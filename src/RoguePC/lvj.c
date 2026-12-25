#include "rs3d_decls.h"

/* lvj: the script that level_scripts has for level 19, four hooks that do nothing. The levels to fly end at
   18; 19 is the number of the cut scene with the logos, which runs no level script. */

/* Level j's start function (level table slot 0): does nothing and returns 0. */
int __cdecl lvj_Init(void)
{
    return 0;
}

/* Level j's restart hook (level table slot 1): does nothing and returns 0. */
int __cdecl lvj_Restart(void)
{
    return 0;
}

/* Level j's exit function (level table slot 2): does nothing and returns 0. */
int __cdecl lvj_CalculateFriendliesSaved(void)
{
    return 0;
}

/* Level j's per-frame objective check (level table slot 3): does nothing and returns 0. */
int __cdecl lvj_CheckComplexObjectives(float dt)
{
    return 0;
}
