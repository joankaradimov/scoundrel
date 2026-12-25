#include "rs3d_decls.h"

/* hal_glide_texture: the Glide back end's textures and palettes, two tables of 2048 each. Every texture is
   kept in main memory, converted to a Glide format, and is downloaded to the board's texture memory when it
   is made, and again when it is drawn with and no longer there. That memory, of one or two texture units
   (TMUs), is handed out in blocks; where none is free that is large enough, the texture that was not used
   for the longest time among those large enough makes room. The code for a texture spread over both TMUs
   (dual_tmu) is there, but no texture is ever marked so. d3d_texture.c is its counterpart. */

#ifndef HAL_TEXFORM_RGBA
#define HAL_TEXFORM_RGBA 0x4
#endif
#ifndef HAL_TEXFORM_GRAY
#define HAL_TEXFORM_GRAY 0x8
#endif
#ifndef GR_SSTTYPE_SST96
#define GR_SSTTYPE_SST96 1
#endif
#ifndef GR_SSTTYPE_VOODOO
#define GR_SSTTYPE_VOODOO 0
#endif
#ifndef GR_SSTTYPE_Voodoo2
#define GR_SSTTYPE_Voodoo2 3
#endif

/* Resets the TMU memory lists: one free block per TMU spanning [min, max) and an empty used list. */
bool __cdecl hal_tmu_Init(void)
{
    hal_glide_tmublock *block;
    int tmu;

    hal_tmu_used_lists[0] = NULL;
    hal_tmu_used_lists[1] = NULL;
    hal_tmu_free_lists[0] = NULL;
    hal_tmu_free_lists[1] = NULL;
    for (tmu = 0; tmu < hal_tmu_count; tmu++) {
        block = gsys_malloc(sizeof(hal_glide_tmublock), 0);
        if (block == NULL) {
            return false;
        }
        hal_tmu_free_lists[tmu] = block;
        block->next = NULL;
        block->prev = NULL;
        block->start = hal_tmu_min_addr[tmu];
        block->size = hal_tmu_max_addr[tmu] - hal_tmu_min_addr[tmu];
        block->tmu = (uchar)tmu;
    }
    hal_tmu_frame = 0;
    return true;
}

/* Frees every block of the used and free TMU lists. */
void __cdecl hal_tmu_Exit(void)
{
    hal_glide_tmublock *block;
    hal_glide_tmublock *next;
    int tmu;

    for (tmu = 0; tmu < hal_tmu_count; tmu++) {
        for (block = hal_tmu_used_lists[tmu]; block != NULL; block = next) {
            next = block->next;
            gsys_free(block);
        }
        for (block = hal_tmu_free_lists[tmu]; block != NULL; block = next) {
            next = block->next;
            gsys_free(block);
        }
    }
}

/* Releases a texture's TMU block: unlinks it from the used list, clears the owner's block pointer and
   returns the range to the free list, merged into an adjacent free block when merge is set. */
bool __fastcall hal_tmu_Free(hal_glide_tmublock *block, bool merge)
{
    hal_glide_tmublock *free_block;

    block->owner->block[block->tmu] = NULL;
    if (block->prev != NULL) {
        block->prev->next = block->next;
    } else {
        hal_tmu_used_lists[block->tmu] = block->next;
    }
    if (block->next != NULL) {
        block->next->prev = block->prev;
    }
    if (merge) {
        for (free_block = hal_tmu_free_lists[block->tmu]; free_block != NULL; free_block = free_block->next) {
            if (free_block->start == block->start + block->size) {
                free_block->start = block->start;
                free_block->size += block->size;
                gsys_free(block);
                return true;
            }
            if (free_block->start + free_block->size == block->start) {
                free_block->size += block->size;
                gsys_free(block);
                return true;
            }
        }
    }
    block->prev = NULL;
    block->next = hal_tmu_free_lists[block->tmu];
    if (block->next != NULL) {
        block->next->prev = block;
    }
    hal_tmu_free_lists[block->tmu] = block;
    return true;
}

/* Allocates TMU memory for a texture (2 KB granularity). With two TMUs it takes the one that has a
   free block large enough, the one with more free memory in all where both have, and TMU 1 where
   neither has; a dual-TMU texture gets a block on each. */
bool __fastcall hal_tmu_AllocTexture(hal_glide_texture *tex)
{
    hal_glide_tmublock *free_block;
    hal_glide_tmublock *block0;
    hal_glide_tmublock *block1;
    uint sizes[2];
    uint free0;
    uint free1;
    uchar tmu;

    if (hal_tmu_count == 1) {
        tex->block[1] = NULL;
        sizes[0] = (grTexTextureMemRequired(3, &tex->info) + 0x7ff) & 0xfffff800;
        free_block = hal_tmu_free_lists[0];
        while (free_block != NULL && free_block->size < sizes[0]) {
            free_block = free_block->next;
        }
        return hal_tmu_AllocOn(tex, 0, 0, free_block, sizes);
    }

    if (tex->dual_tmu == 0) {
        sizes[0] = (grTexTextureMemRequired(3, &tex->info) + 0x7ff) & 0xfffff800;
        free0 = 0;
        block0 = NULL;
        for (free_block = hal_tmu_free_lists[0]; free_block != NULL; free_block = free_block->next) {
            if (free_block->size >= sizes[0] && block0 == NULL) {
                block0 = free_block;
            }
            free0 += free_block->size;
        }
        free1 = 0;
        block1 = NULL;
        for (free_block = hal_tmu_free_lists[1]; free_block != NULL; free_block = free_block->next) {
            if (free_block->size >= sizes[0] && block1 == NULL) {
                block1 = free_block;
            }
            free1 += free_block->size;
        }
        tmu = 0;
        if (block0 == NULL || (block1 != NULL && free0 < free1)) {
            block0 = block1;
            tmu = 1;
        }
        return hal_tmu_AllocOn(tex, tmu, 0, block0, sizes);
    }

    sizes[0] = (grTexTextureMemRequired(3, &tex->info) + 0x7ff) & 0xfffff800;
    sizes[1] = (grTexTextureMemRequired(3, &tex->info2) + 0x7ff) & 0xfffff800;
    free_block = hal_tmu_free_lists[0];
    while (free_block != NULL && free_block->size < sizes[0]) {
        free_block = free_block->next;
    }
    if (!hal_tmu_AllocOn(tex, 0, 0, free_block, sizes)) {
        return false;
    }
    free_block = hal_tmu_free_lists[1];
    while (free_block != NULL && free_block->size < sizes[1]) {
        free_block = free_block->next;
    }
    if (!hal_tmu_AllocOn(tex, 1, 1, free_block, sizes)) {
        return false;
    }
    return true;
}

