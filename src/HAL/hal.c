#include "rs3d_platform.h"
#include "rs3d_decls.h"

/* hal.c: the part of the HAL above its two back ends, Glide and Direct3D (hal_driver), through which the
   game draws. Between hal_BeginFrame and hal_EndFrame each view's nodes, meshes, sprites, heightmap tiles
   and layers become display lists, chains of 4 KB chunks of drawing commands; hal_RenderFrame then swaps the
   buffers, which shows the frame before, and has the back end execute the new list. The frames' lists,
   matrices and vertices are kept twice and alternate (hal_frame_index), and a mesh can keep its own lists
   for later frames. The module also keeps the settings for fog, clearing, borders and dithering, measures
   the frame times, locks the frame buffer for others, and starts, resizes and ends the HAL for boot.c. */

/* hal_driver: the back end in use */
#ifndef HAL_DRIVER_GLIDE
#define HAL_DRIVER_GLIDE 0
#endif
#ifndef HAL_DRIVER_D3D
#define HAL_DRIVER_D3D 1
#endif

/* a time stamp that was not taken yet */
#ifndef HAL_STAMP_UNSET
#define HAL_STAMP_UNSET 0xffffffffffffffffULL
#endif

/* a texture's HAL format: it has a colour key */
#ifndef HAL_FORMAT_COLORKEY
#define HAL_FORMAT_COLORKEY 0x4000
#endif

/* hal_mesh.format */
#ifndef HAL_MESH_CACHE
#define HAL_MESH_CACHE 0x8 /* compile into the mesh's own list */
#endif
#ifndef HAL_MESH_CACHED
#define HAL_MESH_CACHED 0x10 /* that list is built */
#endif
#ifndef HAL_MESH_POINT_SAMPLED
#define HAL_MESH_POINT_SAMPLED 0x8000
#endif
#ifndef HAL_MESH_NO_FOG
#define HAL_MESH_NO_FOG 0x10000
#endif
#ifndef HAL_MESH_FIXED_DEPTH
#define HAL_MESH_FIXED_DEPTH 0x80000 /* all of it is drawn at one depth */
#endif
#ifndef HAL_MESH_DITHER_MASK
#define HAL_MESH_DITHER_MASK 0x1c00000 /* index into hal_dither_modes, 0 for the default mode */
#endif
#ifndef HAL_MESH_DITHER_SHIFT
#define HAL_MESH_DITHER_SHIFT 22
#endif
#ifndef HAL_MESH_BILLBOARDS
#define HAL_MESH_BILLBOARDS 0x40000000
#endif
#ifndef HAL_MESH_HEIGHTMAP
#define HAL_MESH_HEIGHTMAP 0x80000000
#endif
#ifndef HAL_MESH_FLOAT_VERTICES
#define HAL_MESH_FLOAT_VERTICES 0x1 /* vertices are hal_vec3, not four shorts of 1/256 */
#endif
#ifndef HAL_MESH_FLOAT_NORMALS
#define HAL_MESH_FLOAT_NORMALS 0x2
#endif
#ifndef HAL_MESH_INSTANCE
#define HAL_MESH_INSTANCE 0x4 /* draws the lists of the mesh instance_of */
#endif
#ifndef HAL_MESH_RECOMPILE_MASK
#define HAL_MESH_RECOMPILE_MASK 0x260 /* any of these: drawing gives up the cached list and compiles the mesh again */
#endif
#ifndef HAL_MESH_UNLIT
#define HAL_MESH_UNLIT 0x100000
#endif

/* a face's flags, its first word */
#ifndef HAL_FACE_TEXTURED
#define HAL_FACE_TEXTURED 0x4
#endif
#ifndef HAL_FACE_QUAD
#define HAL_FACE_QUAD 0x8
#endif
#ifndef HAL_FACE_VERTEX_COLORS
#define HAL_FACE_VERTEX_COLORS 0x10
#endif
#ifndef HAL_FACE_VERTEX_NORMALS
#define HAL_FACE_VERTEX_NORMALS 0x20
#endif
#ifndef HAL_FACE_LIT
#define HAL_FACE_LIT 0x40
#endif
#ifndef HAL_FACE_DOUBLE_SIDED
#define HAL_FACE_DOUBLE_SIDED 0x80
#endif

/* display-list opcodes */
#ifndef HAL_DL_RENDER_STATE
#define HAL_DL_RENDER_STATE 0x07
#endif
#ifndef HAL_DL_CULL
#define HAL_DL_CULL 0x0d
#endif
#ifndef HAL_DL_TRI
#define HAL_DL_TRI 0x20
#endif
#ifndef HAL_DL_TEX_TRI
#define HAL_DL_TEX_TRI 0x21
#endif
#ifndef HAL_DL_FLAT_TRI
#define HAL_DL_FLAT_TRI 0x22
#endif
#ifndef HAL_DL_FLAT_TEX_TRI
#define HAL_DL_FLAT_TEX_TRI 0x23
#endif
#ifndef HAL_DL_QUAD
#define HAL_DL_QUAD 0x30
#endif
#ifndef HAL_DL_TEX_QUAD
#define HAL_DL_TEX_QUAD 0x31
#endif
#ifndef HAL_DL_FLAT_QUAD
#define HAL_DL_FLAT_QUAD 0x32
#endif
#ifndef HAL_DL_FLAT_TEX_QUAD
#define HAL_DL_FLAT_TEX_QUAD 0x33
#endif
#ifndef HAL_DL_NEXT_CHUNK
#define HAL_DL_NEXT_CHUNK 0xff
#endif

/* the flags of HAL_DL_RENDER_STATE */
#ifndef HAL_DL_STATE_POINT_FILTER
#define HAL_DL_STATE_POINT_FILTER 0x1
#endif
#ifndef HAL_DL_STATE_FIXED_DEPTH
#define HAL_DL_STATE_FIXED_DEPTH 0x2
#endif
#ifndef HAL_DL_STATE_FOG
#define HAL_DL_STATE_FOG 0x4
#endif

/* hal_mesh.draw_state */
#ifndef HAL_MESH_STATE_FRESH
#define HAL_MESH_STATE_FRESH 0x20000000 /* hal_DrawMesh compiled it again or for an instance; the mesh's own next draw takes it back */
#endif

/* the first word of a face */
#ifndef HAL_FACE_TRANSPARENT
#define HAL_FACE_TRANSPARENT 0x2
#endif
#ifndef HAL_FACE_HIDDEN
#define HAL_FACE_HIDDEN 0x100 /* left out of the lists */
#endif

/* hal_material_desc.flags */
#ifndef HAL_MATERIAL_TEXTURED
#define HAL_MATERIAL_TEXTURED 0x1
#endif

/* the mode of the functions that emit a material */
#ifndef HAL_MODE_TEXTURE_ALPHA
#define HAL_MODE_TEXTURE_ALPHA 0x1
#endif
#ifndef HAL_MODE_UNTEXTURED
#define HAL_MODE_UNTEXTURED 0x4
#endif

/* sfx_sprite.flags */
#ifndef SFX_SPRITE_ROTATED
#define SFX_SPRITE_ROTATED 0x1 /* by angle, in degrees */
#endif
#ifndef SFX_SPRITE_ALIGNED
#define SFX_SPRITE_ALIGNED 0x2 /* along axis; goes before SFX_SPRITE_ROTATED */
#endif
#ifndef SFX_SPRITE_TRANSPARENT
#define SFX_SPRITE_TRANSPARENT 0x100
#endif
#ifndef SFX_SPRITE_COLORED
#define SFX_SPRITE_COLORED 0x200 /* drawn in rgba, not in white */
#endif
#ifndef SFX_SPRITE_QUARTER_TURN
#define SFX_SPRITE_QUARTER_TURN 0x400 /* of the texture, and of the corners when it is rotated by angle */
#endif
#ifndef SFX_SPRITE_FLIP_U
#define SFX_SPRITE_FLIP_U 0x800
#endif
#ifndef SFX_SPRITE_FLIP_V
#define SFX_SPRITE_FLIP_V 0x1000
#endif

/* display-list ops */
#ifndef HAL_DL_END
#define HAL_DL_END 0x00
#endif
#ifndef HAL_DL_VIEWPORT
#define HAL_DL_VIEWPORT 0x04
#endif
#ifndef HAL_DL_PROJECTION
#define HAL_DL_PROJECTION 0x06
#endif
#ifndef HAL_DL_ITERATED_COLOR
#define HAL_DL_ITERATED_COLOR 0x08
#endif
#ifndef HAL_DL_VERTICES
#define HAL_DL_VERTICES 0x0b
#endif
#ifndef HAL_DL_VIEW_BOX
#define HAL_DL_VIEW_BOX 0x0c
#endif
#ifndef HAL_DL_BEGIN_VIEW
#define HAL_DL_BEGIN_VIEW 0x11
#endif
#ifndef HAL_DL_HEIGHTMAP_TILE
#define HAL_DL_HEIGHTMAP_TILE 0x41
#endif
#ifndef HAL_DL_LIGHT
#define HAL_DL_LIGHT 0x50
#endif
#ifndef HAL_DL_FREE_LOCAL_LIGHTS
#define HAL_DL_FREE_LOCAL_LIGHTS 0x51
#endif
#ifndef HAL_DL_LIGHTING
#define HAL_DL_LIGHTING 0x52
#endif

#ifndef MAX_SOLID_LISTS
#define MAX_SOLID_LISTS 1024
#endif
#ifndef MAX_TRANS_LISTS
#define MAX_TRANS_LISTS 512
#endif
#ifndef HAL_VTXBUF_SIZE
#define HAL_VTXBUF_SIZE 4096
#endif
#ifndef HAL_MAT_BUCKETS
#define HAL_MAT_BUCKETS 4098 /* two for no texture and two for each texture, the odd one for faces of iterated color */
#endif
#ifndef HAL_DEPTH_BUCKETS
#define HAL_DEPTH_BUCKETS 1024
#endif
#ifndef HAL_DEPTH_ITERATED
#define HAL_DEPTH_ITERATED 0x200 /* set in the depth bucket of a face of iterated color */
#endif
#ifndef HAL_VIEW_TRANS_BUCKETS
#define HAL_VIEW_TRANS_BUCKETS 64
#endif

/* Points dl at the data of a new chunk. */
#ifndef HAL_DL_NEW
#define HAL_DL_NEW(dl) \
    do { \
        (dl) = hal_dl_NewChunk()->data; \
        hal_dl_limit = (dl) + 4095; \
    } while (0)
#endif

/* Goes on in a new chunk when an op of size bytes does not fit in this one. */
#ifndef HAL_DL_RESERVE
#define HAL_DL_RESERVE(dl, size) \
    do { \
        if ((dl) + (size) > hal_dl_limit) { \
            *(dl) = HAL_DL_NEXT_CHUNK; \
            HAL_DL_NEW(dl); \
        } \
    } while (0)
#endif

/* Emits an op of four bytes with no argument. */
#ifndef HAL_DL_EMIT
#define HAL_DL_EMIT(dl, code) \
    do { \
        HAL_DL_RESERVE(dl, 4); \
        (dl)[0] = (code); \
        (dl) += 4; \
    } while (0)
#endif

/* Emits an op of four bytes with one argument. */
#ifndef HAL_DL_EMIT_ARG
#define HAL_DL_EMIT_ARG(dl, code, arg) \
    do { \
        HAL_DL_RESERVE(dl, 4); \
        (dl)[0] = (code); \
        (dl)[1] = (arg); \
        (dl) += 4; \
    } while (0)
#endif

/* Starts the quad op of a sprite, all but its color and its texture coordinates, at dl. */
#ifndef HAL_DL_BEGIN_SPRITE_QUAD
#define HAL_DL_BEGIN_SPRITE_QUAD(dl, quad) \
    do { \
        HAL_DL_RESERVE(dl, sizeof(hal_dl_flattexquad)); \
        (quad) = (hal_dl_flattexquad *)(dl); \
        (quad)->op = HAL_DL_FLAT_TEX_QUAD; \
        (quad)->flags = HAL_FACE_DOUBLE_SIDED | HAL_FACE_QUAD | HAL_FACE_TEXTURED; \
        (quad)->verts[0] = 0; \
        (quad)->verts[1] = 1; \
        (quad)->verts[2] = 3; \
        (quad)->verts[3] = 2; \
        (quad)->normal = 0; \
    } while (0)
#endif

#ifndef INFINITE
#define INFINITE 0xffffffff
#endif

/* layer.flags */
#ifndef LAYER_TRANSLUCENT
#define LAYER_TRANSLUCENT 0x1
#endif
#ifndef LAYER_COLORED
#define LAYER_COLORED 0x2
#endif
#ifndef LAYER_DEPTH_WRITE
#define LAYER_DEPTH_WRITE 0x4
#endif
#ifndef LAYER_DEPTH_TEST
#define LAYER_DEPTH_TEST 0x8
#endif
#ifndef LAYER_TILE_OFFSETS
#define LAYER_TILE_OFFSETS 0x10
#endif
#ifndef LAYER_POINT_SAMPLED
#define LAYER_POINT_SAMPLED 0x20
#endif

/* hal_mesh.format, which the display-list functions take for a layer too */
#ifndef HAL_MESH_NO_DEPTH_WRITE
#define HAL_MESH_NO_DEPTH_WRITE 0x20000
#endif
#ifndef HAL_MESH_NO_DEPTH_TEST
#define HAL_MESH_NO_DEPTH_TEST 0x40000
#endif

/* The material number of a layer's empty tile. */
#ifndef HAL_MATERR
#define HAL_MATERR 0xffff
#endif

#ifndef HAL_MAX_UNCACHE
#define HAL_MAX_UNCACHE 256
#endif

/* The first byte of a display-list op. */
#ifndef HAL_DL_JUMP
#define HAL_DL_JUMP 0x01
#endif
#ifndef HAL_DL_CALL
#define HAL_DL_CALL 0x02
#endif
#ifndef HAL_DL_CLEAR
#define HAL_DL_CLEAR 0x03
#endif
#ifndef HAL_DL_MATRIX
#define HAL_DL_MATRIX 0x05
#endif
#ifndef HAL_DL_FLATTEXRECT
#define HAL_DL_FLATTEXRECT 0x40
#endif
#ifndef HAL_DL_LIGHT_MATRIX
#define HAL_DL_LIGHT_MATRIX 0x53
#endif

#ifndef HAL_DL_CHUNK_SIZE
#define HAL_DL_CHUNK_SIZE 4096
#endif

/* hal_dither_mode: 4x4 dithering on Glide; Direct3D only turns dithering on */
#ifndef HAL_DITHER_4X4
#define HAL_DITHER_4X4 2
#endif

/* hal_LockFrameBuffer's mode: the caller reads the buffer; the bits below choose the back buffer */
#ifndef HAL_LOCK_READ
#define HAL_LOCK_READ 0x80
#endif

/* the size of one frame's matrix buffer, in pairs; each view also takes a 64-byte projection matrix from
   it */
#ifndef HAL_FRAME_MATRIX_PAIRS
#define HAL_FRAME_MATRIX_PAIRS 256
#endif

/* Makes room for size bytes at dl: where the chunk is full, links to a new one and goes on there. */
#define HAL_DL_ROOM(dl, size) \
    do { \
        if ((dl) + (size) > hal_dl_limit) { \
            *(dl) = HAL_DL_NEXT_CHUNK; \
            (dl) = hal_dl_NewChunk()->data; \
            hal_dl_limit = (dl) + sizeof(((hal_dl_chunk *)0)->data) - 1; \
        } \
    } while (0)

/* The parts of the primitive commands. A face's texture coordinates are 4.12 fixed point. */
#define HAL_UV(uv) ((float)(uv) * (1.0f / 4096.0f))

#define HAL_SET3(to, a, b, c) \
    do { \
        (to)[0] = (a); \
        (to)[1] = (b); \
        (to)[2] = (c); \
    } while (0)

