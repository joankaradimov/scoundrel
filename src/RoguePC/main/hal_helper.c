#include "rs3d_decls.h"

/* hal_helper.c: the making of materials from image resources: from one image, from a run of images in one
   resource, or from an image cut into strips. The HUD, the particles, the explosions and the sky's clouds
   get their textures this way. An image on disk has offsets where the renderer expects pointers;
   hal_helper_RelocateTexInfo turns them, also for modules that load their images themselves. */

/* hal_material_desc.flags: the material has a texture */
#ifndef HAL_MATERIAL_TEXTURED
#define HAL_MATERIAL_TEXTURED 0x1
#endif

#define HAL_HELPER_FILE "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\hal_helper.c"
/* hal_tex_info.format: the kind of the image's texels, in its low bits */
#ifndef HAL_FORMAT_KIND
#define HAL_FORMAT_KIND 0xf
#endif
#ifndef HAL_FORMAT_PAL4
#define HAL_FORMAT_PAL4 0
#endif
#ifndef HAL_FORMAT_PAL8
#define HAL_FORMAT_PAL8 1 /* indexes into a palette of 256 colors */
#endif
#ifndef HAL_FORMAT_RGB16
#define HAL_FORMAT_RGB16 2
#endif
#ifndef HAL_FORMAT_RGB32
#define HAL_FORMAT_RGB32 3 /* 3 bytes a texel in the data, unless it has an alpha */
#endif
#ifndef HAL_FORMAT_GREY4
#define HAL_FORMAT_GREY4 4
#endif
#ifndef HAL_FORMAT_GREY8
#define HAL_FORMAT_GREY8 5
#endif
#ifndef HAL_FORMAT_ALPHA
#define HAL_FORMAT_ALPHA 0x8000 /* the data has an alpha of its own */
#endif

/* Turns the offsets in a loaded image's texture info (its nine data pointers and its name) into
   pointers by adding base, the address they count from. An entry that is zero stays zero. */
void __cdecl hal_helper_RelocateTexInfo(hal_tex_info *texinfo, int base)
{
    int i;

    for (i = 0; i < 8; i++) {
        if (texinfo->data[i] != NULL) {
            texinfo->data[i] = (char *)texinfo->data[i] + base;
        }
    }
    if (texinfo->data[8] != NULL) {
        texinfo->data[8] = (char *)texinfo->data[8] + base;
    }
    if (texinfo->name != NULL) {
        texinfo->name += base;
    }
}

/* Loads the image resource res_name, sets format_flags in its texture format and creates a material
   from it, named mat_name or, where that is NULL, by the image's own name. Returns what
   hal_CreateMaterial does: the material's id, or 0xffff. */
ushort __cdecl hal_helper_LoadMaterial(char *res_name, char *mat_name, ushort format_flags)
{
    ushort mat_id;
    hal_material_desc mat;
    hal_helper_image *data;

    data = data_LoadResource(res_name);
    if (data == NULL) {
        _assert("data != NULL", HAL_HELPER_FILE, 51);
    }
    hal_helper_RelocateTexInfo(&data->info, (int)&data->info);

    mat.flags = HAL_MATERIAL_TEXTURED;
    mat.ambient = 0.2f;
    mat.diffuse = 1.0f;
    mat.specular = 0.0f;
    mat.spec_exponent = 1;
    data->info.format |= format_flags;
    if (mat_name != NULL) {
        strncpy(mat.name, mat_name, sizeof(mat.name));
        data->info.name = mat.name;
    } else {
        strncpy(mat.name, data->info.name, sizeof(mat.name));
    }
    mat_id = hal_CreateMaterial(&mat, &data->info, false);
    gsys_free(data);
    return mat_id;
}

/* Loads the resource res_name, a run of images one after the other, and creates materials from them,
   each named "<mat_prefix><index>" or, where mat_prefix is NULL, by the image's own name. With share
   0 every image gets a material; otherwise only the first of each share images does, and the others
   of the group get its id. The ids, one for each image, go to ids, which has to have room for them,
   or, where ids is NULL, to a new block that ends with 0xffff. Returns the list written. */
