#include "rs3d_decls.h"

#ifndef GAME_FLAG_HIGH_RES
#define GAME_FLAG_HIGH_RES 0x1 /* the high resolution, which takes the expansion pak; the menu text's name */
#endif
#ifndef LEVEL_CORELLIA
#define LEVEL_CORELLIA 3
#endif
#ifndef LEVEL_GERRARD_V
#define LEVEL_GERRARD_V 4
#endif
#ifndef LEVEL_JADE_MOON
#define LEVEL_JADE_MOON 5
#endif
#ifndef LEVEL_CONSTRUCTION_YARDS
#define LEVEL_CONSTRUCTION_YARDS 6
#endif
#ifndef LEVEL_KILE
#define LEVEL_KILE 7
#endif
#ifndef LEVEL_KESSEL_2
#define LEVEL_KESSEL_2 9
#endif
#ifndef LEVEL_SULLUST
#define LEVEL_SULLUST 13
#endif
#ifndef LEVEL_MOFF_SEERDON
#define LEVEL_MOFF_SEERDON 14
#endif
#ifndef LEVEL_SILVER_BONUS
#define LEVEL_SILVER_BONUS 17
#endif

/* params: settings that the rest of the game asks for by a call: the look of the current level's terrain,
   sky and horizon, from its record in level_params, the size of the screen, and fixed numbers for the
   loading of a level: the size of the tile pool, the room for extra map nodes and which of two models some
   object types take. */

/* Empty: game_start_part2 calls it right before boot_ResetHALAndSound and GameLoop_InitLevel each time it starts a level. */
void __cdecl params_InitLevel(void)
{
}

/* The current level's terrain_format from level_params, or 0 on levels 13, 6 and 7 while bit 0 of current_game.Flags is set. */
uint __cdecl params_GetTerrainFormat(void)
{
    if ((current_game.Flags & GAME_FLAG_HIGH_RES) &&
        (current_game.Level == LEVEL_SULLUST || current_game.Level == LEVEL_CONSTRUCTION_YARDS || current_game.Level == LEVEL_KILE)) {
        return 0;
    }
    return level_params[current_game.Level].terrain_format;
}

/* As params_GetTerrainFormat with level 7 left out of the exceptions: 0 only on levels 13 and 6 while bit 0 of current_game.Flags is set. */
uint __cdecl params_GetTerrainFormat2(void)
{
    if ((current_game.Flags & GAME_FLAG_HIGH_RES) &&
        (current_game.Level == LEVEL_SULLUST || current_game.Level == LEVEL_CONSTRUCTION_YARDS)) {
        return 0;
    }
    return level_params[current_game.Level].terrain_format;
}

/* The current level's horizon_format_0 from level_params; sky_BuildHorizon ORs 0x3d0008 into it for the eight
   meshes that hold the sky model's own faces. */
uint __cdecl params_GetHorizonFormat0(void)
{
    return level_params[current_game.Level].horizon_format_0;
}

/* The current level's horizon_format_1 from level_params; sky_BuildHorizon ORs 0x3d0008 into it for the eight
   meshes of quads that go on from the sky model's lower edge. */
uint __cdecl params_GetHorizonFormat1(void)
{
    return level_params[current_game.Level].horizon_format_1;
}

/* The current level's sky_y_offset from level_params; sky_Handler adds it to the camera's y over sky_y_divisor to place the sky. */
float __cdecl params_GetSkyYOffset(void)
{
    return level_params[current_game.Level].sky_y_offset;
}

/* The current level's sky_y_divisor from level_params; sky_Handler divides the camera's y by it to place the sky. */
float __cdecl params_GetSkyYDivisor(void)
{
    return level_params[current_game.Level].sky_y_divisor;
}

/* Copies the three bytes of the current level's clear_color from level_params into rgb; world_LoadLevel passes them on to hal_SetClearColor. */
void __cdecl params_GetClearColor(hal_rgb *rgb)
{
    rgb->r = level_params[current_game.Level].clear_color[0];
    rgb->g = level_params[current_game.Level].clear_color[1];
    rgb->b = level_params[current_game.Level].clear_color[2];
}

/* Writes the current level's horizon_color from level_params through colour; sky_BuildHorizon passes a stack local for it. */
void __cdecl params_GetHorizonColor(uint *colour)
{
    *colour = level_params[current_game.Level].horizon_color;
}

/* The current level's horizon_y_offset from level_params, sign-extended to int; sky_BuildHorizon adds it to the y of
   two of the four vertices of each horizon quad, the two that leave the sky model's edge. */
int __cdecl params_GetHorizonYOffset(void)
{
    return level_params[current_game.Level].horizon_y_offset;
}