#define HAL_SET4(to, a, b, c, d) \
    do { \
        HAL_SET3(to, a, b, c); \
        (to)[3] = (d); \
    } while (0)

#define HAL_SET_UVS3(to, uv) \
    do { \
        (to)[0] = HAL_UV((uv)[0]); \
        (to)[1] = HAL_UV((uv)[1]); \
        (to)[2] = HAL_UV((uv)[2]); \
        (to)[3] = HAL_UV((uv)[3]); \
        (to)[4] = HAL_UV((uv)[4]); \
        (to)[5] = HAL_UV((uv)[5]); \
    } while (0)

#define HAL_SET_UVS4(to, uv) \
    do { \
        HAL_SET_UVS3(to, uv); \
        (to)[6] = HAL_UV((uv)[6]); \
        (to)[7] = HAL_UV((uv)[7]); \
    } while (0)

/* Allocates a display-list chunk and appends it to the current list (hal_dl_head, hal_dl_tail).
   Asserts when there is no memory, and then returns NULL. */
hal_dl_chunk * __cdecl hal_dl_NewChunk(void)
{
    hal_dl_chunk *rm;

    rm = gsys_malloc(sizeof(hal_dl_chunk), 0);
    if (rm == NULL) {
        _assert("rm!=NULL", "hal.c", 53);
        return rm;
    }
    if (*hal_dl_tail == NULL) {
        rm->next = NULL;
        rm->prev = NULL;
        *hal_dl_head = rm;
        *hal_dl_tail = rm;
    } else {
        (*hal_dl_tail)->next = rm;
        rm->next = NULL;
        rm->prev = *hal_dl_tail;
        *hal_dl_tail = rm;
    }
    return rm;
}

/* Frees chunk and every chunk after it; chunk may be NULL. */
void __fastcall hal_dl_FreeChunks(hal_dl_chunk *chunk)
{
    hal_dl_chunk *next;

    while (chunk != NULL) {
        next = chunk->next;
        gsys_free(chunk);
        chunk = next;
    }
}

/* Returns the chunk whose data starts at data: its two links lie in the 8 bytes before. */
hal_dl_chunk * __fastcall hal_dl_GetChunk(uchar *data)
{
    return (hal_dl_chunk *)(data - 8);
}

/* Starts timing the execution of a display list. */
void __cdecl hal_StartRenderTimer(void)
{
    hal_ReadTimeStamp(&hal_render_stamp);
}

/* Sets hal_render_time to the seconds since hal_StartRenderTimer. */
void __cdecl hal_StopRenderTimer(void)
{
    hal_render_time = (float)hal_ElapsedCycles(&hal_render_stamp) / ((float)boot_cpu_mhz * 1000000.0f);
}

/* Starts the build timer. hal_RenderFrame does so once it has swapped the buffers and stops it when it is
   next called: the time takes in the drawing of the display list as well as the building of a frame. */
void __cdecl hal_StartBuildTimer(void)
{
    hal_ReadTimeStamp(&hal_build_stamp);
}

/* Sets hal_build_time to the seconds since hal_StartBuildTimer. */
void __cdecl hal_StopBuildTimer(void)
{
    hal_build_time = (float)hal_ElapsedCycles(&hal_build_stamp) / ((float)boot_cpu_mhz * 1000000.0f);
}

/* Takes the first stamp of the time between two calls of hal_GetFrameStats. */
void __cdecl hal_StartElapsedTimer(void)
{
    hal_ReadTimeStamp(&hal_elapsed_stamp);
}

/* Sets hal_elapsed_time to the seconds since the stamp was last taken, and takes it again
   (hal_ElapsedCycles does). */
void __cdecl hal_StopElapsedTimer(void)
{
    hal_elapsed_time = (float)hal_ElapsedCycles(&hal_elapsed_stamp) / ((float)boot_cpu_mhz * 1000000.0f);
}

/* Starts timing a frame. */
void __cdecl hal_StartFrameTimer(void)
{
    hal_ReadTimeStamp(&hal_frame_stamp);
}

/* Sets hal_frame_time to the seconds since hal_frame_stamp was last taken, or to 0 where it never
   was. */
void __cdecl hal_StopFrameTimer(void)
{
    if (hal_frame_stamp == HAL_STAMP_UNSET) {
        hal_frame_time = 0.0f;
        return;
    }
    hal_frame_time = (float)hal_ElapsedCycles(&hal_frame_stamp) / ((float)boot_cpu_mhz * 1000000.0f);
}

/* Clears the sums, their counts and the times, all but hal_elapsed_time, marks the frame and elapsed
   stamps as not taken, and starts the build timer. */
void __cdecl hal_InitTimers(void)
{
    hal_build_time_sum = 0.0f;
    hal_build_time_count = 0.0f;
    hal_render_time_sum = 0.0f;
    hal_render_time_count = 0.0f;
    hal_render_time = 0.0f;
    hal_build_time = 0.0f;
    hal_frame_time = 0.0f;
    hal_frame_stamp = HAL_STAMP_UNSET;
    hal_elapsed_stamp = HAL_STAMP_UNSET;
    hal_StartBuildTimer();
}

/* Fills stats with the last build, render and frame times, the averages of the first two over the
   calls of this function since hal_InitTimers, and the seconds since its last call (0 at the first
   after hal_InitTimers). Always returns true. */
bool __fastcall hal_GetFrameStats(hal_frame_stats *stats)
{
    if (hal_elapsed_stamp == HAL_STAMP_UNSET) {
        hal_elapsed_time = 0.0f;
        hal_StartElapsedTimer();
    } else {
        hal_StopElapsedTimer();
    }
    hal_build_time_sum += hal_build_time;
    hal_build_time_count += 1.0f;
    hal_render_time_sum += hal_render_time;
    hal_render_time_count += 1.0f;
    stats->field_0x0 = 0;
    stats->field_0x4 = 0;
    stats->field_0x8 = 0;
    stats->build_time = hal_build_time;
    stats->render_time = hal_render_time;
    stats->display_period = 0.0f;
    stats->elapsed = hal_elapsed_time;
    stats->avg_build_time = hal_build_time_sum / hal_build_time_count;
    stats->avg_render_time = hal_render_time_sum / hal_render_time_count;
    stats->frame_time = hal_frame_time;
    return true;
}

/* Empties the render lists: the views, the solid and transparent lists, the layers, and the buckets
   of every view. */
void __cdecl hal_ResetLists(void)
{
    int i;

    hal_view_num = 0;
    hal_solidlist_num = 0;
    hal_translist_num = 0;
    hal_layer_num = 0;
    hal_layernode_num = 0;
    for (i = 0; i < 16; i++) {
        memset(hal_view_buckets[i].trans, 0, sizeof(hal_view_buckets[i].trans));
        memset(hal_view_buckets[i].layers, 0, sizeof(hal_view_buckets[i].layers));
    }
}

/* Starts building a frame: frees the display list last built for this frame index, starts its matrix
   buffer, the vertex count, the uncache list and the render lists over, and latches hal_borders.
   Always returns true. */
bool __cdecl hal_BeginFrame(void)
{
    hal_mesh_num = 0;
    hal_hmtile_num = 0;
    hal_tri_num = 0;
    hal_dl_FreeChunks(hal_dl_frame_lists[hal_frame_index]);
    hal_dl_frame_tail = NULL;
    hal_dl_frame_lists[hal_frame_index] = NULL;
    hal_dl_UseFrameList();
    hal_uncache_num = 0;
    hal_frame_dl_end = NULL;
    hal_vtx_num = 0;
    hal_matrix_next = hal_matrix_bufs[hal_frame_index];
    hal_border_pending = hal_borders;
    hal_ResetLists();
    switch (hal_driver) {
    case HAL_DRIVER_GLIDE:
        hal_glide_BeginFrame();
        break;
    case HAL_DRIVER_D3D:
        FUN_00587660();
        break;
    }
    return true;
}

/* Makes hal_dl_NewChunk append to the current frame's display list. */
void __cdecl hal_dl_UseFrameList(void)
{
    hal_dl_tail = &hal_dl_frame_tail;
    hal_dl_head = &hal_dl_frame_lists[hal_frame_index];
}

/* Clears the stamps of the material and depth buckets, so that all of them are empty at the first
   sort, sets hal_sort_stamp to 1, which hal_BeginSort advances before each sort, and both stamp
   positions to 0. */
void __cdecl hal_InitSort(void)
{
    memset(hal_mat_stamps, 0, sizeof(hal_mat_stamps));
    memset(hal_depth_stamps, 0, sizeof(hal_depth_stamps));
    hal_sort_stamp = 1;
    hal_mat_stamp_pos = 0;
    hal_depth_stamp_pos = 0;
}

/* Writes the render-state command for a mesh, a layer or the debug text at dl: dither mode, texture
   filter, fog, and the fixed depth in hal_fixed_z and hal_fixed_scale, with the view's clip range (0.2
   to 1.0 where view is NULL). flags has the bits of hal_mesh.format. Returns the end of the command,
   which lies in a new chunk where the current one had no room. */
uchar * __fastcall hal_dl_SetRenderState(uchar *dl, uint flags, hal_view *view)
{
    hal_dl_renderstate *cmd;
    uchar dither;
    ushort state;

    state = (flags & HAL_MESH_POINT_SAMPLED) ? HAL_DL_STATE_POINT_FILTER : 0;
    if (flags & HAL_MESH_FIXED_DEPTH) {
        state |= HAL_DL_STATE_FIXED_DEPTH;
    }
    if (!(flags & HAL_MESH_NO_FOG) && hal_fog_enable) {
        state |= HAL_DL_STATE_FOG;
    }
    if (flags & HAL_MESH_DITHER_MASK) {
        dither = (uchar)hal_dither_modes[(flags & HAL_MESH_DITHER_MASK) >> HAL_MESH_DITHER_SHIFT];
    } else {
        dither = (uchar)hal_dither_mode;
    }
    if (view != NULL) {
        HAL_DL_ROOM(dl, sizeof(hal_dl_renderstate));
        cmd = (hal_dl_renderstate *)dl;
        cmd->op = HAL_DL_RENDER_STATE;
        cmd->flags = state;
        cmd->dither = dither;
        cmd->fixed_z = hal_fixed_z;
        cmd->fixed_scale = hal_fixed_scale;
        cmd->near_clip = view->near_clip;
        cmd->far_clip = view->far_clip;
    } else {
        HAL_DL_ROOM(dl, sizeof(hal_dl_renderstate));
        cmd = (hal_dl_renderstate *)dl;
        cmd->op = HAL_DL_RENDER_STATE;
        cmd->flags = state;
        cmd->dither = dither;
        cmd->fixed_z = hal_fixed_z;
        cmd->fixed_scale = hal_fixed_scale;
        cmd->near_clip = 0.2f;
        cmd->far_clip = 1.0f;
    }
    return dl + sizeof(hal_dl_renderstate);
}

/* Writes the command that draws a face at *dl and moves *dl past it, after a cull command where the
   face is double-sided and prev_flags is not, or the other way round. The command depends on whether
   the face is a quad, is textured, and has a colour or a normal per vertex; without either, or with
   normals alone and no lighting, it is a flat one. The face's second word holds the places of its vertex
   indices, colours, normals and texture coordinates, in words from its start. mesh and view are not
   used. Returns the face's flags, the next call's prev_flags. */
