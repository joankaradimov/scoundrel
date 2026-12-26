/* salDirectSound.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

GUID IID_IDirectSoundNotify = {
    .Data1 = 0xb0210783u,
    .Data2 = 35277,
    .Data3 = 4560,
    .Data4 = {175, 8, 0, 160, 201, 37, 205, 22}
};
void *lockPtr1;
void *lockPtr2;
DWORD lockBytes1;
DWORD lockBytes2;
byte isWindowsNT;
HANDLE irqSemaphore;
uint fpuControlWord;
byte outputPaused;
uint outputFrameBytes;
uint writeOffset;
void *mixBuffer;
uint totalFramesMixed;
MMRESULT timerId;
uint timerPeriod;
byte fpuInitPending;
byte useNotify;
HANDLE serviceSemaphore;
HANDLE callbackThread;
DWORD callbackThreadId;
uint notifyCount;
DSBPOSITIONNOTIFY *notifyPositions;
HANDLE *notifyEvents;
uint writeAheadBytes;
byte outputActive;
uint writeErrors;
uint restoreErrors;
uint lastServiceTick;
uint maxFramesToMix;
uint seqTicks;
SAL_DEVICE deviceList[8];
WAVEFORMATEX primaryFormat;
uint synthTicks;
uint framesToMix;
uint streamTicks;
SAL_MIX0_VOICE salMix0Voice[64];
LPDIRECTSOUNDNOTIFY secondaryBufferNotify;
LPDIRECTSOUNDBUFFER primaryBuffer;
LPDIRECTSOUND directSound;
ushort deviceCount;
LPDIRECTSOUNDBUFFER secondaryBuffer;
DSBCAPS secondaryBufferCaps;
uint serviceInterval;
uint emitterTicks;
ushort deviceIndex;
