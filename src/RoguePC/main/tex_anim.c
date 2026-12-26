#include "rs3d_decls.h"

/* tex_anim.c: textures that move, in two ways. A texture animation loads a list of images for a material,
   converted to the format of its texture, and uploads the next one as its time comes; the troopers, the
   water spray, the train's hatch and the pilot in the hangar have one. A palette cycle rotates a range of a
   material's palette instead, which the World Devastator's vacuum uses. Each kind has a table, tanim_tab and
   tanim_palette_cycles, and an update function that a level calls in each frame; the cut scenes and the
   hangar run the texture animations alone. Both keep speeds and positions in 256ths of a frame or an entry. */

#ifndef TANIM_RUNNING
#define TANIM_RUNNING 0x4000
#endif
#ifndef TANIM_USED
#define TANIM_USED 0x8000
#endif
#ifndef TEX_ANIM_ERROR
#define TEX_ANIM_ERROR 0xffff
#endif
#ifndef TANIM_MAX_PALETTE_CYCLES
#define TANIM_MAX_PALETTE_CYCLES 8
#endif
#ifndef TANIM_CYCLE_FORWARD
#define TANIM_CYCLE_FORWARD 0x1
#endif
#ifndef HAL_MATERR
#define HAL_MATERR 0xffff
#endif
#ifndef HAL_NO_PALETTE
#define HAL_NO_PALETTE 0xffff
#endif

/* Allocates the table of count texture animations and marks each slot free. */
void __cdecl tex_anim_Init(int count)
{
    int i;

    tanim_count = count;
    /* note: 28 bytes a slot, where a slot takes 16 */
    tanim_tab = gsys_malloc(count * 28, 0);
    if (tanim_tab == NULL) {
        _assert("tanim_tab != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\tex_anim.c", 45);
    }
    for (i = 0; i < count; i++) {
        tanim_tab[i].flags = 0;
    }
}

/* Frees the frames of every used slot, then the table. */
void __cdecl tex_anim_Exit(void)
{
    int i;

    for (i = 0; i < tanim_count; i++) {
        if (tanim_tab[i].flags & TANIM_USED) {
            gsys_free(tanim_tab[i].buf);
        }
    }
    gsys_free(tanim_tab);
}

/* Runs animation id at speed frames a second. flags is stored with the slot's own flags, and nothing
   reads what it adds to them. Does nothing for an id past the table, such as the 0xffff of a failed
   tex_anim_Load. */
void __cdecl tex_anim_Start(ushort id, float speed, ushort flags)
{
    if (id < tanim_count) {
        tanim_tab[id].speed = (uint)(speed * 256.0f);
        tanim_tab[id].flags = flags | TANIM_USED | TANIM_RUNNING;
    }
}

/* Sets an animation's speed, in frames a second. Does nothing for an id past the table. */
void __cdecl tex_anim_SetSpeed(ushort id, float speed)
{
    if (id < tanim_count) {
        tanim_tab[id].speed = (uint)(speed * 256.0f);
    }
}

/* Returns the number of the frame an animation is at. The id is not checked. */
uint __cdecl tex_anim_GetFrame(ushort id)
{
    return (tanim_tab[id].frame_pos >> 8) % tanim_tab[id].num_frames;
}

/* Advances every running animation by dt seconds and uploads its frame to its material when the frame
   has changed. */
void __cdecl tex_anim_Update(float dt)
{
    tex_anim *anim;
    ushort frame;
    int n;

    n = tanim_count;
    for (anim = tanim_tab; n > 0; anim++) {
        if (anim->flags & TANIM_RUNNING) {
            frame = (ushort)(anim->frame_pos >> 8);
            anim->frame_pos += frame_time_Whole((float)anim->speed, dt); /* the original drops the fraction in each frame */
            if (frame != anim->frame_pos >> 8) {
                frame = (ushort)((anim->frame_pos >> 8) % anim->num_frames);
                /* the converted frames follow the record */
                hal_SetTexAnimFrame(anim->buf, (uchar *)(anim->buf + 1) + anim->buf->size * frame);
            }
        }
        n--;
    }
}

/* Loads the frames of resource res_name, converts them to the texture format of material mat_name and
   keeps them in the first free slot, stopped at frame 0. Returns the slot, or 0xffff when there is no
   such material, it has no texture, or no slot is free. */