uint __fastcall hal_dl_AddFace(uchar **dl, uint *face, hal_mesh *mesh, uint prev_flags, hal_view *view)
{
    uchar *cur;
    ushort *verts;
    ushort *normals;
    hal_rgba *colors;
    short *uvs;

    verts = (ushort *)(face + ((face[1] >> 18) & 0x3f));
    colors = (hal_rgba *)(face + ((face[1] >> 12) & 0x3f));
    normals = (ushort *)(face + ((face[1] >> 6) & 0x3f));
    cur = *dl;
    if ((face[0] ^ prev_flags) & HAL_FACE_DOUBLE_SIDED) {
        HAL_DL_ROOM(cur, 4);
        cur[0] = HAL_DL_CULL;
        cur[1] = !(face[0] & HAL_FACE_DOUBLE_SIDED);
        cur += 4;
    }

    if (face[0] & HAL_FACE_QUAD) {
        if (face[0] & HAL_FACE_TEXTURED) {
            hal_dl_texquad *quad;
            hal_dl_flattexquad *flat;

            uvs = (short *)(face + (face[1] & 0x3f));
            switch (face[0] & (HAL_FACE_VERTEX_COLORS | HAL_FACE_VERTEX_NORMALS)) {
            case HAL_FACE_VERTEX_COLORS:
                HAL_DL_ROOM(cur, sizeof(hal_dl_texquad));
                quad = (hal_dl_texquad *)cur;
                quad->op = HAL_DL_TEX_QUAD;
                quad->flags = face[0];
                HAL_SET4(quad->verts, verts[0], verts[1], verts[2], verts[3]);
                HAL_SET4(quad->normals, normals[0], normals[0], normals[0], normals[0]);
                HAL_SET4(quad->colors, colors[0], colors[1], colors[2], colors[3]);
                HAL_SET_UVS4(quad->uvs, uvs);
                *dl = cur + sizeof(hal_dl_texquad);
                return face[0];
            case HAL_FACE_VERTEX_NORMALS:
                if (!(face[0] & HAL_FACE_LIT)) {
                    break;
                }
                HAL_DL_ROOM(cur, sizeof(hal_dl_texquad));
                quad = (hal_dl_texquad *)cur;
                quad->op = HAL_DL_TEX_QUAD;
                quad->flags = face[0];
                HAL_SET4(quad->verts, verts[0], verts[1], verts[2], verts[3]);
                HAL_SET4(quad->normals, normals[0], normals[1], normals[2], normals[3]);
                HAL_SET4(quad->colors, colors[0], colors[0], colors[0], colors[0]);
                HAL_SET_UVS4(quad->uvs, uvs);
                *dl = cur + sizeof(hal_dl_texquad);
                return face[0];
            case HAL_FACE_VERTEX_COLORS | HAL_FACE_VERTEX_NORMALS:
                HAL_DL_ROOM(cur, sizeof(hal_dl_texquad));
                quad = (hal_dl_texquad *)cur;
                quad->op = HAL_DL_TEX_QUAD;
                quad->flags = face[0];
                HAL_SET4(quad->verts, verts[0], verts[1], verts[2], verts[3]);
                HAL_SET4(quad->normals, normals[0], normals[1], normals[2], normals[3]);
                HAL_SET4(quad->colors, colors[0], colors[1], colors[2], colors[3]);
                HAL_SET_UVS4(quad->uvs, uvs);
                *dl = cur + sizeof(hal_dl_texquad);
                return face[0];
            }
            HAL_DL_ROOM(cur, sizeof(hal_dl_flattexquad));
            flat = (hal_dl_flattexquad *)cur;
            flat->op = HAL_DL_FLAT_TEX_QUAD;
            flat->flags = face[0];
            HAL_SET4(flat->verts, verts[0], verts[1], verts[2], verts[3]);
            flat->normal = normals[0];
            flat->color = colors[0];
            HAL_SET_UVS4(flat->uvs, uvs);
            *dl = cur + sizeof(hal_dl_flattexquad);
            return face[0];
        } else {
            hal_dl_quad *quad;
            hal_dl_flatquad *flat;

            switch (face[0] & (HAL_FACE_VERTEX_COLORS | HAL_FACE_VERTEX_NORMALS)) {
            case HAL_FACE_VERTEX_COLORS:
                HAL_DL_ROOM(cur, sizeof(hal_dl_quad));
                quad = (hal_dl_quad *)cur;
                quad->op = HAL_DL_QUAD;
                quad->flags = face[0];
                HAL_SET4(quad->verts, verts[0], verts[1], verts[2], verts[3]);
                HAL_SET4(quad->normals, normals[0], normals[0], normals[0], normals[0]);
                HAL_SET4(quad->colors, colors[0], colors[1], colors[2], colors[3]);
                *dl = cur + sizeof(hal_dl_quad);
                return face[0];
            case HAL_FACE_VERTEX_NORMALS:
                if (!(face[0] & HAL_FACE_LIT)) {
                    break;
                }
                HAL_DL_ROOM(cur, sizeof(hal_dl_quad));
                quad = (hal_dl_quad *)cur;
                quad->op = HAL_DL_QUAD;
                quad->flags = face[0];
                HAL_SET4(quad->verts, verts[0], verts[1], verts[2], verts[3]);
                HAL_SET4(quad->normals, normals[0], normals[1], normals[2], normals[3]);
                HAL_SET4(quad->colors, colors[0], colors[0], colors[0], colors[0]);
                *dl = cur + sizeof(hal_dl_quad);
                return face[0];
            case HAL_FACE_VERTEX_COLORS | HAL_FACE_VERTEX_NORMALS:
                HAL_DL_ROOM(cur, sizeof(hal_dl_quad));
                quad = (hal_dl_quad *)cur;
                quad->op = HAL_DL_QUAD;
                quad->flags = face[0];
                HAL_SET4(quad->verts, verts[0], verts[1], verts[2], verts[3]);
                HAL_SET4(quad->normals, normals[0], normals[1], normals[2], normals[3]);
                HAL_SET4(quad->colors, colors[0], colors[1], colors[2], colors[3]);
                *dl = cur + sizeof(hal_dl_quad);
                return face[0];
            }
            HAL_DL_ROOM(cur, sizeof(hal_dl_flatquad));
            flat = (hal_dl_flatquad *)cur;
            flat->op = HAL_DL_FLAT_QUAD;
            flat->flags = face[0];
            HAL_SET4(flat->verts, verts[0], verts[1], verts[2], verts[3]);
            flat->normal = normals[0];
            flat->color = colors[0];
            *dl = cur + sizeof(hal_dl_flatquad);
            return face[0];
        }
    } else {
        if (face[0] & HAL_FACE_TEXTURED) {
            hal_dl_textri *tri;
            hal_dl_flattextri *flat;

            uvs = (short *)(face + (face[1] & 0x3f));
            switch (face[0] & (HAL_FACE_VERTEX_COLORS | HAL_FACE_VERTEX_NORMALS)) {
            case HAL_FACE_VERTEX_COLORS:
                HAL_DL_ROOM(cur, sizeof(hal_dl_textri));
                tri = (hal_dl_textri *)cur;
                tri->op = HAL_DL_TEX_TRI;
                tri->flags = face[0];
                HAL_SET3(tri->verts, verts[0], verts[1], verts[2]);
                HAL_SET3(tri->normals, normals[0], normals[0], normals[0]);
                HAL_SET3(tri->colors, colors[0], colors[1], colors[2]);
                HAL_SET_UVS3(tri->uvs, uvs);
                *dl = cur + sizeof(hal_dl_textri);
                return face[0];
            case HAL_FACE_VERTEX_NORMALS:
                if (!(face[0] & HAL_FACE_LIT)) {
                    break;
                }
                HAL_DL_ROOM(cur, sizeof(hal_dl_textri));
                tri = (hal_dl_textri *)cur;
                tri->op = HAL_DL_TEX_TRI;
                tri->flags = face[0];
                HAL_SET3(tri->verts, verts[0], verts[1], verts[2]);
                HAL_SET3(tri->normals, normals[0], normals[1], normals[2]);
                HAL_SET3(tri->colors, colors[0], colors[0], colors[0]);
                HAL_SET_UVS3(tri->uvs, uvs);
                *dl = cur + sizeof(hal_dl_textri);
                return face[0];
            case HAL_FACE_VERTEX_COLORS | HAL_FACE_VERTEX_NORMALS:
                HAL_DL_ROOM(cur, sizeof(hal_dl_textri));
                tri = (hal_dl_textri *)cur;
                tri->op = HAL_DL_TEX_TRI;
                tri->flags = face[0];
                HAL_SET3(tri->verts, verts[0], verts[1], verts[2]);
                HAL_SET3(tri->normals, normals[0], normals[1], normals[2]);
                HAL_SET3(tri->colors, colors[0], colors[1], colors[2]);
                HAL_SET_UVS3(tri->uvs, uvs);
                *dl = cur + sizeof(hal_dl_textri);
                return face[0];
            }
            HAL_DL_ROOM(cur, sizeof(hal_dl_flattextri));
            flat = (hal_dl_flattextri *)cur;
            flat->op = HAL_DL_FLAT_TEX_TRI;
            flat->flags = face[0];
            HAL_SET3(flat->verts, verts[0], verts[1], verts[2]);
            flat->normal = normals[0];
            flat->color = colors[0];
            HAL_SET_UVS3(flat->uvs, uvs);
            *dl = cur + sizeof(hal_dl_flattextri);
            return face[0];
        } else {
            hal_dl_tri *tri;
            hal_dl_flattri *flat;

            switch (face[0] & (HAL_FACE_VERTEX_COLORS | HAL_FACE_VERTEX_NORMALS)) {
            case HAL_FACE_VERTEX_COLORS:
                HAL_DL_ROOM(cur, sizeof(hal_dl_tri));
                tri = (hal_dl_tri *)cur;
                tri->op = HAL_DL_TRI;
                tri->flags = face[0];
                HAL_SET3(tri->verts, verts[0], verts[1], verts[2]);
                HAL_SET3(tri->normals, normals[0], normals[0], normals[0]);
                HAL_SET3(tri->colors, colors[0], colors[1], colors[2]);
                *dl = cur + sizeof(hal_dl_tri);
                return face[0];
            case HAL_FACE_VERTEX_NORMALS:
                if (!(face[0] & HAL_FACE_LIT)) {
                    break;
                }
                HAL_DL_ROOM(cur, sizeof(hal_dl_tri));
                tri = (hal_dl_tri *)cur;
                tri->op = HAL_DL_TRI;
                tri->flags = face[0];
                HAL_SET3(tri->verts, verts[0], verts[1], verts[2]);
                HAL_SET3(tri->normals, normals[0], normals[1], normals[2]);
                HAL_SET3(tri->colors, colors[0], colors[0], colors[0]);
                *dl = cur + sizeof(hal_dl_tri);
                return face[0];
            case HAL_FACE_VERTEX_COLORS | HAL_FACE_VERTEX_NORMALS:
                HAL_DL_ROOM(cur, sizeof(hal_dl_tri));
                tri = (hal_dl_tri *)cur;
                tri->op = HAL_DL_TRI;
                tri->flags = face[0];
                HAL_SET3(tri->verts, verts[0], verts[1], verts[2]);
                HAL_SET3(tri->normals, normals[0], normals[1], normals[2]);
                HAL_SET3(tri->colors, colors[0], colors[1], colors[2]);
                *dl = cur + sizeof(hal_dl_tri);
                return face[0];
            }
            HAL_DL_ROOM(cur, sizeof(hal_dl_flattri));
            flat = (hal_dl_flattri *)cur;
            /* note: both back ends draw this command as a HAL_DL_TRI, which has three normals and three
               colours: they read past its one normal and its colour, into the next command */
            flat->op = HAL_DL_FLAT_TRI;
            flat->flags = face[0];
            HAL_SET3(flat->verts, verts[0], verts[1], verts[2]);
            flat->normal = normals[0];
            flat->color = colors[0];
            *dl = cur + sizeof(hal_dl_flattri);
            return face[0];
        }
    }
}

/* Returns whether a texture has a colour key; false under any other driver. */
bool __fastcall hal_IsTextureKeyed(ushort tex_id)
{
    switch (hal_driver) {
    case HAL_DRIVER_GLIDE:
        return (hal_glide_GetTextureFormat(tex_id) & HAL_FORMAT_COLORKEY) != 0;
    case HAL_DRIVER_D3D:
        return (hal_d3d_GetTextureFormat(tex_id) & HAL_FORMAT_COLORKEY) != 0;
    }
    return false;
}

/* Returns whether the driver can test alpha: Glide always, Direct3D where the device can. */
bool __cdecl hal_CanAlphaTest(void)
{
    switch (hal_driver) {
    case HAL_DRIVER_GLIDE:
        return true;
    case HAL_DRIVER_D3D:
        return hal_d3d_CanAlphaTest();
    }
    return false;
}

/* Compiles a face mesh into display lists of its own, which later frames draw again, and returns
   true; returns false for a mesh of billboards or of heightmap tiles. m is the mesh's matrix, or NULL
   for none; with a matrix, and for a mesh of fixed depth, view must not be NULL. */
bool __fastcall hal_Cache(hal_mesh *mesh, hal_matrix *m, hal_view *view)
{
    hal_matrix world;
    hal_matrix inverse;

    if (mesh->format & HAL_MESH_FIXED_DEPTH) {
        if (view == NULL) {
            _assert("view!=NULL", "hal.c", 1037);
        }
        hal_SetFixedDepth(view, mesh->fixed_depth);
    }
    if (mesh->format & (HAL_MESH_BILLBOARDS | HAL_MESH_HEIGHTMAP)) {
        return false;
    }
    mesh->format = (mesh->format & ~HAL_MESH_CACHED) | HAL_MESH_CACHE;
    if (m == NULL) {
        hal_mtx_SetIdentity(&world);
        hal_dl_CompileFaces(&world, NULL, mesh, NULL, false);
    } else {
        hal_mtx_Invert(&inverse, m);
        hal_mtx_Invert(&world, &view->matrix);
        hal_mtx_Multiply(&world, m, &world);
        hal_dl_CompileFaces(&world, &inverse, mesh, view, false);
    }
    return true;
}

/* Compiles a face mesh into a list of its opaque faces, sorted by texture, and one of its transparent
   faces, those of iterated color before the others and the farthest first in each half, and keeps them in
   the mesh (NULL for none). A face is transparent when its flag says so or, on a device without alpha
   test, when its texture has a color key. With add_to_lists
   the two lists are also entered in the frame's render lists under the matrices at hal_matrix_next.
   Always returns true. */
bool __fastcall hal_dl_CompileFaces(hal_matrix *world, hal_matrix *inverse, hal_mesh *mesh, hal_view *view, bool add_to_lists)
{
    bool solid;
    bool trans;
    bool blend;
    hal_sortnode *nodes;
    hal_sortnode *node;
    hal_prim_group *group;
    uint *face;
    uint i;
    uint vertex;
    uint key;
    uint mode;
    uint material;
    uint last_material;
    uint prev_flags;
    int bucket;
    uchar *dl;
    hal_dl_vertices *vertices;
    hal_solidlist *solidlist;
    hal_translist *translist;
    hal_translist *next;
    hal_matrix_pair *matrices;

    hal_dl_UseMeshList(mesh);
    solid = false;
    trans = false;
    nodes = hal_BeginSort();

    for (group = mesh->list.face; group != NULL; group = group->next) {
        face = group->faces;
        for (i = 0; i < group->face_num; i++) {
            if ((face[0] & HAL_FACE_HIDDEN) == 0) {
                key = 0;
                blend = (face[0] & HAL_FACE_TRANSPARENT) != 0;
                if (!blend) {
                    /* note: set for a color-keyed face too, which then goes to the transparent list */
                    solid = true;
                    material = face[2] >> 16;
                    if ((hal_materials[material].flags & HAL_MATERIAL_TEXTURED) != 0 && (face[0] & HAL_FACE_TEXTURED) != 0) {
                        if (!hal_alpha_test && hal_IsTextureKeyed(hal_materials[material].tex_id)) {
                            blend = true;
                        } else {
                            key = hal_materials[material].tex_id * 2 + 2;
                        }
                    }
                }
                if (blend) {
                    trans = true;
                    /* the depth of the face's first vertex */
                    vertex = (ushort)face[(face[1] >> 18) & 0x3f];
                    if ((mesh->format & HAL_MESH_FLOAT_VERTICES) != 0) {
                        hal_vec3 *v = mesh->vertices;

                        v += vertex;
                        bucket = (int)((world->rot[6] * v->x + (v->y * world->rot[7] + v->z * world->rot[8]) + world->pos[2])
                                       * 256.0f * 0.015625f);
                    } else {
                        short (*v)[4] = mesh->vertices;

                        v += vertex;
                        bucket = (int)(((*v)[0] * 0.00390625f * world->rot[6]
                                        + ((*v)[1] * 0.00390625f * world->rot[7] + (*v)[2] * 0.00390625f * world->rot[8])
                                        + world->pos[2])
                                       * 256.0f * 0.015625f);
                    }
                    if (bucket < 0) {
                        bucket = 0;
                    } else if (bucket >= HAL_DEPTH_ITERATED) {
                        bucket = HAL_DEPTH_ITERATED - 1;
                    }
                    if ((face[0] & HAL_FACE_VERTEX_COLORS) != 0
                        || (face[0] & (HAL_FACE_LIT | HAL_FACE_VERTEX_NORMALS)) == (HAL_FACE_LIT | HAL_FACE_VERTEX_NORMALS)) {
                        bucket |= HAL_DEPTH_ITERATED;
                    }
                    node = nodes++;
                    node->item = face;
                    if (hal_depth_stamps[bucket] == hal_sort_stamp) {
                        node->next = hal_depth_buckets[bucket];
                    } else {
                        node->next = NULL;
                        hal_depth_stamps[bucket] = hal_sort_stamp;
                    }
                    hal_depth_buckets[bucket] = node;
                } else {
                    if ((face[0] & HAL_FACE_VERTEX_COLORS) != 0
                        || (face[0] & (HAL_FACE_LIT | HAL_FACE_VERTEX_NORMALS)) == (HAL_FACE_LIT | HAL_FACE_VERTEX_NORMALS)) {
                        key |= 1;
                    }
                    node = nodes++;
                    node->item = face;
                    if (hal_mat_stamps[key] == hal_sort_stamp) {
                        node->next = hal_mat_buckets[key];
                    } else {
                        node->next = NULL;
                        hal_mat_stamps[key] = hal_sort_stamp;
                    }
                    hal_mat_buckets[key] = node;
                }
            }
            face += (face[1] >> 24) & 0x3f;
        }
    }

    if (solid) {
        HAL_DL_NEW(dl);
        mesh->solid_dl = dl;
        if (add_to_lists) {
            matrices = hal_matrix_next;
            solidlist = &hal_solidlists[hal_solidlist_num];
            solidlist->dl = dl;
            solidlist->matrices = matrices;
            solidlist->inverse = &matrices->inverse;
            solidlist->mesh = mesh;
            hal_solidlist_num++;
            if (hal_solidlist_num >= MAX_SOLID_LISTS) {
                _assert("hal_solidlist_num<MAX_SOLID_LISTS", "hal.c", 849);
            }
        }
        dl = hal_dl_SetRenderState(dl, mesh->format, view);
        HAL_DL_EMIT_ARG(dl, HAL_DL_LIGHTING, (mesh->format & HAL_MESH_UNLIT) == 0);
        HAL_DL_RESERVE(dl, sizeof(hal_dl_vertices));
        vertices = (hal_dl_vertices *)dl;
        vertices->op = HAL_DL_VERTICES;
        vertices->float_vertices = (mesh->format & HAL_MESH_FLOAT_VERTICES) != 0;
        vertices->float_normals = (mesh->format & HAL_MESH_FLOAT_NORMALS) != 0;
        vertices->vertices = mesh->vertices;
        vertices->normals = mesh->normals;
        vertices->vertex_num = mesh->vertex_num;
        vertices->num_normals = mesh->num_normals;
        dl += sizeof(hal_dl_vertices);

        last_material = 0xffffffff;
        for (key = 0; key < HAL_MAT_BUCKETS; key++) {
            if (hal_mat_stamps[key] == hal_sort_stamp) {
                node = hal_mat_buckets[key];
                if ((key & 1) != 0) {
                    HAL_DL_EMIT_ARG(dl, HAL_DL_ITERATED_COLOR, 1);
                } else {
                    HAL_DL_EMIT_ARG(dl, HAL_DL_ITERATED_COLOR, 0);
                }
                /* note: all the bucket's faces get the first one's material, though only their texture is the same */
                face = node->item;
                material = face[2] >> 16;
                if (material != last_material) {
                    mode = (key & ~1u) != 0 ? 0 : HAL_MODE_UNTEXTURED;
                    dl = hal_dl_SetSolidMaterial(dl, (ushort)material, mesh->format, mode);
                    last_material = material;
                }
                face = node->item;
                prev_flags = ~face[0]; /* so that the first face sets the cull mode */
                do {
                    prev_flags = hal_dl_AddFace(&dl, node->item, mesh, prev_flags, view);
                    node = node->next;
                } while (node != NULL);
            }
        }
        HAL_DL_EMIT(dl, HAL_DL_FREE_LOCAL_LIGHTS);
        HAL_DL_EMIT_ARG(dl, HAL_DL_LIGHTING, 0);
        HAL_DL_EMIT(dl, HAL_DL_END);
    } else {
        mesh->solid_dl = NULL;
    }

    if (trans) {
        HAL_DL_NEW(dl);
        mesh->trans_dl = dl;
        if (add_to_lists) {
            bucket = (int)(world->pos[2] * 256.0f * 0.001953125f);
            if (bucket < 0) {
                bucket = 0;
            } else if (bucket >= HAL_VIEW_TRANS_BUCKETS) {
                bucket = HAL_VIEW_TRANS_BUCKETS - 1;
            }
            translist = &hal_translists[hal_translist_num];
            next = hal_view_buckets[hal_view_num].trans[bucket];
            hal_view_buckets[hal_view_num].trans[bucket] = translist;
            translist->next = next;
            matrices = hal_matrix_next;
            translist->dl = dl;
            translist->matrices = matrices;
            translist->inverse = &matrices->inverse;
            translist->mesh = mesh;
            translist->trans_only = !solid;
            hal_translist_num++;
            if (hal_translist_num >= MAX_TRANS_LISTS) {
                _assert("hal_translist_num<MAX_TRANS_LISTS", "hal.c", 939);
            }
        }
        dl = hal_dl_SetRenderState(dl, mesh->format, view);
        HAL_DL_EMIT_ARG(dl, HAL_DL_LIGHTING, (mesh->format & HAL_MESH_UNLIT) == 0);
        HAL_DL_RESERVE(dl, sizeof(hal_dl_vertices));
        vertices = (hal_dl_vertices *)dl;
        vertices->op = HAL_DL_VERTICES;
        vertices->float_vertices = (mesh->format & HAL_MESH_FLOAT_VERTICES) != 0;
        vertices->float_normals = (mesh->format & HAL_MESH_FLOAT_NORMALS) != 0;
        vertices->vertices = mesh->vertices;
        vertices->normals = mesh->normals;
        vertices->vertex_num = mesh->vertex_num;
        vertices->num_normals = mesh->num_normals;
        dl += sizeof(hal_dl_vertices);

        last_material = 0xffffffff;
        for (bucket = HAL_DEPTH_BUCKETS - 1; bucket >= 0; bucket--) {
            if (hal_depth_stamps[bucket] == hal_sort_stamp) {
                node = hal_depth_buckets[bucket];
                face = node->item;
                prev_flags = ~face[0];
                do {
                    face = node->item;
                    material = face[2] >> 16;
                    if (material != last_material) {
                        if ((bucket & HAL_DEPTH_ITERATED) != 0) {
                            HAL_DL_EMIT_ARG(dl, HAL_DL_ITERATED_COLOR, 1);
                        } else {
                            HAL_DL_EMIT_ARG(dl, HAL_DL_ITERATED_COLOR, 0);
                        }
                        /* a face that is not textured gives HAL_MODE_UNTEXTURED, the same bit */
                        face = node->item;
                        dl = hal_dl_SetTransMaterial(dl, (ushort)material, mesh->format, ~face[0] & HAL_FACE_TEXTURED);
                        last_material = material;
                    }
                    prev_flags = hal_dl_AddFace(&dl, node->item, mesh, prev_flags, view);
                    node = node->next;
                } while (node != NULL);
            }
        }
        HAL_DL_EMIT(dl, HAL_DL_FREE_LOCAL_LIGHTS);
        HAL_DL_EMIT_ARG(dl, HAL_DL_LIGHTING, 0);
        HAL_DL_EMIT(dl, HAL_DL_END);
    } else {
        mesh->trans_dl = NULL;
    }

    hal_dl_UseFrameList();
    return true;
}