/* Gets TMU memory for a texture on one TMU: takes the given free block, or, where it is NULL, evicts
   the least recently used block that is large enough (waiting for the board when it was used this
   frame), with its owner's block on the other TMU. Where no used block is large enough it waits for
   the board and frees them all; returns false where there is none. */
bool __fastcall hal_tmu_AllocOn(hal_glide_texture *tex, uchar tmu, uchar size_index, hal_glide_tmublock *block, uint *sizes)
{
    hal_glide_tmublock *last;
    hal_glide_tmublock *victim;
    hal_glide_tmublock *prev;
    hal_glide_tmublock *other;

    /* note: every call below takes sizes[0] bytes, also for the second block of a dual-TMU texture,
       whose size is sizes[1] */
    if (block != NULL) {
        return hal_tmu_Take(block, &tex->block[tmu], sizes[0], tmu, tex, &hal_tmu_free_lists[tmu],
                            &hal_tmu_used_lists[tmu]);
    }

    last = hal_tmu_used_lists[tmu];
    if (last == NULL) {
        return false;
    }
    while (last->next != NULL) {
        last = last->next;
    }

    for (victim = last; victim != NULL; victim = victim->prev) {
        if (victim->size >= sizes[size_index]) {
            if (victim->last_frame == hal_tmu_frame) {
                while (grSstIsBusy()) {
                }
            }
            other = victim->owner->block[victim->tmu ^ 1];
            if (hal_tmu_Free(victim, false)) {
                if (other != NULL) {
                    hal_tmu_Free(other, true);
                }
                /* note: TMU 0, whichever TMU the block is on */
                return hal_tmu_Take(victim, &tex->block[tmu], sizes[0], 0, tex, &hal_tmu_free_lists[tmu],
                                    &hal_tmu_used_lists[tmu]);
            }
        }
    }

    while (grSstIsBusy()) {
    }
    for (victim = last; victim != NULL; victim = prev) {
        prev = victim->prev;
        other = victim->owner->block[victim->tmu ^ 1];
        if (hal_tmu_Free(victim, true) && other != NULL) {
            hal_tmu_Free(other, true);
        }
    }
    /* note: the block is NULL here, and hal_tmu_Take reads its size */
    return hal_tmu_Take(block, &tex->block[tmu], sizes[0], 0, tex, &hal_tmu_free_lists[tmu],
                        &hal_tmu_used_lists[tmu]);
}

/* Takes size bytes from a free TMU block (the whole block, or a new block split off its start), links
   it at the head of the used list and stores it in the texture's slot. */
bool __fastcall hal_tmu_Take(hal_glide_tmublock *block, hal_glide_tmublock **slot, uint size, uchar tmu, hal_glide_texture *owner, hal_glide_tmublock **free_list, hal_glide_tmublock **used_list)
{
    hal_glide_tmublock *free_block;
    FxU32 start;

    if (block->size == size) {
        if (block->prev != NULL) {
            block->prev->next = block->next;
        } else {
            *free_list = block->next;
        }
        if (block->next != NULL) {
            block->next->prev = block->prev;
        }
    } else {
        start = block->start;
        block->start += size;
        block->size -= size;
        for (free_block = hal_tmu_free_lists[tmu]; free_block != NULL; free_block = free_block->next) {
            if (free_block->start == block->start + block->size) {
                free_block->start = block->start;
                free_block->size += block->size;
                break;
            }
            if (free_block->start + free_block->size == block->start) {
                free_block->size += block->size;
                break;
            }
        }
        if (free_block != NULL) {
            if (block->prev != NULL) {
                block->prev->next = block->next;
            } else {
                *free_list = block->next;
            }
            if (block->next != NULL) {
                block->next->prev = block->prev;
            }
            gsys_free(block);
        }
        block = gsys_malloc(sizeof(hal_glide_tmublock), 0);
        if (block == NULL) {
            return false;
        }
        block->start = start;
        block->size = size;
        block->tmu = tmu;
    }

    block->prev = NULL;
    block->next = *used_list;
    if (block->next != NULL) {
        block->next->prev = block;
    }
    *used_list = block;
    block->owner = owner;
    block->last_frame = hal_tmu_frame;
    *slot = block;
    return true;
}

/* Makes a Glide texture current in texture memory: moves each of its blocks to the head of its TMU's
   used list and stamps it with the current frame, allocating and downloading the texels when it has no
   block, then downloads the palette table of an indexed or a dual-TMU texture, each time; returns
   false when the allocation fails. */
