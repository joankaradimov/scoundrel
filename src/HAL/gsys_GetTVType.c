#include "rs3d_decls.h"

/* obj@0x584570: the type of the TV system, which the PC does not have. The game's N64 build takes it from the
   console: there it is TV_TYPE_NTSC, TV_TYPE_PAL or TV_TYPE_MPAL. load_save_IsPAL compares it with TV_TYPE_PAL,
   and by its answer, here always false, title.c picks the marks on its logo and the set of legal lines, and
   leaves the language entry out of the settings menu; for the same reason the game does not ask for a
   language at its first start. */

/* the types of TV system */
#ifndef TV_TYPE_NTSC
#define TV_TYPE_NTSC 0
#endif
#ifndef TV_TYPE_PAL
#define TV_TYPE_PAL 1
#endif
#ifndef TV_TYPE_MPAL
#define TV_TYPE_MPAL 2
#endif
#ifndef TV_TYPE_NONE
#define TV_TYPE_NONE 3
#endif

/* Returns the type of the TV system: TV_TYPE_NONE, always. */
byte __cdecl gsys_GetTVType(void)
{
    return TV_TYPE_NONE;
}