/* Starts a sort: takes the next stamp, never 0, which empties every material and depth bucket, since a
   bucket counts only while its stamp is the current one, and returns the pool the sort's nodes come
   from. Each call also clears 32 stamps of each kind, going round, so that none is left from the last
   time the same stamp was in use. */
hal_sortnode *__cdecl hal_BeginSort(void)
{
    uint mat_pos;
    uint depth_pos;
    int i;

    hal_sort_stamp++;
    if (hal_sort_stamp == 0) {
        hal_sort_stamp = 1;
    }
    mat_pos = hal_mat_stamp_pos;
    depth_pos = hal_depth_stamp_pos;
    i = 32;
    do {
        hal_mat_stamps[mat_pos] = 0;
        mat_pos++;
        if (mat_pos == HAL_MAT_BUCKETS) {
            mat_pos = 0;
        }
        hal_depth_stamps[depth_pos] = 0;
        depth_pos++;
        if (depth_pos == HAL_DEPTH_BUCKETS) {
            depth_pos = 0;
        }
        i--;
    } while (i != 0);
    hal_depth_stamp_pos = depth_pos;
    hal_mat_stamp_pos = mat_pos;
    return hal_sortnodes;
}

/* Emits the ops that select a material for opaque drawing, its texture only when it has one and mode
   does not say HAL_MODE_UNTEXTURED; returns the new list end. */
uchar *__fastcall hal_dl_SetSolidMaterial(uchar *dl, ushort material, uint mesh_flags, uint mode)
{
    if ((hal_materials[material].flags & HAL_MATERIAL_TEXTURED) != 0 && (mode & HAL_MODE_UNTEXTURED) == 0) {
        dl = hal_dl_SetTexture(dl, material, mode);
        return hal_dl_SetSolidMode(dl, mesh_flags, material, mode);
    }
    return hal_dl_SetSolidMode(dl, mesh_flags, material, mode | HAL_MODE_UNTEXTURED);
}

/* Emits the ops that select a material for transparent drawing, its texture only when it has one and
   mode does not say HAL_MODE_UNTEXTURED; returns the new list end. */
uchar *__fastcall hal_dl_SetTransMaterial(uchar *dl, ushort material, uint mesh_flags, uint mode)
{
    mode |= HAL_MODE_TEXTURE_ALPHA;
    if ((hal_materials[material].flags & HAL_MATERIAL_TEXTURED) != 0 && (mode & HAL_MODE_UNTEXTURED) == 0) {
        dl = hal_dl_SetTexture(dl, material, mode);
        return hal_dl_SetTransMode(dl, mesh_flags, material, mode);
    }
    return hal_dl_SetTransMode(dl, mesh_flags, material, mode | HAL_MODE_UNTEXTURED);
}

/* Stamps the mesh as compiled in this pass and, when it is to be cached, starts its own chunk list,
   makes that the one hal_dl_NewChunk adds to and marks the mesh compiled. A list the mesh already had is
   dropped, not freed. */
void __fastcall hal_dl_UseMeshList(hal_mesh *mesh)
{
    hal_StampMesh(mesh);
    if ((mesh->format & HAL_MESH_CACHE) != 0) {
        hal_dl_head = &mesh->dl_head;
        hal_dl_tail = &mesh->dl_tail;
        mesh->dl_head = NULL;
        mesh->dl_tail = NULL;
        mesh->format |= HAL_MESH_CACHED;
    }
}

/* Records in the mesh that it was compiled in the current pass. */
void __fastcall hal_StampMesh(hal_mesh *mesh)
{
    mesh->pass_stamp = hal_pass_stamp;
}

/* Sets the values the next render-state ops carry for a mesh drawn at one depth: the depth's place
   between the view's clip distances, 0 at the near one and 1 at the far one, and the near distance over
   the depth. */
void __fastcall hal_SetFixedDepth(hal_view *view, float depth)
{
    hal_fixed_z = (depth - view->near_clip) / (view->far_clip - view->near_clip);
    hal_fixed_scale = view->near_clip / depth;
}

/* Draws a mesh in the current view: compiles it, which also enters its lists in the render lists, or
   enters the lists it already has, those of the mesh it is an instance of when it is one. A mesh to be
   compiled again whose last compile has HAL_MESH_STATE_FRESH still set is left out once. The matrices
   have to be the pair at hal_matrix_next, which the lists refer to. Returns false only when compiling
   fails. */
bool __fastcall hal_DrawMesh(hal_matrix *world, hal_matrix *inverse, hal_mesh *mesh, hal_view *view)
{
    hal_mesh *source;
    hal_solidlist *solidlist;
    hal_translist *translist;
    hal_translist *next;
    hal_matrix_pair *matrices;
    int bucket;

    hal_mesh_num++;
    if ((mesh->format & HAL_MESH_INSTANCE) != 0) {
        source = mesh->instance_of;
        if (hal_pass_stamp != source->pass_stamp) {
            if ((source->format & HAL_MESH_CACHED) == 0) {
                if (!hal_CompileMesh(world, inverse, source, view)) {
                    return false;
                }
                source->draw_state |= HAL_MESH_STATE_FRESH;
                return true;
            }
            if ((source->format & HAL_MESH_RECOMPILE_MASK) != 0) {
                source->draw_state &= ~0x40000000;
                hal_Uncache(source);
                source->draw_state |= HAL_MESH_STATE_FRESH;
                return hal_CompileMesh(world, inverse, source, view);
            }
        }
    } else if ((mesh->format & HAL_MESH_CACHE) != 0 && (mesh->format & HAL_MESH_CACHED) != 0) {
        if ((mesh->format & HAL_MESH_RECOMPILE_MASK) != 0) {
            if ((mesh->draw_state & HAL_MESH_STATE_FRESH) != 0) {
                /* note: not drawn here: the draw that set the flag entered the lists, with its own matrices */
                mesh->draw_state &= ~HAL_MESH_STATE_FRESH;
                return true;
            }
            mesh->draw_state &= ~0x40000000;
            hal_Uncache(mesh);
            mesh->draw_state |= HAL_MESH_STATE_FRESH;
            return hal_CompileMesh(world, inverse, mesh, view);
        }
        source = mesh;
    } else {
        if ((mesh->draw_state & HAL_MESH_STATE_FRESH) == 0) {
            return hal_CompileMesh(world, inverse, mesh, view);
        }
        mesh->draw_state &= ~HAL_MESH_STATE_FRESH;
        if (hal_pass_stamp != mesh->pass_stamp) {
            return hal_CompileMesh(world, inverse, mesh, view);
        }
        /* note: the mesh is no instance here, yet the lists taken are those of the mesh instance_of */
        source = mesh->instance_of;
    }

    if (source->solid_dl != NULL) {
        if (hal_solidlist_num >= MAX_SOLID_LISTS) {
            _assert("hal_solidlist_num<MAX_SOLID_LISTS", "hal.c", 1572);
        }
        solidlist = &hal_solidlists[hal_solidlist_num];
        solidlist->dl = source->solid_dl;
        matrices = hal_matrix_next;
        solidlist->matrices = matrices;
        solidlist->inverse = &matrices->inverse;
        solidlist->mesh = mesh;
        hal_solidlist_num++;
    }
    if (source->trans_dl != NULL) {
        bucket = (int)(world->pos[2] * 256.0f) / 512;
        if (bucket < 0) {
            bucket = 0;
        } else if (bucket >= HAL_VIEW_TRANS_BUCKETS) {
            bucket = HAL_VIEW_TRANS_BUCKETS - 1;
        }
        if (hal_translist_num >= MAX_TRANS_LISTS) {
            _assert("hal_translist_num<MAX_TRANS_LISTS", "hal.c", 1586);
        }
        translist = &hal_translists[hal_translist_num];
        next = hal_view_buckets[hal_view_num].trans[bucket];
        hal_view_buckets[hal_view_num].trans[bucket] = translist;
        translist->next = next;
        translist->dl = source->trans_dl;
        matrices = hal_matrix_next;
        translist->matrices = matrices;
        translist->inverse = &matrices->inverse;
        translist->mesh = mesh;
        translist->trans_only = source->solid_dl == NULL;
        hal_translist_num++;
    }
    return true;
}

/* Compiles a mesh by its kind, billboards, heightmap tiles or faces, and enters its lists in the render
   lists; returns what the kind's function does, true. */
bool __fastcall hal_CompileMesh(hal_matrix *world, hal_matrix *inverse, hal_mesh *mesh, hal_view *view)
{
    if ((mesh->format & HAL_MESH_FIXED_DEPTH) != 0) {
        hal_SetFixedDepth(view, mesh->fixed_depth);
    }
    if ((mesh->format & HAL_MESH_BILLBOARDS) != 0) {
        return hal_dl_CompileBillboards(world, mesh, view);
    }
    if ((mesh->format & HAL_MESH_HEIGHTMAP) != 0) {
        return hal_dl_CompileHeightmap(world, mesh, view);
    }
    return hal_dl_CompileFaces(world, inverse, mesh, view, true);
}

/* Compiles a mesh of sprites into a list of its opaque ones, by texture, and one of its transparent
   ones, the farthest first, keeps them in the mesh (NULL for none) and enters them in the render lists,
   without matrices, since the corners are already transformed by world. Of the opaque sprites with the
   same texture only the last is drawn. Always returns true. */
