#include "rs3d_decls.h"

/* hal_material.c: the HAL's materials, a table of 2048 (hal_materials) whose slot 0 is the default one, and
   the textures behind them. Deleting a material (hal_DeleteMaterial) deletes its texture only where no other
   material uses it. What concerns the texture itself, also the frames of texture animations and the cycling
   of palettes, is passed on to the back end in use (hal_driver 0 is Glide, 1 is Direct3D). */

#ifndef HAL_DRIVER_GLIDE
#define HAL_DRIVER_GLIDE 0
#endif
#ifndef HAL_DRIVER_D3D
#define HAL_DRIVER_D3D 1
#endif
#ifndef HAL_MATERIAL_TEXTURED
#define HAL_MATERIAL_TEXTURED 0x1
#endif
#ifndef HAL_MATERR
#define HAL_MATERR 0xffff /* the material id that stands for no material */
#endif
#ifndef HAL_NO_PALETTE
#define HAL_NO_PALETTE 0xffff
#endif

/* a texture's HAL format */
#ifndef HAL_FORMAT_KIND
#define HAL_FORMAT_KIND 0xf
#endif
#ifndef HAL_FORMAT_PAL4
#define HAL_FORMAT_PAL4 0
#endif
#ifndef HAL_FORMAT_PAL8
#define HAL_FORMAT_PAL8 1
#endif
#ifndef HAL_FORMAT_COLORKEY
#define HAL_FORMAT_COLORKEY 0x4000
#endif
#ifndef HAL_FORMAT_ALPHA
#define HAL_FORMAT_ALPHA 0x8000
#endif

/* Deletes a texture in the current driver. */
void __fastcall hal_DeleteTexture(ushort tex_id)
{
    switch (hal_driver) {
    case HAL_DRIVER_GLIDE:
        hal_glide_DeleteTexture(tex_id);
        break;
    case HAL_DRIVER_D3D:
        hal_d3d_DeleteTexture(tex_id);
        break;
    }
}

/* Creates a texture in the current driver, after deleting the texture tex_id where that is not 0xffff.
   Returns the new texture's id, the first free one, which need not be tex_id; 0xffff on failure. */
ushort __fastcall hal_CreateTexture(ushort tex_id, hal_tex_info *tex, hal_rgb *palette, ushort width, ushort height, ushort format, uchar num_mipmaps, uchar alpha_shift, hal_rgba *colorkey, char *name)
{
    ushort id = 0xffff;

    switch (hal_driver) {
    case HAL_DRIVER_GLIDE:
        id = hal_glide_CreateTexture(tex_id, tex, palette, width, height, format,
                                     num_mipmaps, alpha_shift, colorkey, name);
        break;
    case HAL_DRIVER_D3D:
        id = hal_d3d_CreateTexture(tex_id, tex, palette, width, height, format,
                                   num_mipmaps, alpha_shift, colorkey, name);
        break;
    }
    return id;
}

/* Gives a texture's width and height; an unknown driver writes nothing. */
void __fastcall hal_GetTextureSize(ushort tex_id, ushort *width, ushort *height)
{
    switch (hal_driver) {
    case HAL_DRIVER_GLIDE:
        hal_glide_GetTextureSize(tex_id, width, height);
        break;
    case HAL_DRIVER_D3D:
        hal_d3d_GetTextureSize(tex_id, width, height);
        break;
    }
}

/* Asks the driver whether a texture has the format. */
bool __fastcall hal_IsTextureFormat(ushort tex_id, ushort format)
{
    /* note: the back end's answer is dropped, so this is always true */
    switch (hal_driver) {
    case HAL_DRIVER_GLIDE:
        hal_glide_IsTextureFormat(tex_id, format);
        break;
    case HAL_DRIVER_D3D:
        hal_d3d_IsTextureFormat(tex_id, format);
        break;
    }
    return true;
}

/* Frees a material's slot, and deletes its texture unless another material uses it.
   False for slot 0 and for a free slot. */
bool __fastcall hal_DeleteMaterial(ushort id)
{
    ushort flags;
    ushort other;

    if (id == 0)
        return false;
    flags = hal_materials[id].flags;
    if (flags == 0)
        return false;

    hal_materials[id].flags = 0;
    if (flags & HAL_MATERIAL_TEXTURED) {
        for (other = 0; other < 2048; other++) {
            if (hal_materials[other].flags != 0 &&
                hal_materials[other].tex_id == hal_materials[id].tex_id)
                return true;
        }
        hal_DeleteTexture(hal_materials[id].tex_id);
    }
    return true;
}

/* Deletes every material except slot 0, the default one. */
bool __cdecl hal_DeleteAllMaterials(void)
{
    int id;

    for (id = 1; id < 2048; id++) {
        if (hal_materials[id].flags != 0)
            hal_DeleteMaterial((ushort)id);
    }
    return true;
}

