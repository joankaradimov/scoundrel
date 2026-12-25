#include "rs3d_decls.h"

/* obj@0x57c4e0: the HAL display-list commands that set up the drawing of a face: its texture, the depth test
   and write, the material, the blending. hal.c puts them before the faces of each material,
   hal_AppendDebugText before the debug text. Each command takes four bytes, an opcode byte and its operands;
   where one would reach the chunk's last byte, the chunk ends with HAL_DL_NEXT_CHUNK and the list goes on in
   a new one, whose last byte becomes hal_dl_limit. That byte stays free for the HAL_DL_NEXT_CHUNK. */

/* the bits of mode */
#ifndef HAL_MODE_TEXTURE_ALPHA
#define HAL_MODE_TEXTURE_ALPHA 0x1
#endif
#ifndef HAL_MODE_TEXTURE_REPLACE
#define HAL_MODE_TEXTURE_REPLACE 0x2 /* the texture replaces the colour instead of multiplying it */
#endif
#ifndef HAL_MODE_UNTEXTURED
#define HAL_MODE_UNTEXTURED 0x4
#endif

/* the display list's commands */
#ifndef HAL_DL_DEPTH_MODE
#define HAL_DL_DEPTH_MODE 0x09
#endif
#ifndef HAL_DL_MATERIAL
#define HAL_DL_MATERIAL 0x0a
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
#ifndef HAL_DL_NEXT_CHUNK
#define HAL_DL_NEXT_CHUNK 0xff
#endif
#ifndef HAL_DL_CHUNK_SIZE
#define HAL_DL_CHUNK_SIZE 4096
#endif

/* Appends the texture-bind command with the material id and the texture-blend command; returns the new list end. */
uchar * __fastcall hal_dl_SetTexture(uchar *dl, ushort material, uint mode)
{
    hal_dl_chunk *chunk;

    if (dl + 4 > hal_dl_limit) {
        *dl = HAL_DL_NEXT_CHUNK;
        chunk = hal_dl_NewChunk();
        dl = chunk->data;
        hal_dl_limit = chunk->data + HAL_DL_CHUNK_SIZE - 1;
    }
    /* texture bind: the material id is the 16-bit operand at +2 */
    dl[0] = HAL_DL_TEX_MATERIAL;
    *(ushort *)(dl + 2) = material;
    dl += 4;

    /* texture blend: +1 is 1 for the texture times the colour, which is the vertices' or a constant, and 0 for the
       texture alone, which no caller asks for; +2 is 1 where the alpha is to be combined too, in the same way (the
       colour's alone where the texture has none). A colour-keyed texture gives its alpha without that */
    if (mode & HAL_MODE_TEXTURE_REPLACE) {
        if (dl + 4 > hal_dl_limit) {
            *dl = HAL_DL_NEXT_CHUNK;
            chunk = hal_dl_NewChunk();
            dl = chunk->data;
            hal_dl_limit = chunk->data + HAL_DL_CHUNK_SIZE - 1;
        }
        dl[0] = HAL_DL_TEX_COMBINE;
        dl[1] = 0;
        dl[2] = mode & HAL_MODE_TEXTURE_ALPHA;
        return dl + 4;
    }
    if (dl + 4 > hal_dl_limit) {
        *dl = HAL_DL_NEXT_CHUNK;
        chunk = hal_dl_NewChunk();
        dl = chunk->data;
        hal_dl_limit = chunk->data + HAL_DL_CHUNK_SIZE - 1;
    }
    dl[0] = HAL_DL_TEX_COMBINE;
    dl[1] = 1;
    dl[2] = mode & HAL_MODE_TEXTURE_ALPHA;
    return dl + 4;
}

/* Appends an opaque face's depth command, the plain material command where bit 2 of mode says no texture command came
   before, and the blend command with blending off; returns the new list end. */
uchar * __fastcall hal_dl_SetSolidMode(uchar *dl, uint mesh_flags, ushort material, uint mode)
{
    hal_dl_chunk *chunk;

    if (dl + 4 > hal_dl_limit) {
        *dl = HAL_DL_NEXT_CHUNK;
        chunk = hal_dl_NewChunk();
        dl = chunk->data;
        hal_dl_limit = chunk->data + HAL_DL_CHUNK_SIZE - 1;
    }
    /* depth: +1 z write unless bit 17 of mesh_flags is set, +2 z test unless bit 18 is (stored in the code's order) */
    dl[1] = ~(mesh_flags >> 17) & 1;
    dl[0] = HAL_DL_DEPTH_MODE;
    dl[2] = ~(mesh_flags >> 18) & 1;
    dl += 4;

    if (mode & HAL_MODE_UNTEXTURED) {
        if (dl + 4 > hal_dl_limit) {
            *dl = HAL_DL_NEXT_CHUNK;
            chunk = hal_dl_NewChunk();
            dl = chunk->data;
            hal_dl_limit = chunk->data + HAL_DL_CHUNK_SIZE - 1;
        }
        /* material: the material id is the 16-bit operand at +2 */
        dl[0] = HAL_DL_MATERIAL;
        *(ushort *)(dl + 2) = material;
        dl += 4;
    }

    if (dl + 4 > hal_dl_limit) {
        *dl = HAL_DL_NEXT_CHUNK;
        chunk = hal_dl_NewChunk();
        dl = chunk->data;
        hal_dl_limit = chunk->data + HAL_DL_CHUNK_SIZE - 1;
    }
    /* blend: off */
    dl[0] = HAL_DL_BLEND;
    dl[1] = 0;
    return dl + 4;
}

/* Appends a transparent face's depth command with z write off, the plain material command where bit 2 of mode says no
   texture command came before, and the blend command with alpha blending on; returns the new list end. Name
   inferred. */
uchar * __fastcall hal_dl_SetTransMode(uchar *dl, uint mesh_flags, ushort material, uint mode)
{
    hal_dl_chunk *chunk;

    if (dl + 4 > hal_dl_limit) {
        *dl = HAL_DL_NEXT_CHUNK;
        chunk = hal_dl_NewChunk();
        dl = chunk->data;
        hal_dl_limit = chunk->data + HAL_DL_CHUNK_SIZE - 1;
    }
    /* depth: +1 z write off, +2 z test unless bit 18 of mesh_flags is set */
    dl[0] = HAL_DL_DEPTH_MODE;
    dl[1] = 0;
    dl[2] = ~(mesh_flags >> 18) & 1;
    dl += 4;

    if (mode & HAL_MODE_UNTEXTURED) {
        if (dl + 4 > hal_dl_limit) {
            *dl = HAL_DL_NEXT_CHUNK;
            chunk = hal_dl_NewChunk();
            dl = chunk->data;
            hal_dl_limit = chunk->data + HAL_DL_CHUNK_SIZE - 1;
        }
        /* material: the material id is the 16-bit operand at +2 */
        dl[0] = HAL_DL_MATERIAL;
        *(ushort *)(dl + 2) = material;
        dl += 4;
    }

    if (dl + 4 > hal_dl_limit) {
        *dl = HAL_DL_NEXT_CHUNK;
        chunk = hal_dl_NewChunk();
        dl = chunk->data;
        hal_dl_limit = chunk->data + HAL_DL_CHUNK_SIZE - 1;
    }
    /* blend: alpha blending on */
    dl[0] = HAL_DL_BLEND;
    dl[1] = 1;
    return dl + 4;
}
