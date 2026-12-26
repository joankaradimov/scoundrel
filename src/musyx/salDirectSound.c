#include "rs3d_platform.h"
#include "rs3d_decls.h"

/* MusyX's sound output through DirectSound. It opens the device with a primary and a looping secondary buffer, and a
   periodic callback (a multimedia timer, or a thread that waits for DirectSound's position events) keeps the secondary
   buffer filled: each service of it runs the sequencer, the synthesizer, the streams and the mixer for as many blocks as
   there is room for. The hw functions at the end start and stop all of it for the sound library's start-up and shutdown.
   The module keeps the DirectSound objects, the list of devices, the place to write next, two semaphores and the times
   the parts of a service took. */

/* The platform's constants, by the names of its headers. */
#ifndef INFINITE
#define INFINITE 0xffffffff
#endif
#ifndef WAIT_OBJECT_0
#define WAIT_OBJECT_0 0
#endif
#ifndef TIME_PERIODIC
#define TIME_PERIODIC 0x1
#endif
#ifndef VER_PLATFORM_WIN32_WINDOWS
#define VER_PLATFORM_WIN32_WINDOWS 1
#endif
#ifndef WAVE_FORMAT_PCM
#define WAVE_FORMAT_PCM 1
#endif
#ifndef DS_OK
#define DS_OK 0
#endif
#ifndef DSSCL_EXCLUSIVE
#define DSSCL_EXCLUSIVE 3
#endif
#ifndef DSCAPS_PRIMARYSTEREO
#define DSCAPS_PRIMARYSTEREO 0x2
#endif
#ifndef DSCAPS_PRIMARY16BIT
#define DSCAPS_PRIMARY16BIT 0x8
#endif
#ifndef DSBCAPS_PRIMARYBUFFER
#define DSBCAPS_PRIMARYBUFFER 0x1
#endif
#ifndef DSBCAPS_STICKYFOCUS
#define DSBCAPS_STICKYFOCUS 0x4000
#endif
#ifndef DSBCAPS_GETCURRENTPOSITION2
#define DSBCAPS_GETCURRENTPOSITION2 0x10000
#endif
#ifndef DSBPLAY_LOOPING
#define DSBPLAY_LOOPING 0x1
#endif
#ifndef DSBSTATUS_PLAYING
#define DSBSTATUS_PLAYING 0x1
#endif
#ifndef DSBSTATUS_BUFFERLOST
#define DSBSTATUS_BUFFERLOST 0x2
#endif
#ifndef DSBPN_OFFSETSTOP
#define DSBPN_OFFSETSTOP 0xffffffff
#endif

/* The runtime's constants for _control87, by the names of <float.h>. */
#ifndef _MCW_EM
#define _MCW_EM 0x0008001f
#endif
#ifndef _MCW_IC
#define _MCW_IC 0x00040000
#endif
#ifndef _MCW_RC
#define _MCW_RC 0x00000300
#endif
#ifndef _MCW_PC
#define _MCW_PC 0x00030000
#endif
#ifndef _RC_NEAR
#define _RC_NEAR 0x00000000
#endif
#ifndef _PC_24
#define _PC_24 0x00020000
#endif

/* the x87 control word as FINIT leaves it, and its two bits for the precision, which are 0 for single precision */
#ifndef FPU_CW_INIT
#define FPU_CW_INIT 0x37f
#endif
#ifndef FPU_CW_PRECISION
#define FPU_CW_PRECISION 0x300
#endif

/* what the functions that open the output return besides 0 */
#ifndef SAL_ERR_DIRECTSOUND
#define SAL_ERR_DIRECTSOUND 1       /* a DirectSound call failed, or there is no device */
#endif
#ifndef SAL_ERR_NO_MEMORY
#define SAL_ERR_NO_MEMORY 3         /* no memory for mixBuffer; salSetupMixer has 3 for its buses, too */
#endif

/* the entries of deviceList */
#ifndef SAL_MAX_DEVICES
#define SAL_MAX_DEVICES 8
#endif

