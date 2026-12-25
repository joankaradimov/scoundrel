#include "rs3d_platform.h"
#include "rs3d_decls.h"

/* hal_glide: the HAL's Glide back end for 3dfx boards. It loads glide2x.dll at run time, lists the boards
   and their modes for boot.c, opens the display, and executes the display lists that hal.c builds: it
   transforms, lights and clips the vertices itself, on the CPU, sets the board's state and draws the
   triangles and quads. A heightmap tile's triangles are first sorted by depth. Fog is worked out for each
   vertex and goes to the board as its alpha. hal_d3d is its counterpart. */

/* boot_device_list.driver */
#ifndef DEVICE_DRIVER_GLIDE
#define DEVICE_DRIVER_GLIDE 1
#endif

#ifndef GR_SSTTYPE_VOODOO
#define GR_SSTTYPE_VOODOO 0
#endif
#ifndef GR_SSTTYPE_Voodoo2
#define GR_SSTTYPE_Voodoo2 3
#endif
#ifndef GR_RESOLUTION_NONE
#define GR_RESOLUTION_NONE 0xff
#endif
#ifndef GR_REFRESH_60Hz
#define GR_REFRESH_60Hz 0
#endif
#ifndef GR_COLORFORMAT_ABGR
#define GR_COLORFORMAT_ABGR 1
#endif
#ifndef GR_ORIGIN_UPPER_LEFT
#define GR_ORIGIN_UPPER_LEFT 0
#endif
#ifndef GR_CONTROL_ACTIVATE
#define GR_CONTROL_ACTIVATE 1
#endif
#ifndef GR_CONTROL_DEACTIVATE
#define GR_CONTROL_DEACTIVATE 2
#endif
#ifndef GR_LFB_WRITE_ONLY
#define GR_LFB_WRITE_ONLY 1
#endif
#ifndef GR_BUFFER_FRONTBUFFER
#define GR_BUFFER_FRONTBUFFER 0
#endif
#ifndef GR_BUFFER_BACKBUFFER
#define GR_BUFFER_BACKBUFFER 1
#endif
#ifndef GR_LFBWRITEMODE_565
#define GR_LFBWRITEMODE_565 0
#endif

/* boot_hal_config.flags, which the callers of the HAL's functions pass on */
#ifndef HAL_CONFIG_VSYNC
#define HAL_CONFIG_VSYNC 0x1
#endif

/* The Glide 2.x constants, by the names of the SDK's glide.h. */
#ifndef GR_COMBINE_FUNCTION_LOCAL
#define GR_COMBINE_FUNCTION_LOCAL 1
#define GR_COMBINE_FUNCTION_SCALE_OTHER 3
#define GR_COMBINE_FUNCTION_SCALE_OTHER_MINUS_LOCAL_ADD_LOCAL_ALPHA 8
#define GR_COMBINE_FACTOR_NONE 0
#define GR_COMBINE_FACTOR_LOCAL 1
#define GR_COMBINE_FACTOR_ONE 8
#define GR_COMBINE_LOCAL_ITERATED 0
#define GR_COMBINE_LOCAL_CONSTANT 1
#define GR_COMBINE_OTHER_TEXTURE 1
#define GR_COMBINE_OTHER_NONE 2
#define GR_CMP_LEQUAL 3
#define GR_CMP_GREATER 4
#define GR_CMP_ALWAYS 7
#define GR_BLEND_ZERO 0
#define GR_BLEND_SRC_ALPHA 1
#define GR_BLEND_ONE 4
#define GR_BLEND_ONE_MINUS_SRC_ALPHA 5
#define GR_FOG_DISABLE 0
#define GR_FOG_WITH_ITERATED_ALPHA 1
#define GR_DITHER_DISABLE 0
#define GR_DITHER_2x2 1
#define GR_DITHER_4x4 2
#define GR_CULL_DISABLE 0
#define GR_CULL_POSITIVE 2
#define GR_DEPTHBUFFER_WBUFFER 2
#define GR_HINT_STWHINT 0
#define GR_STWHINT_W_DIFF_TMU0 2
#define GR_STWHINT_W_DIFF_TMU1 8
#define GR_MIPMAPLEVELMASK_BOTH 3
#define GR_SSTTYPE_SST96 1
#define GR_SSTTYPE_AT3D 2
#define GR_TMU0 0
#define GR_TMU1 1
#define GR_WDEPTHVALUE_FARTHEST 0xffff
#endif

/* display-list opcodes */
#ifndef HAL_DL_END
#define HAL_DL_END 0x00
#endif
#ifndef HAL_DL_JUMP
#define HAL_DL_JUMP 0x01
#endif
#ifndef HAL_DL_CALL
#define HAL_DL_CALL 0x02
#endif
#ifndef HAL_DL_CLEAR
#define HAL_DL_CLEAR 0x03
#endif
#ifndef HAL_DL_VIEWPORT
#define HAL_DL_VIEWPORT 0x04
#endif
#ifndef HAL_DL_MATRIX
#define HAL_DL_MATRIX 0x05
#endif
#ifndef HAL_DL_PROJECTION
#define HAL_DL_PROJECTION 0x06
#endif
#ifndef HAL_DL_RENDER_STATE
#define HAL_DL_RENDER_STATE 0x07
#endif
#ifndef HAL_DL_ITERATED_COLOR
#define HAL_DL_ITERATED_COLOR 0x08
#endif
#ifndef HAL_DL_DEPTH_MODE
#define HAL_DL_DEPTH_MODE 0x09
#endif
#ifndef HAL_DL_MATERIAL
#define HAL_DL_MATERIAL 0x0a
#endif
#ifndef HAL_DL_VERTICES
#define HAL_DL_VERTICES 0x0b
#endif
#ifndef HAL_DL_VIEW_BOX
#define HAL_DL_VIEW_BOX 0x0c
#endif
#ifndef HAL_DL_CULL
#define HAL_DL_CULL 0x0d
#endif
#ifndef HAL_DL_BLEND
#define HAL_DL_BLEND 0x0e
#endif
#ifndef HAL_DL_TEX_MATERIAL
#define HAL_DL_TEX_MATERIAL 0x0f
#endif
#ifndef HAL_DL_TEX_COMBINE
#define HAL_DL_TEX_COMBINE 0x10
#endif
#ifndef HAL_DL_BEGIN_VIEW
#define HAL_DL_BEGIN_VIEW 0x11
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
#ifndef HAL_DL_FLATTEXRECT
#define HAL_DL_FLATTEXRECT 0x40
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
#ifndef HAL_DL_LIGHT_MATRIX
#define HAL_DL_LIGHT_MATRIX 0x53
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

/* flags of a texture's HAL format */
#ifndef HAL_FORMAT_ALPHA_MAP8
#define HAL_FORMAT_ALPHA_MAP8 0x400 /* a separate alpha map of 8 bits a texel */
#endif
#ifndef HAL_FORMAT_ALPHA_MAP4
#define HAL_FORMAT_ALPHA_MAP4 0x800 /* a separate alpha map of 4 bits a texel */
#endif
#ifndef HAL_FORMAT_VALUE_ALPHA
#define HAL_FORMAT_VALUE_ALPHA 0x2000 /* a texel's value is its alpha too */
#endif
#ifndef HAL_FORMAT_COLORKEY
#define HAL_FORMAT_COLORKEY 0x4000 /* texels of the colour key are transparent */
#endif
#ifndef HAL_FORMAT_ALPHA
#define HAL_FORMAT_ALPHA 0x8000 /* the data has an alpha of its own */
#endif
/* any alpha but the colour key's */
#define HAL_FORMAT_ANY_ALPHA \
    (HAL_FORMAT_ALPHA | HAL_FORMAT_VALUE_ALPHA | HAL_FORMAT_ALPHA_MAP4 | HAL_FORMAT_ALPHA_MAP8)

/* bits of a primitive command's flags */
#ifndef HAL_PRIM_VERTEX_ALPHA
#define HAL_PRIM_VERTEX_ALPHA 0x2
#endif
#ifndef HAL_PRIM_QUAD
#define HAL_PRIM_QUAD 0x8
#endif
#ifndef HAL_PRIM_LIT
#define HAL_PRIM_LIT 0x40
#endif

/* Adding and subtracting this at single precision rounds a coordinate to a sixteenth of a pixel. */
#define SNAP_BIAS 786432.0f

/* The largest w the driver gives Glide. */
#define W_RANGE 52428.0f

/* A field of a display-list command, at its offset in the command. */
#define CMD_U16(cmd, offset) (*(ushort *)((cmd) + (offset)))
#define CMD_INT(cmd, offset) (*(int *)((cmd) + (offset)))
#define CMD_UINT(cmd, offset) (*(uint *)((cmd) + (offset)))
#define CMD_FLOAT(cmd, offset) (*(float *)((cmd) + (offset)))
#define CMD_COLOR(cmd, offset) (*(GrColor_t *)((cmd) + (offset)))
#define CMD_PTR(type, cmd, offset) (*(type **)((cmd) + (offset)))

/* A float's bits as an integer, which the hand-written code compares and negates. */
#define FLOAT_BITS(f) (*(int *)&(f))
#define NEG_FLOAT_BITS(f) ((int)(FLOAT_BITS(f) ^ 0x80000000))

/* Gives a Glide vertex the 1/w and the perspective texture coordinates of its transformed vertex. */
#define SET_TEXCOORDS(vert, xvert)                                         \
    do {                                                                   \
        GrVertex *vert_ = (vert);                                          \
        hal_xvertex *xvert_ = (xvert);                                     \
        vert_->tmuvtx[0].oow = vert_->tmuvtx[1].oow = xvert_->oow;         \
        vert_->tmuvtx[hal_glide_tmu].sow = xvert_->s * xvert_->oow;        \
        vert_->tmuvtx[hal_glide_tmu].tow = xvert_->t * xvert_->oow;        \
    } while (0)
#ifndef HAL_TEXFORM_RGBA
#define HAL_TEXFORM_RGBA 0x4
#endif

#ifndef TRUE
#define TRUE 1
#endif

/* Returns TRUE and does nothing else. This build keeps one copy of seven functions with this body, which version
   1.0 has apart: hal.c's wait for the frame before, its setting of the alpha channel's dither mode, and its two
   functions that switch features of the video output on and off; gsys_input's function about the rumble pak of a
   player's controller; and one each of hal_glide and hal_d3d, which hal_RenderFrame asks before it shows a frame:
   it alone looks at the answer, and skips the rest of the frame where that is FALSE. It stands where version 1.0
   has hal_glide's.
   note: 14 of the 30 calls load ECX or CL right before the call, the argument of the function that this one stands
   for there. */
bool __cdecl FUN_00573d40(void)
{
    return TRUE;
}

/* Swaps the Glide buffers, waiting for a retrace with HAL_GLIDE_VSYNC set. */
void __cdecl hal_glide_SwapBuffers(void)
{
    grBufferSwap((hal_glide_state & HAL_GLIDE_VSYNC) != 0);
    hal_glide_state &= ~HAL_GLIDE_SWAP_PENDING;
}

/* Returns a view-space distance as clip-space depth: 0 at the near clip distance, 1 at the far. */
float __stdcall hal_glide_GetClipDepth(float z)
{
    return (z - hal_glide_nearclip) / (hal_glide_farclip - hal_glide_nearclip);
}

/* Marks the back buffer as holding a frame not yet swapped and executes the frame's display list. */
bool __fastcall hal_glide_RenderDisplayList(uchar *dl)
{
    hal_glide_state |= HAL_GLIDE_SWAP_PENDING;
    return hal_glide_ExecuteDisplayList(dl);
}