bool __fastcall hal_tmu_UseTexture(hal_glide_texture *tex)
{
    hal_glide_tmublock *block;
    ushort kind;
    uchar tmus; /* bit 0: the texture is on TMU 0, bit 1: on TMU 1 */

    if (tex->dual_tmu == 0) {
        if (tex->block[0] != NULL) {
            block = tex->block[0];
            if (block->prev != NULL) {
                block->prev->next = block->next;
                if (block->prev->next != NULL) {
                    block->next->prev = block->prev;
                }
                block->next = hal_tmu_used_lists[block->tmu];
                block->next->prev = block;
                block->prev = NULL;
                hal_tmu_used_lists[block->tmu] = block;
            }
            block->last_frame = hal_tmu_frame;
            tmus = 1;
        } else if (tex->block[1] != NULL) {
            block = tex->block[1];
            if (block->prev != NULL) {
                block->prev->next = block->next;
                if (block->prev->next != NULL) {
                    block->next->prev = block->prev;
                }
                block->next = hal_tmu_used_lists[block->tmu];
                block->next->prev = block;
                block->prev = NULL;
                hal_tmu_used_lists[block->tmu] = block;
            }
            block->last_frame = hal_tmu_frame;
            tmus = 2;
        } else {
            if (!hal_tmu_AllocTexture(tex)) {
                return false;
            }
            hal_glide_DownloadTexture(tex);
            tmus = tex->block[0] != NULL;
            if (tex->block[1] != NULL) {
                tmus |= 2;
            }
        }

        kind = tex->format & 0xf;
        if (kind == 0) {
            if (tmus & 1) {
                grTexDownloadTablePartial(0, 2, hal_glide_GetPaletteData(tex->palette), 0, 15);
            }
            if (tmus & 2) {
                grTexDownloadTablePartial(1, 2, hal_glide_GetPaletteData(tex->palette), 0, 15);
            }
        } else if (kind == 1) {
            if (tmus & 1) {
                grTexDownloadTable(0, 2, hal_glide_GetPaletteData(tex->palette));
            }
            if (tmus & 2) {
                grTexDownloadTable(1, 2, hal_glide_GetPaletteData(tex->palette));
            }
        }
        return true;
    }

    if (tex->block[0] != NULL && tex->block[1] != NULL) {
        block = tex->block[0];
        if (block->prev != NULL) {
            block->prev->next = block->next;
            if (block->prev->next != NULL) {
                block->next->prev = block->prev;
            }
            block->next = hal_tmu_used_lists[block->tmu];
            block->next->prev = block;
            block->prev = NULL;
            hal_tmu_used_lists[block->tmu] = block;
        }
        block->last_frame = hal_tmu_frame;

        block = tex->block[1];
        if (block->prev != NULL) {
            block->prev->next = block->next;
            if (block->prev->next != NULL) {
                block->next->prev = block->prev;
            }
            block->next = hal_tmu_used_lists[block->tmu];
            block->next->prev = block;
            block->prev = NULL;
            hal_tmu_used_lists[block->tmu] = block;
        }
        block->last_frame = hal_tmu_frame;
    } else {
        if (!hal_tmu_AllocTexture(tex)) {
            return false;
        }
        hal_glide_DownloadTexture(tex);
    }
    grTexDownloadTable(0, 2, hal_glide_dual_tmu_palette);
    return true;
}

/* Downloads a Glide texture's texels into the TMU memory its blocks hold: one image on the TMU that
   holds its block, or, for a dual-TMU texture, the second image to TMU 0 and the first to TMU 1. */
void __fastcall hal_glide_DownloadTexture(hal_glide_texture *tex)
{
    ushort *texels;

    if (hal_tmu_count == 1) {
        tex->info.data = tex->data;
        grTexDownloadMipMap(0, tex->block[0]->start, 3, &tex->info);
    } else if (tex->dual_tmu == 0) {
        tex->info.data = tex->data;
        if (tex->block[0] != NULL) {
            grTexDownloadMipMap(0, tex->block[0]->start, 3, &tex->info);
        } else {
            grTexDownloadMipMap(1, tex->block[1]->start, 3, &tex->info);
        }
    } else {
        texels = tex->data;
        tex->info2.data = texels;
        tex->info.data = texels + tex->tex_height * tex->tex_width;
        grTexDownloadMipMap(0, tex->block[0]->start, 3, &tex->info);
        grTexDownloadMipMap(1, tex->block[1]->start, 3, &tex->info2);
    }
}

/* Counts one frame for the texture-memory allocator's least-recently-used bookkeeping. */
void __cdecl hal_tmu_BeginFrame(void)
{
    hal_tmu_frame++;
}

/* Computes a texture's power-of-two size (aspect at most 8:1) into its record, and the LODs, the aspect
   ratio and the Glide texture format into info; info2 is not used. Clears dual_tmu, which no function
   sets, so that no texture is a dual-TMU one. */
