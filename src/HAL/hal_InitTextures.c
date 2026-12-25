#include "rs3d_decls.h"

/* obj@0x5696a0: sets up the texture and palette tables of the back end in use, Glide or Direct3D
   (hal_driver). hal.c calls it whenever it initializes its logic level, at the start and after a change of
   the resolution. */

#ifndef HAL_DRIVER_GLIDE
#define HAL_DRIVER_GLIDE 0
#endif
#ifndef HAL_DRIVER_D3D
#define HAL_DRIVER_D3D 1
#endif

/* Initialises the texture and palette tables of the current driver. */
void __cdecl hal_InitTextures(void)
{
    switch (hal_driver) {
    case HAL_DRIVER_GLIDE:
        hal_glide_InitTextures();
        break;
    case HAL_DRIVER_D3D:
        hal_d3d_InitTextures();
        break;
    }
}