/* Executes a HAL display list, following chunk links and nested lists, until its end command. */
bool __fastcall hal_glide_ExecuteDisplayList(uchar *dl)
{
    struct {
        uchar *dl;
        hal_dl_chunk *chunk;
    } ret_stack[8];
    hal_dl_chunk *chunk;
    byte depth;
    byte tmu_mask;
    float oow;
    int filter;

    hal_StartRenderTimer();
    chunk = hal_dl_GetChunk(dl);
    depth = 0;
    for (;;) {
        switch (*dl) {
        case HAL_DL_END: /* end of the list */
            if (depth == 0) {
                hal_StopRenderTimer();
                return true;
            }
            depth--;
            chunk = ret_stack[depth].chunk;
            dl = ret_stack[depth].dl;
            break;

        case HAL_DL_CALL: /* call a list */
            ret_stack[depth].chunk = chunk;
            ret_stack[depth].dl = dl + 8;
            depth++;
            /* fall through */
        case HAL_DL_JUMP: /* jump to a list */
            dl = CMD_PTR(uchar, dl, 4);
            chunk = hal_dl_GetChunk(dl);
            break;

        case HAL_DL_CLEAR: /* clear the buffers */
            grColorMask(dl[1], 1);
            grDepthMask(dl[2]);
            grBufferClear(CMD_COLOR(dl, 4), 0, GR_WDEPTHVALUE_FARTHEST);
            grColorMask(1, 0);
            grDepthMask(1);
            dl += 8;
            break;

        case HAL_DL_VIEWPORT: /* clip window, near and far clip distances */
            if ((short)CMD_U16(dl, 4) < 0 || (short)CMD_U16(dl, 6) < 0
                || CMD_U16(dl, 8) >= hal_screen_width || CMD_U16(dl, 10) >= hal_display_height
                || CMD_U16(dl, 4) > CMD_U16(dl, 8) || CMD_U16(dl, 6) > CMD_U16(dl, 10)) {
                CMD_U16(dl, 4) = CMD_U16(dl, 6) = 0;
                CMD_U16(dl, 8) = hal_screen_width - 1;
                CMD_U16(dl, 10) = hal_display_height - 1;
            }
            grClipWindow(CMD_U16(dl, 4), CMD_U16(dl, 6), CMD_U16(dl, 8) + 1, CMD_U16(dl, 10) + 1);
            hal_glide_nearclip = CMD_FLOAT(dl, 0xc);
            hal_glide_farclip = CMD_FLOAT(dl, 0x10);
            hal_glide_wscale = hal_glide_nearclip * W_RANGE / hal_glide_farclip;
            hal_glide_oowscale = 1.0f / hal_glide_wscale;
            hal_glide_UpdateFogDepth();
            dl += 0x14;
            break;

        case HAL_DL_MATRIX: /* the mesh's matrix, into view space */
            hal_mtx_Multiply4x4(hal_glide_projmatrix, CMD_PTR(hal_matrix, dl, 4), hal_glide_matrix);
            dl += 8;
            break;

        case HAL_DL_PROJECTION: /* projection matrix */
            hal_glide_projmatrix = CMD_PTR(float, dl, 4);
            dl += 8;
            break;

        case HAL_DL_RENDER_STATE: /* render state */
            if (dl[2] & HAL_DL_STATE_FIXED_DEPTH) {
                oow = CMD_FLOAT(dl, 0x10) / (CMD_FLOAT(dl, 0xc) * W_RANGE);
                if (CMD_FLOAT(dl, 4) >= 0.0f) {
                    oow *= CMD_FLOAT(dl, 8);
                }
                hal_glide_fixedoow = oow;
                hal_glide_state |= HAL_GLIDE_FIXED_DEPTH;
                grHints(GR_HINT_STWHINT, GR_STWHINT_W_DIFF_TMU0 | GR_STWHINT_W_DIFF_TMU1);
            } else {
                hal_glide_state &= ~HAL_GLIDE_FIXED_DEPTH;
                grHints(GR_HINT_STWHINT, 0);
            }
            filter = ~dl[2] & HAL_DL_STATE_POINT_FILTER;
            grTexFilterMode(GR_TMU0, filter, filter);
            if (hal_tmu_count > 1) {
                grTexFilterMode(GR_TMU1, filter, filter);
            }
            if (dl[2] & HAL_DL_STATE_FOG) {
                grFogMode(GR_FOG_WITH_ITERATED_ALPHA);
                hal_glide_state |= HAL_GLIDE_FOG;
            } else {
                grFogMode(GR_FOG_DISABLE);
                hal_glide_state &= ~HAL_GLIDE_FOG;
            }
            switch (dl[1]) {
            case 0:
                grDitherMode(GR_DITHER_DISABLE);
                break;
            case 1:
                grDitherMode(GR_DITHER_2x2);
                break;
            case 2:
            case 3:
                grDitherMode(GR_DITHER_4x4);
                break;
            }
            dl += 0x14;
            break;

        case HAL_DL_ITERATED_COLOR: /* iterated or constant colour */
            if (dl[1] != 0) {
                hal_glide_state |= HAL_GLIDE_ITERATED_COLOR;
            } else {
                hal_glide_state &= ~HAL_GLIDE_ITERATED_COLOR;
            }
            dl += 4;
            break;

        case HAL_DL_DEPTH_MODE: /* depth test and depth writes */
            grDepthBufferFunction(dl[2] != 0 ? GR_CMP_LEQUAL : GR_CMP_ALWAYS);
            if (dl[1] != 0) {
                grDepthMask(1);
            } else {
                grDepthMask(0);
            }
            dl += 4;
            break;

        case HAL_DL_MATERIAL: /* untextured material */
            if (hal_glide_state & HAL_GLIDE_ITERATED_COLOR) {
                grColorCombine(GR_COMBINE_FUNCTION_LOCAL, GR_COMBINE_FACTOR_NONE,
                               GR_COMBINE_LOCAL_ITERATED, GR_COMBINE_OTHER_NONE, 0);
                if (hal_glide_state & HAL_GLIDE_FOG) {
                    grAlphaCombine(GR_COMBINE_FUNCTION_LOCAL, GR_COMBINE_FACTOR_NONE,
                                   GR_COMBINE_LOCAL_CONSTANT, GR_COMBINE_OTHER_NONE, 0);
                } else {
                    grAlphaCombine(GR_COMBINE_FUNCTION_LOCAL, GR_COMBINE_FACTOR_NONE,
                                   GR_COMBINE_LOCAL_ITERATED, GR_COMBINE_OTHER_NONE, 0);
                }
            } else {
                grColorCombine(GR_COMBINE_FUNCTION_LOCAL, GR_COMBINE_FACTOR_NONE,
                               GR_COMBINE_LOCAL_CONSTANT, GR_COMBINE_OTHER_NONE, 0);
                grAlphaCombine(GR_COMBINE_FUNCTION_LOCAL, GR_COMBINE_FACTOR_NONE,
                               GR_COMBINE_LOCAL_CONSTANT, GR_COMBINE_OTHER_NONE, 0);
            }
            grAlphaTestFunction(GR_CMP_ALWAYS);
            hal_glide_curmaterial = &hal_materials[CMD_U16(dl, 2)];
            if (hal_glide_lighting != 0) {
                hal_SetLightParams(hal_glide_curmaterial);
            }
            dl += 4;
            break;

        case HAL_DL_VERTICES: /* vertices */
            hal_glide_TransformVertices(CMD_PTR(void, dl, 4), CMD_INT(dl, 0xc), dl[1]);
            if (hal_glide_lighting != 0 && CMD_UINT(dl, 0x10) != 0) {
                hal_SetLightArrays(CMD_PTR(void, dl, 4), CMD_UINT(dl, 0xc), dl[1],
                                   CMD_PTR(void, dl, 8), CMD_UINT(dl, 0x10), dl[2]);
            }
            dl += 0x14;
            break;

        case HAL_DL_VIEW_BOX: /* the view's centre and size on the screen */
            hal_glide_centerx = CMD_FLOAT(dl, 4);
            hal_glide_centery = CMD_FLOAT(dl, 8);
            hal_glide_scalex = CMD_FLOAT(dl, 0xc) * 0.5f;
            hal_glide_scaley = CMD_FLOAT(dl, 0x10) * 0.5f;
            hal_glide_roundcenterx = hal_glide_centerx + SNAP_BIAS;
            hal_glide_roundcentery = hal_glide_centery + SNAP_BIAS;
            dl += 0x14;
            break;

        case HAL_DL_CULL: /* culling */
            if (dl[1] != 0) {
                grCullMode(GR_CULL_POSITIVE);
                hal_glide_state |= HAL_GLIDE_CULL;
            } else {
                grCullMode(GR_CULL_DISABLE);
                hal_glide_state &= ~HAL_GLIDE_CULL;
            }
            dl += 4;
            break;

        case HAL_DL_BLEND: /* blending: none, by alpha, additive */
            switch (dl[1]) {
            case 0:
                grAlphaBlendFunction(GR_BLEND_ONE, GR_BLEND_ZERO, GR_BLEND_ONE, GR_BLEND_ZERO);
                break;
            case 1:
                grAlphaBlendFunction(GR_BLEND_SRC_ALPHA, GR_BLEND_ONE_MINUS_SRC_ALPHA,
                                     GR_BLEND_ONE, GR_BLEND_ZERO);
                break;
            case 2:
                grAlphaBlendFunction(GR_BLEND_ONE, GR_BLEND_ONE, GR_BLEND_ONE, GR_BLEND_ZERO);
                break;
            }
            dl += 4;
            break;

        case HAL_DL_TEX_MATERIAL: /* textured material */
            hal_glide_curtexture = hal_glide_textures[hal_materials[CMD_U16(dl, 2)].tex_id];
            if (hal_tmu_UseTexture(hal_glide_curtexture)) {
                if (hal_glide_curtexture->block[0] != NULL) {
                    hal_glide_tmu = 0;
                    tmu_mask = 1;
                } else {
                    hal_glide_tmu = 1;
                    tmu_mask = 0;
                }
                if (hal_glide_curtexture->block[1] != NULL) {
                    tmu_mask |= 2;
                }
                if (tmu_mask & 1) {
                    grTexSource(GR_TMU0, hal_glide_curtexture->block[0]->start,
                                GR_MIPMAPLEVELMASK_BOTH, &hal_glide_curtexture->info);
                }
                if (tmu_mask & 2) {
                    grTexSource(GR_TMU1, hal_glide_curtexture->block[1]->start,
                                GR_MIPMAPLEVELMASK_BOTH,
                                hal_glide_curtexture->dual_tmu != 0 ? &hal_glide_curtexture->info2
                                                                    : &hal_glide_curtexture->info);
                }
                /* bit 9 of the format: the texture repeats along s; bit 8: along t; clamped without */
                if (tmu_mask & 1) {
                    grTexClampMode(GR_TMU0, (~hal_glide_curtexture->format >> 9) & 1,
                                   (~hal_glide_curtexture->format >> 8) & 1);
                }
                if (tmu_mask & 2) {
                    grTexClampMode(GR_TMU1, (~hal_glide_curtexture->format >> 9) & 1,
                                   (~hal_glide_curtexture->format >> 8) & 1);
                }
                if (tmu_mask == 3) {
                    if (hal_glide_curtexture->dual_tmu != 0) {
                        grTexCombine(GR_TMU0,
                                     GR_COMBINE_FUNCTION_SCALE_OTHER_MINUS_LOCAL_ADD_LOCAL_ALPHA,
                                     GR_COMBINE_FACTOR_ONE,
                                     GR_COMBINE_FUNCTION_SCALE_OTHER_MINUS_LOCAL_ADD_LOCAL_ALPHA,
                                     GR_COMBINE_FACTOR_ONE, 0, 0);
                        grTexCombine(GR_TMU1, GR_COMBINE_FUNCTION_LOCAL, GR_COMBINE_FACTOR_NONE,
                                     GR_COMBINE_FUNCTION_LOCAL, GR_COMBINE_FACTOR_NONE, 0, 0);
                    }
                } else if (tmu_mask & 1) {
                    grTexCombine(GR_TMU0, GR_COMBINE_FUNCTION_LOCAL, GR_COMBINE_FACTOR_NONE,
                                 GR_COMBINE_FUNCTION_LOCAL, GR_COMBINE_FACTOR_NONE, 0, 0);
                } else {
                    grTexCombine(GR_TMU0, GR_COMBINE_FUNCTION_SCALE_OTHER, GR_COMBINE_FACTOR_ONE,
                                 GR_COMBINE_FUNCTION_SCALE_OTHER, GR_COMBINE_FACTOR_ONE, 0, 0);
                    grTexCombine(GR_TMU1, GR_COMBINE_FUNCTION_LOCAL, GR_COMBINE_FACTOR_NONE,
                                 GR_COMBINE_FUNCTION_LOCAL, GR_COMBINE_FACTOR_NONE, 0, 0);
                }
                grAlphaTestFunction(hal_glide_curtexture->format & HAL_FORMAT_COLORKEY ? GR_CMP_GREATER
                                                                                       : GR_CMP_ALWAYS);
                if (tmu_mask & 1) {
                    grTexMipMapMode(GR_TMU0, hal_glide_curtexture->num_mipmaps != 1, 0);
                }
                if (tmu_mask & 2) {
                    grTexMipMapMode(GR_TMU1, hal_glide_curtexture->num_mipmaps != 1, 0);
                }
                hal_glide_curmaterial = &hal_materials[CMD_U16(dl, 2)];
                if (hal_glide_lighting != 0) {
                    hal_SetLightParams(hal_glide_curmaterial);
                }
            }
            dl += 4;
            break;

        case HAL_DL_TEX_COMBINE: /* how the texture combines with the colour: replaces it, or is
                                    multiplied by it */
            switch (dl[1]) {
            case 0:
                grColorCombine(GR_COMBINE_FUNCTION_SCALE_OTHER, GR_COMBINE_FACTOR_ONE,
                               GR_COMBINE_LOCAL_CONSTANT, GR_COMBINE_OTHER_TEXTURE, 0);
                if (dl[2] != 0 || (hal_glide_curtexture->format & HAL_FORMAT_COLORKEY)) {
                    grAlphaCombine(GR_COMBINE_FUNCTION_SCALE_OTHER, GR_COMBINE_FACTOR_ONE,
                                   GR_COMBINE_LOCAL_CONSTANT, GR_COMBINE_OTHER_TEXTURE, 0);
                }
                break;
            case 1:
                if (hal_glide_state & HAL_GLIDE_ITERATED_COLOR) {
                    grColorCombine(GR_COMBINE_FUNCTION_SCALE_OTHER, GR_COMBINE_FACTOR_LOCAL,
                                   GR_COMBINE_LOCAL_ITERATED, GR_COMBINE_OTHER_TEXTURE, 0);
                    if (dl[2] != 0) {
                        if (hal_glide_curtexture->format & HAL_FORMAT_ANY_ALPHA) {
                            if (hal_glide_state & HAL_GLIDE_FOG) {
                                grAlphaCombine(GR_COMBINE_FUNCTION_SCALE_OTHER,
                                               GR_COMBINE_FACTOR_LOCAL, GR_COMBINE_LOCAL_CONSTANT,
                                               GR_COMBINE_OTHER_TEXTURE, 0);
                            } else {
                                grAlphaCombine(GR_COMBINE_FUNCTION_SCALE_OTHER,
                                               GR_COMBINE_FACTOR_LOCAL, GR_COMBINE_LOCAL_ITERATED,
                                               GR_COMBINE_OTHER_TEXTURE, 0);
                            }
                        } else if (hal_glide_state & HAL_GLIDE_FOG) {
                            grAlphaCombine(GR_COMBINE_FUNCTION_LOCAL, GR_COMBINE_FACTOR_NONE,
                                           GR_COMBINE_LOCAL_CONSTANT, GR_COMBINE_OTHER_NONE, 0);
                        } else {
                            grAlphaCombine(GR_COMBINE_FUNCTION_LOCAL, GR_COMBINE_FACTOR_NONE,
                                           GR_COMBINE_LOCAL_ITERATED, GR_COMBINE_OTHER_NONE, 0);
                        }
                    } else if (hal_glide_curtexture->format & HAL_FORMAT_COLORKEY) {
                        grAlphaCombine(GR_COMBINE_FUNCTION_SCALE_OTHER, GR_COMBINE_FACTOR_ONE,
                                       GR_COMBINE_LOCAL_CONSTANT, GR_COMBINE_OTHER_TEXTURE, 0);
                    }
                } else {
                    grColorCombine(GR_COMBINE_FUNCTION_SCALE_OTHER, GR_COMBINE_FACTOR_LOCAL,
                                   GR_COMBINE_LOCAL_CONSTANT, GR_COMBINE_OTHER_TEXTURE, 0);
                    if (dl[2] != 0) {
                        if (hal_glide_curtexture->format & HAL_FORMAT_ANY_ALPHA) {
                            grAlphaCombine(GR_COMBINE_FUNCTION_SCALE_OTHER, GR_COMBINE_FACTOR_LOCAL,
                                           GR_COMBINE_LOCAL_CONSTANT, GR_COMBINE_OTHER_TEXTURE, 0);
                        } else {
                            grAlphaCombine(GR_COMBINE_FUNCTION_LOCAL, GR_COMBINE_FACTOR_NONE,
                                           GR_COMBINE_LOCAL_CONSTANT, GR_COMBINE_OTHER_NONE, 0);
                        }
                    } else if (hal_glide_curtexture->format & HAL_FORMAT_COLORKEY) {
                        grAlphaCombine(GR_COMBINE_FUNCTION_SCALE_OTHER, GR_COMBINE_FACTOR_ONE,
                                       GR_COMBINE_LOCAL_CONSTANT, GR_COMBINE_OTHER_TEXTURE, 0);
                    }
                }
                break;
            }
            dl += 4;
            break;

        case HAL_DL_BEGIN_VIEW: /* start of a view: default state, no lights, and the borders cleared */
            grDepthBufferMode(GR_DEPTHBUFFER_WBUFFER);
            grAlphaTestReferenceValue(0x80);
            grColorMask(1, 0);
            hal_ResetLights();
            hal_glide_lighting = 0;
            if (hal_glide_bordertop != 0) {
                grDepthMask(0);
                grClipWindow(0, 0, hal_screen_width, hal_glide_bordertop);
                grBufferClear(0, 0, GR_WDEPTHVALUE_FARTHEST);
            }
            if (hal_glide_borderbottom != 0) {
                grDepthMask(0);
                grClipWindow(0, hal_display_height - hal_glide_borderbottom - 1, hal_screen_width,
                             hal_display_height);
                grBufferClear(0, 0, GR_WDEPTHVALUE_FARTHEST);
            }
            grDepthMask(1);
            dl += 4;
            break;

        case HAL_DL_TRI:
            hal_glide_DrawTriangle(dl);
            dl += 0x20;
            break;
        case HAL_DL_TEX_TRI:
            hal_glide_DrawTexTriangle(dl);
            dl += 0x38;
            break;
        case HAL_DL_FLAT_TRI:
            /* note: a flat triangle's command is 0x14 bytes, yet DrawTriangle reads three vertex colours
               from its offset 0x14, in the next command */
            hal_glide_DrawTriangle(dl);
            dl += 0x14;
            break;
        case HAL_DL_FLAT_TEX_TRI:
            hal_glide_DrawFlatTexTriangle(dl);
            dl += 0x2c;
            break;

        case HAL_DL_QUAD:
            hal_glide_DrawQuad(dl);
            dl += 0x28;
            break;
        case HAL_DL_TEX_QUAD:
            hal_glide_DrawTexQuad(dl);
            dl += 0x48;
            break;
        case HAL_DL_FLAT_QUAD:
            hal_glide_DrawFlatQuad(dl);
            dl += 0x14;
            break;
        case HAL_DL_FLAT_TEX_QUAD:
            hal_glide_DrawFlatTexQuad(dl);
            dl += 0x34;
            break;

        case HAL_DL_FLATTEXRECT:
            hal_glide_DrawFlatTexRect(&CMD_COLOR(dl, 0x24), CMD_FLOAT(dl, 4), CMD_FLOAT(dl, 8),
                                      CMD_FLOAT(dl, 0xc), CMD_FLOAT(dl, 0x10), CMD_FLOAT(dl, 0x14),
                                      CMD_FLOAT(dl, 0x18), CMD_FLOAT(dl, 0x1c),
                                      CMD_FLOAT(dl, 0x20));
            dl += 0x28;
            break;
        case HAL_DL_HEIGHTMAP_TILE:
            hal_glide_DrawHeightMap((hal_hmtile *)(dl + 4), dl[1]);
            dl += 0x34;
            break;

        case HAL_DL_LIGHT:
            hal_AddLight((hal_light *)(dl + 4), dl[1]);
            dl += 0x5c;
            break;
        case HAL_DL_FREE_LOCAL_LIGHTS:
            hal_FreeLocalLights();
            dl += 4;
            break;
        case HAL_DL_LIGHTING: /* lighting on or off */
            hal_glide_lighting = dl[1];
            if (hal_glide_lighting != 0) {
                hal_TransformLights();
            }
            dl += 4;
            break;
        case HAL_DL_LIGHT_MATRIX:
            hal_SetLightMatrix(CMD_PTR(hal_matrix, dl, 4));
            dl += 8;
            break;

        case HAL_DL_NEXT_CHUNK: /* end of the chunk */
            chunk = chunk->next;
            dl = chunk->data;
            break;

        default:
            /* note: an unknown command is not skipped, so the loop never ends */
            break;
        }
    }
}