void __fastcall hal_glide_SetupTexInfo(hal_glide_texture *tex, GrTexInfo *info, GrTexInfo *info2)
{
    short left;
    short wlog;
    short hlog;
    short maxlog;
    ushort format;

    (void)info2;

    wlog = 0;
    for (left = (short)(tex->width - 1); left != 0; left >>= 1) {
        wlog++;
    }
    hlog = 0;
    for (left = (short)(tex->height - 1); left != 0; left >>= 1) {
        hlog++;
    }

    if (wlog == hlog) {
        maxlog = wlog;
    } else if (wlog > hlog) {
        if (wlog - hlog > 3) {
            hlog = (short)(wlog - 3);
        }
        maxlog = wlog;
    } else {
        if (hlog - wlog > 3) {
            wlog = (short)(hlog - 3);
        }
        maxlog = hlog;
    }

    info->aspectRatio = hal_glide_aspect_table[hlog - wlog + 3];
    tex->tex_width = (ushort)(1 << wlog);
    tex->tex_height = (ushort)(1 << hlog);
    info->largeLod = hal_glide_lod_table[maxlog];
    info->smallLod = hal_glide_lod_table[maxlog - tex->num_mipmaps + 1];
    tex->dual_tmu = 0;

    format = tex->format;
    switch (format & 0xf) {
    case 0:
    case 1:
        if (format & 0xc000) {
            info->format = 14; /* 8-bit alpha, 8-bit palette index */
        } else {
            info->format = 5; /* 8-bit palette index */
        }
        break;
    case 2:
        if (format & 0xc00) {
            info->format = 12; /* ARGB 4444 */
        } else {
            info->format = 11; /* ARGB 1555 */
        }
        break;
    case 3:
        if (format & 0x8000) {
            info->format = 12;
        } else {
            info->format = 11;
        }
        break;
    case 4:
        if (format & 0xe000) {
            info->format = 4; /* 4-bit alpha, 4-bit intensity */
        } else if (format & 0xc00) {
            info->format = 13; /* 8-bit alpha, 8-bit intensity */
        } else {
            info->format = 3; /* 8-bit intensity */
        }
        break;
    case 5:
        if (format & 0xec00) {
            info->format = 13;
        } else {
            info->format = 3;
        }
        break;
    }
}

/* Converts all of a texture's pixel levels from the HAL formats into Glide texels at dest, halving the
   source and texel sizes each level. A level's pixels are at data[level]; formats 2, 4 and 5 with bit
   0x400 or 0x800 take a separate alpha map from the pointer after it, unless bit 0x8000 (4 and 5) or
   0x2000 (5) comes first. */
void __fastcall hal_glide_ConvertTexture(void *dest, ushort tex_id, void **data, void *palette, uchar alpha_shift, hal_rgba *colorkey)
{
    hal_glide_texture *tex;
    ushort src_width;
    ushort src_height;
    ushort tex_width;
    ushort tex_height;
    int level;

    tex = hal_glide_textures[tex_id];
    src_width = tex->width;
    src_height = tex->height;
    tex_width = tex->tex_width;
    tex_height = tex->tex_height;
    for (level = 0; level < tex->num_mipmaps; level++) {
        switch (tex->format & 0xf) {
        case 0:
            if (tex->format & 0x8000) {
                dest = hal_ExpandIndex4ToIndexAlpha(dest, tex_width, tex_height, data[0], src_width, src_height,
                                                    palette, 0);
            } else {
                dest = hal_ExpandIndex4To8Bit(dest, tex_width, tex_height, data[0], src_width, src_height,
                                              palette, colorkey);
            }
            break;
        case 1:
            if (tex->format & 0x8000) {
                dest = hal_ConvertIndex8ToIndexAlpha(dest, tex_width, tex_height, data[0], src_width, src_height,
                                                     palette, 0);
            } else {
                dest = hal_ConvertIndex8To8Bit(dest, tex_width, tex_height, data[0], src_width, src_height,
                                               palette, colorkey);
            }
            break;
        case 2: {
            hal_alpha_src alpha_src;

            if (tex->format & 0x800) {
                alpha_src.map = data[1];
                alpha_src.shift = alpha_shift;
                dest = hal_Convert1555ToPacked16(dest, tex_width, tex_height, data[0], src_width, src_height,
                                                 8, 4, 4, 4, 0, 4, 12, 4, NULL, 1, &alpha_src);
            } else if (tex->format & 0x400) {
                alpha_src.map = data[1];
                alpha_src.shift = alpha_shift;
                dest = hal_Convert1555ToPacked16(dest, tex_width, tex_height, data[0], src_width, src_height,
                                                 8, 4, 4, 4, 0, 4, 12, 4, NULL, 2, &alpha_src);
            } else {
                dest = hal_Convert1555ToPacked16(dest, tex_width, tex_height, data[0], src_width, src_height,
                                                 10, 5, 5, 5, 0, 5, 15, 1, colorkey, 0, NULL);
            }
            break;
        }
        case 3:
            if (tex->format & 0x8000) {
                dest = hal_Convert32BitToPacked16(dest, tex_width, tex_height, data[0], src_width, src_height,
                                                  8, 4, 4, 4, 0, 4, 12, 4, 0);
            } else {
                dest = hal_Convert24BitToPacked16(dest, tex_width, tex_height, data[0], src_width, src_height,
                                                  10, 5, 5, 5, 0, 5, 15, 1, colorkey);
            }
            break;
        case 4: {
            hal_alpha_src alpha_src;

            if (tex->format & 0x8000) {
                dest = hal_Convert4BitAlphaToValueAlpha4(dest, tex_width, tex_height, data[0], src_width,
                                                         src_height, 0);
            } else if (tex->format & 0x800) {
                alpha_src.map = data[1];
                alpha_src.shift = alpha_shift;
                dest = hal_Expand4BitToValueAlpha(dest, tex_width, tex_height, data[0], src_width, src_height,
                                                  1, &alpha_src);
            } else if (tex->format & 0x400) {
                alpha_src.map = data[1];
                alpha_src.shift = alpha_shift;
                dest = hal_Expand4BitToValueAlpha(dest, tex_width, tex_height, data[0], src_width, src_height,
                                                  2, &alpha_src);
            } else if (tex->format & 0x2000) {
                dest = hal_Expand4BitTo8Bit(dest, tex_width, tex_height, data[0], src_width, src_height, NULL, 4);
            } else {
                dest = hal_Expand4BitTo8Bit(dest, tex_width, tex_height, data[0], src_width, src_height,
                                            colorkey, 0);
            }
            break;
        }
        case 5: {
            hal_alpha_src alpha_src;

            if (tex->format & 0x8000) {
                dest = hal_Convert8BitAlphaToValueAlpha(dest, tex_width, tex_height, data[0], src_width,
                                                        src_height, 0);
            } else if (tex->format & 0x2000) {
                dest = hal_Convert8BitTo8Bit(dest, tex_width, tex_height, data[0], src_width, src_height, NULL, 4);
            } else if (tex->format & 0x800) {
                alpha_src.map = data[1];
                alpha_src.shift = alpha_shift;
                dest = hal_Convert8BitToValueAlpha(dest, tex_width, tex_height, data[0], src_width, src_height,
                                                   1, &alpha_src);
            } else if (tex->format & 0x400) {
                alpha_src.map = data[1];
                alpha_src.shift = alpha_shift;
                dest = hal_Convert8BitToValueAlpha(dest, tex_width, tex_height, data[0], src_width, src_height,
                                                   2, &alpha_src);
            } else {
                dest = hal_Convert8BitTo8Bit(dest, tex_width, tex_height, data[0], src_width, src_height,
                                             colorkey, 0);
            }
            break;
        }
        }
        tex_width >>= 1;
        tex_height >>= 1;
        src_width >>= 1;
        src_height >>= 1;
        data++;
    }
}