/* The screen width in game_boot_config.display.width (640 in the program's data). The subtitles, the score's sprites
   and the pause menu scale layout coordinates by it over 640; camera_Init makes it the view's width. */
ushort __cdecl params_GetScreenWidth(void)
{
    return game_boot_config.display.width;
}

/* The screen height in game_boot_config.display.height (480 in the program's data). The subtitles and the score's
   sprites scale layout coordinates by it over 480; camera_Init makes it the view's height. */
ushort __cdecl params_GetScreenHeight(void)
{
    return game_boot_config.display.height;
}

/* Not in the original, which scales by width / 640 and height / 480, and so stretches everything on a screen that is not 4
   to 3. Gives the scale for a text or a picture made for a screen of 640x480: the largest that keeps its shape and lets
   those 640x480 fit the screen. The two are the same but where the screen's pixels are not square. */
void __cdecl params_GetOverlayScale(float *scale_x, float *scale_y)
{
    /* a cut scene's borders belong to the screen */
    float height = (float)(game_boot_config.display.height + game_boot_config.hal.border_top
                           + game_boot_config.hal.border_bottom);
    float fit = hal_aspect < 4.0f / 3.0f ? hal_aspect / (4.0f / 3.0f) : 1.0f;

    *scale_x = fit * game_boot_config.display.width / (480.0f * hal_aspect);
    *scale_y = fit * height / 480.0f;
}

/* Not in the original. As params_GetOverlayScale, for a text: never less than 1, since the letters are as small as can be
   read. */
void __cdecl params_GetTextScale(float *scale_x, float *scale_y)
{
    params_GetOverlayScale(scale_x, scale_y);
    if (*scale_x < 1.0f || *scale_y < 1.0f) {
        *scale_x = *scale_y = 1.0f;
    }
}

/* Not in the original. Takes a place on a screen of 640x480, in pixels from its middle, to its place on this one: near a
   side, or the upper or the lower edge, it keeps its distance from there, and elsewhere its distance from the middle. */
void __cdecl params_PlaceOverlay(float *x, float *y)
{
    float scale_x;
    float scale_y;
    float side;

    params_GetOverlayScale(&scale_x, &scale_y);
    side = *x < -100.0f ? -320.0f : (*x > 100.0f ? 320.0f : 0.0f);
    *x = side * game_boot_config.display.width / 640.0f + (*x - side) * scale_x;
    side = *y < -100.0f ? -240.0f : (*y > 100.0f ? 240.0f : 0.0f);
    *y = side * game_boot_config.display.height / 480.0f + (*y - side) * scale_y;
}

/* Constant lookup: 1 for ids 1, 2 and 5, 0 for every other id; worldobjects_LoadDatFileAssets picks one of two models of an object type with it. */
int __cdecl params_GetModelVariant(int id)
{
    /* note: the cases stand in the order the code lays out their bodies (0, 1, 2, 5, 6, 7, 3, 4, then the default), each with its own return. */
    switch (id) {
    case 0:
        return 0;
    case 1:
        return 1;
    case 2:
        return 1;
    case 5:
        return 1;
    case 6:
        return 0;
    case 7:
        return 0;
    case 3:
        return 0;
    case 4:
        return 0;
    default:
        return 0;
    }
}

/* The tile-pool size GameLoop_InitLevel passes to world_LoadLevel: 2048, unconditionally; the per-level sizes behind its constant test are unreachable. */
int __cdecl params_GetTilePoolSize(void)
{
    /* note: the code tests the constant 1, so the per-level sizes after the first return are compiled in and never reached. */
    if (1) {
        return 2048;
    }
    if (current_game.Level == LEVEL_CORELLIA) {
        return 400;
    } else if (current_game.Level == LEVEL_KILE) {
        return 625;
    } else if (current_game.Level == LEVEL_JADE_MOON) {
        return 600;
    } else if (current_game.Level == LEVEL_MOFF_SEERDON) {
        return 600;
    } else {
        return 500;
    }
}

/* The extra map-node count world_LoadLevelHmp adds before world_InitMapNodes: 2000, unconditionally; the per-level switch behind its constant test is unreachable. */
int __cdecl params_GetExtraMapNodes(void)
{
    /* note: the code tests the constant 1, so the per-level switch after the first return is compiled in and never reached. */
    if (1) {
        return 2000;
    }
    switch (current_game.Level) {
    case LEVEL_GERRARD_V:
        return 400;
    case LEVEL_KILE:
        return 500;
    case LEVEL_KESSEL_2:
        return 400;
    case LEVEL_SULLUST:
        return 400;
    case LEVEL_MOFF_SEERDON:
        return 600;
    case LEVEL_SILVER_BONUS:
        return 1000;
    default:
        return 300;
    }
}
