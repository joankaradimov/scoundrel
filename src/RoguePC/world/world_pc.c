#include "rs3d_decls.h"

/* world_pc.c: the terrain's textures. As a level's height map is loaded, it creates a HAL material for each
   64 x 64 texture of the level that is in use and puts the material's id into the entries of the texture
   cache (world_hmap.tcache) that name the texture. */

#ifndef HAL_MATERR
#define HAL_MATERR 0xffff
#endif
#ifndef HAL_FORMAT_PAL4
#define HAL_FORMAT_PAL4 0
#endif
#ifndef MAX_WORLD_TEXTURES
#define MAX_WORLD_TEXTURES 300
#endif
#ifndef WORLD_TEXTURE_SIZE
#define WORLD_TEXTURE_SIZE 64 /* texels on a side */
#endif
#ifndef TCACHE_TEXTURE_MASK
#define TCACHE_TEXTURE_MASK 0x3fff /* the texture's number in the first word of an entry */
#endif

/* Returns the material of terrain texture num, an index into texts. mat_ids holds the material ids of
   the textures made so far and HAL_MATERR for the others: for one of those the material is created
   first, under the name "pcworld<num>", and its id is stored. Asserts that this succeeded. */
ushort __cdecl world_pc_GetTextureMaterial(world_pc_text *texts, ushort *mat_ids, int num)
{
    hal_tex_info tex_info;
    hal_material_desc mat_desc;

    if (mat_ids[num] == HAL_MATERR) {
        texts += num;
        sprintf(mat_desc.name, "pcworld%d", num);
        tex_info.level = 1;
        tex_info.data[0] = texts->pixels;
        tex_info.width = tex_info.height = WORLD_TEXTURE_SIZE;
        tex_info.format = HAL_FORMAT_PAL4;
        tex_info.data[8] = texts->palette;
        tex_info.name = mat_desc.name;
        mat_ids[num] = hal_CreateMaterial(&mat_desc, &tex_info, true);
        if (mat_ids[num] == HAL_MATERR) {
            _assert("mat_ids[num]!=0xFFFF", "D:\\Scoundrel\\Code\\RoguePC\\src\\world\\world_pc.c", 53);
        }
    }
    return mat_ids[num];
}

/* Loads the terrain textures of resource res_name, creates a material for each one in use and stores
   its id in the second word of the entries that name it in their first: the first tex_count entries
   of hmap->tcache and the frames of the animated textures, of which this build has none
   (world_water_InitTexAnims leaves their table empty). Textures no entry names get no material.
   note: a texture number of MAX_WORLD_TEXTURES or more would reach past mat_ids; nothing tests it. */
void __cdecl world_pc_LoadTextures(struct world_hmap *hmap, uint tex_count, char *res_name)
{
    uint num_frames;
    world_pc_text *buffer;
    int handle;
    uint j;
    uint i;
    ushort *mat_ids;
    ushort *frames;
    uint size;

    mat_ids = gsys_malloc(MAX_WORLD_TEXTURES * sizeof(ushort), 0);
    if (mat_ids == NULL) {
        _assert("mat_ids != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\world\\world_pc.c", 69);
    }
    for (i = 0; i < MAX_WORLD_TEXTURES; i++) {
        mat_ids[i] = HAL_MATERR;
    }

    size = gsys_GetResourceLength(game_resource_file, res_name);
    buffer = gsys_malloc(size, 0);
    if (buffer == NULL) {
        _assert("buffer!=NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\world\\world_pc.c", 77);
    }
    handle = gsys_LoadResource(game_thread_id, NULL, game_resource_file, res_name, 0);
    gsys_GetData(game_thread_id, NULL, handle, 0, size, buffer);
    gsys_UnloadResource(game_thread_id, handle);

    for (i = 0; i < tex_count; i++) {
        hmap->tcache[i * 2 | 1] =
            world_pc_GetTextureMaterial(buffer, mat_ids, hmap->tcache[i * 2] & TCACHE_TEXTURE_MASK);
    }
    for (i = 0; (num_frames = world_water_GetTexAnimFrames(i, &frames)) > 0; i++) {
        for (j = 0; j < num_frames; j++) {
            frames[j * 2 | 1] =
                world_pc_GetTextureMaterial(buffer, mat_ids, frames[j * 2] & TCACHE_TEXTURE_MASK);
        }
    }
    gsys_free(buffer);
    gsys_free(mat_ids);
}