/* the time from one service of the output to the next, in milliseconds */
#ifndef SAL_SERVICE_PERIOD
#define SAL_SERVICE_PERIOD 40
#endif
/* how far ahead of the play cursor the output is written, in service periods; on Windows NT it is twice as far */
#ifndef SAL_WRITE_AHEAD_PERIODS
#define SAL_WRITE_AHEAD_PERIODS 8.5f
#endif
/* the blocks mixed for a second of sound, before their length is rounded down to a multiple of 16 frames */
#ifndef SAL_BLOCKS_PER_SECOND
#define SAL_BLOCKS_PER_SECOND 50
#endif

/* salSetupMixer's format; salMix0 alone reads it */
#ifndef MIX0_FORMAT_8BIT_MONO
#define MIX0_FORMAT_8BIT_MONO 0x8
#endif
#ifndef MIX0_FORMAT_16BIT_STEREO
#define MIX0_FORMAT_16BIT_STEREO 0x11
#endif

/* The runtime's functions for the FPU's control word, as <float.h> declares them: the sources include no system
   header. */
void __cdecl _fpreset(void);
unsigned int __cdecl _control87(unsigned int newValue, unsigned int mask);

/* Brings the secondary buffer into the state outputPaused asks for and tells how much may be mixed now. A lost buffer is
   restored, a stopped one is started, looping, and with outputPaused a playing one is stopped. The result is true where
   there is room between the place to write next and writeAheadBytes ahead of the play cursor: then *buffer is mixBuffer
   and *bytes the room, rounded up to a multiple of 16 frames. It is false, and the two are not set, while the output is
   paused, where there is no room, and where the buffer cannot be restored or its position read. */
bool __fastcall salGetOutputBuffer(void **buffer, uint *bytes)
{
    DWORD status;
    DWORD playCursor;
    DWORD writeCursor;
    int space;      /* first the place to write next, unwrapped, then the bytes free, then those to mix */

    secondaryBuffer->lpVtbl->GetStatus(secondaryBuffer, &status);
    if ((status & DSBSTATUS_BUFFERLOST) != 0) {
        if (secondaryBuffer->lpVtbl->Restore(secondaryBuffer) != DS_OK) {
            restoreErrors++;
            return false;
        }
    }
    secondaryBuffer->lpVtbl->GetStatus(secondaryBuffer, &status);
    if ((status & DSBSTATUS_PLAYING) == 0) {
        if (outputPaused != 0) {
            return false;
        }
        secondaryBuffer->lpVtbl->Play(secondaryBuffer, 0, 0, DSBPLAY_LOOPING);
        writeOffset = 0;
    } else if (outputPaused != 0) {
        secondaryBuffer->lpVtbl->Stop(secondaryBuffer);
        return false;
    }

    if (secondaryBuffer->lpVtbl->GetCurrentPosition(secondaryBuffer, &playCursor, &writeCursor) == DS_OK) {
        space = writeOffset < playCursor ? writeOffset + secondaryBufferCaps.dwBufferBytes : writeOffset;
        space = playCursor + writeAheadBytes - space;
        if (space > 0) {
            space = ((space / primaryFormat.nBlockAlign + 15) & ~15) * primaryFormat.nBlockAlign;
            *buffer = mixBuffer;
            *bytes = space;
            return true;
        }
    }
    return false;
}

/* Copies the first bytes bytes of mixBuffer into the secondary buffer at writeOffset, going on at its start where its end
   is reached, and moves writeOffset on. The result is false for 0 bytes, and where the buffer cannot be locked (then
   writeOffset stays) or unlocked; the last two are counted in writeErrors. */