/* Returns a Glide palette's data. */
FxU32 *__fastcall hal_glide_GetPaletteData(ushort pal_id)
{
    return hal_glide_palettes[pal_id].data;
}

/* Frees a Glide palette's data. */
void __fastcall hal_glide_DeletePalette(ushort pal_id)
{
    if (hal_glide_palettes[pal_id].data != NULL) {
        gsys_free(hal_glide_palettes[pal_id].data);
        hal_glide_palettes[pal_id].data = NULL;
    }
}

/* Converts count palette entries from src (RGB, or RGBA when has_alpha) into pal in the Glide palette's
   B, G, R, A byte order. The alpha is the source's with has_alpha, else 0 for an entry that matches
   colorkey, which may be NULL, and 0xff otherwise. Returns false when first + count does not fit the
   format's palette of 16 or 256 entries. */
bool __fastcall hal_glide_ConvertPalette(uchar *pal, ushort format, uchar *src, byte first, int count, byte has_alpha, hal_rgba *colorkey)
{
    ushort end;
    ushort i;

    end = (ushort)(first + count);
    if (end > ((format & 0xf) ? 256 : 16)) {
        return false;
    }

    /* note: first only counts in the test above: the loops convert count entries, from entry 0 of both */
    if (has_alpha) {
        for (i = first; i < end; i++) {
            pal[0] = src[2];
            pal[1] = src[1];
            pal[2] = src[0];
            pal[3] = src[3];
            pal += 4;
            src += 4;
        }
    } else if (colorkey != NULL) {
        for (i = first; i < end; i++) {
            pal[0] = src[2];
            pal[1] = src[1];
            pal[2] = src[0];
            if (src[0] == colorkey->r && src[1] == colorkey->g && src[2] == colorkey->b) {
                pal[3] = 0;
            } else {
                pal[3] = 0xff;
            }
            pal += 4;
            src += 3;
        }
    } else {
        for (i = first; i < end; i++) {
            pal[0] = src[2];
            pal[1] = src[1];
            pal[2] = src[0];
            pal[3] = 0xff;
            pal += 4;
            src += 3;
        }
    }
    return true;
}

/* Creates a Glide palette (16 or 256 entries by format) from RGB(A) colours, keying out the colour key;
   returns its id or 0xffff. */
ushort __fastcall hal_glide_CreatePalette(ushort pal_id, void *colors, ushort format, hal_rgba *colorkey)
{
    int count;
    void *pal;

    if (pal_id == 0xffff) {
        for (pal_id = 0; pal_id < 2048; pal_id++) {
            if (hal_glide_palettes[pal_id].data == NULL) {
                break;
            }
        }
        /* note: with no palette free this writes one entry past the table */
        hal_glide_palettes[pal_id].format = format;
    }
    if (pal_id == 2048) {
        return 0xffff;
    }
    count = (format & 0xf) ? 256 : 16;
    pal = gsys_malloc(count * sizeof(FxU32), 0);
    hal_glide_palettes[pal_id].data = pal;
    if (pal == NULL) {
        return 0xffff;
    }
    format = hal_glide_palettes[pal_id].format;
    hal_glide_ConvertPalette(pal, format, colors, 0, count, (format & 0x8000) != 0,
                             (format & 0x4000) ? colorkey : NULL);
    return pal_id;
}

/* Rotates entries first..first+count-1 of a palette by one place, down for a negative step and up
   otherwise; returns false when the palette has no data or first + count is its size or more. */
bool __fastcall hal_glide_CyclePalette(ushort pal_id, uchar first, ushort count, char step)
{
    FxU32 *pal;
    FxU32 saved;
    int end;
    ushort i;

    pal = hal_glide_palettes[pal_id].data;
    if (pal == NULL) {
        return false;
    }
    end = first + count;
    if (end >= ((hal_glide_palettes[pal_id].format & 0xf) ? 256 : 16)) {
        return false;
    }
    if (step < 0) {
        saved = pal[first];
        for (i = (ushort)(first + 1); i < end; i++) {
            pal[i - 1] = pal[i];
        }
        pal[end - 1] = saved;
    } else {
        saved = pal[end - 1];
        for (i = (ushort)(first + count - 1); i > first; i--) {
            pal[i] = pal[i - 1];
        }
        /* note: entry 0, not entry first */
        pal[0] = saved;
    }
    return true;
}

/* Returns the palette id of a Glide texture, or 0xffff when the slot is empty. */
ushort __fastcall hal_glide_GetTexturePalette(ushort tex_id)
{
    if (hal_glide_textures[tex_id] == NULL) {
        return 0xffff;
    }
    return hal_glide_textures[tex_id]->palette;
}