/* Gives the size of a material's texture; false when it has none. */
bool __fastcall hal_GetMaterialTexSize(ushort mat, ushort *width, ushort *height)
{
    if (!(hal_materials[mat].flags & HAL_MATERIAL_TEXTURED))
        return false;
    hal_GetTextureSize(hal_materials[mat].tex_id, width, height);
    return true;
}

/* Creates a material, with its texture when tex is given, in the first free slot.
   Returns its id, HAL_MATERR on failure. */
ushort __fastcall hal_CreateMaterial(hal_material_desc *desc, hal_tex_info *tex, bool set_defaults)
{
    int index;

    for (index = 0; index < 2048; index++) {
        if (hal_materials[index].flags == 0)
            break;
    }
    if (index != 2048)
        hal_materials[index].tex_id = 0xffff;
    return hal_mat_Store(index, desc, tex, set_defaults, false);
}

/* Fills a material's slot from newmat, after creating its texture where texinfo is given; with
   reuse_texture the texture the slot has is deleted first. newmat itself gets the defaults with
   set_defaults, and the new texture's flag and id. Returns index, HAL_MATERR on failure. */
ushort __fastcall hal_mat_Store(uint index, hal_material_desc *newmat, hal_tex_info *texinfo, bool set_defaults, bool reuse_texture)
{
    ushort tex_id;

    if (index == 2048 || index == HAL_MATERR)
        return HAL_MATERR;

    if (strlen(newmat->name) > 16)
        _assert("strlen(newmat->name)<=16", "hal_material.c", 247);

    if (set_defaults) {
        newmat->specular = 0.0f;
        newmat->ambient = 1.0f;
        newmat->diffuse = 1.0f;
        newmat->spec_exponent = 0;
        newmat->flags = 2;
    }

    if (texinfo != NULL) {
        if (strlen(texinfo->name) > 16)
            _assert("strlen(texinfo->name)<=16", "hal_material.c", 264);

        tex_id = hal_CreateTexture(reuse_texture ? hal_materials[index].tex_id : 0xffff,
                                   texinfo, texinfo->data[8], texinfo->width, texinfo->height,
                                   texinfo->format, texinfo->level, texinfo->alpha_shift,
                                   &texinfo->colorkey, texinfo->name);
        if (tex_id == 0xffff)
            return HAL_MATERR;
        newmat->flags |= HAL_MATERIAL_TEXTURED;
        newmat->tex_id = tex_id;
    }

    hal_materials[index] = *newmat;
    return (ushort)index;
}

/* Redefines a material in place. One without a texture that gets none is stored over. Where the new
   texture has the size of the old one, the old one is deleted first, even where another material uses
   it, and the new one can get another id. Otherwise the material is deleted, its texture too unless
   another material uses it, and stored in the same slot, which a failure then leaves free. Returns id, HAL_MATERR on failure and for
   a free slot. */
ushort __fastcall hal_ReplaceMaterial(ushort id, hal_material_desc *desc, hal_tex_info *tex, bool set_defaults)
{
    ushort width;
    ushort height;

    if (hal_materials[id].flags == 0)
        return HAL_MATERR;

    if (hal_materials[id].flags & HAL_MATERIAL_TEXTURED) {
        if (tex != NULL) {
            hal_GetMaterialTexSize(id, &width, &height);
            if (width == (ushort)tex->width && height == (ushort)tex->height &&
                hal_IsTextureFormat(hal_materials[id].tex_id, tex->format))
                return hal_mat_Store(id, desc, tex, set_defaults, true);
        }
    } else if (tex == NULL) {
        return hal_mat_Store(id, desc, NULL, set_defaults, false);
    }

    if (hal_DeleteMaterial(id))
        return hal_mat_Store(id, desc, tex, set_defaults, false);
    return HAL_MATERR;
}

/* Returns the id of the material in use with that name (16 characters), or HAL_MATERR. */
ushort __fastcall hal_FindMaterial(char *name)
{
    ushort id;

    for (id = 0; id < 2048; id++) {
        if (hal_materials[id].flags != 0 &&
            strncmp(hal_materials[id].name, name, 16) == 0)
            return id;
    }
    return HAL_MATERR;
}

/* Rotates count entries of a palette from first on by one place, down for a negative step and up for
   any other; going up, the last of them goes to entry 0, not to entry first. False for an unknown
   driver, a palette without data and a range that takes in the palette's last entry. */
bool __fastcall hal_CyclePalette(ushort pal_id, uchar first, ushort count, char step)
{
    bool ok = false;

    switch (hal_driver) {
    case HAL_DRIVER_GLIDE:
        ok = hal_glide_CyclePalette(pal_id, first, count, step);
        break;
    case HAL_DRIVER_D3D:
        ok = hal_d3d_CyclePalette(pal_id, first, count, step);
        break;
    }
    return ok;
}