/* Transforms count positions, floats or 8.8 fixed point, by hal_glide_matrix and projects them. */
void __cdecl hal_glide_TransformVertices(void *positions, int count, byte is_float)
{
    float *float_pos;
    short *short_pos;
    hal_xvertex *xvert;
    GrVertex *vert;
    float x;
    float y;
    float z;
    int n;

    if (is_float != 0) {
        float_pos = positions;
        xvert = hal_glide_xverts;
        vert = hal_glide_verts;
        n = count;
        do {
            z = float_pos[2];
            y = float_pos[1];
            x = float_pos[0];
            float_pos += 3;
            xvert->x = (hal_glide_matrix[2] * z + hal_glide_matrix[3])
                       + (hal_glide_matrix[1] * y + hal_glide_matrix[0] * x);
            xvert->y = (hal_glide_matrix[6] * z + hal_glide_matrix[7])
                       + (hal_glide_matrix[5] * y + hal_glide_matrix[4] * x);
            xvert->z = (hal_glide_matrix[10] * z + hal_glide_matrix[11])
                       + (hal_glide_matrix[9] * y + hal_glide_matrix[8] * x);
            xvert->w = (y * hal_glide_matrix[13] + z * hal_glide_matrix[14])
                       + (x * hal_glide_matrix[12] + hal_glide_matrix[15]);
            hal_glide_ProjectVertex(vert, xvert);
            xvert++;
            vert++;
        } while (--n != 0);
    } else {
        short_pos = positions;
        xvert = hal_glide_xverts;
        vert = hal_glide_verts;
        n = count;
        do {
            x = short_pos[0] * hal_glide_posscale;
            y = short_pos[1] * hal_glide_posscale;
            z = short_pos[2] * hal_glide_posscale;
            short_pos += 4;
            xvert->x = (hal_glide_matrix[2] * z + hal_glide_matrix[3])
                       + (hal_glide_matrix[1] * y + hal_glide_matrix[0] * x);
            xvert->y = (hal_glide_matrix[6] * z + hal_glide_matrix[7])
                       + (hal_glide_matrix[5] * y + hal_glide_matrix[4] * x);
            xvert->z = (hal_glide_matrix[10] * z + hal_glide_matrix[11])
                       + (hal_glide_matrix[9] * y + hal_glide_matrix[8] * x);
            xvert->w = (y * hal_glide_matrix[13] + z * hal_glide_matrix[14])
                       + (x * hal_glide_matrix[12] + hal_glide_matrix[15]);
            hal_glide_ProjectVertex(vert, xvert);
            xvert++;
            vert++;
        } while (--n != 0);
    }
    hal_glide_vtx_num = count;
}

/* Sets a transformed vertex's clip bits and, where it has none, projects it to the screen. */
void __cdecl hal_glide_ProjectVertex(GrVertex *vert, hal_xvertex *xvert)
{
    int w;
    byte clip;
    float inv_w;
    float oow;
    float px;
    float py;

    /* The floats are compared as integers, which orders them the same unless both are negative. */
    w = FLOAT_BITS(xvert->w);
    if (FLOAT_BITS(xvert->z) > FLOAT_BITS(hal_glide_one)) {
        clip = 1;
    } else if (FLOAT_BITS(xvert->z) < 0) {
        clip = 0x20;
    } else {
        clip = 0;
    }
    /* note: a vertex nearer than the near plane is not tested against the four side planes */
    if (clip != 0x20) {
        if (FLOAT_BITS(xvert->x) > w) {
            clip |= 2;
        } else if (NEG_FLOAT_BITS(xvert->x) > w) {
            clip |= 4;
        }
        if (FLOAT_BITS(xvert->y) > w) {
            clip |= 8;
        } else if (NEG_FLOAT_BITS(xvert->y) > w) {
            clip |= 0x10;
        }
    }
    xvert->clip = clip;
    if (clip != 0) {
        return;
    }

    inv_w = hal_glide_one / xvert->w;
    oow = hal_glide_oowscale * inv_w;
    px = inv_w * xvert->x;
    py = inv_w * xvert->y;
    xvert->px = px;
    xvert->py = py;
    vert->x = px * hal_glide_scalex + hal_glide_roundcenterx - hal_glide_snapbias;
    vert->y = py * hal_glide_scaley + hal_glide_roundcentery - hal_glide_snapbias;
    if (hal_glide_state & HAL_GLIDE_FIXED_DEPTH) {
        vert->oow = hal_glide_fixedoow;
    } else {
        vert->oow = oow;
    }
    xvert->oow = oow;
    if (hal_glide_state & HAL_GLIDE_FOG) {
        if (FLOAT_BITS(hal_glide_fogstartdepth) > FLOAT_BITS(xvert->z)) {
            vert->a = 0.0f;
        } else if (FLOAT_BITS(hal_glide_fogenddepth) < FLOAT_BITS(xvert->z)) {
            vert->a = hal_glide_maxalpha;
        } else {
            vert->a = (xvert->z - hal_glide_fogstartdepth) * hal_glide_fogscale;
        }
    }
}

/* Draws a textured rectangle of one colour, clipped to the screen; its y counts from under the top
   border. */
void __fastcall hal_glide_DrawFlatTexRect(GrColor_t *color, float x0, float y0, float x1, float y1,
                                          float s0, float t0, float s1, float t1)
{
    float screen_w;
    float screen_h;
    float s_scale;
    float t_scale;
    float oow;
    int i;

    /* note: a rectangle that crosses both edges of an axis is clipped at the first one only */
    if (x0 < 0.0f) {
        if (x1 < 0.0f) {
            return;
        }
        s0 = (s1 - s0) * (1.0f - x1 / (x1 - x0)) + s0;
        x0 = 0.0f;
    } else {
        screen_w = hal_screen_width;
        if (x1 > screen_w) {
            if (x0 > screen_w) {
                return;
            }
            s1 = (s1 - s0) * (screen_w - x0) / (x1 - x0) + s0;
            x1 = screen_w;
        }
    }
    if (y0 < 0.0f) {
        if (y1 < 0.0f) {
            return;
        }
        t0 = (t1 - t0) * (1.0f - y1 / (y1 - y0)) + t0;
        y0 = 0.0f;
    } else {
        screen_h = hal_screen_height;
        if (y1 > screen_h) {
            if (y0 > screen_h) {
                return;
            }
            t1 = (t1 - t0) * (screen_h - y0) / (y1 - y0) + t0;
            y1 = screen_h;
        }
    }

    grConstantColorValue(*color);
    hal_glide_rectverts[0].x = x0 + SNAP_BIAS - SNAP_BIAS;
    hal_glide_rectverts[0].y = hal_border_top + y0 + SNAP_BIAS - SNAP_BIAS;
    hal_glide_rectverts[1].x = x1 + SNAP_BIAS - SNAP_BIAS;
    hal_glide_rectverts[1].y = hal_glide_rectverts[0].y;
    hal_glide_rectverts[2].x = hal_glide_rectverts[1].x;
    hal_glide_rectverts[2].y = hal_border_top + y1 + SNAP_BIAS - SNAP_BIAS;
    hal_glide_rectverts[3].x = hal_glide_rectverts[0].x;
    hal_glide_rectverts[3].y = hal_glide_rectverts[2].y;

    s_scale = hal_glide_fixedoow * hal_glide_curtexture->s_scale;
    t_scale = hal_glide_fixedoow * hal_glide_curtexture->t_scale;
    hal_glide_rectverts[0].tmuvtx[hal_glide_tmu].sow = s_scale * s0;
    hal_glide_rectverts[0].tmuvtx[hal_glide_tmu].tow = t_scale * t0;
    hal_glide_rectverts[1].tmuvtx[hal_glide_tmu].sow = s_scale * s1;
    hal_glide_rectverts[1].tmuvtx[hal_glide_tmu].tow = t_scale * t0;
    hal_glide_rectverts[2].tmuvtx[hal_glide_tmu].sow = s_scale * s1;
    hal_glide_rectverts[2].tmuvtx[hal_glide_tmu].tow = t_scale * t1;
    hal_glide_rectverts[3].tmuvtx[hal_glide_tmu].sow = s_scale * s0;
    hal_glide_rectverts[3].tmuvtx[hal_glide_tmu].tow = t_scale * t1;
    for (i = 0; i < 4; i++) {
        oow = hal_glide_fixedoow;
        hal_glide_rectverts[i].oow = oow;
        hal_glide_rectverts[i].tmuvtx[1].oow = oow;
        hal_glide_rectverts[i].tmuvtx[0].oow = oow;
    }

    if (hal_glide_hwconfig.SSTs[0].type == GR_SSTTYPE_SST96
        || hal_glide_hwconfig.SSTs[0].type == GR_SSTTYPE_AT3D) {
        grDrawPolygonVertexList(4, hal_glide_rectverts);
    } else {
        grDrawPlanarPolygonVertexList(4, hal_glide_rectverts);
    }
}

