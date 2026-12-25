/* ai.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

int PlayerTargetChance[4] = {20, 40, 60, 80};
int PlayerFireConeChance[4] = {0, 20, 40, 60};
AI_PROBE_GROUP ProbeGroups[8] = {
    {.SphereOnly = 1},
    {.Group = 1, .SphereOnly = 1},
    {.Group = 5, .SphereOnly = 1},
    {.Group = 6},
    {.Group = 7, .SphereOnly = 1},
    {.Group = 8},
    {.Group = 9, .SphereOnly = 1},
    {.Group = 255, .SphereOnly = 1}
};
float SpreadYaw;
float SpreadPitch;