bool __fastcall salWriteOutputBuffer(uint bytes)
{
    if (bytes != 0) {
        if (secondaryBuffer->lpVtbl->Lock(secondaryBuffer, writeOffset, bytes, &lockPtr1, &lockBytes1, &lockPtr2,
                                          &lockBytes2, 0) == DS_OK) {
            writeOffset = (writeOffset + bytes) % secondaryBufferCaps.dwBufferBytes;
            if (lockBytes1 != 0) {
                if (bytes >= lockBytes1) {
                    salCopyBuffer(lockPtr1, mixBuffer, lockBytes1);
                    bytes -= lockBytes1;
                } else {
                    salCopyBuffer(lockPtr1, mixBuffer, bytes);
                    bytes = 0;
                }
            }
            if (bytes != 0) {
                if (bytes >= lockBytes2) {
                    salCopyBuffer(lockPtr2, (uchar *)mixBuffer + lockBytes1, lockBytes2);
                } else {
                    salCopyBuffer(lockPtr2, (uchar *)mixBuffer + lockBytes1, bytes);
                }
            }
            if (secondaryBuffer->lpVtbl->Unlock(secondaryBuffer, lockPtr1, lockBytes1, lockPtr2, lockBytes2)
                == DS_OK) {
                return true;
            }
        }
        writeErrors++;
    }
    return false;
}

/* Copies bytes bytes from src to dst, four at a time; the one to three bytes over a multiple of four are left out.
   note: the count is tested behind the first copy: with fewer than four bytes it wraps, and the copy does not stop. */
void __cdecl salCopyBuffer(void *dst, void *src, uint bytes)
{
    uint *to = dst;
    uint *from = src;
    uint count = bytes >> 2;

    do {
        *to++ = *from++;
        count--;
    } while (count != 0);
}

/* One service of the output, for the timer's callback or the thread, which hold irqSemaphore around it. While the output
   and the sound library are up it runs the 3D emitters and then, where salGetOutputBuffer finds room, mixes the room in
   blocks of outputBlockFrames frames, rounded up to whole blocks: before each block the songs and the voices move on by
   its length, and after it the streams are told what was played. The mixed blocks then go to the secondary buffer. The
   times in the ...Ticks variables, serviceInterval, framesToMix and its maximum are statistics that nothing in the
   program reads. */
void __cdecl salCallback(void)
{
    LARGE_INTEGER start;
    LARGE_INTEGER end;
    LARGE_INTEGER synthEnd;
    void *buffer;
    uint avail;
    uint frames;        /* to mix: the room and most of a block, so that whole blocks of it cover the room */
    uint framesDone;

    seqTicks = synthTicks = streamTicks = 0;
    QueryPerformanceCounter(&start);
    if (lastServiceTick != 0) {
        serviceInterval = start.s.LowPart - lastServiceTick;
    } else {
        serviceInterval = 0;
    }
    lastServiceTick = start.s.LowPart;

    if (outputActive != 0 && sndActive != 0) {
        QueryPerformanceCounter(&start);
        s3dHandle();
        QueryPerformanceCounter(&end);
        emitterTicks = end.s.LowPart - start.s.LowPart;

        if (salGetOutputBuffer(&buffer, &avail)) {
            frames = avail / outputFrameBytes + outputBlockFrames - 1;
            framesToMix = frames - frames % outputBlockFrames;
            if (framesToMix > maxFramesToMix) {
                maxFramesToMix = framesToMix;
            }
            framesDone = 0;
            while (frames >= outputBlockFrames) {
                streamCorrectLoops();
                QueryPerformanceCounter(&start);
                seqHandle();
                QueryPerformanceCounter(&end);
                synthHandle();
                QueryPerformanceCounter(&synthEnd);
                seqTicks += end.s.LowPart - start.s.LowPart;
                synthTicks += synthEnd.s.LowPart - end.s.LowPart;

                salMixOutput(salMix0Voice, outputBlockFrames, (uchar *)buffer + framesDone * outputFrameBytes);
                framesDone += outputBlockFrames;
                totalFramesMixed += outputBlockFrames;
                frames -= outputBlockFrames;

                QueryPerformanceCounter(&start);
                streamHandle();
                QueryPerformanceCounter(&end);
                streamTicks += end.s.LowPart - start.s.LowPart;
            }
            salWriteOutputBuffer(framesDone * outputFrameBytes);
        }
    }
}

/* The multimedia timer's callback: services the output once. It does nothing where a service is still running, and waits
   while hwDisableIrq keeps the output out. The first one after salStartCallback sets the FPU of the timer's thread. */
