#include "rs3d_decls.h"

/* Random: the pseudo-random numbers of the front end, a linear congruential generator that seeds itself on
   its first call. Scripts call it as a native, and a graphic takes a random frame with it. */

/* Returns a pseudo-random number in 0..range-1 from a 32-bit linear congruential generator, seeded on its first call from this function's own address plus whatever the stack holds in the dword 0x80 bytes past its parameter ([EBP + 0x88]). */
int __cdecl Random(int range)
{
    if (random_seed_needed) {
        random_seed_needed = 0;
        /* note: (&range)[32] is the dword 0x80 bytes past range ([EBP + 0x88]), outside this
           function's frame: whatever the stack holds there seeds the generator. Called by
           swe_GraphicAnimate (one argument pushed), it lies past that caller's parameters.
           Random is also the script native "Random" (rogue_script_natives[2]), which the
           interpreter's code_callfunction calls with 16 arguments pushed: from there it is a
           dword of code_callfunction's own frame, which that function does not write before
           the call. */
        random_seed = (&range)[32] + (uint)Random;
    }
    random_seed = random_seed * 0x1502f8a3 + 0x335570f;
    return (((random_seed >> 3) & 0xffff) * range) >> 16;
}