/* Draws an untextured triangle from its display-list command. */
void __fastcall hal_glide_DrawTriangle(uchar *cmd)
{
    GrVertex *verts[3];
    ushort *indices = (ushort *)(cmd + 8);

    verts[0] = &hal_glide_verts[indices[0]];
    verts[1] = &hal_glide_verts[indices[1]];
    verts[2] = &hal_glide_verts[indices[2]];
    hal_glide_SetVertexColors(verts, cmd + 0x14, CMD_UINT(cmd, 4), indices, (ushort *)(cmd + 0xe));
    hal_glide_DrawIndexedTriangle(indices[0], indices[1], indices[2], 0, 1);
}

/* Draws a triangle of transformed vertices by index, clipped where a vertex is outside. */
void __fastcall hal_glide_DrawIndexedTriangle(ushort v0, ushort v1, ushort v2, byte textured,
                                              byte colored)
{
    hal_tri_num++;
    if ((hal_glide_xverts[v2].clip | hal_glide_xverts[v1].clip | hal_glide_xverts[v0].clip) == 0) {
        if (textured != 0) {
            SET_TEXCOORDS(&hal_glide_verts[v0], &hal_glide_xverts[v0]);
            SET_TEXCOORDS(&hal_glide_verts[v1], &hal_glide_xverts[v1]);
            SET_TEXCOORDS(&hal_glide_verts[v2], &hal_glide_xverts[v2]);
        }
        grDrawTriangle(&hal_glide_verts[v0], &hal_glide_verts[v1], &hal_glide_verts[v2]);
    } else if ((hal_glide_xverts[v2].clip & hal_glide_xverts[v1].clip & hal_glide_xverts[v0].clip)
               == 0) {
        hal_glide_cliplist_a[0] = v0;
        hal_glide_cliplist_a[1] = v1;
        hal_glide_cliplist_a[2] = v2;
        hal_glide_DrawClippedPolygon(textured, colored);
    }
}

/* Clips the triangle in hal_glide_cliplist_a against the six planes and draws what is left. */
void __fastcall hal_glide_DrawClippedPolygon(byte textured, byte colored)
{
    int plane;
    byte planebit;
    int *src_list;
    int *dst_list;
    int *src;
    int *dst;
    int num;
    int idx;
    int new_idx;
    hal_xvertex *xverts;
    GrVertex *verts;
    hal_xvertex *xcur;
    hal_xvertex *xnext;
    hal_xvertex *xnew;
    hal_xvertex *inside;
    hal_xvertex *outside;
    GrVertex *vcur;
    GrVertex *vnext;
    GrVertex *vnew;
    GrVertex *inside_v;
    GrVertex *outside_v;
    float t;
    float dw;
    int i;

    hal_glide_cliplist_a[3] = -1;
    new_idx = hal_glide_vtx_num;
    xverts = hal_glide_xverts;
    verts = hal_glide_verts;
    plane = 0;
    do {
        planebit = hal_glide_clipbits[plane];
        if (plane & 1) {
            src_list = hal_glide_cliplist_b;
            dst_list = hal_glide_cliplist_a;
        } else {
            src_list = hal_glide_cliplist_a;
            dst_list = hal_glide_cliplist_b;
        }
        idx = *src_list;
        if (idx == -1) {
            return;
        }
        num = 0;
        src = src_list;
        dst = dst_list;
        xcur = &xverts[idx];
        vcur = &verts[idx];
        do {
            if ((xcur->clip & planebit) == 0) {
                *dst++ = *src;
                num++;
            }
            src++;
            idx = *src;
            if (idx == -1) {
                idx = *src_list;
            }
            xnext = &xverts[idx];
            vnext = &verts[idx];
            if ((xnext->clip ^ xcur->clip) & planebit) {
                /* The edge crosses the plane: a new vertex where it does. */
                *dst++ = new_idx;
                num++;
                xnew = &xverts[new_idx];
                vnew = &verts[new_idx];
                new_idx++;
                if (xcur->clip & planebit) {
                    inside = xnext;
                    inside_v = vnext;
                    outside = xcur;
                    outside_v = vcur;
                } else {
                    inside = xcur;
                    inside_v = vcur;
                    outside = xnext;
                    outside_v = vnext;
                }
                /* note: no default: a bit of no plane would leave t unset where it is read below, but
                   hal_glide_clipbits holds only these six */
                switch (planebit) {
                case 0x01: /* z = 1 */
                    t = (1.0f - inside->z) / (outside->z - inside->z);
                    xnew->x = (outside->x - inside->x) * t + inside->x;
                    xnew->z = 1.0f;
                    xnew->y = (outside->y - inside->y) * t + inside->y;
                    xnew->w = (outside->w - inside->w) * t + inside->w;
                    break;
                case 0x02: /* x = w */
                    dw = outside->w - inside->w;
                    t = (inside->w - inside->x) / (outside->x - inside->x - dw);
                    xnew->x = xnew->w = dw * t + inside->w;
                    xnew->y = (outside->y - inside->y) * t + inside->y;
                    xnew->z = (outside->z - inside->z) * t + inside->z;
                    break;
                case 0x04: /* x = -w */
                    dw = outside->w - inside->w;
                    t = (inside->w + inside->x) / (inside->x - outside->x - dw);
                    xnew->w = dw * t + inside->w;
                    xnew->x = -xnew->w;
                    xnew->y = (outside->y - inside->y) * t + inside->y;
                    xnew->z = (outside->z - inside->z) * t + inside->z;
                    break;
                case 0x08: /* y = w */
                    t = (inside->w - inside->y)
                        / (outside->y - inside->y - (outside->w - inside->w));
                    xnew->x = (outside->x - inside->x) * t + inside->x;
                    xnew->y = xnew->w = (outside->w - inside->w) * t + inside->w;
                    xnew->z = (outside->z - inside->z) * t + inside->z;
                    break;
                case 0x10: /* y = -w */
                    t = (inside->w + inside->y)
                        / (inside->y - outside->y - (outside->w - inside->w));
                    xnew->x = (outside->x - inside->x) * t + inside->x;
                    xnew->w = (outside->w - inside->w) * t + inside->w;
                    xnew->y = -xnew->w;
                    xnew->z = (outside->z - inside->z) * t + inside->z;
                    break;
                case 0x20: /* z = 0 */
                    t = -inside->z / (outside->z - inside->z);
                    xnew->x = (outside->x - inside->x) * t + inside->x;
                    xnew->z = 0.0f;
                    xnew->y = (outside->y - inside->y) * t + inside->y;
                    xnew->w = (outside->w - inside->w) * t + inside->w;
                    break;
                }
                if (colored != 0) {
                    vnew->r = (outside_v->r - inside_v->r) * t + inside_v->r;
                    vnew->g = (outside_v->g - inside_v->g) * t + inside_v->g;
                    vnew->b = (outside_v->b - inside_v->b) * t + inside_v->b;
                    vnew->a = (outside_v->a - inside_v->a) * t + inside_v->a;
                }
                if (textured != 0) {
                    xnew->s = (outside->s - inside->s) * t + inside->s;
                    xnew->t = (outside->t - inside->t) * t + inside->t;
                }
                hal_glide_ProjectVertex(vnew, xnew);
                xverts = hal_glide_xverts;
                verts = hal_glide_verts;
            }
            xcur = xnext;
            vcur = vnext;
        } while (*src != -1);
        dst_list[num] = -1;
        plane++;
    } while (plane < 6);

    if (num != 0) {
        if (textured != 0) {
            for (i = 0; i < num; i++) {
                idx = dst_list[i];
                SET_TEXCOORDS(&verts[idx], &xverts[idx]);
                verts = hal_glide_verts;
                xverts = hal_glide_xverts;
            }
        }
        grDrawPolygon(num, dst_list, verts);
    }
}

/* Colours a face's three or four vertices, by the lights where it is lit, else as the command says. */
void __fastcall hal_glide_SetVertexColors(GrVertex **verts, uchar *vertex_colors, uint flags,
                                          ushort *positions, ushort *normals)
{
    float lit_colors[4][4];
    int i;

    /* In fog the vertices' alpha is the fog's, and the face's own alpha goes into the constant
       colour. */
    if (hal_glide_lighting != 0 && (flags & HAL_PRIM_LIT)) {
        hal_LightVertices(lit_colors[0], positions, vertex_colors, normals, flags);
        if (hal_glide_state & HAL_GLIDE_FOG) {
            for (i = ((flags & HAL_PRIM_QUAD) | 0x10) >> 3; i >= 0; i--) {
                verts[i]->r = lit_colors[i][0];
                verts[i]->g = lit_colors[i][1];
                verts[i]->b = lit_colors[i][2];
            }
            grConstantColorValue(CMD_COLOR(vertex_colors, 0));
        } else {
            for (i = ((flags & HAL_PRIM_QUAD) | 0x10) >> 3; i >= 0; i--) {
                verts[i]->r = lit_colors[i][0];
                verts[i]->g = lit_colors[i][1];
                verts[i]->b = lit_colors[i][2];
                verts[i]->a = lit_colors[i][3];
            }
        }
    } else if (flags & HAL_PRIM_QUAD) {
        if (flags & HAL_PRIM_VERTEX_ALPHA) {
            if (hal_glide_state & HAL_GLIDE_FOG) {
                grConstantColorValue(CMD_COLOR(vertex_colors, 0));
            } else {
                verts[0]->a = vertex_colors[3];
                verts[1]->a = vertex_colors[7];
                verts[2]->a = vertex_colors[11];
                verts[3]->a = vertex_colors[15];
            }
        }
        verts[0]->r = vertex_colors[0];
        verts[0]->g = vertex_colors[1];
        verts[0]->b = vertex_colors[2];
        verts[1]->r = vertex_colors[4];
        verts[1]->g = vertex_colors[5];
        verts[1]->b = vertex_colors[6];
        verts[2]->r = vertex_colors[8];
        verts[2]->g = vertex_colors[9];
        verts[2]->b = vertex_colors[10];
        verts[3]->r = vertex_colors[12];
        verts[3]->g = vertex_colors[13];
        verts[3]->b = vertex_colors[14];
    } else {
        if (flags & HAL_PRIM_VERTEX_ALPHA) {
            if (hal_glide_state & HAL_GLIDE_FOG) {
                grConstantColorValue(CMD_COLOR(vertex_colors, 0));
            } else {
                verts[0]->a = vertex_colors[3];
                verts[1]->a = vertex_colors[7];
                verts[2]->a = vertex_colors[11];
            }
        }
        verts[0]->r = vertex_colors[0];
        verts[0]->g = vertex_colors[1];
        verts[0]->b = vertex_colors[2];
        verts[1]->r = vertex_colors[4];
        verts[1]->g = vertex_colors[5];
        verts[1]->b = vertex_colors[6];
        verts[2]->r = vertex_colors[8];
        verts[2]->g = vertex_colors[9];
        verts[2]->b = vertex_colors[10];
    }
}

/* Draws a textured triangle with a colour for each vertex from its display-list command. */
void __fastcall hal_glide_DrawTexTriangle(uchar *cmd)
{
    GrVertex *verts[3];
    ushort *indices = (ushort *)(cmd + 8);
    float *st = (float *)(cmd + 0x20);
    hal_xvertex *xvert;
    int i;

    verts[0] = &hal_glide_verts[indices[0]];
    verts[1] = &hal_glide_verts[indices[1]];
    verts[2] = &hal_glide_verts[indices[2]];
    hal_glide_SetVertexColors(verts, cmd + 0x14, CMD_UINT(cmd, 4), indices, (ushort *)(cmd + 0xe));
    for (i = 0; i < 3; i++) {
        xvert = &hal_glide_xverts[indices[i]];
        xvert->s = (st[i * 2] + hal_glide_curtexture->s_bias) * hal_glide_curtexture->s_scale;
        xvert->t = (st[i * 2 + 1] + hal_glide_curtexture->t_bias) * hal_glide_curtexture->t_scale;
    }
    hal_glide_DrawIndexedTriangle(indices[0], indices[1], indices[2], 1, 1);
}