void __stdcall salTimerCallback(UINT uTimerID, UINT uMsg, DWORD_PTR dwUser, DWORD_PTR dw1, DWORD_PTR dw2)
{
    if (WaitForSingleObject(serviceSemaphore, 0) == WAIT_OBJECT_0) {
        WaitForSingleObject(irqSemaphore, INFINITE);
        if (fpuInitPending != 0) {
            salInitFpu();
            fpuInitPending = 0;
        }
        salCallback();
        ReleaseSemaphore(irqSemaphore, 1, NULL);
        ReleaseSemaphore(serviceSemaphore, 1, NULL);
    }
}

/* Resets the calling thread's FPU and sets it to single precision, with every exception masked and rounding to the
   nearest: the control word 0x7f, which fpuControlWord keeps.
   note: the original does it in assembly (FINIT, FSTCW, FLDCW) and works fpuControlWord out from the word it stores. */
void __cdecl salInitFpu(void)
{
    _fpreset();
    fpuControlWord = FPU_CW_INIT & ~FPU_CW_PRECISION;
    _control87(_PC_24 | _RC_NEAR | _MCW_EM, _MCW_PC | _MCW_RC | _MCW_EM | _MCW_IC);
}

/* The thread that services the output where DirectSound tells the play position by events: starts the secondary buffer,
   looping, and then services the output at each event but the last, which DirectSound sets when the buffer stops and
   which ends the thread. Like the timer's callback it leaves a service out while another is running.
   note: a pause stops the buffer (salGetOutputBuffer), and so ends the thread, and the end of the pause does not start
   it again. */
DWORD __stdcall salCallbackThread(LPVOID lpThreadParameter)
{
    DWORD event;

    salInitFpu();
    secondaryBuffer->lpVtbl->Play(secondaryBuffer, 0, 0, DSBPLAY_LOOPING);
    for (;;) {
        event = WaitForMultipleObjects(notifyCount + 1, notifyEvents, false, INFINITE);
        if (event == notifyCount) {
            break;
        }
        if (WaitForSingleObject(serviceSemaphore, 0) == WAIT_OBJECT_0) {
            WaitForSingleObject(irqSemaphore, INFINITE);
            salCallback();
            ReleaseSemaphore(irqSemaphore, 1, NULL);
            ReleaseSemaphore(serviceSemaphore, 1, NULL);
        }
    }
    return 0;
}

/* Starts the callback that keeps the output filled, and takes the output out of a pause. bufferFrames is the length of the
   secondary buffer and rate its frames a second. Where the buffer takes position events, one for each period milliseconds
   of its length and one for its stop, salCallbackThread waits for them; else, and without the memory for them, a timer
   calls salTimerCallback every period milliseconds.
   note: salCreateSecondaryBuffer does not ask for DSBCAPS_CTRLPOSITIONNOTIFY, which DirectSound wants for the events. */
void __fastcall salStartCallback(uint period, uint bufferFrames, uint rate)
{
    HRESULT hr;
    float periodFrames;
    int i;

    outputPaused = 0;
    serviceSemaphore = CreateSemaphoreA(NULL, 1, 1, NULL);
    hr = secondaryBuffer->lpVtbl->QueryInterface(secondaryBuffer, &IID_IDirectSoundNotify,
                                                 (void **)&secondaryBufferNotify);
    if (hr == DS_OK) {
        useNotify = 1;
        periodFrames = (float)rate / 1000.0f * (float)period;
        notifyCount = (int)((float)bufferFrames / periodFrames);
        /* note: where the memory is missing, the notify interface is not released */
        notifyPositions = malloc((notifyCount + 1) * sizeof(DSBPOSITIONNOTIFY));
        if (notifyPositions != NULL) {
            notifyEvents = malloc((notifyCount + 1) * sizeof(HANDLE));
            if (notifyEvents == NULL) {
                free(notifyPositions);
            } else {
                for (i = 0; i < notifyCount; i++) {
                    notifyEvents[i] = CreateEventA(NULL, false, false, NULL);
                    /* note: DirectSound takes the offset in bytes, and this is one in frames */
                    notifyPositions[i].dwOffset = (int)((float)i * periodFrames);
                    notifyPositions[i].hEventNotify = notifyEvents[i];
                }
                notifyEvents[i] = CreateEventA(NULL, false, false, NULL);
                notifyPositions[i].dwOffset = DSBPN_OFFSETSTOP;
                notifyPositions[i].hEventNotify = notifyEvents[i];
                if (secondaryBufferNotify->lpVtbl->SetNotificationPositions(secondaryBufferNotify, notifyCount + 1,
                                                                            notifyPositions) == DS_OK) {
                    callbackThread = CreateThread(NULL, 0, salCallbackThread, NULL, 0, &callbackThreadId);
                    return;
                }
                /* note: the event for the stop stays open */
                for (i = 0; i < notifyCount; i++) {
                    CloseHandle(notifyEvents[i]);
                }
                free(notifyPositions);
                free(notifyEvents);
                secondaryBufferNotify->lpVtbl->Release(secondaryBufferNotify);
            }
        }
    }

    secondaryBufferNotify = NULL;
    useNotify = 0;
    timerPeriod = period;
    fpuInitPending = 1;
    timeBeginPeriod(timerPeriod);
    timerId = timeSetEvent(timerPeriod, 0, salTimerCallback, 0, TIME_PERIODIC);
}

