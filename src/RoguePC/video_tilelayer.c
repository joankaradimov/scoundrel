#include "rs3d_decls.h"

/* obj@0x4dc5f0: the front end's video tile layer, a layer of screen tiles with a material for each and a HAL
   view that shows it. It is left over: the front end sets the layer up and frees it with its other
   resources, but nothing sets the number of tiles, so there are none, and nothing calls the function that
   draws them. */

/* hal_CreateMaterial's result when it fails */
#ifndef HAL_MATERR
#define HAL_MATERR 0xffff
#endif

/* hal_tex_info.format */
#ifndef HAL_FORMAT_RGB16
#define HAL_FORMAT_RGB16 0x2
#endif

/* Sets up the video tile layer, a map of video_tile_columns by video_tile_rows tiles whose upper left
   corner is the screen's, and the view that shows it as its only front layer, and creates one texture material
   "Tile<n>" per tile, whose id goes into the map and into video_tiles. Exits the program when a
   material cannot be created. video_tiles has to be allocated by then if there is any tile; nothing
   in the program sets video_tile_count, so there is none. */
void __cdecl video_CreateTileLayer(void)
{
    hal_material_desc *desc;
    hal_tex_info *tex;
    ushort material;
    int tile;

    video_tile_layer.next = video_tile_layer.prev = NULL;
    video_tile_layer.width = (ushort)video_tile_columns;
    video_tile_layer.height = (ushort)video_tile_rows;
    video_tile_layer.map = gsys_malloc(video_tile_count * sizeof(ushort), 0);
    video_tile_layer.offsets = NULL;
    video_tile_layer.flags = 0;
    video_tile_layer.x = -(float)floor(video_screen_width / 2);
    video_tile_layer.y = -(float)floor(video_screen_height / 2);
    video_tile_layer.depth = 0.0f;
    video_tile_layer.scale_x = video_tile_layer.scale_y = 1.0f;

    video_tile_view.nodes = NULL;
    video_tile_view.lights = NULL;
    video_tile_view.front_layers = &video_tile_layer;
    video_tile_view.back_layers = NULL;
    video_tile_view.width = video_screen_width;
    video_tile_view.height = video_screen_height;
    video_tile_view.center_x = (int)floor(video_tile_view.width / 2);
    video_tile_view.center_y = (int)floor(video_tile_view.height / 2);
    video_tile_view.fov = 45.0f;
    video_tile_view.near_clip = 1.0f;
    video_tile_view.far_clip = 2.0f;
    hal_mtx_SetIdentity(&video_tile_view.matrix);

    for (tile = 0; tile < video_tile_count; tile++) {
        desc = gsys_malloc(sizeof(hal_material_desc), 0);
        sprintf(desc->name, "Tile%d", tile);
        tex = gsys_malloc(sizeof(hal_tex_info), 0);
        tex->name = desc->name;
        tex->width = (short)video_tile_width;
        tex->height = (short)video_tile_height;
        tex->level = 1;
        tex->format = HAL_FORMAT_RGB16;
        tex->data[0] = gsys_malloc(video_bytes_per_pixel * video_tile_width * video_tile_height, 0);
        material = hal_CreateMaterial(desc, tex, true);
        if (material == HAL_MATERR) {
            exit(1);
        }
        video_tile_layer.map[tile] = material;
        video_tiles[tile].material = material;
        gsys_free(tex->data[0]);
        gsys_free(tex);
        gsys_free(desc);
    }
    video_tile_layer_created = true;
}

/* Clears the flag byte of every tile and draws the tile layer's view as a frame of its own, under
   the video lock. Does nothing while a blit is under way, and draws nothing when the frame buffer
   cannot be locked. Nothing in the program calls it. */
void __cdecl video_DrawTileLayer(void)
{
    int tile;

    if (video_blit_count != 0) {
        return;
    }
    /* note: the program passes no argument to vid_video_Lock and vid_video_Unlock here; neither
       reads its caller parameter */
    if (vid_video_Lock(NULL)) {
        for (tile = 0; tile < video_tile_count; tile++) {
            if (video_tiles[tile].field_0x4 != 0) {
                video_tiles[tile].field_0x4 = 0;
            }
        }
        FUN_00573d40();
        hal_BeginFrame();
        hal_DrawView(&video_tile_view);
        hal_EndFrame();
        hal_RenderFrame();
    }
    /* note: also when the lock failed */
    vid_video_Unlock(NULL);
}

/* Deletes the tiles' materials and frees the layer's map; does nothing unless
   video_CreateTileLayer has run since the last call. */
void __cdecl video_FreeTileLayer(void)
{
    int tile;

    if (!video_tile_layer_created) {
        return;
    }
    video_tile_layer_created = false;
    for (tile = 0; tile < video_tile_count; tile++) {
        hal_DeleteMaterial(video_tile_layer.map[tile]);
    }
    gsys_free(video_tile_layer.map);
}
