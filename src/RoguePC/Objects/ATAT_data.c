/* ATAT.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

float atat_lod_dists = 22.0f;
float atat_stopped_lod_dists = 22.0f;
hal_vec3 atat_forward = {.z = 1.0f};
hal_vec3 atat_shot_scale = {.x = 3.0f, .y = 3.0f, .z = 3.0f};
float atat_step_times[9] = {0.139f, 0.202f, 0.378f, 0.447f, 0.632f, 0.712f, 0.881f, 0.954f, 2.0f};
char atat_step_sounds[8] = {0, 1, 0, 1, 0, 1, 0, 1};
char *atat_point_names[9] = {"llft", "llrt", "rlrt", "rlft", "llfb", "llrb", "rlrb", "rlfb"};