/* Ends what salStartCallback started: the timer, or the position events and their notify interface; then closes
   serviceSemaphore. The thread is not waited for: it ends by itself when the secondary buffer stops.
   note: notifyEvents, the event for the stop and the thread's handle are not given back. */
void __cdecl salStopCallback(void)
{
    uint i;

    switch (useNotify) {
    case 0:
        timeKillEvent(timerId);
        timeEndPeriod(timerPeriod);
        break;
    case 1:
        for (i = 0; i < notifyCount; i++) {
            CloseHandle(notifyEvents[i]);
        }
        secondaryBufferNotify->lpVtbl->Release(secondaryBufferNotify);
        free(notifyPositions);
        break;
    }
    CloseHandle(serviceSemaphore);
}

/* Sets the primary buffer to *rate frames a second, stereo with *stereo other than 0, of *bits bits a sample, makes the
   looping secondary buffer in the same format (two seconds long, or eight on Windows NT) and mixBuffer of the same size,
   and starts the callback. The primary buffer has to exist, and deviceIndex has to say whose it is. The result is 0, and
   then *frames is the secondary buffer's length and deviceName holds the device's description (at most 256 bytes); or
   SAL_ERR_DIRECTSOUND or SAL_ERR_NO_MEMORY, and then the callback does not run.
   note: a secondary buffer that was made before the failure is not released. */
