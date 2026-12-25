/* math_utility.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

hal_vec3 math_utility_box_corners[8] = {
    {.x = -1.0f, .y = -1.0f, .z = -1.0f},
    {.x = 1.0f, .y = 1.0f, .z = -1.0f},
    {.x = 1.0f, .y = -1.0f, .z = -1.0f},
    {.x = -1.0f, .y = 1.0f, .z = -1.0f},
    {.x = -1.0f, .y = -1.0f, .z = 1.0f},
    {.x = 1.0f, .y = 1.0f, .z = 1.0f},
    {.x = 1.0f, .y = -1.0f, .z = 1.0f},
    {.x = -1.0f, .y = 1.0f, .z = 1.0f}
};
byte math_utility_box_edges[12][2] = {
    {0, 2},
    {1, 2},
    {1, 3},
    {0, 3},
    {4, 6},
    {5, 6},
    {5, 7},
    {4, 7},
    {0, 4},
    {2, 6},
    {3, 7},
    {1, 5}
};