/* Draws a textured triangle of one colour from its display-list command. */
void __fastcall hal_glide_DrawFlatTexTriangle(uchar *cmd)
{
    ushort *indices = (ushort *)(cmd + 8);
    float *st = (float *)(cmd + 0x14);
    hal_xvertex *xvert;
    int i;

    hal_glide_SetConstantColor(cmd + 0x10, CMD_UINT(cmd, 4), indices, (ushort *)(cmd + 0xe));
    for (i = 0; i < 3; i++) {
        xvert = &hal_glide_xverts[indices[i]];
        xvert->s = (st[i * 2] + hal_glide_curtexture->s_bias) * hal_glide_curtexture->s_scale;
        xvert->t = (st[i * 2 + 1] + hal_glide_curtexture->t_bias) * hal_glide_curtexture->t_scale;
    }
    hal_glide_DrawIndexedTriangle(indices[0], indices[1], indices[2], 1, 0);
}

/* Sets the constant colour of a face of one colour, by the lights where the face is lit. */
void __fastcall hal_glide_SetConstantColor(uchar *vertex_colors, uint flags, ushort *positions,
                                           ushort *normals)
{
    float lit_color[4];
    hal_rgba color;

    if (hal_glide_lighting != 0 && (flags & HAL_PRIM_LIT)) {
        hal_LightVertices(lit_color, positions, vertex_colors, normals, flags);
        color.r = (uchar)(int)lit_color[0];
        color.g = (uchar)(int)lit_color[1];
        color.b = (uchar)(int)lit_color[2];
        color.a = (uchar)(int)lit_color[3];
        grConstantColorValue(*(GrColor_t *)&color);
    } else {
        grConstantColorValue(CMD_COLOR(vertex_colors, 0));
    }
}

/* Draws an untextured quad with a colour for each vertex from its display-list command. */
void __fastcall hal_glide_DrawQuad(uchar *cmd)
{
    GrVertex *verts[4];
    ushort *indices = (ushort *)(cmd + 8);

    verts[0] = &hal_glide_verts[indices[0]];
    verts[1] = &hal_glide_verts[indices[1]];
    verts[2] = &hal_glide_verts[indices[2]];
    verts[3] = &hal_glide_verts[indices[3]];
    hal_glide_SetVertexColors(verts, cmd + 0x18, CMD_UINT(cmd, 4), indices, (ushort *)(cmd + 0x10));
    hal_glide_DrawIndexedQuad(indices[0], indices[1], indices[2], indices[3], 0, 1);
}

/* Draws a quad of transformed vertices by index, as two clipped triangles where one is outside. */
void __fastcall hal_glide_DrawIndexedQuad(ushort v0, ushort v1, ushort v2, ushort v3, byte textured,
                                          byte colored)
{
    int indices[4];

    hal_tri_num += 2;
    if ((hal_glide_xverts[v3].clip | hal_glide_xverts[v2].clip | hal_glide_xverts[v1].clip
         | hal_glide_xverts[v0].clip) == 0) {
        if (textured != 0) {
            SET_TEXCOORDS(&hal_glide_verts[v0], &hal_glide_xverts[v0]);
            SET_TEXCOORDS(&hal_glide_verts[v1], &hal_glide_xverts[v1]);
            SET_TEXCOORDS(&hal_glide_verts[v2], &hal_glide_xverts[v2]);
            SET_TEXCOORDS(&hal_glide_verts[v3], &hal_glide_xverts[v3]);
        }
        indices[0] = v0;
        indices[1] = v1;
        indices[2] = v2;
        indices[3] = v3;
        grDrawPolygon(4, indices, hal_glide_verts);
    } else if ((hal_glide_xverts[v3].clip & hal_glide_xverts[v2].clip & hal_glide_xverts[v1].clip
                & hal_glide_xverts[v0].clip) == 0) {
        hal_glide_cliplist_a[0] = v0;
        hal_glide_cliplist_a[1] = v1;
        hal_glide_cliplist_a[2] = v2;
        hal_glide_DrawClippedPolygon(textured, colored);
        hal_glide_cliplist_a[0] = v0;
        hal_glide_cliplist_a[1] = v2;
        hal_glide_cliplist_a[2] = v3;
        hal_glide_DrawClippedPolygon(textured, colored);
    }
}

/* Draws an untextured quad of one colour from its display-list command. */
void __fastcall hal_glide_DrawFlatQuad(uchar *cmd)
{
    ushort *indices = (ushort *)(cmd + 8);

    hal_glide_SetConstantColor(cmd + 0x10, CMD_UINT(cmd, 4), indices, (ushort *)(cmd + 2));
    hal_glide_DrawIndexedQuad(indices[0], indices[1], indices[2], indices[3], 0, 0);
}

/* Draws a textured quad from a display-list primitive command: colours the four vertices from the
   command's colour array, scales its four (s,t) pairs by the current texture's bias and scale into
   the transformed vertices, and draws the quad textured. */
void __fastcall hal_glide_DrawTexQuad(uchar *cmd)
{
    hal_dl_texquad *quad = (hal_dl_texquad *)cmd;
    GrVertex *verts[4];
    int i;

    verts[0] = &hal_glide_verts[quad->verts[0]];
    verts[1] = &hal_glide_verts[quad->verts[1]];
    verts[2] = &hal_glide_verts[quad->verts[2]];
    verts[3] = &hal_glide_verts[quad->verts[3]];
    hal_glide_SetVertexColors(verts, (uchar *)quad->colors, quad->flags, quad->verts, quad->normals);

    for (i = 0; i < 4; i++) {
        hal_xvertex *xvert = &hal_glide_xverts[quad->verts[i]];

        xvert->s = (quad->uvs[i * 2] + hal_glide_curtexture->s_bias) * hal_glide_curtexture->s_scale;
        xvert->t = (quad->uvs[i * 2 + 1] + hal_glide_curtexture->t_bias) * hal_glide_curtexture->t_scale;
    }
    hal_glide_DrawIndexedQuad(quad->verts[0], quad->verts[1], quad->verts[2], quad->verts[3], 1, 1);
}

/* Draws a textured, flat-shaded quad from a display-list primitive command: sets Glide's constant
   colour from the command's single colour, scales its four (s,t) pairs into the transformed
   vertices, and draws the quad textured. */
void __fastcall hal_glide_DrawFlatTexQuad(uchar *cmd)
{
    hal_dl_flattexquad *quad = (hal_dl_flattexquad *)cmd;
    int i;

    hal_glide_SetConstantColor((uchar *)&quad->color, quad->flags, quad->verts, &quad->normal);

    for (i = 0; i < 4; i++) {
        hal_xvertex *xvert = &hal_glide_xverts[quad->verts[i]];

        xvert->s = (quad->uvs[i * 2] + hal_glide_curtexture->s_bias) * hal_glide_curtexture->s_scale;
        xvert->t = (quad->uvs[i * 2 + 1] + hal_glide_curtexture->t_bias) * hal_glide_curtexture->t_scale;
    }
    hal_glide_DrawIndexedQuad(quad->verts[0], quad->verts[1], quad->verts[2], quad->verts[3], 1, 0);
}

/* Draws one height-map patch: fills the grid's vertex colours and, when textured, its texture
   coordinates, transforms the grid's points, adds two triangles per cell to the sorted list, adds
   one more for every second point of each edge whose neighbour has another detail level, and draws
   the list in its order, with culling off for the edge triangles. */
void __fastcall hal_glide_DrawHeightMap(hal_hmtile *tile, byte textured)
{
    float fracs[5];
    uint count;
    uint base;
    uint v;
    int idx;
    int row;
    int col;
    int x;
    int y;
    int i;
    bool culling;

    for (i = 0; i < 5; i++)
        fracs[i] = tile->blends[i] * (1.0f / 65536.0f);
    hal_hm_BuildGrid(tile->heights, tile->colors, tile->lods, fracs, tile->color_shift, tile->size);
    count = hal_hm_BuildPoints(tile->step, tile->x * (1.0f / 256.0f), tile->y * (1.0f / 256.0f),
                               tile->z * (1.0f / 256.0f));

    idx = 0;
    for (y = hal_hm_dim - 1; y >= 0; y--) {
        for (x = 0; x < hal_hm_dim; x++) {
            GrVertex *vert = &hal_glide_verts[idx];

            vert->r = hal_hm_colors[idx].r;
            vert->g = hal_hm_colors[idx].g;
            vert->b = hal_hm_colors[idx].b;
            vert->a = hal_hm_colors[idx].a;
            if (textured) {
                hal_xvertex *xvert = &hal_glide_xverts[idx];

                xvert->s = ((float)x / (float)(hal_hm_dim - 1) + hal_glide_curtexture->s_bias)
                           * hal_glide_curtexture->s_scale;
                xvert->t = ((float)y / (float)(hal_hm_dim - 1) + hal_glide_curtexture->t_bias)
                           * hal_glide_curtexture->t_scale;
            }
            idx++;
        }
    }
    hal_glide_TransformVertices(hal_hm_points, count, 1);

    hal_glide_sortorder = ~tile->flags & 1;
    hal_glide_sorttri_cur = -1;
    hal_glide_sorttri_num = 0;
    for (row = 0; row < hal_hm_dim - 1; row++) {
        for (col = 0; col < hal_hm_dim - 1; col++) {
            base = hal_hm_dim * row + col;
            hal_glide_AddSortedTriangle(base, base + 1, base + hal_hm_dim + 1, 0);
            hal_glide_AddSortedTriangle(base, base + hal_hm_dim + 1, base + hal_hm_dim, 0);
        }
    }

    /* the edges: first row, last row, first column, last column */
    if (tile->lods[0] != tile->lods[3]) {
        for (i = 1; i < hal_hm_dim - 1; i += 2)
            hal_glide_AddSortedTriangle(i - 1, i + 1, i, 1);
    }
    if (tile->lods[0] != tile->lods[4]) {
        v = (hal_hm_dim - 1) * hal_hm_dim + 1;
        for (i = 1; i < hal_hm_dim - 1; i += 2) {
            hal_glide_AddSortedTriangle(v, v + 1, v - 1, 1);
            v += 2;
        }
    }
    if (tile->lods[0] != tile->lods[1]) {
        v = hal_hm_dim;
        for (i = 1; i < hal_hm_dim - 1; i += 2) {
            hal_glide_AddSortedTriangle(v - hal_hm_dim, v, v + hal_hm_dim, 1);
            v += hal_hm_dim * 2;
        }
    }
    if (tile->lods[0] != tile->lods[2]) {
        v = hal_hm_dim * 2 - 1;
        for (i = 1; i < hal_hm_dim - 1; i += 2) {
            hal_glide_AddSortedTriangle(v, v + hal_hm_dim, v - hal_hm_dim, 1);
            v += hal_hm_dim * 2;
        }
    }

    hal_glide_sorttri_cur = hal_glide_sorttri_head;
    if (hal_glide_state & HAL_GLIDE_CULL) {
        culling = true;
        do {
            if (hal_glide_sorttris[hal_glide_sorttri_cur].nocull) {
                if (culling) {
                    grCullMode(GR_CULL_DISABLE);
                    culling = false;
                }
            } else if (!culling) {
                grCullMode(GR_CULL_POSITIVE);
                culling = true;
            }
            hal_glide_DrawIndexedTriangle((ushort)hal_glide_sorttris[hal_glide_sorttri_cur].v0,
                                          (ushort)hal_glide_sorttris[hal_glide_sorttri_cur].v1,
                                          (ushort)hal_glide_sorttris[hal_glide_sorttri_cur].v2, textured, 1);
            hal_glide_sorttri_cur = hal_glide_sorttris[hal_glide_sorttri_cur].next;
        } while (hal_glide_sorttri_cur != -1);
        if (!culling)
            grCullMode(GR_CULL_POSITIVE);
    } else {
        do {
            hal_glide_DrawIndexedTriangle((ushort)hal_glide_sorttris[hal_glide_sorttri_cur].v0,
                                          (ushort)hal_glide_sorttris[hal_glide_sorttri_cur].v1,
                                          (ushort)hal_glide_sorttris[hal_glide_sorttri_cur].v2, textured, 1);
            hal_glide_sorttri_cur = hal_glide_sorttris[hal_glide_sorttri_cur].next;
        } while (hal_glide_sorttri_cur != -1);
    }
}

/* Adds one height-map triangle to hal_glide_sorttris, inserting it in the doubly linked list at the
   place its average clip-space depth belongs, searched from the triangle added last, in the
   direction hal_glide_sortorder selects; nocull marks a triangle to draw with culling off. */