uchar __fastcall salCreateSecondaryBuffer(uint *rate, uchar *stereo, uchar *bits, uint *frames, char *deviceName)
{
    DSBUFFERDESC desc;
    HRESULT hr;
    uchar result;
    uint period;

    result = SAL_ERR_DIRECTSOUND;
    primaryFormat.wFormatTag = WAVE_FORMAT_PCM;
    primaryFormat.nChannels = *stereo != 0 ? 2 : 1;
    primaryFormat.nSamplesPerSec = *rate;
    primaryFormat.nBlockAlign = (WORD)(primaryFormat.nChannels * (*bits >> 3));
    primaryFormat.nAvgBytesPerSec = *rate * primaryFormat.nBlockAlign;
    primaryFormat.wBitsPerSample = *bits;
    primaryFormat.cbSize = 0;
    hr = primaryBuffer->lpVtbl->SetFormat(primaryBuffer, &primaryFormat);
    if (hr == DS_OK) {
        memset(&desc, 0, sizeof(desc));
        desc.dwSize = sizeof(desc);
        desc.dwFlags = DSBCAPS_STICKYFOCUS | DSBCAPS_GETCURRENTPOSITION2;
        desc.dwBufferBytes = (*rate * 2 * primaryFormat.nBlockAlign + 15) & ~15;
        desc.lpwfxFormat = &primaryFormat;
        if (isWindowsNT != 0) {
            desc.dwBufferBytes *= 4;
        }
        hr = directSound->lpVtbl->CreateSoundBuffer(directSound, &desc, &secondaryBuffer, NULL);
        if (hr == DS_OK) {
            memset(&secondaryBufferCaps, 0, sizeof(secondaryBufferCaps));
            secondaryBufferCaps.dwSize = sizeof(secondaryBufferCaps);
            hr = secondaryBuffer->lpVtbl->GetCaps(secondaryBuffer, &secondaryBufferCaps);
            if (hr == DS_OK) {
                mixBuffer = malloc(secondaryBufferCaps.dwBufferBytes);
                if (mixBuffer != NULL) {
                    period = SAL_SERVICE_PERIOD;
                    memset(mixBuffer, 0, secondaryBufferCaps.dwBufferBytes);
                    writeOffset = 0;
                    writeAheadBytes = primaryFormat.nBlockAlign
                                      * (int)((float)*rate / 1000.0f * SAL_WRITE_AHEAD_PERIODS * (float)period);
                    if (isWindowsNT != 0) {
                        writeAheadBytes *= 2;
                    }
                    writeAheadBytes = (writeAheadBytes + 15) & ~15;
                    if (writeAheadBytes > secondaryBufferCaps.dwBufferBytes) {
                        writeAheadBytes = secondaryBufferCaps.dwBufferBytes;
                    }
                    /* full volume */
                    secondaryBuffer->lpVtbl->SetVolume(secondaryBuffer, 0);
                    primaryBuffer->lpVtbl->SetVolume(primaryBuffer, 0);
                    irqSemaphore = CreateSemaphoreA(NULL, 1, 1, NULL);
                    *frames = secondaryBufferCaps.dwBufferBytes / primaryFormat.nBlockAlign;
                    salStartCallback(period, *frames, *rate);
                    strcpy(deviceName, deviceList[deviceIndex].description);
                    return 0;
                }
                result = SAL_ERR_NO_MEMORY;
            } else {
                salReportDirectSoundError("Could not get caps of secondary buffer", hr);
            }
        } else {
            salReportDirectSoundError("Could not create secondary buffer", hr);
        }
    } else {
        salReportDirectSoundError("Could not set format of primary buffer", hr);
    }
    return result;
}

/* Is told of six of the DirectSound calls that can fail while the output is opened, with a text and the call's result,
   and does nothing with them in this build. It is not told when DirectSoundEnumerateA, DirectSoundCreate, SetVolume or a
   call for the position events fails. */
void __fastcall salReportDirectSoundError(char *message, HRESULT result)
{
}

/* Opens the output on the first DirectSound device that takes every step: exclusive for the window hwnd, with a primary
   buffer and what salCreateSecondaryBuffer makes. *rate is the frames a second to use. *stereo and *bits are only set: to
   the best the device's primary buffer can do, 1 or 0 and 16 or 8. *frames becomes the secondary buffer's length and
   deviceName gets the device's description. The result is 0; or SAL_ERR_DIRECTSOUND or what salCreateSecondaryBuffer
   returned for the last device that came so far, and then no device is open and directSound is NULL. */
