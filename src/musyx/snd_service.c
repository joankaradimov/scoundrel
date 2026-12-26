#include "rs3d_decls.h"

/* MusyX's helpers without a home of their own: a pseudo-random number, which the macro commands
   with a random wait, loop count, branch or key draw, and a sine, which moves the voices' LFOs and
   their vibrato. The only state is the last random number, last_rnd. */

#ifndef SND_RND_FACTOR
#define SND_RND_FACTOR 0xa8351d63
#endif

/* A full turn of sndSin's angle is 4096; the table holds the first quarter of it. */
#ifndef SIN_ANGLE_MASK
#define SIN_ANGLE_MASK 0xfff
#endif
#ifndef SIN_QUARTER
#define SIN_QUARTER 1024
#endif
#ifndef SIN_QUARTER_MASK
#define SIN_QUARTER_MASK 0x3ff
#endif

/* Returns the next pseudo-random number, 0 to 0xffff: last_rnd is multiplied by a constant, and
   bits 6 to 21 of the product are the result. */
ushort __cdecl sndRand(void)
{
    last_rnd *= SND_RND_FACTOR;
    return (ushort)(last_rnd >> 6);
}

/* Returns the sine of an angle, with 4096 for 1.0. A full turn is 4096 too, and the bits of the
   angle above that are ignored. The second quarter reads the table backwards, the third and the
   fourth are the first two negated. */
short __fastcall sndSin(ushort angle)
{
    angle &= SIN_ANGLE_MASK;
    if (angle < SIN_QUARTER) {
        return sndSintab[angle];
    }
    if (angle < 2 * SIN_QUARTER) {
        return sndSintab[SIN_QUARTER_MASK - (angle & SIN_QUARTER_MASK)];
    }
    if (angle < 3 * SIN_QUARTER) {
        return (short)-sndSintab[angle & SIN_QUARTER_MASK];
    }
    return (short)-sndSintab[SIN_QUARTER_MASK - (angle & SIN_QUARTER_MASK)];
}