bool __fastcall hal_dl_CompileBillboards(hal_matrix *world, hal_mesh *mesh, hal_view *view)
{
    int key_min;
    int key_max;
    int depth_min;
    int depth_max;
    bool solid;
    bool trans;
    hal_sortnode *nodes;
    hal_sortnode *node;
    sfx_sprite *sprite;
    int key;
    int depth;
    int bucket;
    uint material;
    uint last_material;
    uchar *dl;
    hal_solidlist *solidlist;
    hal_translist *translist;
    hal_translist *next;

    key_min = 0x7fffffff;
    key_max = 0x80000000;
    depth_min = 0x7fffffff;
    depth_max = 0x80000000;
    solid = false;
    trans = false;
    nodes = hal_BeginSort();

    for (sprite = mesh->list.sprite; sprite != NULL; sprite = sprite->next) {
        if ((sprite->flags & SFX_SPRITE_TRANSPARENT) != 0) {
            trans = true;
            depth = (int)((sprite->pos[0] * 0.00390625f * world->rot[6]
                           + (sprite->pos[1] * 0.00390625f * world->rot[7] + sprite->pos[2] * 0.00390625f * world->rot[8])
                           + world->pos[2])
                          * 256.0f * 0.015625f);
            if (depth < 0) {
                depth = 0;
            } else if (depth >= 512) {
                depth = 511;
            }
            /* note: the range is not used, all the buckets are gone through below */
            if (depth_min > depth) {
                depth_min = depth;
            }
            if (depth_max < depth) {
                depth_max = depth;
            }
            node = nodes++;
            node->item = sprite;
            if (hal_depth_stamps[depth] == hal_sort_stamp) {
                node->next = hal_depth_buckets[depth];
            } else {
                node->next = NULL;
                hal_depth_stamps[depth] = hal_sort_stamp;
            }
            hal_depth_buckets[depth] = node;
        } else {
            solid = true;
            key = hal_materials[sprite->material].tex_id * 2 + 2;
            if (key_min > key) {
                key_min = key;
            }
            if (key_max < key) {
                key_max = key;
            }
            node = nodes++;
            node->item = sprite;
            if (hal_mat_stamps[key] == hal_sort_stamp) {
                node->next = hal_mat_buckets[key];
            } else {
                node->next = NULL;
                hal_mat_stamps[key] = hal_sort_stamp;
            }
            hal_mat_buckets[key] = node;
        }
    }

    if (solid) {
        HAL_DL_NEW(dl);
        mesh->solid_dl = dl;
        solidlist = &hal_solidlists[hal_solidlist_num];
        solidlist->dl = dl;
        solidlist->matrices = NULL;
        solidlist->inverse = NULL;
        solidlist->mesh = mesh;
        hal_solidlist_num++;
        if (hal_solidlist_num >= MAX_SOLID_LISTS) {
            _assert("hal_solidlist_num<MAX_SOLID_LISTS", "hal.c", 1378);
        }
        dl = hal_dl_SetRenderState(dl, mesh->format, view);
        HAL_DL_EMIT_ARG(dl, HAL_DL_ITERATED_COLOR, 0);
        HAL_DL_EMIT_ARG(dl, HAL_DL_CULL, 0);
        for (key = key_min; key <= key_max; key++) {
            if (hal_mat_stamps[key] == hal_sort_stamp) {
                /* note: only the bucket's first sprite, the last one put in, is drawn */
                sprite = hal_mat_buckets[key]->item;
                dl = hal_dl_SetSolidMaterial(dl, sprite->material, mesh->format, 0);
                dl = hal_dl_AddBillboard(dl, sprite, world);
            }
        }
        HAL_DL_EMIT(dl, HAL_DL_END);
    } else {
        mesh->solid_dl = NULL;
    }

    if (trans) {
        HAL_DL_NEW(dl);
        mesh->trans_dl = dl;
        bucket = (int)(world->pos[2] * 256.0f * 0.001953125f);
        if (bucket < 0) {
            bucket = 0;
        } else if (bucket >= HAL_VIEW_TRANS_BUCKETS) {
            bucket = HAL_VIEW_TRANS_BUCKETS - 1;
        }
        translist = &hal_translists[hal_translist_num];
        next = hal_view_buckets[hal_view_num].trans[bucket];
        hal_view_buckets[hal_view_num].trans[bucket] = translist;
        translist->next = next;
        translist->dl = dl;
        translist->matrices = NULL;
        translist->inverse = NULL;
        translist->mesh = mesh;
        translist->trans_only = !solid;
        hal_translist_num++;
        if (hal_translist_num >= MAX_TRANS_LISTS) {
            _assert("hal_translist_num<MAX_TRANS_LISTS", "hal.c", 1421);
        }
        dl = hal_dl_SetRenderState(dl, mesh->format, view);
        HAL_DL_EMIT_ARG(dl, HAL_DL_ITERATED_COLOR, 0);
        HAL_DL_EMIT_ARG(dl, HAL_DL_CULL, 0);
        last_material = 0xffffffff;
        for (depth = HAL_DEPTH_BUCKETS - 1; depth >= 0; depth--) {
            if (hal_depth_stamps[depth] == hal_sort_stamp) {
                node = hal_depth_buckets[depth];
                do {
                    sprite = node->item;
                    material = sprite->material;
                    if (material != last_material) {
                        dl = hal_dl_SetTransMaterial(dl, (ushort)material, mesh->format, 0);
                        last_material = material;
                    }
                    dl = hal_dl_AddBillboard(dl, node->item, world);
                    node = node->next;
                } while (node != NULL);
            }
        }
        HAL_DL_EMIT(dl, HAL_DL_END);
    } else {
        mesh->trans_dl = NULL;
    }
    return true;
}

/* Emits one sprite: transforms its center by world, lays its four corners around it at that depth in the
   frame's vertex buffer, turned by its angle or along its axis, and emits a vertex op and a textured quad
   for them; returns the new list end. A sprite whose axis points straight along the view gives no ops. */
uchar *__fastcall hal_dl_AddBillboard(uchar *dl, sfx_sprite *sprite, hal_matrix *world)
{
    hal_vec3 pos;
    hal_vec3 center;
    hal_vec3 axis;
    hal_vec3 view_axis;
    hal_vec3 *verts;
    float width;
    float height;
    float left;
    float top;
    float right;
    float bottom;
    float angle;
    float sine;
    float cosine;
    float left_cos;
    float left_sin;
    float right_cos;
    float right_sin;
    float top_cos;
    float top_sin;
    float bottom_cos;
    float bottom_sin;
    float u0;
    float u1;
    float v0;
    float v1;
    hal_dl_vertices *vertices;
    hal_dl_flattexquad *quad;

    pos.x = sprite->pos[0] * 0.00390625f;
    pos.y = sprite->pos[1] * 0.00390625f;
    pos.z = sprite->pos[2] * 0.00390625f;
    hal_mtx_TransformPoint(world, &pos, &center);

    verts = hal_vtxbufs[hal_frame_index] + hal_vtx_num;
    hal_vtx_num += 4;
    if (hal_vtx_num >= HAL_VTXBUF_SIZE) {
        _assert("hal_vtx_num<HAL_VTXBUF_SIZE", "hal.c", 1087);
    }
    verts[3].z = center.z;
    verts[2].z = center.z;
    verts[1].z = center.z;
    verts[0].z = center.z;

    width = sprite->width;
    height = sprite->height;
    if ((sprite->flags & (SFX_SPRITE_ROTATED | SFX_SPRITE_ALIGNED)) != 0) {
        left = sprite->pivot_x * 0.00390625f;
        top = sprite->pivot_y * 0.00390625f;
        if ((sprite->flags & SFX_SPRITE_ALIGNED) != 0) {
            axis.x = sprite->axis[0] * 0.00390625f;
            axis.y = sprite->axis[1] * 0.00390625f;
            axis.z = sprite->axis[2] * 0.00390625f;
            hal_mtx_TransformVector(world, &axis, &view_axis);
            view_axis.z = 0.0f;
            if (view_axis.x == 0.0f && view_axis.y == 0.0f) {
                return dl;
            }
            hal_vec_Normalize(&view_axis);
            pos.x = 0.0f;
            pos.y = -1.0f;
            pos.z = 0.0f;
            cosine = hal_vec_Dot(&pos, &view_axis);
            sine = (float)sqrt(1.0f - cosine * cosine);
            if (hal_vec_CrossZ(&pos, &view_axis) > 0.0f) {
                sine = -sine;
            }
        } else {
            if ((sprite->flags & SFX_SPRITE_ROTATED) != 0) {
                angle = sprite->angle * 0.017453292f; /* degrees to radians */
            } else {
                angle = 0.0f;
            }
            if ((sprite->flags & SFX_SPRITE_QUARTER_TURN) != 0) {
                angle += 1.5707964f;
            }
            sine = (float)sin(angle);
            cosine = (float)cos(angle);
        }
        /* the distances of the edges from the center */
        left = width * 0.5f + left;
        top = height * 0.5f + top;
        left_cos = cosine * left;
        top_sin = sine * top;
        verts[0].x = center.x - left_cos - top_sin;
        left_sin = sine * left;
        top_cos = cosine * top;
        verts[0].y = left_sin + center.y - top_cos;
        right = width - left;
        right_cos = right * cosine;
        verts[1].x = right_cos + center.x - top_sin;
        right_sin = right * sine;
        verts[1].y = center.y - right_sin - top_cos;
        bottom = height - top;
        bottom_sin = bottom * sine;
        verts[2].x = center.x - left_cos + bottom_sin;
        bottom_cos = bottom * cosine;
        verts[2].y = bottom_cos + left_sin + center.y;
        verts[3].x = bottom_sin + right_cos + center.x;
        verts[3].y = center.y - right_sin + bottom_cos;
    } else {
        center.x -= width * 0.5f;
        center.y -= height * 0.5f;
        verts[0].x = center.x;
        verts[0].y = center.y;
        verts[1].x = center.x + width;
        verts[1].y = center.y;
        verts[2].x = center.x;
        verts[2].y = center.y + height;
        verts[3].x = center.x + width;
        verts[3].y = center.y + height;
    }

    if ((sprite->flags & SFX_SPRITE_FLIP_U) != 0) {
        u0 = 1.0f;
        u1 = 0.0f;
    } else {
        u0 = 0.0f;
        u1 = 1.0f;
    }
    if ((sprite->flags & SFX_SPRITE_FLIP_V) != 0) {
        v0 = 1.0f;
        v1 = 0.0f;
    } else {
        v0 = 0.0f;
        v1 = 1.0f;
    }

    HAL_DL_RESERVE(dl, sizeof(hal_dl_vertices));
    vertices = (hal_dl_vertices *)dl;
    vertices->vertices = verts;
    vertices->op = HAL_DL_VERTICES;
    vertices->float_vertices = true;
    vertices->float_normals = true;
    vertices->normals = NULL;
    vertices->vertex_num = 4;
    vertices->num_normals = 0;
    dl += sizeof(hal_dl_vertices);

    if ((sprite->flags & SFX_SPRITE_QUARTER_TURN) != 0) {
        if ((sprite->flags & SFX_SPRITE_COLORED) != 0) {
            HAL_DL_BEGIN_SPRITE_QUAD(dl, quad);
            quad->color = sprite->rgba;
            quad->uvs[0] = u0;
            quad->uvs[1] = v1;
            quad->uvs[2] = u0;
            quad->uvs[3] = v0;
            quad->uvs[4] = u1;
            quad->uvs[5] = v0;
            quad->uvs[6] = u1;
            quad->uvs[7] = v1;
        } else {
            HAL_DL_BEGIN_SPRITE_QUAD(dl, quad);
            quad->color = hal_white;
            quad->uvs[0] = u0;
            quad->uvs[1] = v1;
            quad->uvs[2] = u0;
            quad->uvs[3] = v0;
            quad->uvs[4] = u1;
            quad->uvs[5] = v0;
            quad->uvs[6] = u1;
            quad->uvs[7] = v1;
        }
    } else {
        if ((sprite->flags & SFX_SPRITE_COLORED) != 0) {
            HAL_DL_BEGIN_SPRITE_QUAD(dl, quad);
            quad->color = sprite->rgba;
            quad->uvs[0] = u0;
            quad->uvs[1] = v0;
            quad->uvs[2] = u1;
            quad->uvs[3] = v0;
            quad->uvs[4] = u1;
            quad->uvs[5] = v1;
            quad->uvs[6] = u0;
            quad->uvs[7] = v1;
        } else {
            HAL_DL_BEGIN_SPRITE_QUAD(dl, quad);
            quad->color = hal_white;
            quad->uvs[0] = u0;
            quad->uvs[1] = v0;
            quad->uvs[2] = u1;
            quad->uvs[3] = v0;
            quad->uvs[4] = u1;
            quad->uvs[5] = v1;
            quad->uvs[6] = u0;
            quad->uvs[7] = v1;
        }
    }
    return dl + sizeof(hal_dl_flattexquad);
}

/* Compiles a heightmap mesh into one opaque list, a tile op for each tile in the order of the mesh's
   list, with a material op before each whose material is not the last one's, keeps it in the mesh and
   enters it in the render lists under the matrices at hal_matrix_next. A mesh without tiles gets no
   list. Always returns true. */
bool __fastcall hal_dl_CompileHeightmap(hal_matrix *world, hal_mesh *mesh, hal_view *view)
{
    uchar *dl;
    hal_solidlist *solidlist;
    hal_hmtile *tile;
    hal_dl_hmtile *op;
    ushort last_material;
    uchar textured;

    if (mesh->list.tile == NULL) {
        mesh->solid_dl = NULL;
        mesh->trans_dl = NULL;
        return true;
    }

    HAL_DL_NEW(dl);
    mesh->solid_dl = dl;
    solidlist = &hal_solidlists[hal_solidlist_num];
    solidlist->dl = dl;
    solidlist->matrices = hal_matrix_next;
    solidlist->inverse = NULL;
    solidlist->mesh = mesh;
    hal_solidlist_num++;
    if (hal_solidlist_num >= MAX_SOLID_LISTS) {
        _assert("hal_solidlist_num<MAX_SOLID_LISTS", "hal.c", 1491);
    }
    dl = hal_dl_SetRenderState(dl, mesh->format, view);
    HAL_DL_EMIT_ARG(dl, HAL_DL_ITERATED_COLOR, 1);
    HAL_DL_EMIT_ARG(dl, HAL_DL_CULL, 1);

    last_material = 0xffff;
    textured = 0xff;
    for (tile = mesh->list.tile; tile != NULL; tile = tile->next) {
        if (tile->mat_id != last_material) {
            textured = hal_materials[tile->mat_id].flags & HAL_MATERIAL_TEXTURED;
            dl = hal_dl_SetSolidMaterial(dl, tile->mat_id, mesh->format, textured != 0 ? 0 : HAL_MODE_UNTEXTURED);
            last_material = tile->mat_id;
        }
        HAL_DL_RESERVE(dl, sizeof(hal_dl_hmtile));
        op = (hal_dl_hmtile *)dl;
        op->op = HAL_DL_HEIGHTMAP_TILE;
        op->textured = textured;
        op->tile = *tile;
        dl += sizeof(hal_dl_hmtile);
        hal_hmtile_num++;
    }
    HAL_DL_EMIT(dl, HAL_DL_END);
    mesh->trans_dl = NULL;
    return true;
}

/* Draws a list of nodes and, below each, its children: puts parent times the node's matrix, and the
   inverse of the node's matrix times parent_inverse, at hal_matrix_next, where the lists of its meshes
   refer to them, and draws the meshes until one fails. For the top nodes parent is the view's matrix and
   parent_inverse NULL, so that the inverses leave the view out. Goes on to the next node only while the
   last drawing did not fail, and returns whether it did not. */
bool __fastcall hal_DrawNodes(hal_node *node, hal_matrix *parent, hal_matrix *parent_inverse, hal_view *view)
{
    bool ok;
    hal_matrix world;
    hal_matrix inverse;
    hal_matrix node_inverse;
    hal_matrix_pair *matrices;
    hal_mesh *mesh;

    ok = true;
    do {
        hal_mtx_Multiply(parent, &node->matrix, &world);
        if (parent_inverse != NULL) {
            hal_mtx_Invert(&node_inverse, &node->matrix);
            hal_mtx_Multiply(&node_inverse, parent_inverse, &inverse);
        } else {
            hal_mtx_Invert(&inverse, &node->matrix);
        }
        if (node->meshes != NULL) {
            matrices = hal_matrix_next;
            matrices->world = world;
            matrices = hal_matrix_next;
            matrices->inverse = inverse;
            for (mesh = node->meshes; mesh != NULL && ok; mesh = mesh->next) {
                matrices = hal_matrix_next;
                ok = hal_DrawMesh(&matrices->world, &matrices->inverse, mesh, view);
            }
            matrices = hal_matrix_next;
            hal_matrix_next = matrices + 1;
        }
        if (node->child != NULL) {
            /* note: this also replaces a false from the node's own meshes */
            ok = hal_DrawNodes(node->child, &world, &inverse, view);
        }
        node = node->next;
    } while (node != NULL && ok);
    return ok;
}

/* Not in the original, which has the calculation in hal_DrawView. Returns how much wider than high the view is on the
   screen. */
float __cdecl hal_GetViewAspect(hal_view *view)
{
    return (float)view->width / (float)view->height * ((float)hal_display_height / (float)hal_screen_width) * hal_aspect;
}

/* Draws one view: emits its first list (view box, projection, clears, viewport and lights), draws its
   nodes, then its back and its front layers, and goes on to the next view and pass. Returns what
   hal_DrawNodes does, true for a view without nodes. */