ushort * __cdecl hal_helper_LoadMaterialList(char *res_name, char *mat_prefix, ushort *ids,
                                             ushort format_flags, int share)
{
    uint size;
    int handle;
    ushort *Materials;
    int i;
    uint offset;
    hal_helper_image *image;
    hal_material_desc mat;
    char *data;
    int count;

    size = gsys_GetResourceLength(game_resource_file, res_name);
    data = gsys_malloc(size, 4);
    if (data == NULL) {
        data = gsys_malloc(size, 0);
    }
    if (data == NULL) {
        _assert("data != NULL", HAL_HELPER_FILE, 94);
    }
    size = gsys_GetResourceDataLength(game_resource_file, res_name);
    handle = gsys_LoadResource(game_thread_id, NULL, game_resource_file, res_name, 0);
    gsys_GetData(game_thread_id, NULL, handle, 0, size, data);
    gsys_UnloadResource(game_thread_id, handle);

    /* an image's size leaves out its own four bytes; the next image starts at a multiple of 4 */
    image = (hal_helper_image *)data;
    offset = 0;
    for (count = 0; offset < size - 16; count++) {
        offset += (image->size + 7) & 0xfffffffc;
        image = (hal_helper_image *)(data + offset);
    }

    Materials = ids != NULL ? ids : gsys_malloc(count * sizeof(ushort) + sizeof(ushort), 0);
    if (Materials == NULL) {
        _assert("Materials != NULL", HAL_HELPER_FILE, 108);
    }

    mat.flags = HAL_MATERIAL_TEXTURED;
    mat.ambient = 0.2f;
    mat.diffuse = 1.0f;
    mat.specular = 0.0f;
    mat.spec_exponent = 1;
    image = (hal_helper_image *)data;
    offset = 0;
    for (i = 0; i < count; i++) {
        hal_helper_RelocateTexInfo(&image->info, (int)&image->info);
        if (share == 0 || i % share == 0) {
            image->info.format |= format_flags;
            if (mat_prefix != NULL) {
                sprintf(mat.name, "%s%d", mat_prefix, i);
                image->info.name = mat.name;
            } else {
                strncpy(mat.name, image->info.name, sizeof(mat.name));
            }
            Materials[i] = hal_CreateMaterial(&mat, &image->info, false);
        } else {
            Materials[i] = Materials[i - i % share];
        }
        offset += (image->size + 7) & 0xfffffffc;
        image = (hal_helper_image *)(data + offset);
    }
    if (ids == NULL) {
        Materials[i] = 0xffff;
    }
    gsys_free(data);
    return Materials;
}

/* Loads the image res_name and cuts it from the top into strips of strip_height rows, at most
   max_count of them, each a material named "<mat_prefix>_<index>" whose id goes to ids.
   format_flags are set in the texture format of all of them. */
void __cdecl hal_helper_LoadMaterialStrips(char *res_name, char *mat_prefix, ushort strip_height,
                                           ushort *ids, int max_count, ushort format_flags)
{
    int count;
    hal_material_desc mat;
    int handle;
    uint size;
    int stride;
    int i;
    hal_helper_image *data;

    size = gsys_GetResourceLength(game_resource_file, res_name);
    data = gsys_malloc(size, 0);
    if (data == NULL) {
        _assert("data != NULL", HAL_HELPER_FILE, 163);
    }
    handle = gsys_LoadResource(game_thread_id, NULL, game_resource_file, res_name, 0);
    gsys_GetData(game_thread_id, NULL, handle, 0, size, data);
    gsys_UnloadResource(game_thread_id, handle);
    hal_helper_RelocateTexInfo(&data->info, (int)&data->info);

    count = data->info.height / strip_height;
    if (count > max_count) {
        count = max_count;
    }
    data->info.height = strip_height;

    /* the bytes of a row, then of a strip */
    switch (data->info.format & HAL_FORMAT_KIND) {
    case HAL_FORMAT_PAL4:
        stride = (data->info.width + 1) >> 1;
        break;
    case HAL_FORMAT_PAL8:
        stride = data->info.width;
        break;
    case HAL_FORMAT_RGB16:
        stride = data->info.width * 2;
        break;
    case HAL_FORMAT_RGB32:
        stride = (data->info.format & HAL_FORMAT_ALPHA) != 0 ? data->info.width * 4 : data->info.width * 3;
        break;
    case HAL_FORMAT_GREY4:
        stride = (data->info.format & HAL_FORMAT_ALPHA) != 0 ? data->info.width : (data->info.width + 1) >> 1;
        break;
    case HAL_FORMAT_GREY8:
        stride = data->info.width;
        break;
    default:
        stride = 0;
        break;
    }
    stride *= strip_height;

    mat.flags = HAL_MATERIAL_TEXTURED;
    mat.ambient = 0.2f;
    mat.diffuse = 1.0f;
    mat.specular = 0.0f;
    mat.spec_exponent = 1;
    data->info.format |= format_flags;
    for (i = 0; i < count; i++) {
        sprintf(mat.name, "%s_%d", mat_prefix, i);
        /* note: nothing checks that the image's own name has room for the new one */
        strcpy(data->info.name, mat.name);
        *ids = hal_CreateMaterial(&mat, &data->info, false);
        data->info.data[0] = (char *)data->info.data[0] + stride;
        ids++;
    }
    gsys_free(data);
}