/* Frees a Glide texture: its texel buffer, its TMU blocks, its palette and the record. */
void __fastcall hal_glide_DeleteTexture(ushort tex_id)
{
    if (hal_glide_textures[tex_id] != NULL) {
        gsys_free(hal_glide_textures[tex_id]->data);
        if (hal_glide_textures[tex_id]->block[0] != NULL) {
            hal_tmu_Free(hal_glide_textures[tex_id]->block[0], true);
        }
        if (hal_glide_textures[tex_id]->block[1] != NULL) {
            hal_tmu_Free(hal_glide_textures[tex_id]->block[1], true);
        }
        if (hal_glide_textures[tex_id]->palette != 0xffff) {
            hal_glide_DeletePalette(hal_glide_textures[tex_id]->palette);
        }
        gsys_free(hal_glide_textures[tex_id]);
        hal_glide_textures[tex_id] = NULL;
    }
}

/* Glide back end of hal_CreateTexture: allocates the texture record and its Glide-format texel buffer,
   converts the pixel levels and the palette, and makes it resident; returns its id or 0xffff. */
ushort __fastcall hal_glide_CreateTexture(ushort tex_id, hal_tex_info *tex, hal_rgb *palette, ushort width, ushort height, ushort format, uchar num_mipmaps, uchar alpha_shift, hal_rgba *colorkey, char *name)
{
    hal_glide_texture *glide_tex;
    void *dest;
    ushort id;
    ushort kind;
    float tex_w;
    float tex_h;
    float last_x;
    float last_y;

    if (tex_id != 0xffff) {
        hal_glide_DeleteTexture(tex_id);
    }
    for (id = 0; id < 2048; id++) {
        if (hal_glide_textures[id] == NULL) {
            break;
        }
    }
    if (id == 2048) {
        return 0xffff;
    }
    glide_tex = gsys_malloc(sizeof(hal_glide_texture), 0);
    hal_glide_textures[id] = glide_tex;
    if (glide_tex == NULL) {
        return 0xffff;
    }

    glide_tex->block[1] = NULL;
    glide_tex->block[0] = NULL;
    strcpy(glide_tex->name, name);
    glide_tex->format = format;
    glide_tex->width = width;
    glide_tex->height = height;
    if (format & 0x1000) {
        glide_tex->num_mipmaps = 1;
    } else {
        glide_tex->num_mipmaps = num_mipmaps;
    }
    if (format & 0x4000) {
        glide_tex->colorkey = *colorkey;
    }
    hal_glide_SetupTexInfo(glide_tex, &glide_tex->info, &glide_tex->info2);

    /* Glide's texture coordinates run to 256 along the longer side */
    if (glide_tex->tex_width >= glide_tex->tex_height) {
        tex_w = (float)glide_tex->tex_width;
        last_x = (float)(glide_tex->width - 1);
        glide_tex->s_scale = 256.0f / tex_w * last_x;
        tex_h = (float)glide_tex->tex_height;
        last_y = (float)(glide_tex->height - 1);
        glide_tex->t_scale = tex_h * 256.0f / tex_w / tex_h * last_y;
    } else {
        tex_h = (float)glide_tex->tex_height;
        last_y = (float)(glide_tex->height - 1);
        glide_tex->t_scale = 256.0f / tex_h * last_y;
        tex_w = (float)glide_tex->tex_width;
        last_x = (float)(glide_tex->width - 1);
        glide_tex->s_scale = tex_w * 256.0f / tex_h / tex_w * last_x;
    }
    glide_tex->s_bias = 0.5f / last_x;
    glide_tex->t_bias = 0.5f / last_y;

    /* note: from here on a failed allocation leaves the record in its slot */
    if (glide_tex->dual_tmu == 0) {
        glide_tex->data_size = grTexTextureMemRequired(3, &glide_tex->info);
        glide_tex->data = gsys_malloc(glide_tex->data_size, 0);
        if (glide_tex->data == NULL) {
            return 0xffff;
        }
        hal_glide_ConvertTexture(glide_tex->data, id, tex->data, palette, alpha_shift,
                                 (format & 0x4000) ? &glide_tex->colorkey : NULL);
        kind = glide_tex->format & 0xf;
        if (kind == 0 || kind == 1) {
            glide_tex->palette = hal_glide_CreatePalette(0xffff, palette, glide_tex->format, &glide_tex->colorkey);
        } else {
            glide_tex->palette = 0xffff;
        }
    } else {
        glide_tex->palette = 0xffff;
        glide_tex->data_size = grTexTextureMemRequired(3, &glide_tex->info);
        glide_tex->data_size += grTexTextureMemRequired(3, &glide_tex->info2);
        glide_tex->data = gsys_malloc(glide_tex->data_size, 0);
        if (glide_tex->data == NULL) {
            return 0xffff;
        }
        dest = hal_Convert24BitToPacked16(glide_tex->data, glide_tex->tex_width, glide_tex->tex_height, tex->data[0],
                                          glide_tex->width, glide_tex->height, 11, 5, 5, 6, 0, 5, 0, 0, NULL);
        hal_Convert24BitToResidual323(dest, glide_tex->tex_width, glide_tex->tex_height, tex->data[0],
                                      glide_tex->width, glide_tex->height);
    }
    hal_tmu_UseTexture(glide_tex);
    return id;
}

/* Gives a Glide texture's width and height, or zeroes when the slot is empty. */
void __fastcall hal_glide_GetTextureSize(ushort tex_id, ushort *width, ushort *height)
{
    if (hal_glide_textures[tex_id] != NULL) {
        *width = hal_glide_textures[tex_id]->width;
        *height = hal_glide_textures[tex_id]->height;
    } else {
        *height = 0;
        *width = 0;
    }
}