ushort __cdecl tex_anim_Load(char *mat_name, char *res_name)
{
    hal_texanim_info info;
    tex_anim *ta;
    hal_helper_image *data;
    hal_helper_image *rec;
    void *dst;
    uint length;
    int handle;
    ushort material;
    ushort slot;
    int i;

    material = hal_FindMaterial(mat_name);
    if (material == HAL_MATERR) {
        return TEX_ANIM_ERROR;
    }
    if (!hal_GetTexAnimInfo(material, &info)) {
        return TEX_ANIM_ERROR;
    }
    for (slot = 0; slot < tanim_count; slot++) {
        if ((tanim_tab[slot].flags & TANIM_USED) == 0) {
            break;
        }
    }
    if (slot >= tanim_count) {
        return TEX_ANIM_ERROR;
    }

    ta = &tanim_tab[slot];
    ta->flags = TANIM_USED;
    ta->speed = 0;
    ta->frame_pos = 0;

    length = gsys_GetResourceLength(game_resource_file, res_name);
    data = gsys_malloc(length, 0);
    if (data == NULL) {
        _assert("data != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\tex_anim.c", 147);
    }
    length = gsys_GetResourceDataLength(game_resource_file, res_name);
    handle = gsys_LoadResource(game_thread_id, NULL, game_resource_file, res_name, 0);
    gsys_GetData(game_thread_id, NULL, handle, 0, length, data);
    gsys_UnloadResource(game_thread_id, handle);

    /* each record is its size, the size field left out, then the image, padded to 4 bytes */
    rec = data;
    for (ta->num_frames = 0; (uint)data + length - (uint)rec > 16; ta->num_frames++) {
        rec = (hal_helper_image *)(((uint)rec + rec->size + 7) & ~3u);
    }

    ta->buf = gsys_malloc(ta->num_frames * info.size + sizeof(hal_texanim_info), 0);
    if (ta->buf == NULL) {
        _assert("ta->buf != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\tex_anim.c", 164);
    }
    gsys_memcpy(ta->buf, &info, sizeof(hal_texanim_info));

    rec = data;
    for (i = 0; i < ta->num_frames; i++) {
        hal_helper_RelocateTexInfo(&rec->info, (int)&rec->info);
        dst = (uchar *)(ta->buf + 1) + info.size * i;
        hal_ConvertTexAnimFrame(ta->buf, &dst, rec->info.data, rec->info.data[8]);
        rec = (hal_helper_image *)(((uint)rec + rec->size + 7) & ~3u);
    }
    gsys_free(data);
    return slot;
}

/* Marks the 8 palette-cycle slots free. */
void __cdecl tex_anim_ClearPaletteCycles(void)
{
    int i;

    for (i = 0; i < TANIM_MAX_PALETTE_CYCLES; i++) {
        tanim_palette_cycles[i].flags = 0;
    }
}

/* Rotates count entries, from first on, of the palette of material mat_name, by speed entries a second,
   in steps of 1 when flags has bit 0 and of -1 otherwise. Takes the first free slot and returns its
   index, or 0xffff when none is free or the material or its palette is missing. flags must not be 0:
   that marks the slot free. */
ushort __cdecl tex_anim_AddPaletteCycle(char *mat_name, uchar first, uchar count, float speed, ushort flags)
{
    tex_anim_palette_cycle *cycle;
    ushort id;
    int i;

    cycle = tanim_palette_cycles;
    for (i = 0; i < TANIM_MAX_PALETTE_CYCLES; i++) {
        if (cycle->flags == 0) {
            id = hal_FindMaterial(mat_name);
            if (id != HAL_MATERR) {
                id = hal_GetTexturePalette(id);
                if (id != HAL_NO_PALETTE) {
                    cycle->palette = id;
                    cycle->first = first;
                    cycle->count = count;
                    cycle->speed = (ushort)(int)(speed * 256.0f);
                    cycle->phase = 0;
                    cycle->flags = flags;
                    return (ushort)i;
                }
            }
        }
        cycle++;
    }
    return TEX_ANIM_ERROR;
}

/* Advances every palette cycle in use by dt seconds and rotates its palette entries by one for each
   whole step (0x100 of phase) passed. */
void __cdecl tex_anim_UpdatePaletteCycles(float dt)
{
    tex_anim_palette_cycle *cycle;
    int i;

    cycle = tanim_palette_cycles;
    for (i = 0; i < TANIM_MAX_PALETTE_CYCLES; i++) {
        if (cycle->flags != 0) {
            cycle->phase = (ushort)(cycle->phase + frame_time_Whole(cycle->speed, dt)); /* as in tex_anim_Update */
            while (cycle->phase & 0xff00) {
                cycle->phase -= 0x100;
                hal_CyclePalette(cycle->palette, cycle->first, cycle->count,
                                 (cycle->flags & TANIM_CYCLE_FORWARD) ? 1 : -1);
            }
        }
        cycle++;
    }
}
