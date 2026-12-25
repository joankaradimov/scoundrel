/* pc_cifr_effects.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

char *pc_cifr_effect_names[20] = {
    "GForce", "Acceleration2", "Acceleration2", "StartSpecial", "EndSpecial", "Special_Y", "StartSpecial_V",
    "EndSpecial_V", "PrimaryWeapon", "SecondaryWeapon", "ActivateTow", "ReleaseTow", "EnemyFire2", "GndCollision",
    "ObjCollision", "DevSuck", "Shockwave", "Crashing", "Exploding"
};
int pc_cifr_name_index_last[6] = {0, 7, 8, 11, 14, 18};
int pc_cifr_axis_limits[9][8] = {
    {-600, 600, -800, 800, -600, 600, -800, 800},
    {-600, 600, -800, 800, -600, 600, -800, 800},
    {-600, 600, -800, 800, -600, 500, -800, 700},
    {-600, 600, -800, 800, -450, 450, -600, 600},
    {-600, 600, -800, 800, -600, 600, -800, 800},
    {-600, 600, -800, 800, -600, 600, -800, 800},
    {-600, 600, -800, 800, -600, 600, -800, 800},
    {-600, 600, -800, 800, -600, 600, -800, 800},
    {-600, 600, -800, 800, -600, 600, -800, 800}
};
byte pc_cifr_loaded_craft = 9;
float pc_cifr_axis_clamp[8] = {-6e+02f, 6e+02f, -8e+02f, 8e+02f, -6e+02f, 6e+02f, -8e+02f, 8e+02f};
float pc_cifr_axis_duration_x;
float pc_cifr_axis_duration_y;
byte pc_cifr_effect_started[19];
cifr_project pc_cifr_project;