/* Returns whether the Glide texture's HAL format word equals format; false when there is no texture. */
bool __fastcall hal_glide_IsTextureFormat(ushort tex_id, ushort format)
{
    if (hal_glide_textures[tex_id] == NULL) {
        return false;
    }
    return hal_glide_textures[tex_id]->format == format;
}

/* Describes a Glide texture for texture animation: its data pointer, colour key and format, and the size
   of a frame, which is the texels and the palette the format implies. */
void __fastcall hal_glide_GetTexAnimInfo(ushort tex_id, hal_texanim_info *info)
{
    ushort format;

    info->size = hal_glide_textures[tex_id]->data_size;
    info->handle = (uint)hal_glide_textures[tex_id]->data;
    info->colorkey = hal_glide_textures[tex_id]->colorkey;
    format = hal_glide_textures[tex_id]->format;
    info->format = format;
    if ((format & 0xf) == 0) {
        info->size += (format & 0x8000) ? 16 * 4 : 16 * 3;
    } else if ((format & 0xf) == 1) {
        info->size += (format & 0x8000) ? 256 * 4 : 256 * 3;
    }
    info->allocated = 0;
}

/* Copies an animation frame's texels into the material's texture buffer and the palette that follows
   them into the texture's Glide palette, and downloads the texture again when it is resident. */
void __fastcall hal_glide_SetTexAnimFrame(hal_texanim_info *info, void *frame)
{
    uchar *src;
    uint data_size;
    uint pal_size;
    ushort format;

    src = frame;
    format = info->format;
    data_size = info->size;
    if ((format & 0xf) == 0) {
        data_size -= (format & 0x8000) ? 16 * 4 : 16 * 3;
    } else if ((format & 0xf) == 1) {
        data_size -= (format & 0x8000) ? 256 * 4 : 256 * 3;
    }
    gsys_memcpy((void *)info->handle, src, data_size);

    /* note: hal_ConvertTexAnimFrame puts a palette of four bytes an entry at the end of the frame, also
       without bit 0x8000, where the size allows three: it then starts a quarter before data_size, and
       only its last three quarters are copied, to entry 0 on */
    format = info->format;
    if ((format & 0xf) == 0) {
        pal_size = (format & 0x8000) ? 16 * 4 : 16 * 3;
        gsys_memcpy(hal_glide_GetPaletteData(hal_glide_textures[hal_materials[info->material].tex_id]->palette),
                    src + data_size, pal_size);
    } else if ((format & 0xf) == 1) {
        pal_size = (format & 0x8000) ? 256 * 4 : 256 * 3;
        gsys_memcpy(hal_glide_GetPaletteData(hal_glide_textures[hal_materials[info->material].tex_id]->palette),
                    src + data_size, pal_size);
    }

    if (hal_glide_IsTextureResident(hal_glide_textures[hal_materials[info->material].tex_id])) {
        hal_glide_DownloadTexture(hal_glide_textures[hal_materials[info->material].tex_id]);
    }
}

/* True when either of a Glide texture's two texture-memory blocks is allocated. */
bool __fastcall hal_glide_IsTextureResident(hal_glide_texture *tex)
{
    return tex->block[0] != NULL || tex->block[1] != NULL;
}

/* Fills form with the pixel layout a Glide texture's format word describes: the bit count and the shift
   and width of each of the four channels.
   note: not always the format hal_glide_SetupTexInfo chose: format 3 without bit 0x8000 is ARGB 1555
   there and 4444 here. */
void __fastcall hal_glide_GetTexForm(ushort tex_id, hal_texform *form)
{
    ushort format;

    format = hal_glide_textures[tex_id]->format;
    switch (format & 0xf) {
    case 0:
    case 1:
        form->flags = 2;
        if (format & 0x8000) {
            form->bpp = 16;
            form->r_shift = form->g_shift = form->b_shift = 8;
            form->r_bits = form->g_bits = form->b_bits = 8;
            form->a_shift = 0;
            form->a_bits = 8;
        } else {
            form->bpp = 8;
            form->r_shift = form->g_shift = form->b_shift = 0;
            form->r_bits = form->g_bits = form->b_bits = 8;
            form->a_shift = 0;
            form->a_bits = 0;
        }
        break;
    case 2:
        if ((format & 0xc00) == 0) {
            form->flags = HAL_TEXFORM_RGBA;
            form->bpp = 16;
            form->r_shift = 10;
            form->r_bits = 5;
            form->g_shift = 5;
            form->g_bits = 5;
            form->b_shift = 0;
            form->b_bits = 5;
            form->a_shift = 15;
            form->a_bits = 1;
        } else {
            form->flags = HAL_TEXFORM_RGBA;
            form->bpp = 16;
            form->r_shift = 8;
            form->r_bits = 4;
            form->g_shift = 4;
            form->g_bits = 4;
            form->b_shift = 0;
            form->b_bits = 4;
            form->a_shift = 12;
            form->a_bits = 4;
        }
        break;
    case 3:
        form->flags = HAL_TEXFORM_RGBA;
        form->bpp = 16;
        form->r_shift = 8;
        form->r_bits = 4;
        form->g_shift = 4;
        form->g_bits = 4;
        form->b_shift = 0;
        form->b_bits = 4;
        form->a_shift = 12;
        form->a_bits = 4;
        break;
    case 4:
        form->flags = HAL_TEXFORM_GRAY;
        form->bpp = 8;
        if (format & 0x8000) {
            form->r_shift = form->g_shift = form->b_shift = 0;
            form->r_bits = form->g_bits = form->b_bits = 4;
            form->a_shift = 4;
            form->a_bits = 4;
        } else {
            form->r_shift = form->g_shift = form->b_shift = 0;
            form->r_bits = form->g_bits = form->b_bits = 8;
            form->a_shift = 0;
            form->a_bits = 0;
        }
        break;
    case 5:
        form->flags = HAL_TEXFORM_GRAY;
        if (format & 0x8000) {
            form->bpp = 16;
            form->r_shift = form->g_shift = form->b_shift = 8;
            form->r_bits = form->g_bits = form->b_bits = 8;
            form->a_shift = 0;
            form->a_bits = 8;
        } else {
            form->bpp = 8;
            form->r_shift = form->g_shift = form->b_shift = 0;
            form->r_bits = form->g_bits = form->b_bits = 8;
            form->a_shift = 0;
            form->a_bits = 0;
        }
        break;
    }
}