bool __fastcall hal_DrawView(hal_view *view)
{
    bool ok;
    uchar *dl;
    hal_solidlist *solidlist;
    float *projection;
    hal_light *light;
    hal_dl_viewbox *box;
    hal_dl_projection *projection_op;
    hal_dl_viewport *viewport;
    hal_dl_light *light_op;

    ok = true;
    hal_view_x0 = (short)(view->center_x - view->width / 2);
    hal_view_x1 = (short)(view->width / 2 + view->center_x - 1);
    hal_view_y0 = (short)(view->center_y - view->height / 2 + hal_border_top);
    hal_view_y1 = (short)(view->height / 2 + view->center_y + hal_border_top - 1);

    dl = hal_dl_NewChunk()->data;
    solidlist = &hal_solidlists[hal_solidlist_num];
    solidlist->dl = dl;
    solidlist->matrices = NULL;
    solidlist->inverse = NULL;
    hal_dl_limit = dl + 4095;
    hal_viewlists[hal_view_num].first_solid = hal_solidlist_num;
    hal_solidlist_num++;

    HAL_DL_EMIT(dl, HAL_DL_BEGIN_VIEW);

    HAL_DL_RESERVE(dl, sizeof(hal_dl_viewbox));
    box = (hal_dl_viewbox *)dl;
    box->op = HAL_DL_VIEW_BOX;
    box->center_x = (float)view->center_x;
    box->center_y = (float)(hal_border_top + view->center_y);
    box->width = (float)view->width;
    box->height = (float)view->height;
    dl += sizeof(hal_dl_viewbox);

    projection = hal_matrix_next;
    hal_mtx_SetPerspective(projection, view->fov,
                           hal_GetViewAspect(view),
                           view->near_clip, view->far_clip);
    HAL_DL_RESERVE(dl, sizeof(hal_dl_projection));
    projection_op = (hal_dl_projection *)dl;
    projection_op->op = HAL_DL_PROJECTION;
    projection_op->matrix = hal_matrix_next;
    dl += sizeof(hal_dl_projection);
    projection = hal_matrix_next;
    hal_matrix_next = projection + 16;

    if (hal_clear_enable && (hal_clear_depth || hal_clear_color)) {
        dl = hal_dl_AddClears(dl, hal_clear_color, hal_clear_depth);
    }
    if (hal_border_pending) {
        hal_border_pending = false;
        dl = hal_dl_AddBorderClears(dl);
    }

    HAL_DL_RESERVE(dl, sizeof(hal_dl_viewport));
    viewport = (hal_dl_viewport *)dl;
    viewport->op = HAL_DL_VIEWPORT;
    viewport->x0 = hal_view_x0 < 0 ? 0 : hal_view_x0;
    viewport->y0 = hal_view_y0 < hal_border_top ? hal_border_top : hal_view_y0;
    viewport->x1 = hal_view_x1 >= hal_screen_width ? (short)(hal_screen_width - 1) : hal_view_x1;
    viewport->y1 = hal_view_y1 >= hal_screen_height + hal_border_top ? (short)(hal_screen_height + hal_border_top - 1)
                                                                     : hal_view_y1;
    viewport->near_clip = view->near_clip;
    viewport->far_clip = view->far_clip;
    dl += sizeof(hal_dl_viewport);

    for (light = view->lights; light != NULL; light = light->next) {
        HAL_DL_RESERVE(dl, sizeof(hal_dl_light));
        light_op = (hal_dl_light *)dl;
        light_op->op = HAL_DL_LIGHT;
        light_op->view_light = true;
        light_op->light = *light;
        dl += sizeof(hal_dl_light);
    }
    HAL_DL_EMIT(dl, HAL_DL_END);

    if (view->nodes != NULL) {
        ok = hal_DrawNodes(view->nodes, &view->matrix, NULL, view);
    }
    hal_viewlists[hal_view_num].end_solid = hal_solidlist_num;
    hal_DrawLayers(view->back_layers, view, false);
    hal_DrawLayers(view->front_layers, view, true);

    hal_view_num++;
    hal_pass_stamp++;
    if (hal_pass_stamp == 0) {
        hal_pass_stamp = 1;
    }
    return ok;
}

/* Makes room for an op of size bytes at dl: where the chunk has none left, ends it with the link to
   the next chunk and moves dl to a new one. */
#define DL_ROOM(dl, size)                              \
    do {                                               \
        if ((dl) + (size) > hal_dl_limit) {            \
            *(dl) = HAL_DL_NEXT_CHUNK;                 \
            (dl) = hal_dl_NewChunk()->data;            \
            hal_dl_limit = (dl) + HAL_DL_CHUNK_SIZE - 1; \
        }                                              \
    } while (0)

/* Appends an op whose one operand is an address. */
#define DL_ADDRESS_OP(dl, op, type, address)  \
    do {                                      \
        DL_ROOM(dl, 8);                       \
        *(dl) = (op);                         \
        *(type *)((dl) + 4) = (address);      \
        (dl) += 8;                            \
    } while (0)

/* Appends the clip window, its corners inclusive, with near and far distances of 0.5 and 1. */
#define DL_VIEWPORT(dl, left, top, right, bottom)  \
    do {                                           \
        hal_dl_viewport *viewport;                 \
        DL_ROOM(dl, 20);                           \
        viewport = (hal_dl_viewport *)(dl);        \
        viewport->op = HAL_DL_VIEWPORT;            \
        viewport->x0 = (ushort)(left);             \
        viewport->y0 = (ushort)(top);              \
        viewport->x1 = (ushort)(right);            \
        viewport->y1 = (ushort)(bottom);           \
        viewport->near_clip = 0.5f;                \
        viewport->far_clip = 1.0f;                 \
        (dl) += 20;                                \
    } while (0)

/* Appends a clear of the clip window. */
#define DL_CLEAR(dl, color, depth, r, g, b)  \
    do {                                     \
        DL_ROOM(dl, 8);                      \
        (dl)[0] = HAL_DL_CLEAR;              \
        (dl)[1] = (color);                   \
        (dl)[2] = (depth);                   \
        (dl)[4] = (r);                       \
        (dl)[5] = (g);                       \
        (dl)[6] = (b);                       \
        (dl)[7] = 0xff;                      \
        (dl) += 8;                           \
    } while (0)

/* Appends a textured rectangle in one colour, its top left corner at texture coordinates 0, 0. */
#define DL_FLATTEXRECT(dl, left, top, width, height, right_u, bottom_v, red, green, blue, alpha) \
    do {                                                                 \
        hal_dl_flattexrect *rect;                                        \
        DL_ROOM(dl, 40);                                                 \
        rect = (hal_dl_flattexrect *)(dl);                               \
        rect->op = HAL_DL_FLATTEXRECT;                                   \
        rect->x1 = (float)(left);                                        \
        rect->y1 = (float)(top);                                         \
        rect->x2 = (float)((width) + (left));                            \
        rect->y2 = (float)((height) + (top));                            \
        rect->u0 = 0.0f;                                                 \
        rect->v0 = 0.0f;                                                 \
        rect->u1 = (right_u);                                            \
        rect->v1 = (bottom_v);                                           \
        rect->color.r = (red);                                           \
        rect->color.g = (green);                                         \
        rect->color.b = (blue);                                          \
        rect->color.a = (alpha);                                         \
        (dl) += 40;                                                      \
    } while (0)

/* Draws a list of layers for the current view and records, as the view's front or back layers, the
   range of hal_layer_dls they took. The translucent ones take none there: hal_DrawLayer puts them
   in the view's buckets. No layers: an empty range. */
void __fastcall hal_DrawLayers(layer *layers, hal_view *view, bool front)
{
    if (layers == NULL) {
        if (front) {
            hal_viewlists[hal_view_num].first_front = 0;
            hal_viewlists[hal_view_num].end_front = 0;
        } else {
            hal_viewlists[hal_view_num].first_back = 0;
            hal_viewlists[hal_view_num].end_back = 0;
        }
        return;
    }

    if (front) {
        hal_viewlists[hal_view_num].first_front = (ushort)hal_layer_num;
    } else {
        hal_viewlists[hal_view_num].first_back = (ushort)hal_layer_num;
    }
    do {
        hal_DrawLayer(layers, view);
        layers = layers->next;
    } while (layers != NULL);
    if (front) {
        hal_viewlists[hal_view_num].end_front = (ushort)hal_layer_num;
    } else {
        hal_viewlists[hal_view_num].end_back = (ushort)hal_layer_num;
    }
}

/* Not in the original. While hal_layer_scale_x and hal_layer_scale_y are not 1, hal_DrawLayer draws every layer that much
   larger, and its distance from the view's middle grows with it. So a screen that is laid out for 640x480 fills a larger
   one. This gives a tile its place and its size on one axis: it begins offset texels from start and reaches to where the
   next one begins, so that rounding leaves no gap between them. */
static void hal_ScaleTileAxis(short *pos, ushort *size, short start, float offset, float length, float scale)
{
    int first = (int)floor(offset * scale + 0.5f);
    int end = (int)floor((offset + length) * scale + 0.5f);

    *pos = (short)(start + first);
    *size = (ushort)(end > first ? end - first : 1);
}

/* Not in the original. The place and the size of tile index of l, which begins at x0, y0, on a screen with larger layers.
   grid_w and grid_h are the size of a tile without LAYER_TILE_OFFSETS. */
static void hal_ScaleTile(layer *l, int index, short x0, short y0, float grid_w, float grid_h,
                          short *x, short *y, ushort *tile_w, ushort *tile_h)
{
    float left = index % l->width * grid_w;
    float top = index / l->width * grid_h;

    if (l->flags & LAYER_TILE_OFFSETS) {
        left = l->offsets[index].x;
        top = l->offsets[index].y;
        hal_GetMaterialTexSize(l->map[index], tile_w, tile_h);
        grid_w = *tile_w;
        grid_h = *tile_h;
    }
    hal_ScaleTileAxis(x, tile_w, x0, left, grid_w, l->scale_x * hal_layer_scale_x);
    hal_ScaleTileAxis(y, tile_h, y0, top, grid_h, l->scale_y * hal_layer_scale_y);
}

/* Compiles a layer, a map of width x height tiles each with a material, into a display list of its
   own, one rectangle per tile that has a material. An opaque layer's list goes to hal_layer_dls, in
   drawing order; a translucent one's into one of the current view's 32 layer buckets, by its depth,
   or into the first, drawn last, where the layer neither tests nor writes depth.
   The tiles lie in a grid of the first material's size, or, with LAYER_TILE_OFFSETS, each at its
   own offset and in its own material's size. */
void __fastcall hal_DrawLayer(layer *l, hal_view *view)
{
    uchar *dl;
    uchar *list;
    uint format;
    short x0;
    short y0;
    short x;
    short y;
    ushort tile_w;
    ushort tile_h;
    float width = 0.0f; /* in the original the two are not set here */
    float height = 0.0f;
    float u1;
    float v1;
    layer_pos *offsets;
    ushort material;
    ushort last_material;
    ushort col;
    ushort row;
    int index;
    bool scaled = hal_layer_scale_x != 1.0f || hal_layer_scale_y != 1.0f; /* not in the original */

    list = hal_dl_NewChunk()->data;
    hal_dl_limit = list + HAL_DL_CHUNK_SIZE - 1;

    format = HAL_MESH_FIXED_DEPTH | HAL_MESH_NO_FOG;
    if ((l->flags & LAYER_DEPTH_WRITE) == 0) {
        format |= HAL_MESH_NO_DEPTH_WRITE;
    }
    if ((l->flags & LAYER_DEPTH_TEST) == 0) {
        format |= HAL_MESH_NO_DEPTH_TEST;
    }
    if ((l->flags & LAYER_POINT_SAMPLED) && !scaled) { /* the original does not test scaled */
        format |= HAL_MESH_POINT_SAMPLED;
    }
    /* the dither mode and the three bits above it have the same places in both words */
    format |= l->flags & 0xfc00000;

    /* with HAL_MESH_FIXED_DEPTH, hal_fixed_z carries the layer's depth; negative: in front of everything */
    if (l->flags & (LAYER_DEPTH_WRITE | LAYER_DEPTH_TEST)) {
        hal_fixed_z = l->depth;
    } else {
        hal_fixed_z = -1.0f;
    }
    dl = hal_dl_SetRenderState(list, format, view);

    DL_ROOM(dl, 4);
    dl[0] = HAL_DL_CULL;
    dl[1] = false;
    dl += 4;
    DL_ROOM(dl, 4);
    dl[0] = HAL_DL_ITERATED_COLOR;
    dl[1] = false;
    dl += 4;

    x0 = (short)(int)((float)view->center_x + l->x * hal_layer_scale_x);
    y0 = (short)(int)((float)view->center_y + l->y * hal_layer_scale_y);
    /* note: with LAYER_TILE_OFFSETS tile_w, tile_h, u1 and v1 stay unset here, and each tile that has a
       material sets its own below; without it offsets stays unset, and nothing reads it */
    if (l->flags & LAYER_TILE_OFFSETS) {
        offsets = l->offsets;
    } else {
        index = 0;
        while (l->map[index] == HAL_MATERR) {
            index++;
        }
        hal_GetMaterialTexSize(l->map[index], &tile_w, &tile_h);
        width = tile_w;
        height = tile_h;
        u1 = 1.0f / width + 1.0f;
        v1 = 1.0f / height + 1.0f;
        tile_w = (ushort)(width * l->scale_x);
        tile_h = (ushort)(height * l->scale_y);
    }

    if ((l->flags & LAYER_TRANSLUCENT) == 0) {
        hal_layer_dls[hal_layer_num] = list;
        hal_layer_num++;

        index = 0;
        last_material = HAL_MATERR;
        y = y0;
        for (row = 0; row < l->height; row++) {
            x = x0;
            for (col = 0; col < l->width; col++) {
                material = l->map[index];
                if (material != HAL_MATERR) {
                    if (last_material != material) {
                        dl = hal_dl_SetSolidMaterial(dl, material, format, 0);
                        last_material = material;
                    }
                    if (l->flags & LAYER_TILE_OFFSETS) {
                        hal_GetMaterialTexSize(l->map[index], &tile_w, &tile_h);
                        width = tile_w;
                        height = tile_h;
                        u1 = 1.0f / width + 1.0f;
                        v1 = 1.0f / height + 1.0f;
                        tile_w = (ushort)(width * l->scale_x);
                        tile_h = (ushort)(height * l->scale_y);
                        x = (short)((int)(offsets[index].x * l->scale_x) + x0);
                        y = (short)((int)(offsets[index].y * l->scale_y) + y0);
                    }
                    if (scaled) { /* not in the original */
                        hal_ScaleTile(l, index, x0, y0, width, height, &x, &y, &tile_w, &tile_h);
                        u1 = 1.0f / tile_w + 1.0f;
                        v1 = 1.0f / tile_h + 1.0f;
                    }
                    if (l->flags & LAYER_COLORED) {
                        DL_FLATTEXRECT(dl, x, y, tile_w, tile_h, u1, v1, l->r, l->g, l->b, l->a);
                    } else {
                        DL_FLATTEXRECT(dl, x, y, tile_w, tile_h, u1, v1, 0xff, 0xff, 0xff, 0xff);
                    }
                }
                /* note: with LAYER_TILE_OFFSETS the sizes are unset until the first tile that has a
                   material, but then x and y are set anew for each such tile */
                x += tile_w;
                index++;
            }
            y += tile_h;
        }
    } else {
        uint bucket;
        hal_layernode *head;
        hal_layernode *node;

        if (l->flags & (LAYER_DEPTH_WRITE | LAYER_DEPTH_TEST)) {
            bucket = (int)(l->depth * 256.0f * (1.0f / 1024.0f));
            if (bucket >= 32) {
                bucket = 31;
            }
        } else {
            bucket = 0;
        }
        head = hal_view_buckets[hal_view_num].layers[bucket];
        node = &hal_layernodes[hal_layernode_num];
        hal_view_buckets[hal_view_num].layers[bucket] = node;
        hal_layernode_num++;
        node->next = head;
        node->dl = list;

        index = 0;
        last_material = HAL_MATERR;
        y = y0;
        for (row = 0; row < l->height; row++) {
            x = x0;
            for (col = 0; col < l->width; col++) {
                material = l->map[index];
                if (material != HAL_MATERR) {
                    if (last_material != material) {
                        dl = hal_dl_SetTransMaterial(dl, material, format, 0);
                        last_material = material;
                    }
                    if (l->flags & LAYER_TILE_OFFSETS) {
                        hal_GetMaterialTexSize(l->map[index], &tile_w, &tile_h);
                        tile_w = (ushort)(tile_w * l->scale_x);
                        if (tile_w == 0) {
                            tile_w = 1;
                        }
                        tile_h = (ushort)(tile_h * l->scale_y);
                        if (tile_h == 0) {
                            tile_h = 1;
                        }
                        /* note: of the scaled size, where the opaque layer takes the texture's */
                        u1 = 1.0f / tile_w + 1.0f;
                        v1 = 1.0f / tile_h + 1.0f;
                        x = (short)((int)(offsets[index].x * l->scale_x) + x0);
                        y = (short)((int)(offsets[index].y * l->scale_y) + y0);
                    }
                    if (scaled) { /* not in the original */
                        hal_ScaleTile(l, index, x0, y0, width, height, &x, &y, &tile_w, &tile_h);
                        u1 = 1.0f / tile_w + 1.0f;
                        v1 = 1.0f / tile_h + 1.0f;
                    }
                    if (l->flags & LAYER_COLORED) {
                        DL_FLATTEXRECT(dl, x, y, tile_w, tile_h, u1, v1, l->r, l->g, l->b, l->a);
                    } else {
                        DL_FLATTEXRECT(dl, x, y, tile_w, tile_h, u1, v1, 0xff, 0xff, 0xff, 0xff);
                    }
                }
                x += tile_w;
                index++;
            }
            y += tile_h;
        }
    }

    DL_ROOM(dl, 4);
    *dl = HAL_DL_END;
}