void __fastcall hal_glide_AddSortedTriangle(uint v0, uint v1, uint v2, byte nocull)
{
    hal_glide_sorttri *tri;
    short prev;
    short num;
    float depth = (hal_glide_xverts[v0].z + hal_glide_xverts[v1].z + hal_glide_xverts[v2].z) * (1.0f / 3.0f);
    short cur = hal_glide_sorttri_cur;
    uint order;

    if (cur == -1) {
        hal_glide_sorttris[0].depth = depth;
        hal_glide_sorttris[0].next = -1;
        hal_glide_sorttris[0].prev = -1;
        hal_glide_sorttris[0].v0 = v0;
        hal_glide_sorttris[0].v1 = v1;
        hal_glide_sorttris[0].v2 = v2;
        hal_glide_sorttris[0].nocull = nocull;
        hal_glide_sorttri_head = 0;
        hal_glide_sorttri_cur = hal_glide_sorttri_num;
        hal_glide_sorttri_num++;
        return;
    }

    tri = &hal_glide_sorttris[cur];
    order = hal_glide_sortorder;
    if (order ^ (depth < tri->depth)) {
        /* towards the head */
        do {
            prev = cur;
            cur = tri->prev;
            hal_glide_sorttri_prev = prev;
            if (cur == -1)
                break;
            tri = &hal_glide_sorttris[cur];
        } while (order ^ (depth < tri->depth));

        num = hal_glide_sorttri_num;
        hal_glide_sorttris[num].depth = depth;
        hal_glide_sorttris[num].v0 = v0;
        hal_glide_sorttris[num].v1 = v1;
        hal_glide_sorttris[num].v2 = v2;
        hal_glide_sorttris[num].nocull = nocull;
        hal_glide_sorttris[num].next = prev;
        hal_glide_sorttris[num].prev = cur;
        if (cur != -1)
            hal_glide_sorttris[cur].next = num;
        else
            hal_glide_sorttri_head = num;
        hal_glide_sorttris[prev].prev = num;
    } else {
        /* towards the tail */
        do {
            prev = cur;
            cur = tri->next;
            hal_glide_sorttri_prev = prev;
            if (cur == -1)
                break;
            tri = &hal_glide_sorttris[cur];
        } while (order ^ (depth >= tri->depth));

        num = hal_glide_sorttri_num;
        hal_glide_sorttris[num].depth = depth;
        hal_glide_sorttris[num].v0 = v0;
        hal_glide_sorttris[num].v1 = v1;
        hal_glide_sorttris[num].v2 = v2;
        hal_glide_sorttris[num].nocull = nocull;
        hal_glide_sorttris[num].prev = prev;
        hal_glide_sorttris[num].next = cur;
        if (cur != -1)
            hal_glide_sorttris[cur].prev = num;
        hal_glide_sorttris[prev].next = num;
    }
    hal_glide_sorttri_cur = num;
    hal_glide_sorttri_num = num + 1;
}

/* Sets Glide's fog colour from three colour bytes, with a full alpha byte. */
void __fastcall hal_glide_SetFogColor(uchar r, uchar g, uchar b)
{
    hal_rgba color;

    color.r = r;
    color.g = g;
    color.b = b;
    color.a = 255;
    grFogColorValue(*(GrColor_t *)&color);
}

/* Records where fog begins and ends: the start distance as given, the end 32 / density further on. */
void __stdcall hal_glide_SetFogRange(float start, float density)
{
    hal_glide_fogstart = start;
    hal_glide_fogend = 32.0f / density + start;
}

/* Converts the fog range into clip-space depths and the alpha-per-depth slope
   hal_glide_ProjectVertex uses, for the view's current near and far clip planes. */
void __cdecl hal_glide_UpdateFogDepth(void)
{
    hal_glide_fogstartdepth = hal_glide_GetClipDepth(hal_glide_fogstart);
    hal_glide_fogenddepth = hal_glide_GetClipDepth(hal_glide_fogend);
    hal_glide_fogscale = 255.0f / (hal_glide_fogenddepth - hal_glide_fogstartdepth);
}

/* The Glide back end's begin-frame step: counts the frame for the texture-memory allocator. */
void __cdecl hal_glide_BeginFrame(void)
{
    hal_tmu_BeginFrame();
}

/* Waits until the board has finished: completes a pending buffer swap, then spins while a swap is
   queued or the board is busy. */
void __cdecl hal_glide_WaitIdle(void)
{
    if (hal_glide_state & HAL_GLIDE_SWAP_PENDING)
        hal_glide_SwapBuffers();
    while (grBufferNumPending() != 0)
        ;
    while (grSstIsBusy())
        ;
}

/* Opens the display at the mode of this width whose height is height plus the two borders: looks the
   mode up, sets hal_glide_state from the flags and the board's gamma support and, unless the display
   has that mode already, closes the one that is open and opens the new one. Logs and returns false
   when it cannot. depth is not used. */
bool __fastcall hal_glide_SetResolution(short width, short height, ushort depth, short border_top,
                                        short border_bottom, byte flags)
{
    int i;

    for (i = 0; hal_glide_resolutions[i].width != 0; i++) {
        if (hal_glide_resolutions[i].width == width
            && hal_glide_resolutions[i].height == height + border_top + border_bottom)
            break;
    }
    if (hal_glide_resolutions[i].width == 0) {
        log_Print("*** Glide does not support selected resolution.");
        return false;
    }

    hal_glide_bordertop = border_top;
    hal_glide_borderbottom = border_bottom;
    hal_glide_state = 0;
    if (flags & HAL_CONFIG_VSYNC)
        hal_glide_state |= HAL_GLIDE_VSYNC;
    if (hal_glide_hwconfig.SSTs[hal_glide_board].type != GR_SSTTYPE_SST96)
        hal_glide_state |= HAL_GLIDE_GAMMA;

    if (hal_glide_curres == hal_glide_resolutions[i].res)
        return true;
    if (hal_glide_curres != GR_RESOLUTION_NONE)
        grSstWinClose();
    /* two colour buffers and a depth buffer */
    if (!grSstWinOpen((FxU32)boot_hWnd, hal_glide_resolutions[i].res, GR_REFRESH_60Hz,
                      GR_COLORFORMAT_ABGR, GR_ORIGIN_UPPER_LEFT, 2, 1)) {
        /* note: hal_glide_curres keeps the mode that was closed, so a later call for that mode returns
           true and opens nothing */
        log_Print("*** Could not open display (Driver does not support selected resolution?).");
        return false;
    }
    hal_glide_curres = hal_glide_resolutions[i].res;
    grGammaCorrectionValue(1.3f);
    return true;
}

/* Reports whether glide2x.dll can be found on the search path. */
bool __cdecl hal_glide_FindDll(void)
{
    char path[512];
    char *file_part;

    return SearchPathA(NULL, "glide2x.dll", NULL, sizeof(path), path, &file_part) != 0;
}

/* Adds the Glide boards to the caller's device list: saves and sets FX_GLIDE_NO_SPLASH, loads
   glide2x.dll where it is not loaded yet, queries the boards, and fills one device row for each --
   its name from its type (and a Banshee's from its chip revision), 640x480 always, 800x600 from 4 MB
   of frame-buffer memory and 1024x768 from 8 MB, or from 4 MB with a second board in SLI -- then
   shuts Glide down again. */
void __fastcall hal_glide_EnumDevices(boot_device_list *devices)
{
    char *env;
    uint board;
    uint fbram;
    uchar sli;

    env = getenv("FX_GLIDE_NO_SPLASH");
    if (env == NULL)
        hal_glide_splashenv[0] = '\0';
    else
        strcpy(hal_glide_splashenv, env);
    _putenv("FX_GLIDE_NO_SPLASH=1");

    if (!hal_glide_FindDll())
        return;
    if (!hal_glide_loaded) {
        if (hal_glide_LoadDll())
            hal_glide_loaded = true;
        else if (!hal_glide_loaded)
            return;
    }
    if (!grSstQueryBoards(&hal_glide_hwconfig))
        return;

    grGlideInit();
    if (grSstQueryHardware(&hal_glide_hwconfig)) {
        for (board = 0; board < (uint)hal_glide_hwconfig.num_sst && board < 4; board++) {
            /* note: a full list leaves without grGlideShutdown */
            if (devices->count == 4)
                return;
            devices->driver_index[devices->count] = (uchar)board;
            devices->driver[devices->count] = DEVICE_DRIVER_GLIDE;
            devices->modes[devices->count] = hal_glide_modes[board];

            switch (hal_glide_hwconfig.SSTs[board].type) {
            case GR_SSTTYPE_VOODOO:
                if (hal_glide_hwconfig.SSTs[board].sstBoard.VoodooConfig.fbiRev & 0x1000) {
                    fbram = 8;
                    strcpy(devices->name[devices->count], "Banshee (Glide)");
                } else {
                    fbram = hal_glide_hwconfig.SSTs[board].sstBoard.VoodooConfig.fbRam;
                    strcpy(devices->name[devices->count], "Voodoo (Glide)");
                }
                sli = (uchar)hal_glide_hwconfig.SSTs[board].sstBoard.VoodooConfig.sliDetect;
                break;
            case GR_SSTTYPE_SST96:
                fbram = hal_glide_hwconfig.SSTs[board].sstBoard.SST96Config.fbRam;
                strcpy(devices->name[devices->count], "Voodoo Rush - SST96 (Glide)");
                sli = 0;
                break;
            case GR_SSTTYPE_AT3D:
                fbram = 2;
                strcpy(devices->name[devices->count], "Voodoo Rush - AT3D (Glide)");
                sli = 0;
                break;
            case GR_SSTTYPE_Voodoo2:
                fbram = hal_glide_hwconfig.SSTs[board].sstBoard.Voodoo2Config.fbRam;
                strcpy(devices->name[devices->count], "Voodoo2 (Glide)");
                sli = (uchar)hal_glide_hwconfig.SSTs[board].sstBoard.Voodoo2Config.sliDetect;
                break;
            default:
                fbram = 2;
                strcpy(devices->name[devices->count], "Unknown (Glide)");
                sli = 0;
                break;
            }

            devices->modes[devices->count][0].width = 640;
            devices->modes[devices->count][0].height = 480;
            devices->modes[devices->count][0].depth = 16;
            if (fbram >= 4) {
                devices->modes[devices->count][1].width = 800;
                devices->modes[devices->count][1].height = 600;
                devices->modes[devices->count][1].depth = 16;
                if (sli || fbram >= 8) {
                    /* note: a row of hal_glide_modes holds two modes; the third is written over the
                       next board's first, and past the table for the last board */
                    devices->modes[devices->count][2].width = 1024;
                    devices->modes[devices->count][2].height = 768;
                    devices->modes[devices->count][2].depth = 16;
                    devices->mode_count[devices->count] = 3;
                } else {
                    devices->mode_count[devices->count] = 2;
                }
            } else {
                devices->mode_count[devices->count] = 1;
            }
            devices->count++;
        }
    }
    grGlideShutdown();
}

/* Loads glide2x.dll and fills the driver's table of Glide entry points by name; returns zero as soon
   as the library or one of the names cannot be resolved. */