uchar __fastcall salInitDirectSound(HWND hwnd, uint *rate, uchar *stereo, uchar *bits, uint *frames, char *deviceName)
{
    _OSVERSIONINFOA osVersion;
    DSCAPS caps;
    DSBUFFERDESC desc;
    HRESULT hr;
    uchar result;
    int i;

    *deviceName = '\0';
    osVersion.dwOSVersionInfoSize = sizeof(osVersion);
    GetVersionExA(&osVersion);
    isWindowsNT = osVersion.dwPlatformId != VER_PLATFORM_WIN32_WINDOWS;
    mixBuffer = NULL;
    result = SAL_ERR_DIRECTSOUND;
    deviceCount = 0;
    if (DirectSoundEnumerateA(salEnumDeviceCallback, NULL) == DS_OK) {
        for (i = 0; i < deviceCount; i++) {
            if (DirectSoundCreate(deviceList[i].no_guid != 0 ? NULL : &deviceList[i].guid, &directSound, NULL)
                == DS_OK) {
                hr = directSound->lpVtbl->SetCooperativeLevel(directSound, hwnd, DSSCL_EXCLUSIVE);
                if (hr == DS_OK) {
                    memset(&caps, 0, sizeof(caps));
                    caps.dwSize = sizeof(caps);
                    hr = directSound->lpVtbl->GetCaps(directSound, &caps);
                    if (hr == DS_OK) {
                        *stereo = (caps.dwFlags & DSCAPS_PRIMARYSTEREO) != 0;
                        *bits = (caps.dwFlags & DSCAPS_PRIMARY16BIT) != 0 ? 16 : 8;
                        memset(&desc, 0, sizeof(desc));
                        desc.dwSize = sizeof(desc);
                        desc.dwFlags = DSBCAPS_PRIMARYBUFFER;
                        desc.dwBufferBytes = 0;
                        desc.lpwfxFormat = NULL;
                        hr = directSound->lpVtbl->CreateSoundBuffer(directSound, &desc, &primaryBuffer, NULL);
                        if (hr == DS_OK) {
                            deviceIndex = (ushort)i;
                            result = salCreateSecondaryBuffer(rate, stereo, bits, frames, deviceName);
                            if (result == 0) {
                                return result;
                            }
                        } else {
                            salReportDirectSoundError("Could not create primary sound buffer", hr);
                        }
                    } else {
                        salReportDirectSoundError("Could not get DirectSound capabilities", hr);
                    }
                } else {
                    salReportDirectSoundError("Could not set cooperative level", hr);
                }
                directSound->lpVtbl->Release(directSound);
            }
        }
    }
    directSound = NULL;
    return result;
}

/* DirectSoundEnumerateA's callback: adds a device to deviceList, with its description and its GUID, or with no_guid set
   for the default device, which has none. The result ends the list once SAL_MAX_DEVICES are in it.
   note: a description of 256 characters or more would run on past the room it has. */
WINBOOL __stdcall salEnumDeviceCallback(LPGUID guid, LPCSTR description, LPCSTR module, LPVOID context)
{
    if (guid != NULL) {
        deviceList[deviceCount].guid = *guid;
        deviceList[deviceCount].no_guid = 0;
    } else {
        deviceList[deviceCount].no_guid = 1;
    }
    strcpy(deviceList[deviceCount].description, description);
    deviceCount++;
    return deviceCount < SAL_MAX_DEVICES;
}

/* Stops the output and releases the secondary buffer, once a service that is running has ended; the device and the
   primary buffer stay for salCreateSecondaryBuffer. The result is true where nothing else holds the secondary buffer.
   Where the buffer cannot be stopped, nothing else happens and the result is false.
   note: mixBuffer and irqSemaphore stay too, and salCreateSecondaryBuffer makes new ones without giving them back. */
bool __cdecl salReleaseSecondaryBuffer(void)
{
    bool ok;

    ok = false;
    if (secondaryBuffer->lpVtbl->Stop(secondaryBuffer) == DS_OK) {
        WaitForSingleObject(irqSemaphore, INFINITE);
        salStopCallback();
        if (secondaryBuffer->lpVtbl->Release(secondaryBuffer) == 0) {
            ok = true;
        }
        ReleaseSemaphore(irqSemaphore, 1, NULL);
    }
    return ok;
}

/* Closes the output: stops the secondary buffer and, once a service that is running has ended, the callback, and releases
   the secondary buffer, the primary buffer and the device, each only where nothing else held the one before. Where the
   buffer cannot be stopped, the callback goes on and nothing is released. irqSemaphore is closed and mixBuffer freed in
   any case, also with no device open.
   note: the result looks turned round: it is true where no device was open or where the device is still held by others,
   and false where all went well and where a step before the device's failed. hwExit does not read it. */
