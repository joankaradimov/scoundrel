#include "rs3d_decls.h"

/* obj@0x5696c0: deletes all textures and palettes of the back end in use, Glide or Direct3D (hal_driver),
   when the HAL is shut down. */

#ifndef HAL_DRIVER_GLIDE
#define HAL_DRIVER_GLIDE 0
#endif
#ifndef HAL_DRIVER_D3D
#define HAL_DRIVER_D3D 1
#endif

/* Deletes all textures and palettes of the current driver. */
void __cdecl hal_ExitTextures(void)
{
    switch (hal_driver) {
    case HAL_DRIVER_GLIDE:
        hal_glide_ExitTextures();
        break;
    case HAL_DRIVER_D3D:
        hal_d3d_ExitTextures();
        break;
    }
}
