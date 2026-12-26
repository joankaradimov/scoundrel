/* The sound's way out: XAudio2, which is a part of Windows 10 and later (xaudio2.h loads its library at run time;
   without it the game is silent). This file takes the place of the original's DirectSound code (not in the original). A
   thread of its own asks for the sound one block at a time and keeps BLOCKS_AHEAD blocks waiting, so what is mixed now
   is heard about 80 ms later. The original mixed 340 ms ahead, and 680 ms on Windows NT and everything that came after
   it.
   Without a sound device, or when the device goes away, the blocks are still asked for at the same pace, because the
   music and the effects keep their time by them, and the device is looked for again every two seconds. */
#define COBJMACROS
#define WIN32_LEAN_AND_MEAN
#define _WIN32_WINNT 0x0A00
#include <windows.h>
#include <objbase.h>
#include <xaudio2.h>
#include "xaudio_out.h"

#define BLOCKS_AHEAD 4
#define RETRY_MS 2000

static WAVEFORMATEX format;
static unsigned block_frames;
static xaudio_mix mix;
static const volatile unsigned char *paused;
static BYTE *blocks;                            /* BLOCKS_AHEAD of them, used in turn */
static HANDLE thread, stop_event, block_event;
static volatile LONG device_lost;

static IXAudio2 *engine;
static IXAudio2MasteringVoice *master;
static IXAudio2SourceVoice *voice;

static void STDMETHODCALLTYPE on_block_end(IXAudio2VoiceCallback *This, void *context) { SetEvent(block_event); }
static void STDMETHODCALLTYPE on_nothing(IXAudio2VoiceCallback *This) { }
static void STDMETHODCALLTYPE on_pass_start(IXAudio2VoiceCallback *This, UINT32 bytes) { }
static void STDMETHODCALLTYPE on_block(IXAudio2VoiceCallback *This, void *context) { }
static void STDMETHODCALLTYPE on_voice_error(IXAudio2VoiceCallback *This, void *context, HRESULT error)
{
    InterlockedExchange(&device_lost, 1);
    SetEvent(block_event);
}
static IXAudio2VoiceCallbackVtbl voice_calls = {
    on_pass_start, on_nothing, on_nothing, on_block, on_block_end, on_block, on_voice_error
};
static IXAudio2VoiceCallback voice_callback = { &voice_calls };

static void STDMETHODCALLTYPE on_engine_pass(IXAudio2EngineCallback *This) { }
static void STDMETHODCALLTYPE on_engine_error(IXAudio2EngineCallback *This, HRESULT error)
{
    InterlockedExchange(&device_lost, 1);
    SetEvent(block_event);
}
static IXAudio2EngineCallbackVtbl engine_calls = { on_engine_pass, on_engine_pass, on_engine_error };
static IXAudio2EngineCallback engine_callback = { &engine_calls };

static void close_device(void)
{
    if (voice != NULL)
        IXAudio2SourceVoice_DestroyVoice(voice);
    if (master != NULL)
        IXAudio2MasteringVoice_DestroyVoice(master);
    if (engine != NULL)
        IXAudio2_Release(engine);
    voice = NULL;
    master = NULL;
    engine = NULL;
}

static BOOL open_device(void)
{
    InterlockedExchange(&device_lost, 0);
    if (SUCCEEDED(XAudio2Create(&engine, 0, XAUDIO2_USE_DEFAULT_PROCESSOR))
        && SUCCEEDED(IXAudio2_RegisterForCallbacks(engine, &engine_callback))
        && SUCCEEDED(IXAudio2_CreateMasteringVoice(engine, &master, XAUDIO2_DEFAULT_CHANNELS, XAUDIO2_DEFAULT_SAMPLERATE,
                                                   0, NULL, NULL, AudioCategory_GameEffects))
        && SUCCEEDED(IXAudio2_CreateSourceVoice(engine, &voice, &format, XAUDIO2_VOICE_NOPITCH, XAUDIO2_DEFAULT_FREQ_RATIO,
                                                &voice_callback, NULL, NULL))
        && SUCCEEDED(IXAudio2SourceVoice_Start(voice, 0, XAUDIO2_COMMIT_NOW)))
        return TRUE;
    close_device();
    return FALSE;
}