int __cdecl hal_glide_LoadDll(void)
{
    hal_glide_dll = LoadLibraryA("glide2x.dll");
    if (hal_glide_dll == NULL)
        return 0;
    ConvertAndDownloadRle = (PFN_ConvertAndDownloadRle)GetProcAddress(hal_glide_dll, "_ConvertAndDownloadRle@64");
    if (ConvertAndDownloadRle == NULL)
        return 0;
    grAADrawLine = (PFN_grAADrawLine)GetProcAddress(hal_glide_dll, "_grAADrawLine@8");
    if (grAADrawLine == NULL)
        return 0;
    grAADrawPoint = (PFN_grAADrawPoint)GetProcAddress(hal_glide_dll, "_grAADrawPoint@4");
    if (grAADrawPoint == NULL)
        return 0;
    grAADrawPolygon = (PFN_grAADrawPolygon)GetProcAddress(hal_glide_dll, "_grAADrawPolygon@12");
    if (grAADrawPolygon == NULL)
        return 0;
    grAADrawPolygonVertexList = (PFN_grAADrawPolygonVertexList)GetProcAddress(hal_glide_dll, "_grAADrawPolygonVertexList@8");
    if (grAADrawPolygonVertexList == NULL)
        return 0;
    grAADrawTriangle = (PFN_grAADrawTriangle)GetProcAddress(hal_glide_dll, "_grAADrawTriangle@24");
    if (grAADrawTriangle == NULL)
        return 0;
    grAlphaBlendFunction = (PFN_grAlphaBlendFunction)GetProcAddress(hal_glide_dll, "_grAlphaBlendFunction@16");
    if (grAlphaBlendFunction == NULL)
        return 0;
    grAlphaCombine = (PFN_grAlphaCombine)GetProcAddress(hal_glide_dll, "_grAlphaCombine@20");
    if (grAlphaCombine == NULL)
        return 0;
    grAlphaControlsITRGBLighting = (PFN_grAlphaControlsITRGBLighting)GetProcAddress(hal_glide_dll, "_grAlphaControlsITRGBLighting@4");
    if (grAlphaControlsITRGBLighting == NULL)
        return 0;
    grAlphaTestFunction = (PFN_grAlphaTestFunction)GetProcAddress(hal_glide_dll, "_grAlphaTestFunction@4");
    if (grAlphaTestFunction == NULL)
        return 0;
    grAlphaTestReferenceValue = (PFN_grAlphaTestReferenceValue)GetProcAddress(hal_glide_dll, "_grAlphaTestReferenceValue@4");
    if (grAlphaTestReferenceValue == NULL)
        return 0;
    grBufferClear = (PFN_grBufferClear)GetProcAddress(hal_glide_dll, "_grBufferClear@12");
    if (grBufferClear == NULL)
        return 0;
    grBufferNumPending = (PFN_grBufferNumPending)GetProcAddress(hal_glide_dll, "_grBufferNumPending@0");
    if (grBufferNumPending == NULL)
        return 0;
    grBufferSwap = (PFN_grBufferSwap)GetProcAddress(hal_glide_dll, "_grBufferSwap@4");
    if (grBufferSwap == NULL)
        return 0;
    grCheckForRoom = (PFN_grCheckForRoom)GetProcAddress(hal_glide_dll, "_grCheckForRoom@4");
    if (grCheckForRoom == NULL)
        return 0;
    grChromakeyMode = (PFN_grChromakeyMode)GetProcAddress(hal_glide_dll, "_grChromakeyMode@4");
    if (grChromakeyMode == NULL)
        return 0;
    grChromakeyValue = (PFN_grChromakeyValue)GetProcAddress(hal_glide_dll, "_grChromakeyValue@4");
    if (grChromakeyValue == NULL)
        return 0;
    grClipWindow = (PFN_grClipWindow)GetProcAddress(hal_glide_dll, "_grClipWindow@16");
    if (grClipWindow == NULL)
        return 0;
    grColorCombine = (PFN_grColorCombine)GetProcAddress(hal_glide_dll, "_grColorCombine@20");
    if (grColorCombine == NULL)
        return 0;
    grColorMask = (PFN_grColorMask)GetProcAddress(hal_glide_dll, "_grColorMask@8");
    if (grColorMask == NULL)
        return 0;
    grConstantColorValue = (PFN_grConstantColorValue)GetProcAddress(hal_glide_dll, "_grConstantColorValue@4");
    if (grConstantColorValue == NULL)
        return 0;
    grConstantColorValue4 = (PFN_grConstantColorValue4)GetProcAddress(hal_glide_dll, "_grConstantColorValue4@16");
    if (grConstantColorValue4 == NULL)
        return 0;
    grCullMode = (PFN_grCullMode)GetProcAddress(hal_glide_dll, "_grCullMode@4");
    if (grCullMode == NULL)
        return 0;
    grDepthBiasLevel = (PFN_grDepthBiasLevel)GetProcAddress(hal_glide_dll, "_grDepthBiasLevel@4");
    if (grDepthBiasLevel == NULL)
        return 0;
    grDepthBufferFunction = (PFN_grDepthBufferFunction)GetProcAddress(hal_glide_dll, "_grDepthBufferFunction@4");
    if (grDepthBufferFunction == NULL)
        return 0;
    grDepthBufferMode = (PFN_grDepthBufferMode)GetProcAddress(hal_glide_dll, "_grDepthBufferMode@4");
    if (grDepthBufferMode == NULL)
        return 0;
    grDepthMask = (PFN_grDepthMask)GetProcAddress(hal_glide_dll, "_grDepthMask@4");
    if (grDepthMask == NULL)
        return 0;
    grDisableAllEffects = (PFN_grDisableAllEffects)GetProcAddress(hal_glide_dll, "_grDisableAllEffects@0");
    if (grDisableAllEffects == NULL)
        return 0;
    grDitherMode = (PFN_grDitherMode)GetProcAddress(hal_glide_dll, "_grDitherMode@4");
    if (grDitherMode == NULL)
        return 0;
    grDrawLine = (PFN_grDrawLine)GetProcAddress(hal_glide_dll, "_grDrawLine@8");
    if (grDrawLine == NULL)
        return 0;
    grDrawPlanarPolygon = (PFN_grDrawPlanarPolygon)GetProcAddress(hal_glide_dll, "_grDrawPlanarPolygon@12");
    if (grDrawPlanarPolygon == NULL)
        return 0;
    grDrawPlanarPolygonVertexList = (PFN_grDrawPlanarPolygonVertexList)GetProcAddress(hal_glide_dll, "_grDrawPlanarPolygonVertexList@8");
    if (grDrawPlanarPolygonVertexList == NULL)
        return 0;
    grDrawPoint = (PFN_grDrawPoint)GetProcAddress(hal_glide_dll, "_grDrawPoint@4");
    if (grDrawPoint == NULL)
        return 0;
    grDrawPolygon = (PFN_grDrawPolygon)GetProcAddress(hal_glide_dll, "_grDrawPolygon@12");
    if (grDrawPolygon == NULL)
        return 0;
    grDrawPolygonVertexList = (PFN_grDrawPolygonVertexList)GetProcAddress(hal_glide_dll, "_grDrawPolygonVertexList@8");
    if (grDrawPolygonVertexList == NULL)
        return 0;
    grDrawTriangle = (PFN_grDrawTriangle)GetProcAddress(hal_glide_dll, "_grDrawTriangle@12");
    if (grDrawTriangle == NULL)
        return 0;
    grErrorSetCallback = (PFN_grErrorSetCallback)GetProcAddress(hal_glide_dll, "_grErrorSetCallback@4");
    if (grErrorSetCallback == NULL)
        return 0;
    grFogColorValue = (PFN_grFogColorValue)GetProcAddress(hal_glide_dll, "_grFogColorValue@4");
    if (grFogColorValue == NULL)
        return 0;
    grFogMode = (PFN_grFogMode)GetProcAddress(hal_glide_dll, "_grFogMode@4");
    if (grFogMode == NULL)
        return 0;
    grFogTable = (PFN_grFogTable)GetProcAddress(hal_glide_dll, "_grFogTable@4");
    if (grFogTable == NULL)
        return 0;
    grGammaCorrectionValue = (PFN_grGammaCorrectionValue)GetProcAddress(hal_glide_dll, "_grGammaCorrectionValue@4");
    if (grGammaCorrectionValue == NULL)
        return 0;
    grGlideGetState = (PFN_grGlideGetState)GetProcAddress(hal_glide_dll, "_grGlideGetState@4");
    if (grGlideGetState == NULL)
        return 0;
    grGlideGetVersion = (PFN_grGlideGetVersion)GetProcAddress(hal_glide_dll, "_grGlideGetVersion@4");
    if (grGlideGetVersion == NULL)
        return 0;
    grGlideInit = (PFN_grGlideInit)GetProcAddress(hal_glide_dll, "_grGlideInit@0");
    if (grGlideInit == NULL)
        return 0;
    grGlideSetState = (PFN_grGlideSetState)GetProcAddress(hal_glide_dll, "_grGlideSetState@4");
    if (grGlideSetState == NULL)
        return 0;
    grGlideShamelessPlug = (PFN_grGlideShamelessPlug)GetProcAddress(hal_glide_dll, "_grGlideShamelessPlug@4");
    if (grGlideShamelessPlug == NULL)
        return 0;
    grGlideShutdown = (PFN_grGlideShutdown)GetProcAddress(hal_glide_dll, "_grGlideShutdown@0");
    if (grGlideShutdown == NULL)
        return 0;
    grHints = (PFN_grHints)GetProcAddress(hal_glide_dll, "_grHints@8");
    if (grHints == NULL)
        return 0;
    grLfbConstantAlpha = (PFN_grLfbConstantAlpha)GetProcAddress(hal_glide_dll, "_grLfbConstantAlpha@4");
    if (grLfbConstantAlpha == NULL)
        return 0;
    grLfbConstantDepth = (PFN_grLfbConstantDepth)GetProcAddress(hal_glide_dll, "_grLfbConstantDepth@4");
    if (grLfbConstantDepth == NULL)
        return 0;
    grLfbLock = (PFN_grLfbLock)GetProcAddress(hal_glide_dll, "_grLfbLock@24");
    if (grLfbLock == NULL)
        return 0;
    grLfbReadRegion = (PFN_grLfbReadRegion)GetProcAddress(hal_glide_dll, "_grLfbReadRegion@28");
    if (grLfbReadRegion == NULL)
        return 0;
    grLfbUnlock = (PFN_grLfbUnlock)GetProcAddress(hal_glide_dll, "_grLfbUnlock@8");
    if (grLfbUnlock == NULL)
        return 0;
    grLfbWriteColorFormat = (PFN_grLfbWriteColorFormat)GetProcAddress(hal_glide_dll, "_grLfbWriteColorFormat@4");
    if (grLfbWriteColorFormat == NULL)
        return 0;
    grLfbWriteColorSwizzle = (PFN_grLfbWriteColorSwizzle)GetProcAddress(hal_glide_dll, "_grLfbWriteColorSwizzle@8");
    if (grLfbWriteColorSwizzle == NULL)
        return 0;
    grLfbWriteRegion = (PFN_grLfbWriteRegion)GetProcAddress(hal_glide_dll, "_grLfbWriteRegion@32");
    if (grLfbWriteRegion == NULL)
        return 0;
    grRenderBuffer = (PFN_grRenderBuffer)GetProcAddress(hal_glide_dll, "_grRenderBuffer@4");
    if (grRenderBuffer == NULL)
        return 0;
    grResetTriStats = (PFN_grResetTriStats)GetProcAddress(hal_glide_dll, "_grResetTriStats@0");
    if (grResetTriStats == NULL)
        return 0;
    grSplash = (PFN_grSplash)GetProcAddress(hal_glide_dll, "_grSplash@20");
    if (grSplash == NULL)
        return 0;
    grSstControl = (PFN_grSstControl)GetProcAddress(hal_glide_dll, "_grSstControl@4");
    if (grSstControl == NULL)
        return 0;
    grSstIdle = (PFN_grSstIdle)GetProcAddress(hal_glide_dll, "_grSstIdle@0");
    if (grSstIdle == NULL)
        return 0;
    grSstIsBusy = (PFN_grSstIsBusy)GetProcAddress(hal_glide_dll, "_grSstIsBusy@0");
    if (grSstIsBusy == NULL)
        return 0;
    grSstOrigin = (PFN_grSstOrigin)GetProcAddress(hal_glide_dll, "_grSstOrigin@4");
    if (grSstOrigin == NULL)
        return 0;
    grSstPerfStats = (PFN_grSstPerfStats)GetProcAddress(hal_glide_dll, "_grSstPerfStats@4");
    if (grSstPerfStats == NULL)
        return 0;
    grSstQueryBoards = (PFN_grSstQueryBoards)GetProcAddress(hal_glide_dll, "_grSstQueryBoards@4");
    if (grSstQueryBoards == NULL)
        return 0;
    grSstQueryHardware = (PFN_grSstQueryHardware)GetProcAddress(hal_glide_dll, "_grSstQueryHardware@4");
    if (grSstQueryHardware == NULL)
        return 0;
    grSstResetPerfStats = (PFN_grSstResetPerfStats)GetProcAddress(hal_glide_dll, "_grSstResetPerfStats@0");
    if (grSstResetPerfStats == NULL)
        return 0;
    grSstScreenHeight = (PFN_grSstScreenHeight)GetProcAddress(hal_glide_dll, "_grSstScreenHeight@0");
    if (grSstScreenHeight == NULL)
        return 0;
    grSstScreenWidth = (PFN_grSstScreenWidth)GetProcAddress(hal_glide_dll, "_grSstScreenWidth@0");
    if (grSstScreenWidth == NULL)
        return 0;
    grSstSelect = (PFN_grSstSelect)GetProcAddress(hal_glide_dll, "_grSstSelect@4");
    if (grSstSelect == NULL)
        return 0;
    grSstStatus = (PFN_grSstStatus)GetProcAddress(hal_glide_dll, "_grSstStatus@0");
    if (grSstStatus == NULL)
        return 0;
    grSstVRetraceOn = (PFN_grSstVRetraceOn)GetProcAddress(hal_glide_dll, "_grSstVRetraceOn@0");
    if (grSstVRetraceOn == NULL)
        return 0;
    grSstVideoLine = (PFN_grSstVideoLine)GetProcAddress(hal_glide_dll, "_grSstVideoLine@0");
    if (grSstVideoLine == NULL)
        return 0;
    grSstWinClose = (PFN_grSstWinClose)GetProcAddress(hal_glide_dll, "_grSstWinClose@0");
    if (grSstWinClose == NULL)
        return 0;
    grSstWinOpen = (PFN_grSstWinOpen)GetProcAddress(hal_glide_dll, "_grSstWinOpen@28");
    if (grSstWinOpen == NULL)
        return 0;
    grTexCalcMemRequired = (PFN_grTexCalcMemRequired)GetProcAddress(hal_glide_dll, "_grTexCalcMemRequired@16");
    if (grTexCalcMemRequired == NULL)
        return 0;
    grTexClampMode = (PFN_grTexClampMode)GetProcAddress(hal_glide_dll, "_grTexClampMode@12");
    if (grTexClampMode == NULL)
        return 0;
    grTexCombine = (PFN_grTexCombine)GetProcAddress(hal_glide_dll, "_grTexCombine@28");
    if (grTexCombine == NULL)
        return 0;
    grTexCombineFunction = (PFN_grTexCombineFunction)GetProcAddress(hal_glide_dll, "_grTexCombineFunction@8");
    if (grTexCombineFunction == NULL)
        return 0;
    grTexDetailControl = (PFN_grTexDetailControl)GetProcAddress(hal_glide_dll, "_grTexDetailControl@16");
    if (grTexDetailControl == NULL)
        return 0;
    grTexDownloadMipMap = (PFN_grTexDownloadMipMap)GetProcAddress(hal_glide_dll, "_grTexDownloadMipMap@16");
    if (grTexDownloadMipMap == NULL)
        return 0;
    grTexDownloadMipMapLevel = (PFN_grTexDownloadMipMapLevel)GetProcAddress(hal_glide_dll, "_grTexDownloadMipMapLevel@32");
    if (grTexDownloadMipMapLevel == NULL)
        return 0;
    grTexDownloadMipMapLevelPartial = (PFN_grTexDownloadMipMapLevelPartial)GetProcAddress(hal_glide_dll, "_grTexDownloadMipMapLevelPartial@40");
    if (grTexDownloadMipMapLevelPartial == NULL)
        return 0;
    grTexDownloadTable = (PFN_grTexDownloadTable)GetProcAddress(hal_glide_dll, "_grTexDownloadTable@12");
    if (grTexDownloadTable == NULL)
        return 0;
    grTexDownloadTablePartial = (PFN_grTexDownloadTablePartial)GetProcAddress(hal_glide_dll, "_grTexDownloadTablePartial@20");
    if (grTexDownloadTablePartial == NULL)
        return 0;
    grTexFilterMode = (PFN_grTexFilterMode)GetProcAddress(hal_glide_dll, "_grTexFilterMode@12");
    if (grTexFilterMode == NULL)
        return 0;
    grTexLodBiasValue = (PFN_grTexLodBiasValue)GetProcAddress(hal_glide_dll, "_grTexLodBiasValue@8");
    if (grTexLodBiasValue == NULL)
        return 0;
    grTexMaxAddress = (PFN_grTexMaxAddress)GetProcAddress(hal_glide_dll, "_grTexMaxAddress@4");
    if (grTexMaxAddress == NULL)
        return 0;
    grTexMinAddress = (PFN_grTexMinAddress)GetProcAddress(hal_glide_dll, "_grTexMinAddress@4");
    if (grTexMinAddress == NULL)
        return 0;
    grTexMipMapMode = (PFN_grTexMipMapMode)GetProcAddress(hal_glide_dll, "_grTexMipMapMode@12");
    if (grTexMipMapMode == NULL)
        return 0;
    grTexMultibase = (PFN_grTexMultibase)GetProcAddress(hal_glide_dll, "_grTexMultibase@8");
    if (grTexMultibase == NULL)
        return 0;
    grTexMultibaseAddress = (PFN_grTexMultibaseAddress)GetProcAddress(hal_glide_dll, "_grTexMultibaseAddress@20");
    if (grTexMultibaseAddress == NULL)
        return 0;
    grTexNCCTable = (PFN_grTexNCCTable)GetProcAddress(hal_glide_dll, "_grTexNCCTable@8");
    if (grTexNCCTable == NULL)
        return 0;
    grTexSource = (PFN_grTexSource)GetProcAddress(hal_glide_dll, "_grTexSource@16");
    if (grTexSource == NULL)
        return 0;
    grTexTextureMemRequired = (PFN_grTexTextureMemRequired)GetProcAddress(hal_glide_dll, "_grTexTextureMemRequired@8");
    if (grTexTextureMemRequired == NULL)
        return 0;
    grTriStats = (PFN_grTriStats)GetProcAddress(hal_glide_dll, "_grTriStats@8");
    if (grTriStats == NULL)
        return 0;
    gu3dfGetInfo = (PFN_gu3dfGetInfo)GetProcAddress(hal_glide_dll, "_gu3dfGetInfo@8");
    if (gu3dfGetInfo == NULL)
        return 0;
    gu3dfLoad = (PFN_gu3dfLoad)GetProcAddress(hal_glide_dll, "_gu3dfLoad@8");
    if (gu3dfLoad == NULL)
        return 0;
    guAADrawTriangleWithClip = (PFN_guAADrawTriangleWithClip)GetProcAddress(hal_glide_dll, "_guAADrawTriangleWithClip@12");
    if (guAADrawTriangleWithClip == NULL)
        return 0;
    guAlphaSource = (PFN_guAlphaSource)GetProcAddress(hal_glide_dll, "_guAlphaSource@4");
    if (guAlphaSource == NULL)
        return 0;
    guColorCombineFunction = (PFN_guColorCombineFunction)GetProcAddress(hal_glide_dll, "_guColorCombineFunction@4");
    if (guColorCombineFunction == NULL)
        return 0;
    guDrawPolygonVertexListWithClip = (PFN_guDrawPolygonVertexListWithClip)GetProcAddress(hal_glide_dll, "_guDrawPolygonVertexListWithClip@8");
    if (guDrawPolygonVertexListWithClip == NULL)
        return 0;
    guDrawTriangleWithClip = (PFN_guDrawTriangleWithClip)GetProcAddress(hal_glide_dll, "_guDrawTriangleWithClip@12");
    if (guDrawTriangleWithClip == NULL)
        return 0;
    guEncodeRLE16 = (PFN_guEncodeRLE16)GetProcAddress(hal_glide_dll, "_guEncodeRLE16@16");
    if (guEncodeRLE16 == NULL)
        return 0;
    guEndianSwapBytes = (PFN_guEndianSwapBytes)GetProcAddress(hal_glide_dll, "_guEndianSwapBytes@4");
    if (guEndianSwapBytes == NULL)
        return 0;
    guEndianSwapWords = (PFN_guEndianSwapWords)GetProcAddress(hal_glide_dll, "_guEndianSwapWords@4");
    if (guEndianSwapWords == NULL)
        return 0;
    guFogGenerateExp = (PFN_guFogGenerateExp)GetProcAddress(hal_glide_dll, "_guFogGenerateExp@8");
    if (guFogGenerateExp == NULL)
        return 0;
    guFogGenerateExp2 = (PFN_guFogGenerateExp2)GetProcAddress(hal_glide_dll, "_guFogGenerateExp2@8");
    if (guFogGenerateExp2 == NULL)
        return 0;
    guFogGenerateLinear = (PFN_guFogGenerateLinear)GetProcAddress(hal_glide_dll, "_guFogGenerateLinear@12");
    if (guFogGenerateLinear == NULL)
        return 0;
    guFogTableIndexToW = (PFN_guFogTableIndexToW)GetProcAddress(hal_glide_dll, "_guFogTableIndexToW@4");
    if (guFogTableIndexToW == NULL)
        return 0;
    guTexAllocateMemory = (PFN_guTexAllocateMemory)GetProcAddress(hal_glide_dll, "_guTexAllocateMemory@60");
    if (guTexAllocateMemory == NULL)
        return 0;
    guTexChangeAttributes = (PFN_guTexChangeAttributes)GetProcAddress(hal_glide_dll, "_guTexChangeAttributes@48");
    if (guTexChangeAttributes == NULL)
        return 0;
    guTexCombineFunction = (PFN_guTexCombineFunction)GetProcAddress(hal_glide_dll, "_guTexCombineFunction@8");
    if (guTexCombineFunction == NULL)
        return 0;
    guTexCreateColorMipMap = (PFN_guTexCreateColorMipMap)GetProcAddress(hal_glide_dll, "_guTexCreateColorMipMap@0");
    if (guTexCreateColorMipMap == NULL)
        return 0;
    guTexDownloadMipMap = (PFN_guTexDownloadMipMap)GetProcAddress(hal_glide_dll, "_guTexDownloadMipMap@12");
    if (guTexDownloadMipMap == NULL)
        return 0;
    guTexDownloadMipMapLevel = (PFN_guTexDownloadMipMapLevel)GetProcAddress(hal_glide_dll, "_guTexDownloadMipMapLevel@12");
    if (guTexDownloadMipMapLevel == NULL)
        return 0;
    guTexGetCurrentMipMap = (PFN_guTexGetCurrentMipMap)GetProcAddress(hal_glide_dll, "_guTexGetCurrentMipMap@4");
    if (guTexGetCurrentMipMap == NULL)
        return 0;
    guTexGetMipMapInfo = (PFN_guTexGetMipMapInfo)GetProcAddress(hal_glide_dll, "_guTexGetMipMapInfo@4");
    if (guTexGetMipMapInfo == NULL)
        return 0;
    guTexMemQueryAvail = (PFN_guTexMemQueryAvail)GetProcAddress(hal_glide_dll, "_guTexMemQueryAvail@4");
    if (guTexMemQueryAvail == NULL)
        return 0;
    guTexMemReset = (PFN_guTexMemReset)GetProcAddress(hal_glide_dll, "_guTexMemReset@0");
    if (guTexMemReset == NULL)
        return 0;
    guTexSource = (PFN_guTexSource)GetProcAddress(hal_glide_dll, "_guTexSource@4");
    return guTexSource != NULL;
}