/* Appends, for each rectangle of hal_clear_rects (the whole view where that is NULL), a clip window
   of the rectangle cut to the view and a clear of its colour (to hal_clear_rgb), its depth or both.
   The rectangles do not count the border at the screen's top, which is added here. Returns the new
   end of the list. */
uchar * __fastcall hal_dl_AddClears(uchar *dl, bool color, bool depth)
{
    hal_rect_list list;
    hal_rect rect;
    hal_rect_list *rects;
    uint i;

    if (hal_clear_rects == NULL) {
        rect.x0 = hal_view_x0;
        rect.y0 = hal_view_y0 - hal_border_top;
        rect.x1 = hal_view_x1;
        rect.y1 = hal_view_y1 - hal_border_top;
        list.rects = &rect;
        list.num = 1;
        rects = &list;
    } else {
        rects = hal_clear_rects;
    }

    hal_rect *r = rects->rects;
    for (i = 0; i < rects->num; i++, r++) {
        ushort top = r->y0 + hal_border_top;
        ushort bottom = r->y1 + hal_border_top;
        int x0 = r->x0 > hal_view_x0 ? r->x0 : hal_view_x0;
        int y0 = top > hal_view_y0 ? top : hal_view_y0;
        int x1 = r->x1 < hal_view_x1 ? r->x1 : hal_view_x1;
        int y1 = bottom < hal_view_y1 ? bottom : hal_view_y1;

        DL_VIEWPORT(dl, x0, y0, x1, y1);
        DL_CLEAR(dl, color, depth, hal_clear_rgb.r, hal_clear_rgb.g, hal_clear_rgb.b);
    }
    return dl;
}

/* Sets the rectangles that the views drawn from now on clear; NULL: the whole view. Only the
   address is kept, so the list has to outlive those views' drawing. Always TRUE. */
bool __fastcall hal_SetClearRects(hal_rect_list *rects)
{
    hal_clear_rects = rects;
    return true;
}

/* Appends colour clears, to hal_border_rgb, of the bars above, below, left and right of hal_window,
   each only where the window leaves one; returns the new end of the list. */
uchar * __fastcall hal_dl_AddBorderClears(uchar *dl)
{
    uchar r = hal_border_rgb.r;
    uchar g = hal_border_rgb.g;
    uchar b = hal_border_rgb.b;

    if (hal_window.y0 > 0) {
        DL_VIEWPORT(dl, 0, hal_border_top, hal_screen_width - 1, hal_border_top + hal_window.y0);
        DL_CLEAR(dl, true, false, r, g, b);
    }
    if (hal_window.y1 < hal_screen_height) {
        DL_VIEWPORT(dl, 0, hal_window.y1 + hal_border_top, hal_screen_width - 1,
                    hal_screen_height + hal_border_top - 1);
        DL_CLEAR(dl, true, false, r, g, b);
    }
    if (hal_window.x0 > 0) {
        DL_VIEWPORT(dl, 0, hal_border_top + hal_window.y0 + 1, hal_window.x0,
                    hal_window.y1 + hal_border_top);
        DL_CLEAR(dl, true, false, r, g, b);
    }
    if (hal_window.x1 < hal_screen_width) {
        DL_VIEWPORT(dl, hal_window.x1, hal_border_top + hal_window.y0 + 1, hal_screen_width - 1,
                    hal_window.y1 + hal_border_top);
        DL_CLEAR(dl, true, false, r, g, b);
    }
    return dl;
}

/* Sets the picture's window on the screen and the colour of the border bars around it, and turns the
   bars on. The first parameter is not read. Always TRUE. */
bool __fastcall hal_SetBorders(uchar unused, ushort left, ushort top, ushort right, ushort bottom,
                               uchar r, uchar g, uchar b)
{
    (void)unused;
    hal_window.x0 = left;
    hal_window.y0 = top;
    hal_window.x1 = right;
    hal_window.y1 = bottom;
    hal_border_rgb.r = r;
    hal_border_rgb.g = g;
    hal_border_rgb.b = b;
    hal_borders = true;
    return true;
}

/* Turns the border bars off. Always TRUE. */
bool __cdecl hal_DisableBorders(void)
{
    hal_borders = false;
    return true;
}

/* Appends the views drawn so far to the frame's display list and empties the render lists, so that
   the views drawn next come after them. Always TRUE. */
bool __cdecl hal_FlushLists(void)
{
    hal_dl_AppendViews();
    hal_ResetLists();
    return true;
}

/* Continues the frame's display list with the views in the render lists. Each view calls its own
   list (the first of its solid ones), its back layers, its solid meshes, its transparent meshes from
   the last depth bucket to the first, its front layers, and its translucent layers, again from the
   last bucket to the first. Before each mesh's list goes its world matrix, the identity where it has
   no matrix pair, and, where it has an inverse matrix, that and the mesh's lights. Leaves
   hal_frame_dl_end where the next op goes, with room for the jump that a later call writes there. */
void __cdecl hal_dl_AppendViews(void)
{
    uchar *dl;
    uint view_index;

    dl = hal_dl_NewChunk()->data;
    hal_dl_limit = dl + HAL_DL_CHUNK_SIZE - 1;
    if (hal_frame_dl_end != NULL) {
        *hal_frame_dl_end = HAL_DL_JUMP;
        *(uchar **)(hal_frame_dl_end + 4) = dl;
    } else {
        hal_frame_dl = dl;
    }

    for (view_index = 0; view_index < hal_view_num; view_index++) {
        hal_viewlist *vl = &hal_viewlists[view_index];
        int i;
        uint solid;
        int bucket;

        DL_ADDRESS_OP(dl, HAL_DL_CALL, uchar *, hal_solidlists[vl->first_solid].dl);

        for (i = vl->first_back; i < vl->end_back; i++) {
            DL_ADDRESS_OP(dl, HAL_DL_CALL, uchar *, hal_layer_dls[i]);
        }

        for (solid = vl->first_solid + 1; solid < vl->end_solid; solid++) {
            hal_solidlist *sl = &hal_solidlists[solid];

            if (sl->matrices != NULL) {
                DL_ADDRESS_OP(dl, HAL_DL_MATRIX, hal_matrix *, &sl->matrices->world);
            } else {
                DL_ADDRESS_OP(dl, HAL_DL_MATRIX, hal_matrix *, &hal_identity);
            }
            if (sl->inverse != NULL) {
                DL_ADDRESS_OP(dl, HAL_DL_LIGHT_MATRIX, hal_matrix *, sl->inverse);
                dl = hal_dl_AddMeshLights(dl, sl->mesh);
            }
            DL_ADDRESS_OP(dl, HAL_DL_CALL, uchar *, sl->dl);
        }

        for (bucket = 63; bucket >= 0; bucket--) {
            hal_translist *tl;

            for (tl = hal_view_buckets[view_index].trans[bucket]; tl != NULL; tl = tl->next) {
                if (tl->matrices != NULL) {
                    DL_ADDRESS_OP(dl, HAL_DL_MATRIX, hal_matrix *, &tl->matrices->world);
                } else {
                    DL_ADDRESS_OP(dl, HAL_DL_MATRIX, hal_matrix *, &hal_identity);
                }
                if (tl->inverse != NULL) {
                    DL_ADDRESS_OP(dl, HAL_DL_LIGHT_MATRIX, hal_matrix *, tl->inverse);
                    dl = hal_dl_AddMeshLights(dl, tl->mesh);
                }
                DL_ADDRESS_OP(dl, HAL_DL_CALL, uchar *, tl->dl);
            }
        }

        for (i = vl->first_front; i < vl->end_front; i++) {
            DL_ADDRESS_OP(dl, HAL_DL_CALL, uchar *, hal_layer_dls[i]);
        }

        for (bucket = 31; bucket >= 0; bucket--) {
            hal_layernode *node;

            for (node = hal_view_buckets[view_index].layers[bucket]; node != NULL;
                 node = node->next) {
                DL_ADDRESS_OP(dl, HAL_DL_CALL, uchar *, node->dl);
            }
        }
    }

    DL_ROOM(dl, 8);
    hal_frame_dl_end = dl;
}

/* Appends each light of the mesh's own list, copied whole into the op; an instance takes the list of
   the mesh it is an instance of. Returns the new end of the list. */
uchar * __fastcall hal_dl_AddMeshLights(uchar *dl, hal_mesh *mesh)
{
    hal_light *light;
    hal_dl_light *op;

    if (mesh->format & HAL_MESH_INSTANCE) {
        mesh = mesh->instance_of;
    }
    for (light = mesh->lights; light != NULL; light = light->next) {
        DL_ROOM(dl, 92);
        op = (hal_dl_light *)dl;
        op->op = HAL_DL_LIGHT;
        op->view_light = false;
        op->light = *light;
        dl += 92;
    }
    return dl;
}

/* Completes the frame's display list: the views not yet appended, the queued debug text and the end
   op. hal_RenderFrame executes it. Always TRUE. */
bool __cdecl hal_EndFrame(void)
{
    uchar *dl;

    hal_dl_AppendViews();
    dl = hal_AppendDebugText(hal_frame_dl_end);
    DL_ROOM(dl, 4);
    *dl = HAL_DL_END;
    return true;
}

/* Waits until the Glide board has finished drawing; under Direct3D the function called does
   nothing. */
void __cdecl hal_WaitIdle(void)
{
    if (hal_driver == HAL_DRIVER_GLIDE) {
        hal_glide_WaitIdle();
    } else if (hal_driver == HAL_DRIVER_D3D) {
        FUN_00587660();
    }
}

/* Shows the frame drawn before and draws the one that hal_EndFrame completed: swaps the buffers,
   restarts the timers, frees the display lists hal_Uncache queued, switches hal_frame_index and
   executes the frame's display list, all while holding hal_render_semaphore. While the application
   is inactive it first waits, without the semaphore; it does not return once the HAL thread is asked
   to quit. Returns what the driver's display-list function does, FALSE without a driver. */
bool __cdecl hal_RenderFrame(void)
{
    bool ok;

    hal_StopBuildTimer();
    WaitForSingleObject(hal_render_semaphore, INFINITE);
    if (!boot_app_active) {
        ReleaseSemaphore(hal_render_semaphore, 1, NULL);
        do {
            if (boot_IsHALQuitRequested()) {
                boot_EndHALThread();
            }
            Sleep(50);
        } while (!boot_app_active);
        WaitForSingleObject(hal_render_semaphore, INFINITE);
    } else if (boot_IsHALQuitRequested()) {
        ReleaseSemaphore(hal_render_semaphore, 1, NULL);
        boot_EndHALThread();
    }

    ok = false;
    if (hal_driver == HAL_DRIVER_GLIDE) {
        if (FUN_00573d40()) {
            hal_glide_SwapBuffers();
            hal_StopFrameTimer();
            hal_StartFrameTimer();
            hal_StartBuildTimer();
            hal_FreeUncached();
            hal_frame_index ^= 1;
            ok = hal_glide_RenderDisplayList(hal_frame_dl);
        }
    } else if (hal_driver == HAL_DRIVER_D3D) {
        if (FUN_00573d40()) {
            hal_d3d_FlipBuffers();
            hal_StopFrameTimer();
            hal_StartFrameTimer();
            hal_StartBuildTimer();
            hal_FreeUncached();
            hal_frame_index ^= 1;
            ok = hal_d3d_RenderDisplayList(hal_frame_dl);
        }
    }
    ReleaseSemaphore(hal_render_semaphore, 1, NULL);
    return ok;
}

/* Frees the display lists that hal_Uncache queued. The queue keeps its count: hal_BeginFrame empties
   it. */
void __cdecl hal_FreeUncached(void)
{
    uint i;

    for (i = 0; i < hal_uncache_num; i++) {
        hal_dl_FreeChunks(hal_uncache_list[i]);
    }
}

/* Takes hal_render_semaphore, waiting as long as it needs: no frame is drawn until
   hal_ReleaseRenderSemaphore. */
void __cdecl hal_WaitRenderSemaphore(void)
{
    WaitForSingleObject(hal_render_semaphore, INFINITE);
}

/* Gives hal_render_semaphore back. */
void __cdecl hal_ReleaseRenderSemaphore(void)
{
    ReleaseSemaphore(hal_render_semaphore, 1, NULL);
}

/* Clears a new mesh's draw state; the other members stay the caller's to set. Always TRUE. */
bool __fastcall hal_InitMesh(hal_mesh *mesh)
{
    mesh->draw_state = 0;
    return true;
}

/* Queues a cached mesh's display list for hal_FreeUncached and marks the mesh neither cached nor to
   be cached. It does not test that the mesh is cached. Always TRUE. */
bool __fastcall hal_Uncache(hal_mesh *mesh)
{
    if (hal_uncache_num >= HAL_MAX_UNCACHE) {
        _assert("hal_uncache_num<HAL_MAX_UNCACHE", "hal.c", 2598);
    }
    hal_uncache_list[hal_uncache_num] = mesh->dl_head;
    hal_uncache_num++;
    mesh->format &= ~(HAL_MESH_CACHE | HAL_MESH_CACHED);
    return true;
}

/* Sets the dither mode of the meshes and layers whose flags choose none: entry mode + 1 of
   hal_dither_modes. Always TRUE. */
bool __fastcall hal_SetDitherMode(uchar mode)
{
    hal_dither_mode = hal_dither_modes[mode + 1];
    return true;
}

/* Sets the fog's colour and range in the current driver: it starts at start and ends 32 / density
   further on. Always TRUE. */
bool __fastcall hal_SetFog(uchar r, uchar g, uchar b, float start, float density)
{
    if (hal_driver == HAL_DRIVER_GLIDE) {
        hal_glide_SetFogColor(r, g, b);
        hal_glide_SetFogRange(start, density);
    } else if (hal_driver == HAL_DRIVER_D3D) {
        hal_d3d_SetFogColor(r, g, b);
        hal_d3d_SetFogRange(start, density);
    }
    return true;
}

/* Sets the fog's colour in the current driver. Always TRUE. */
bool __fastcall hal_SetFogColor(uchar r, uchar g, uchar b)
{
    if (hal_driver == HAL_DRIVER_GLIDE) {
        hal_glide_SetFogColor(r, g, b);
    } else if (hal_driver == HAL_DRIVER_D3D) {
        hal_d3d_SetFogColor(r, g, b);
    }
    return true;
}