/* asks for blocks until enough of them wait */
static void fill(unsigned *next)
{
    XAUDIO2_VOICE_STATE state;
    XAUDIO2_BUFFER buffer = { 0 };

    IXAudio2SourceVoice_GetState(voice, &state, XAUDIO2_VOICE_NOSAMPLESPLAYED);
    while (state.BuffersQueued < BLOCKS_AHEAD && !device_lost) {
        buffer.AudioBytes = block_frames * format.nBlockAlign;
        buffer.pAudioData = blocks + *next * buffer.AudioBytes;
        mix((void *)buffer.pAudioData);
        if (FAILED(IXAudio2SourceVoice_SubmitSourceBuffer(voice, &buffer, NULL)))
            InterlockedExchange(&device_lost, 1);
        *next = (*next + 1) % BLOCKS_AHEAD;
        state.BuffersQueued++;
    }
}

static DWORD WINAPI feed(void *opened)
{
    HANDLE events[2] = { stop_event, block_event };
    BOOL com = SUCCEEDED(CoInitializeEx(NULL, COINIT_MULTITHREADED));
    BOOL running = open_device(), halted = FALSE;
    DWORD block_ms = block_frames * 1000 / format.nSamplesPerSec, last_try = GetTickCount();
    unsigned next = 0;

    SetEvent((HANDLE)opened);
    /* without a device the wait for the event that never comes is the block's own length */
    while (WaitForMultipleObjects(2, events, FALSE, running && !halted ? 100 : block_ms) != WAIT_OBJECT_0) {
        if (running && device_lost) {
            close_device();
            running = FALSE;
            last_try = GetTickCount();
        }
        if (!running && GetTickCount() - last_try >= RETRY_MS) {
            running = open_device();
            halted = FALSE;
            last_try = GetTickCount();
        }
        if (*paused) {
            if (running && !halted)
                IXAudio2SourceVoice_Stop(voice, 0, XAUDIO2_COMMIT_NOW);
            halted = TRUE;
            continue;
        }
        if (running && halted)
            IXAudio2SourceVoice_Start(voice, 0, XAUDIO2_COMMIT_NOW);
        halted = FALSE;
        if (running)
            fill(&next);
        else
            mix(blocks);
    }
    close_device();
    if (com)
        CoUninitialize();
    return 0;
}

int xaudio_Open(unsigned rate, unsigned frames, xaudio_mix mix_block, const volatile unsigned char *pause_flag)
{
    HANDLE opened;

    format.wFormatTag = WAVE_FORMAT_PCM;
    format.nChannels = 2;
    format.nSamplesPerSec = rate;
    format.wBitsPerSample = 16;
    format.nBlockAlign = 4;
    format.nAvgBytesPerSec = rate * 4;
    block_frames = frames;
    mix = mix_block;
    paused = pause_flag;
    blocks = HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, BLOCKS_AHEAD * frames * 4);
    if (blocks == NULL)
        return 0;
    stop_event = CreateEventA(NULL, TRUE, FALSE, NULL);
    block_event = CreateEventA(NULL, FALSE, TRUE, NULL);        /* set: the first blocks are asked for at once */
    opened = CreateEventA(NULL, TRUE, FALSE, NULL);
    thread = CreateThread(NULL, 0, feed, opened, 0, NULL);
    if (thread != NULL) {
        SetThreadPriority(thread, THREAD_PRIORITY_TIME_CRITICAL);
        WaitForSingleObject(opened, INFINITE);
    }
    CloseHandle(opened);
    return thread != NULL;
}

void xaudio_Close(void)
{
    if (thread == NULL)
        return;
    SetEvent(stop_event);
    WaitForSingleObject(thread, INFINITE);
    CloseHandle(thread);
    CloseHandle(stop_event);
    CloseHandle(block_event);
    HeapFree(GetProcessHeap(), 0, blocks);
    thread = NULL;
}