/* Glide driver-level init: loads glide2x.dll, queries the boards, allocates the transform and vertex
   buffers, sets up the height-map buffers, selects the board and opens the display. Logs and returns
   false when a step fails, and leaves allocated what it had allocated by then. */
bool __fastcall hal_InitGlide(ushort width, ushort height, ushort depth, ushort border_top,
                              ushort border_bottom, uint flags, uchar board)
{
    if (!hal_glide_FindDll()) {
        log_Print("Fatal: Could not find glide2x.dll.");
        return false;
    }
    if (!hal_glide_loaded) {
        if (hal_glide_LoadDll()) {
            hal_glide_loaded = true;
        } else if (!hal_glide_loaded) {
            log_Print("Fatal: Could not load glide2x.dll or find all neccessary functions.");
            return false;
        }
    }
    if (!grSstQueryBoards(&hal_glide_hwconfig)) {
        log_Print("Fatal: Could not detect any Glide compatible gfx cards.");
        return false;
    }
    if (board >= hal_glide_hwconfig.num_sst) {
        log_Print("Fatal: Setup code selected non existant Glide compatible gfx card.");
        return false;
    }

    hal_glide_xverts = gsys_malloc(4096 * sizeof(hal_xvertex), 0x80);
    if (hal_glide_xverts == NULL
        || (hal_glide_verts = gsys_malloc(4096 * sizeof(GrVertex), 0x80)) == NULL) {
        log_Print("Fatal: Glide layer cannot allocate memory.");
        return false;
    }
    if (!hal_hm_Init()) {
        log_Print("Fatal: Heightmap subsystem could not be initialized.");
        return false;
    }

    grGlideInit();
    if (!grSstQueryHardware(&hal_glide_hwconfig)) {
        log_Print("Fatal: Glide layer could not get hardware information from driver.");
        return false;
    }
    grSstSelect(board);
    hal_glide_board = board;
    hal_glide_curres = GR_RESOLUTION_NONE;
    log_Print("Glide library is initialized...");
    if (!hal_glide_SetResolution(width, height, depth, border_top, border_bottom, (byte)flags))
        return false;
    log_Print("Glide subsystem ok.");
    return true;
}

/* Glide driver-level exit: closes the display, shuts Glide down, frees the vertex and height-map
   buffers and, where hal_glide_EnumDevices kept no value of FX_GLIDE_NO_SPLASH, clears the variable. */
void __cdecl hal_ExitGlide(void)
{
    grSstWinClose();
    grGlideShutdown();
    if (hal_glide_verts != NULL)
        gsys_free(hal_glide_verts);
    if (hal_glide_xverts != NULL)
        gsys_free(hal_glide_xverts);
    hal_hm_Exit();
    /* note: hal_glide_splashenv holds the variable's value alone, without "FX_GLIDE_NO_SPLASH=", so an
       earlier value is not put back */
    if (hal_glide_splashenv[0] != '\0')
        _putenv(hal_glide_splashenv);
    else
        _putenv("FX_GLIDE_NO_SPLASH=");
}

/* Sets the display's gamma where the board supports it; returns false where it does not. */
bool __stdcall hal_glide_SetGamma(float gamma)
{
    if (!(hal_glide_state & HAL_GLIDE_GAMMA))
        return false;
    grGammaCorrectionValue(gamma);
    return true;
}

/* Gives the display up when the window is deactivated. */
void __cdecl hal_glide_DeactivateDisplay(void)
{
    grSstControl(GR_CONTROL_DEACTIVATE);
}

/* Takes the display back when the window is activated again. */
void __cdecl hal_glide_ActivateDisplay(void)
{
    grSstControl(GR_CONTROL_ACTIVATE);
}

/* Locks a frame buffer and describes the surface, from below the top border, in info as RGB565. With
   any of the mode's low seven bits it is the back buffer, to read where the top bit is set and else to
   write; without them it is the front buffer, to write whatever the top bit says. Returns false when
   the lock fails. */
bool __fastcall hal_glide_LockFrameBuffer(byte mode, hal_lock_info *info)
{
    GrLfbInfo_t lfb;
    uchar *base;
    uchar ok;

    lfb.size = sizeof(lfb);
    if (mode & 0x7f)
        /* GR_LFB_WRITE_ONLY, or 0, GR_LFB_READ_ONLY, with the top bit set */
        ok = (uchar)grLfbLock((uchar)~mode >> 7, GR_BUFFER_BACKBUFFER, GR_LFBWRITEMODE_565,
                              GR_ORIGIN_UPPER_LEFT, 0, &lfb);
    else
        ok = (uchar)grLfbLock(GR_LFB_WRITE_ONLY, GR_BUFFER_FRONTBUFFER, GR_LFBWRITEMODE_565,
                              GR_ORIGIN_UPPER_LEFT, 0, &lfb);
    if (!ok)
        return false;

    hal_glide_lockmode = mode;
    base = lfb.lfbPtr;
    info->base = base + hal_glide_bordertop * lfb.strideInBytes;
    info->width = hal_screen_width;
    info->height = hal_screen_height;
    info->pitch = lfb.strideInBytes;
    info->format.flags = HAL_TEXFORM_RGBA;
    info->format.bpp = 16;
    info->format.r_shift = 11;
    info->format.r_bits = 5;
    info->format.g_shift = 5;
    info->format.g_bits = 6;
    info->format.b_shift = 0;
    info->format.b_bits = 5;
    info->format.a_shift = 0;
    info->format.a_bits = 0;
    return true;
}

/* Unlocks the buffer hal_glide_LockFrameBuffer locked, with the access it was locked for. */
bool __cdecl hal_glide_UnlockFrameBuffer(void)
{
    if (hal_glide_lockmode & 0x7f)
        grLfbUnlock((uchar)~hal_glide_lockmode >> 7, GR_BUFFER_BACKBUFFER);
    else
        grLfbUnlock(GR_LFB_WRITE_ONLY, GR_BUFFER_FRONTBUFFER);
    return true;
}