bool __cdecl salExitDirectSound(void)
{
    bool result;

    result = false;
    if (directSound != NULL) {
        if (secondaryBuffer->lpVtbl->Stop(secondaryBuffer) == DS_OK) {
            WaitForSingleObject(irqSemaphore, INFINITE);
            salStopCallback();
            if (secondaryBuffer->lpVtbl->Release(secondaryBuffer) == 0) {
                if (primaryBuffer->lpVtbl->Release(primaryBuffer) == 0) {
                    if (directSound->lpVtbl->Release(directSound) != 0) {
                        result = true;
                    }
                }
            }
            ReleaseSemaphore(irqSemaphore, 1, NULL);
        }
    } else {
        result = true;
    }
    CloseHandle(irqSemaphore);
    if (mixBuffer != NULL) {
        free(mixBuffer);
    }
    return result;
}

/* Opens the output for the window hwnd at *frq frames a second, in the best format of the first device that works, and
   sets the mixer up for numVoices voices; maxdelay and flags are salSetupMixer's. *frq stays as it is. The result is 0, or
   the error of the step that failed: a mixer that fails leaves the device open and the callback running, which does
   nothing then. */
uint __fastcall hwInit(HWND hwnd, uint *frq, ushort numVoices, uchar numStudios, uint maxdelay, uint flags)
{
    uchar bits;
    uchar stereo;
    uint frames;
    uchar err;

    bits = 16;
    stereo = 1;
    err = salInitDirectSound(hwnd, frq, &stereo, &bits, &frames, sndPlayBackInfo.devname);
    if (err == 0) {
        err = salInitOutput(*frq, stereo, bits, frames, numVoices, numStudios, maxdelay, flags);
    }
    return err;
}

/* Sets the length of a block and the mixer for an output of rate frames a second, stereo with stereo other than 0, of 16
   or 8 bits a sample; frames is the secondary buffer's length. The result is salSetupMixer's: with 0 the output is
   described in sndPlayBackInfo, for sndGetPlayBackInfo, and outputActive lets the callback do its work; else both stay as
   they were. */
uchar __fastcall salInitOutput(uint rate, uchar stereo, uchar bits, uint frames, ushort voices, uchar numStudios,
                               uint maxdelay, uint flags)
{
    uchar result;

    outputBlockFrames = rate / SAL_BLOCKS_PER_SECOND & ~15;
    if (bits == 16) {
        result = salSetupMixer(salMix0Voice, voices, rate, MIX0_FORMAT_16BIT_STEREO, numStudios, frames, maxdelay,
                               flags);
    } else {
        result = salSetupMixer(salMix0Voice, voices, rate, MIX0_FORMAT_8BIT_MONO, numStudios, frames, maxdelay,
                               flags);
    }
    if (result == 0) {
        sndPlayBackInfo.frq = rate;
        sndPlayBackInfo.bits = bits;
        sndPlayBackInfo.stereo = stereo;
        strcpy(sndPlayBackInfo.version_text, "DirectSound, V2.0 (Nov 10 1998)");
        outputFrameBytes = stereo != 0 ? bits >> 2 : bits >> 3;
        totalFramesMixed = 0;
        outputActive = 1;
    }
    return result;
}

/* Opens the output again after hwReExit, on the device that is still open: 16-bit stereo at *frq frames a second, with
   the mixer set up for numVoices voices and one studio; maxdelay and flags are salSetupMixer's. The result is 0, or the
   error of the step that failed. */
int __fastcall hwReInit(uint *frq, ushort numVoices, uint maxdelay, uint flags)
{
    uchar bits;
    uchar stereo;
    uint frames;
    uchar err;

    bits = 16;
    stereo = 1;
    err = salCreateSecondaryBuffer(frq, &stereo, &bits, &frames, sndPlayBackInfo.devname);
    if (err == 0) {
        err = salInitOutput(*frq, stereo, bits, frames, numVoices, 1, maxdelay, flags);
    }
    return err;
}

/* Closes the output for good, for sndQuit: from here on the callback mixes nothing, and the DirectSound device and the
   mixer's buses are given back. */
void __cdecl hwExit(void)
{
    outputActive = 0;
    salExitDirectSound();
    salExitMixer();
}

/* Closes the output for sndShutdown, so that hwReInit can open it again: the secondary buffer and the mixer's buses are
   given back, and the DirectSound device stays open. */
void __cdecl hwReExit(void)
{
    salReleaseSecondaryBuffer();
    salExitMixer();
}