/* Turns fog on or off for the display lists compiled from now on. Always TRUE. */
bool __fastcall hal_EnableFog(bool on)
{
    hal_fog_enable = on;
    return true;
}

/* Sets the colour that views are cleared to. Always TRUE. */
bool __fastcall hal_SetClearColor(uchar r, uchar g, uchar b)
{
    hal_clear_rgb.r = r;
    hal_clear_rgb.g = g;
    hal_clear_rgb.b = b;
    return true;
}

/* Turns the clearing of the views drawn from now on, on or off. Always TRUE. */
bool __fastcall hal_EnableClear(bool on)
{
    hal_clear_enable = on;
    return true;
}

/* Selects whether view clears include the depth buffer; always returns true. */
bool __fastcall hal_EnableDepthClear(bool on)
{
    hal_clear_depth = on;
    return true;
}

/* Selects whether view clears include the colour buffer; always returns true. */
bool __fastcall hal_EnableColorClear(bool on)
{
    hal_clear_color = on;
    return true;
}

/* Returns whether the display was reactivated since the last call, and clears the flag. */
bool __cdecl hal_CheckRestored(void)
{
    bool restored = hal_restored;

    hal_restored = false;
    return restored;
}

/* Sets the display gamma in the current driver; returns the driver's result, false for an unknown
   driver. */
bool __stdcall hal_SetGamma(float gamma)
{
    switch (hal_driver) {
    case HAL_DRIVER_GLIDE:
        return hal_glide_SetGamma(gamma);
    case HAL_DRIVER_D3D:
        return hal_d3d_SetGamma(gamma);
    }
    return false;
}

/* Initializes the HAL: the driver level of the back end that driver names, the logic level, the frame
   hooks and the two semaphores. Logs and returns false when either level fails. device is the Glide
   board to open; the Direct3D back end is handed it but does not read it (WinMain gave the device to
   hal_InitDirectDraw before). */
bool __fastcall hal_Init(ushort width, ushort height, ushort depth, ushort border_top,
                         ushort border_bottom, uint unused6, uchar unused7, uchar driver, uint flags,
                         uint device)
{
    bool ok;

    switch (driver) {
    case HAL_DRIVER_GLIDE:
        ok = hal_InitGlide(width, height, depth, border_top, border_bottom, flags, (uchar)device);
        break;
    case HAL_DRIVER_D3D:
        ok = hal_InitD3D(width, height, depth, border_top, border_bottom, flags, device);
        break;
    default:
        /* note: the code tests the low byte of border_bottom's stack slot here, probably a result
           variable that was never set */
        ok = (border_bottom & 0xff) != 0;
        break;
    }
    if (!ok) {
        log_Print("*** Gfx driver level could not be initialized.");
        return false;
    }
    if (!hal_InitLogicLevel(width, height, depth, border_top, border_bottom, driver)) {
        log_Print("*** Logic level could not be initialized (Out of memory?).");
        return false;
    }
    hal_ClearHooks();
    hal_InitHook();
    hal_CreateLockSemaphore();
    hal_CreateRenderSemaphore();
    return true;
}

/* Creates hal_render_semaphore, free, with a count of one; asserts that it was created. */
void __cdecl hal_CreateRenderSemaphore(void)
{
    hal_render_semaphore = CreateSemaphoreA(NULL, 1, 1, NULL);
    if (hal_render_semaphore == NULL)
        _assert("(hal_render_semaphore=CreateSemaphore(NULL,1,1,NULL))!=NULL", "hal.c", 2576);
}

/* Initializes the HAL above the driver: keeps the screen geometry and the driver, empties the material
   table and creates mat_default in it, allocates the matrix and vertex buffers of the two frames, and
   resets the textures, the sort buckets, the fog, the clears, the borders and the timers. Returns
   false, with the buffers freed again, when the material or a buffer cannot be had. */
bool __fastcall hal_InitLogicLevel(ushort width, ushort height, ushort depth, ushort border_top,
                                   ushort border_bottom, uchar driver)
{
    hal_material_desc desc;
    int i;

    hal_screen_width = width;
    hal_screen_height = height;
    hal_border_top = border_top;
    hal_display_height = height + border_top + border_bottom;
    hal_screen_depth = depth;
    /* 4 / 3 for every size in the original. The sizes with fewer than 480 lines, such as 320x200 and 640x400, still fill a
       screen of 4 to 3; the pixels of the others are taken to be square */
    hal_aspect = hal_display_height < 480 ? 4.0f / 3.0f : (float)hal_screen_width / (float)hal_display_height;
    hal_driver = driver;
    hal_frame_index = 0;
    hal_restored = false;
    hal_dl_frame_lists[0] = NULL;
    hal_dl_frame_lists[1] = NULL;

    for (i = 0; i < 2048; i++)
        hal_materials[i].flags = 0;

    /* hal_CreateMaterial sets the lighting members to their defaults */
    desc.flags = 2;
    strcpy(desc.name, "mat_default");
    if (hal_CreateMaterial(&desc, NULL, true) == HAL_MATERR)
        return false;

    hal_matrix_bufs[0] = gsys_malloc(HAL_FRAME_MATRIX_PAIRS * sizeof(hal_matrix_pair), 0);
    if (hal_matrix_bufs[0] != NULL) {
        hal_matrix_bufs[1] = gsys_malloc(HAL_FRAME_MATRIX_PAIRS * sizeof(hal_matrix_pair), 0);
        if (hal_matrix_bufs[1] != NULL) {
            hal_vtxbufs[0] = gsys_malloc(HAL_VTXBUF_SIZE * sizeof(hal_vec3), 0);
            if (hal_vtxbufs[0] != NULL) {
                hal_vtxbufs[1] = gsys_malloc(HAL_VTXBUF_SIZE * sizeof(hal_vec3), 0);
                if (hal_vtxbufs[1] != NULL) {
                    hal_InitTextures();
                    hal_InitSort();
                    hal_InitFog();
                    hal_EnableFog(false);
                    hal_SetClearColor(0, 0, 60);
                    hal_EnableClear(true);
                    hal_EnableDepthClear(true);
                    hal_EnableColorClear(true);
                    hal_SetClearRects(NULL);
                    hal_pass_stamp = 1;
                    hal_dither_mode = HAL_DITHER_4X4;
                    hal_alpha_test = hal_CanAlphaTest();
                    hal_DisableBorders();
                    hal_InitTimers();
                    return true;
                }
                gsys_free(hal_vtxbufs[0]);
            }
            gsys_free(hal_matrix_bufs[1]);
        }
        gsys_free(hal_matrix_bufs[0]);
    }
    return false;
}

/* Sets the fog's first parameters: white, from 400.0 on, density 0.1. */
void __cdecl hal_InitFog(void)
{
    hal_SetFog(255, 255, 255, 400.0f, 0.1f);
}

/* Changes the display resolution in the back end that driver names and, when that succeeds, runs the
   logic level's initialization again for the new geometry. It frees nothing of the old logic level:
   the caller does that first. */
bool __fastcall hal_SetResolution(ushort width, ushort height, ushort depth, ushort border_top,
                                  ushort border_bottom, uint unused6, uchar unused7, uchar driver,
                                  uint flags)
{
    bool ok;

    switch (driver) {
    case HAL_DRIVER_GLIDE:
        ok = hal_glide_SetResolution(width, height, depth, border_top, border_bottom, (byte)flags);
        break;
    case HAL_DRIVER_D3D:
        ok = hal_d3d_SetResolution(width, height, depth, border_top, border_bottom, flags);
        break;
    default:
        /* note: as in hal_Init, the low byte of border_bottom's stack slot */
        ok = (border_bottom & 0xff) != 0;
        break;
    }
    if (!ok)
        return false;
    return hal_InitLogicLevel(width, height, depth, border_top, border_bottom, driver);
}

/* Shuts the HAL down: the frame hooks, the lock semaphore, both frames' display lists and matrix
   buffers, the textures, the back end and the render semaphore. Always returns true. */
bool __cdecl hal_Exit(void)
{
    hal_ExitHook();
    hal_DeleteLockSemaphore();
    hal_dl_FreeChunks(hal_dl_frame_lists[0]);
    hal_dl_FreeChunks(hal_dl_frame_lists[1]);
    /* note: the two vertex buffers are not freed */
    if (hal_matrix_bufs[0] != NULL)
        gsys_free(hal_matrix_bufs[0]);
    if (hal_matrix_bufs[1] != NULL)
        gsys_free(hal_matrix_bufs[1]);
    hal_ExitTextures();
    switch (hal_driver) {
    case HAL_DRIVER_GLIDE:
        hal_ExitGlide();
        break;
    case HAL_DRIVER_D3D:
        hal_ExitD3D();
        break;
    }
    hal_DeleteRenderSemaphore();
    return true;
}

/* Closes hal_render_semaphore. */
void __cdecl hal_DeleteRenderSemaphore(void)
{
    CloseHandle(hal_render_semaphore);
}

/* Frees both frames' display lists, deletes every material but mat_default and empties the render
   lists. The matrix and vertex buffers stay allocated. */
void __cdecl hal_FreeListsAndMaterials(void)
{
    hal_dl_FreeChunks(hal_dl_frame_lists[0]);
    hal_dl_FreeChunks(hal_dl_frame_lists[1]);
    hal_DeleteAllMaterials();
    hal_ResetLists();
}

/* Ends the program from the HAL thread, once the driver has finished rendering. Does not return. */
_Noreturn void __cdecl hal_Quit(void)
{
    hal_WaitIdle();
    boot_Quit();
}

/* Gives the display up in the current driver, when the application loses activation. */
void __cdecl hal_DeactivateDisplay(void)
{
    switch (hal_driver) {
    case HAL_DRIVER_GLIDE:
        hal_glide_DeactivateDisplay();
        break;
    case HAL_DRIVER_D3D:
        hal_d3d_RestoreDisplayMode();
        break;
    }
}

/* Takes the display back in the current driver, when the application is activated again, and sets the
   flag that hal_CheckRestored returns. */
void __cdecl hal_ActivateDisplay(void)
{
    hal_restored = true;
    switch (hal_driver) {
    case HAL_DRIVER_GLIDE:
        hal_glide_ActivateDisplay();
        break;
    case HAL_DRIVER_D3D:
        hal_d3d_SetDisplayMode();
        break;
    }
}

/* Creates hal_lock_semaphore, free, with a count of one. */
void __cdecl hal_CreateLockSemaphore(void)
{
    hal_lock_semaphore = CreateSemaphoreA(NULL, 1, 1, NULL);
}

/* Closes hal_lock_semaphore. */
void __cdecl hal_DeleteLockSemaphore(void)
{
    CloseHandle(hal_lock_semaphore);
}

/* Waits for the render and the lock semaphore, then locks a frame buffer in the current driver, which
   describes it in info. Mode 0 is the front buffer. On Glide the low seven bits choose the back buffer,
   and HAL_LOCK_READ beside them asks to read it instead of writing; on Direct3D any bit chooses the
   back buffer. Returns false when the lock fails or the driver is unknown.
   note: both semaphores stay taken then, too. */
bool __fastcall hal_LockFrameBuffer(byte mode, hal_lock_info *info)
{
    hal_WaitRenderSemaphore();
    hal_WaitLockSemaphore();
    switch (hal_driver) {
    case HAL_DRIVER_GLIDE:
        return hal_glide_LockFrameBuffer(mode, info);
    case HAL_DRIVER_D3D:
        return hal_d3d_LockFrameBuffer(mode, info);
    }
    return false;
}

/* Waits for hal_lock_semaphore. */
void __cdecl hal_WaitLockSemaphore(void)
{
    WaitForSingleObject(hal_lock_semaphore, INFINITE);
}

/* Unlocks the frame buffer that hal_LockFrameBuffer locked and releases both semaphores. Returns the
   driver's result, false for an unknown driver. base, the lock record's, is not read. */
bool __fastcall hal_UnlockFrameBuffer(byte *base)
{
    bool ok;

    switch (hal_driver) {
    case HAL_DRIVER_GLIDE:
        ok = hal_glide_UnlockFrameBuffer();
        break;
    case HAL_DRIVER_D3D:
        ok = hal_d3d_UnlockFrameBuffer();
        break;
    default:
        ok = false;
        break;
    }
    hal_ReleaseLockSemaphore();
    hal_ReleaseRenderSemaphore();
    return ok;
}

/* Releases hal_lock_semaphore. */
void __cdecl hal_ReleaseLockSemaphore(void)
{
    ReleaseSemaphore(hal_lock_semaphore, 1, NULL);
}

/* Returns which of the chips that hal_d3d_GetCardType knows the Direct3D device is (1 or 2), and 0 for
   any other and for Glide. */
uint __cdecl hal_GetCardType(void)
{
    switch (hal_driver) {
    case HAL_DRIVER_GLIDE:
        return 0;
    case HAL_DRIVER_D3D:
        return hal_d3d_GetCardType();
    }
    /* note: probably no return statement: what the switch left in the register */
    return hal_driver - 1;
}

/* Copies the frame buffer into a new block of 24-bit pixels, red first, the rows from the top without
   padding, and gives the block, its size and its depth to the caller, who frees it with gsys_free.
   Returns false when the application is inactive, the lock fails or there is no memory. */
bool __fastcall hal_GrabScreen(uchar **pixels, ushort *width, ushort *height, uchar *bpp)
{
    hal_lock_info lock;
    uchar *dst;
    uchar *row;
    uchar *src;
    uchar r_mask, g_mask, b_mask;
    uchar r_up, g_up, b_up;         /* moves a channel's bits to the top of the byte */
    uchar r_down, g_down, b_down;   /* repeats its highest bits below them */
    uint v;
    uint pixel;
    uint x, y;

    /* note: with no lower bit set Glide ignores HAL_LOCK_READ and locks the front buffer for writing,
       while Direct3D locks the back buffer, as for any mode but 0 */
    if (!boot_app_active || !hal_LockFrameBuffer(HAL_LOCK_READ, &lock))
        return false;

    *pixels = gsys_malloc(hal_display_height * hal_screen_width * 3, 0);
    if (*pixels == NULL) {
        hal_UnlockFrameBuffer(lock.base);
        return false;
    }
    *width = lock.width;
    *height = lock.height;
    *bpp = 24;

    dst = *pixels;
    r_mask = (1 << lock.format.r_bits) - 1;
    g_mask = (1 << lock.format.g_bits) - 1;
    b_mask = (1 << lock.format.b_bits) - 1;
    r_up = 8 - lock.format.r_bits;
    g_up = 8 - lock.format.g_bits;
    b_up = 8 - lock.format.b_bits;
    r_down = lock.format.r_bits - r_up;
    g_down = lock.format.g_bits - g_up;
    b_down = lock.format.b_bits - b_up;

    row = lock.base;
    for (y = 0; y < lock.height; y++) {
        src = row;
        for (x = 0; x < lock.width; x++) {
            /* note: any other depth leaves pixel unset */
            switch (lock.format.bpp) {
            case 15:
            case 16:
                pixel = *(ushort *)src;
                src += 2;
                break;
            case 24:
                pixel = *(uint *)src;
                src += 3;
                break;
            case 32:
                pixel = *(uint *)src;
                src += 4;
                break;
            }
            v = (pixel >> lock.format.r_shift) & r_mask;
            *dst++ = (uchar)((v << r_up) | (v >> r_down));
            v = (pixel >> lock.format.g_shift) & g_mask;
            *dst++ = (uchar)((v << g_up) | (v >> g_down));
            v = (pixel >> lock.format.b_shift) & b_mask;
            *dst++ = (uchar)((v << b_up) | (v >> b_down));
        }
        row += lock.pitch;
    }

    hal_UnlockFrameBuffer(lock.base);
    /* note: hal_UnlockFrameBuffer released both semaphores already */
    hal_ReleaseLockSemaphore();
    hal_ReleaseRenderSemaphore();
    return true;
}
