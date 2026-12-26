/* xaudio_out.c: a stream of 16-bit stereo sound to the default device, asked for block by block */
#pragma once

typedef void (*xaudio_mix)(void *block);        /* writes the next block, on the sound's own thread */

/* `rate` samples a second, blocks of `frames` samples; `paused` is read again and again: while it is not 0, no sound is
   asked for and none is played. 0 when there is no memory or no thread for it; a missing device is no error */
int xaudio_Open(unsigned rate, unsigned frames, xaudio_mix mix_block, const volatile unsigned char *paused);
void xaudio_Close(void);