/* Gives a Glide texture's HAL format word. */
ushort __fastcall hal_glide_GetTextureFormat(ushort tex_id)
{
    return hal_glide_textures[tex_id]->format;
}

/* Rebuilds the Glide texture-memory allocator after the display is reactivated: frees all four block
   lists, forgets every texture's residency, reads each TMU's address range again and starts over. Does
   nothing unless hal_glide_InitTextures set hal_glide_texreset_enabled. */
void __cdecl hal_glide_ResetTextures(void)
{
    int i;
    uint tmu;

    if (!hal_glide_texreset_enabled) {
        return;
    }
    hal_tmu_FreeList(hal_tmu_used_lists[0]);
    hal_tmu_FreeList(hal_tmu_used_lists[1]);
    hal_tmu_FreeList(hal_tmu_free_lists[0]);
    hal_tmu_FreeList(hal_tmu_free_lists[1]);
    for (i = 0; i < 2048; i++) {
        if (hal_glide_textures[i] != NULL) {
            hal_glide_textures[i]->block[0] = NULL;
            hal_glide_textures[i]->block[1] = NULL;
        }
    }
    for (tmu = 0; tmu < hal_tmu_count; tmu++) {
        hal_tmu_min_addr[tmu] = grTexMinAddress(tmu);
        hal_tmu_max_addr[tmu] = grTexMaxAddress(tmu);
    }
    hal_tmu_Init();
}

/* Frees a TMU block list by following next. */
void __fastcall hal_tmu_FreeList(hal_glide_tmublock *block)
{
    hal_glide_tmublock *next;

    while (block != NULL) {
        next = block->next;
        gsys_free(block);
        block = next;
    }
}

/* Glide texture init: clears the texture and palette tables, counts the TMUs (two at most), reads their
   address ranges, builds the dual-TMU palette where there are two and resets the TMU memory. */
void __cdecl hal_glide_InitTextures(void)
{
    uchar *entry;
    int i;
    int tmu;

    memset(hal_glide_textures, 0, sizeof(hal_glide_textures));
    for (i = 0; i < 2048; i++) {
        hal_glide_palettes[i].data = NULL;
    }

    hal_glide_texreset_enabled = false;
    switch (hal_glide_hwconfig.SSTs[0].type) {
    case GR_SSTTYPE_VOODOO:
        /* note: i is still 2048 here, so this reads far past the four boards; hal_glide_board, as
           below, was probably meant */
        if (hal_glide_hwconfig.SSTs[i].sstBoard.VoodooConfig.fbiRev & 0x1000) {
            hal_glide_texreset_enabled = true;
        }
        hal_tmu_count = (byte)hal_glide_hwconfig.SSTs[hal_glide_board].sstBoard.VoodooConfig.nTexelfx;
        if (hal_tmu_count > 2) {
            hal_tmu_count = 2;
        }
        break;
    case GR_SSTTYPE_SST96: /* Voodoo Rush */
        hal_tmu_count = (byte)hal_glide_hwconfig.SSTs[hal_glide_board].sstBoard.SST96Config.nTexelfx;
        if (hal_tmu_count > 2) {
            hal_tmu_count = 2;
        }
        break;
    case GR_SSTTYPE_Voodoo2:
        hal_tmu_count = (byte)hal_glide_hwconfig.SSTs[hal_glide_board].sstBoard.Voodoo2Config.nTexelfx;
        if (hal_tmu_count > 2) {
            hal_tmu_count = 2;
        }
        break;
    default:
        hal_tmu_count = 1;
        break;
    }

    for (tmu = 0; tmu < hal_tmu_count; tmu++) {
        hal_tmu_min_addr[tmu] = grTexMinAddress(tmu);
        hal_tmu_max_addr[tmu] = grTexMaxAddress(tmu);
    }

    if (hal_tmu_count >= 2) {
        /* each index holds three signed residuals, of 3, 2 and 3 bits, taken from 0x80 */
        /* note: 256 entries of 4 bytes, and the array ends after 192 of them: the last 64 go over
           hal_d3d_format_map and hal_glide_rectverts */
        entry = hal_glide_dual_tmu_palette;
        for (i = 0; i < 256; i++) {
            entry[0] = (uchar)(0x80 - ((signed char)(i << 5) >> 5));
            entry[1] = (uchar)(0x80 - ((signed char)((i >> 3) << 6) >> 6));
            entry[2] = (uchar)(0x80 - ((signed char)((i >> 5) << 5) >> 5));
            entry[3] = 0;
            entry += 4;
        }
    }
    hal_tmu_Init();
}

/* Deletes all Glide textures and palettes and frees the TMU memory bookkeeping. */
void __cdecl hal_glide_ExitTextures(void)
{
    int id;

    for (id = 0; id < 2048; id++) {
        hal_glide_DeleteTexture((ushort)id);
    }
    for (id = 0; id < 2048; id++) {
        hal_glide_DeletePalette((ushort)id);
    }
    hal_tmu_Exit();
}