/* Fills a texture animation's record for a material; false when it has no texture. */
bool __fastcall hal_GetTexAnimInfo(ushort material, hal_texanim_info *info)
{
    ushort tex_id;

    if (!(hal_materials[material].flags & HAL_MATERIAL_TEXTURED))
        return false;

    tex_id = hal_materials[material].tex_id;
    info->material = material;
    switch (hal_driver) {
    case HAL_DRIVER_GLIDE:
        hal_glide_GetTexAnimInfo(tex_id, info);
        break;
    case HAL_DRIVER_D3D:
        hal_d3d_GetTexAnimInfo(tex_id, info);
        break;
    }
    return true;
}

/* Converts an animation's frame, its pixel levels and its palette, to the driver's format in
   *frame, which is allocated when it is null. An indexed format's palette goes to the end of the
   frame, under Direct3D only where the driver's format is an indexed one too. False only when the
   allocation fails. */
bool __fastcall hal_ConvertTexAnimFrame(hal_texanim_info *info, void **frame, void **pixels, void *palette)
{
    uchar has_alpha;
    uchar *data;

    if (*frame == NULL) {
        *frame = gsys_malloc(info->size, 0);
        if (*frame == NULL)
            return false;
        info->allocated = 1;
    } else {
        info->allocated = 0;
    }

    switch (hal_driver) {
    case HAL_DRIVER_GLIDE:
        has_alpha = (info->format & HAL_FORMAT_ALPHA) != 0;
        hal_glide_ConvertTexture(*frame, hal_materials[info->material].tex_id, pixels, palette, 1,
                                 (info->format & HAL_FORMAT_COLORKEY) ? &info->colorkey : NULL);
        data = *frame;
        /* note: the palette written here has four bytes a color, but without an alpha info->size counts
           three, as hal_glide_SetTexAnimFrame does: the palette then starts too early, over the last texels */
        switch (info->format & HAL_FORMAT_KIND) {
        case HAL_FORMAT_PAL4:
            hal_glide_ConvertPalette(data + info->size - 16 * 4, info->format, palette,
                                     0, 16, has_alpha, NULL);
            break;
        case HAL_FORMAT_PAL8:
            hal_glide_ConvertPalette(data + info->size - 256 * 4, info->format, palette,
                                     0, 256, has_alpha, NULL);
            break;
        }
        break;
    case HAL_DRIVER_D3D:
        has_alpha = (info->format & HAL_FORMAT_ALPHA) != 0;
        if (hal_d3d_ConvertTexture(*frame, hal_materials[info->material].tex_id, pixels, palette, 1,
                                   (info->format & HAL_FORMAT_COLORKEY) ? &info->colorkey : NULL)) {
            data = *frame;
            switch (info->format & HAL_FORMAT_KIND) {
            case HAL_FORMAT_PAL4:
                hal_d3d_ConvertPalette((hal_rgb *)(data + info->size) - 16, palette,
                                       0, 16, has_alpha, NULL);
                break;
            case HAL_FORMAT_PAL8:
                hal_d3d_ConvertPalette((hal_rgb *)(data + info->size) - 256, palette,
                                       0, 256, has_alpha, NULL);
                break;
            }
        }
        break;
    }
    return true;
}

/* Loads a converted frame into the material's texture, and frees the frame when
   hal_ConvertTexAnimFrame allocated it. */
bool __fastcall hal_SetTexAnimFrame(hal_texanim_info *info, void *frame)
{
    if (!(hal_materials[info->material].flags & HAL_MATERIAL_TEXTURED))
        return false;

    switch (hal_driver) {
    case HAL_DRIVER_GLIDE:
        hal_glide_SetTexAnimFrame(info, frame);
        break;
    case HAL_DRIVER_D3D:
        hal_d3d_SetTexAnimFrame(info, frame);
        break;
    }
    if (info->allocated & 1)
        gsys_free(frame);
    return true;
}

/* Returns the palette id of a material's texture, or HAL_NO_PALETTE. */
ushort __fastcall hal_GetTexturePalette(ushort mat)
{
    if (hal_materials[mat].flags & HAL_MATERIAL_TEXTURED) {
        switch (hal_driver) {
        case HAL_DRIVER_GLIDE:
            return hal_glide_GetTexturePalette(hal_materials[mat].tex_id);
        case HAL_DRIVER_D3D:
            return hal_d3d_GetTexturePalette(hal_materials[mat].tex_id);
        }
    }
    return HAL_NO_PALETTE;
}

/* Gives the pixel layout of a material's texture; an unknown driver writes nothing. */
void __fastcall hal_GetTexForm(ushort material, hal_texform *form)
{
    switch (hal_driver) {
    case HAL_DRIVER_GLIDE:
        hal_glide_GetTexForm(hal_materials[material].tex_id, form);
        break;
    case HAL_DRIVER_D3D:
        hal_d3d_GetTexForm(hal_materials[material].tex_id, form);
        break;
    }
}
