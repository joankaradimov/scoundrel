#include "rs3d_decls.h"

/* explosions.c: the sprites of explosions, of ion explosions and of puffs of smoke, each an object of its
   own that plays its animation or fades and then deletes itself; vehicles, weapons and other effects create
   them. It also loads their images and sets the colors of the level's dust and water
   (explosions_dust_colors, explosions_water_colors), which other effects take for what they throw up from
   the ground. */

#ifndef NODE_NIL
#define NODE_NIL 0xffff
#endif
#ifndef OBJ_UMEM_SMALL
#define OBJ_UMEM_SMALL 0x1
#endif

/* the messages the handlers answer */
#ifndef MSG_NEW
#define MSG_NEW 1
#endif
#ifndef MSG_UPDATE
#define MSG_UPDATE 3
#endif
#ifndef MSG_DRAW
#define MSG_DRAW 4
#endif

/* An index into group_ids: effects, static objects and wrecks, which GameLoop_Run sends MSG_UPDATE and
   MSG_DRAW. */
#ifndef GROUP_EFFECTS
#define GROUP_EFFECTS 10
#endif

/* sfx_sprite.flags, as hal_dl_CompileBillboards and hal_dl_AddBillboard read them */
#ifndef SFX_SPRITE_TRANSPARENT
#define SFX_SPRITE_TRANSPARENT 0x100
#endif
#ifndef SFX_SPRITE_COLORED
#define SFX_SPRITE_COLORED 0x200
#endif
#ifndef SFX_SPRITE_QUARTER_TURN
#define SFX_SPRITE_QUARTER_TURN 0x400
#endif
#ifndef SFX_SPRITE_FLIP_U
#define SFX_SPRITE_FLIP_U 0x800
#endif
#ifndef SFX_SPRITE_FLIP_V
#define SFX_SPRITE_FLIP_V 0x1000
#endif

/* EXPLOSION_NEW_MSG.mode: which images an ion explosion shows, and how it runs */
#ifndef ION_EXPLOSION_SLOW
#define ION_EXPLOSION_SLOW 0
#endif
#ifndef ION_EXPLOSION_FAST
#define ION_EXPLOSION_FAST 1
#endif

#ifndef EXPLOSION_FRAMES
#define EXPLOSION_FRAMES 20
#endif

/* Creates an explosion sprite at pos, 0.625 to 0.875 wide and high, at random. pos is copied before
   the call returns. */
void __cdecl explosions_CreateDefaultExplosion(hal_vec3 *pos)
{
    ushort tmp_id;
    EXPLOSION_NEW_MSG msg;

    msg.pos = pos;
    msg.size = 1.0f;
    tmp_id = message_CreateObject(explosions_ExplosionHandler, &msg, OBJ_UMEM_SMALL, 10);
    if (tmp_id == NODE_NIL) {
        _assert("tmp_id != NODE_NIL", "D:\\Scoundrel\\Code\\RoguePC\\src\\weapons\\explosions.c", 473);
    }
}

/* Message handler of an explosion sprite. MSG_NEW (data: EXPLOSION_NEW_MSG, of which it reads pos
   and size) makes it 0.625 to 0.875 of the size wide and high, at random. MSG_UPDATE (data: the
   seconds passed, a float) plays 20 frames a second and deletes the object after the last one.
   MSG_DRAW (data: DRAW_MSG) links the sprite into the view's sprite list if it can be seen.
   Returns 1 always. */
int __cdecl explosions_ExplosionHandler(message_obj *obj, ushort msg, void *data)
{
    EXPLOSION_VARS *vars;
    EXPLOSION_NEW_MSG *new_msg;
    float *dt;
    DRAW_MSG *draw;
    float size;

    vars = obj->data;
    switch (msg) {
    case MSG_NEW:
        new_msg = data;
        vars->sprite.flags = SFX_SPRITE_TRANSPARENT;
        vars->sprite.flags |= rand() & (SFX_SPRITE_QUARTER_TURN | SFX_SPRITE_FLIP_U | SFX_SPRITE_FLIP_V);
        size = (rand() & 0xff) / 255.0f;
        size += 2.5f;
        size = 0.25f * new_msg->size * size;
        vars->sprite.width = vars->sprite.height = size;
        vars->pos = *new_msg->pos;
        vars->frame = 0.0f;
        message_JoinGroup(group_ids[GROUP_EFFECTS], obj);
        break;

    case MSG_UPDATE:
        dt = data;
        vars->frame += *dt * 20.0f;
        if ((int)vars->frame >= EXPLOSION_FRAMES) {
            message_DeleteObject(obj->id);
            return 1;
        }
        break;

    case MSG_DRAW:
        draw = data;
        if (hal_IsSphereVisible(draw->view, NULL, &vars->pos, 1.0f, NULL)) {
            vars->sprite.material = explosions_explo_tex[(int)vars->frame];
            /* in the second half of each frame but the last, the image of the other list */
            if ((int)vars->frame < EXPLOSION_FRAMES - 1 &&
                vars->frame - (int)vars->frame > 0.5f) {
                vars->sprite.material = explosions_explh_tex[(int)vars->frame];
            }
            vars->sprite.pos[0] = (short)((vars->pos.x - draw->camera.pos.x) * 256.0f);
            vars->sprite.pos[1] = (short)((vars->pos.y - draw->camera.pos.y) * 256.0f);
            vars->sprite.pos[2] = (short)((vars->pos.z - draw->camera.pos.z) * 256.0f);
            vars->sprite.next = draw->sprites->list.sprite;
            if (vars->sprite.next != NULL) {
                vars->sprite.next->prev = &vars->sprite;
            }
            vars->sprite.prev = NULL;
            draw->sprites->list.sprite = &vars->sprite;
        }
        break;
    }
    return 1;
}

/* Creates an explosion sprite at pos, 0.625 to 0.875 of size wide and high, at random. pos is
   copied before the call returns. */
void __cdecl explosions_CreateExplosion(hal_vec3 *pos, float size)
{
    ushort tmp_id;
    EXPLOSION_NEW_MSG msg;

    msg.pos = pos;
    msg.size = size;
    msg.end_size = size; /* note: explosions_ExplosionHandler does not read it */
    tmp_id = message_CreateObject(explosions_ExplosionHandler, &msg, OBJ_UMEM_SMALL, 10);
    if (tmp_id == NODE_NIL) {
        _assert("tmp_id != NODE_NIL", "D:\\Scoundrel\\Code\\RoguePC\\src\\weapons\\explosions.c", 488);
    }
}

/* Creates a white ion explosion of the slow kind at pos, which is copied before the call returns.
   The message's start and end sizes are 0.4 and 0.85 of size. */
void __cdecl explosions_CreateIonExplosion(hal_vec3 *pos, float size)
{
    ushort tmp_id;
    EXPLOSION_NEW_MSG msg;

    msg.pos = pos;
    msg.size = size * 0.4f;
    msg.end_size = size * 0.85f;
    msg.mode = ION_EXPLOSION_SLOW;
    msg.color = NULL;
    tmp_id = message_CreateObject(explosions_IonExplosionHandler, &msg, OBJ_UMEM_SMALL, 10);
    if (tmp_id == NODE_NIL) {
        _assert("tmp_id != NODE_NIL", "D:\\Scoundrel\\Code\\RoguePC\\src\\weapons\\explosions.c", 504);
    }
}

/* Message handler of an ion explosion. MSG_NEW (data: EXPLOSION_NEW_MSG) starts it at 0.625 to
   0.875 of the message's size, at random, in the message's color or in white where that is NULL.
   MSG_UPDATE (data: the seconds passed, a float) changes the size at a steady rate and deletes the
   object at the end: the fast kind reaches 0.875 of end_size in half a second and fades all the
   while; the slow kind takes a second for that, and fades in its second half. MSG_DRAW (data:
   DRAW_MSG) links the sprite into the view's sprite list if it can be seen. Returns 1 always. */
int __cdecl explosions_IonExplosionHandler(message_obj *obj, ushort msg, void *data)
{
    EXPLOSION_VARS *vars;
    EXPLOSION_NEW_MSG *new_msg;
    float *dt;
    DRAW_MSG *draw;

    vars = obj->data;
    switch (msg) {
    case MSG_NEW:
        new_msg = data;
        vars->sprite.flags = SFX_SPRITE_TRANSPARENT | SFX_SPRITE_COLORED;
        vars->sprite.flags |= rand() & (SFX_SPRITE_QUARTER_TURN | SFX_SPRITE_FLIP_U | SFX_SPRITE_FLIP_V);
        vars->sprite.rgba.r = vars->sprite.rgba.g = vars->sprite.rgba.b = 0xff;
        vars->sprite.rgba.a = 0xff;
        vars->alpha = 255.0f;
        vars->mode = new_msg->mode;
        switch (vars->mode) {
        default:
            vars->sprite.material = explosions_iexplo_tx[0];
            break;
        case ION_EXPLOSION_FAST:
            vars->sprite.material = explosions_iexpl2_tx[0];
            break;
        }
        vars->size = (float)((fabs(((rand() & 0x7f) - 64.0f) / 256.0f) + 0.625) * new_msg->size);
        vars->size_range = 0.875f * new_msg->end_size - vars->size;
        vars->sprite.width = vars->sprite.height = vars->size;
        if (new_msg->color != NULL) {
            vars->sprite.rgba.r = new_msg->color[0];
            vars->sprite.rgba.g = new_msg->color[1];
            vars->sprite.rgba.b = new_msg->color[2];
        }
        vars->pos = *new_msg->pos;
        vars->frame = 0.0f;
        vars->age = 0.0f;
        message_JoinGroup(group_ids[GROUP_EFFECTS], obj);
        break;

    case MSG_UPDATE:
        dt = data;
        vars->age += *dt;
        switch (vars->mode) {
        default:
            vars->frame += *dt * 20.0f;
            vars->size += vars->size_range * *dt;
            vars->sprite.width = vars->sprite.height = vars->size;
            if (vars->age >= 0.5f) {
                vars->alpha -= 512.0f * *dt;
                if (vars->alpha > 0.0f) {
                    vars->sprite.rgba.a = (uchar)vars->alpha;
                } else {
                    message_DeleteObject(obj->id);
                    return 1;
                }
            }
            break;
        case ION_EXPLOSION_FAST:
            vars->frame = vars->age * 8.0f * 2.0f;
            vars->alpha = 255.0f - vars->age * 255.0f * 2.0f;
            vars->size += vars->size_range * *dt * 2.0f;
            vars->sprite.width = vars->sprite.height = vars->size;
            if (vars->age <= 0.5f) {
                vars->sprite.rgba.a = (uchar)vars->alpha;
            } else {
                message_DeleteObject(obj->id);
                return 1;
            }
            break;
        }
        break;

    case MSG_DRAW:
        draw = data;
        if (hal_IsSphereVisible(draw->view, NULL, &vars->pos, 1.0f, NULL)) {
            switch (vars->mode) {
            default:
                vars->sprite.material = explosions_iexplo_tx[(int)vars->frame % 6];
                break;
            case ION_EXPLOSION_FAST:
                vars->sprite.material = explosions_iexpl2_tx[(int)vars->frame % 8];
                break;
            }
            vars->sprite.pos[0] = (short)((vars->pos.x - draw->camera.pos.x) * 256.0f);
            vars->sprite.pos[1] = (short)((vars->pos.y - draw->camera.pos.y) * 256.0f);
            vars->sprite.pos[2] = (short)((vars->pos.z - draw->camera.pos.z) * 256.0f);
            vars->sprite.next = draw->sprites->list.sprite;
            if (vars->sprite.next != NULL) {
                vars->sprite.next->prev = &vars->sprite;
            }
            vars->sprite.prev = NULL;
            draw->sprites->list.sprite = &vars->sprite;
        }
        break;
    }
    return 1;
}

/* Creates an ion explosion of the fast kind at pos, with the message's start and end sizes as
   given. color points to the red, green and blue that tint it, or is NULL for white. pos and color
   are read before the call returns. */
void __cdecl explosions_CreateColoredIonExplosion(hal_vec3 *pos, float size, float end_size, uchar *color)
{
    ushort tmp_id;
    EXPLOSION_NEW_MSG msg;

    msg.pos = pos;
    msg.size = size;
    msg.end_size = end_size;
    msg.mode = ION_EXPLOSION_FAST;
    msg.color = color;
    tmp_id = message_CreateObject(explosions_IonExplosionHandler, &msg, OBJ_UMEM_SMALL, 10);
    if (tmp_id == NODE_NIL) {
        _assert("tmp_id != NODE_NIL", "D:\\Scoundrel\\Code\\RoguePC\\src\\weapons\\explosions.c", 520);
    }
}

/* Creates a puff of smoke at pos, 0.625 to 0.875 of size wide and high at first, at random. color
   points to its red, green, blue and first alpha, and must not be NULL. pos and color are read
   before the call returns. */
void __cdecl explosions_CreateSmokeExplosion(hal_vec3 *pos, float size, hal_rgba *color)
{
    ushort tmp_id;
    SMOKE_NEW_MSG msg;

    msg.pos = pos;
    msg.size = size;
    msg.color = color;
    tmp_id = message_CreateObject(explosions_SmokeExplosionHandler, &msg, OBJ_UMEM_SMALL, 10);
    if (tmp_id == NODE_NIL) {
        _assert("tmp_id != NODE_NIL", "D:\\Scoundrel\\Code\\RoguePC\\src\\weapons\\explosions.c", 534);
    }
}

/* Message handler of a puff of smoke. MSG_NEW (data: SMOKE_NEW_MSG) makes it 0.625 to 0.875 of the
   size wide and high, at random. MSG_UPDATE (data: the seconds passed, a float) enlarges it, moves
   it up by one unit a second, lowers its alpha by 512 a second and deletes the object once that is
   used up. MSG_DRAW (data: DRAW_MSG) links the sprite into the view's sprite list if it can be
   seen. Returns 1 always. */
int __cdecl explosions_SmokeExplosionHandler(message_obj *obj, ushort msg, void *data)
{
    EXPLOSION_VARS *vars;
    SMOKE_NEW_MSG *new_msg;
    float *dt;
    DRAW_MSG *draw;
    float size;

    vars = obj->data;
    switch (msg) {
    case MSG_NEW:
        new_msg = data;
        vars->sprite.flags = SFX_SPRITE_TRANSPARENT | SFX_SPRITE_COLORED;
        vars->sprite.flags |= rand() & (SFX_SPRITE_QUARTER_TURN | SFX_SPRITE_FLIP_U | SFX_SPRITE_FLIP_V);
        vars->sprite.angle = 0.0f;
        vars->sprite.rgba.r = new_msg->color->r;
        vars->sprite.rgba.g = new_msg->color->g;
        vars->sprite.rgba.b = new_msg->color->b;
        vars->alpha = new_msg->color->a;
        vars->sprite.rgba.a = (uchar)vars->alpha;
        vars->sprite.material = explosions_sexplo_tx;
        size = (rand() & 0xff) / 255.0f;
        size += 2.5f;
        size = 0.25f * new_msg->size * size;
        vars->sprite.width = vars->sprite.height = size;
        vars->pos = *new_msg->pos;
        vars->frame = 0.0f;
        vars->age = 0.0f;
        message_JoinGroup(group_ids[GROUP_EFFECTS], obj);
        break;

    case MSG_UPDATE:
        dt = data;
        vars->age += *dt;
        vars->alpha -= 512.0f * *dt;
        /* by a tenth in 1/30 second; in the original at each update, however long that took */
        vars->sprite.width *= frame_time_Keep(1.1f, *dt);
        vars->sprite.height *= frame_time_Keep(1.1f, *dt);
        vars->pos.y -= 1.0f * *dt;
        if (vars->alpha > 0.0f) {
            vars->sprite.rgba.a = (uchar)vars->alpha;
        } else {
            message_DeleteObject(obj->id);
            return 1;
        }
        break;

    case MSG_DRAW:
        draw = data;
        if (hal_IsSphereVisible(draw->view, NULL, &vars->pos, 1.0f, NULL)) {
            vars->sprite.pos[0] = (short)((vars->pos.x - draw->camera.pos.x) * 256.0f);
            vars->sprite.pos[1] = (short)((vars->pos.y - draw->camera.pos.y) * 256.0f);
            vars->sprite.pos[2] = (short)((vars->pos.z - draw->camera.pos.z) * 256.0f);
            vars->sprite.next = draw->sprites->list.sprite;
            if (vars->sprite.next != NULL) {
                vars->sprite.next->prev = &vars->sprite;
            }
            vars->sprite.prev = NULL;
            draw->sprites->list.sprite = &vars->sprite;
        }
        break;
    }
    return 1;
}

/* Loads the images of the explosions, the ion explosions and the smoke, and fills
   explosions_dust_colors and explosions_water_colors, each with one color of the palette smkexp_PAL
   that game_level picks, at 16 falling alphas. game_level has to be set before the call. */
void __cdecl explosions_LoadTextures(void)
{
    hal_rgba *smkexplo_pal;
    int i;

    hal_helper_LoadMaterialList("explo2_IMGS", "explo_tex", explosions_explo_tex, 0, 0);
    hal_helper_LoadMaterialList("explo2hi_IMGS", "explh_tex", explosions_explh_tex, 0, 0);
    hal_helper_LoadMaterialList("ionexp_IMGS", "iexplo_tx", explosions_iexplo_tx, 0, 0);
    hal_helper_LoadMaterialList("ionex2_IMGS", "iexpl2_tx", explosions_iexpl2_tx, 0, 0);
    hal_helper_LoadMaterialList("smkexp_IMGS", "sexplo_tx", &explosions_sexplo_tx, 0, 0);

    smkexplo_pal = data_LoadResource("smkexp_PAL");
    if (smkexplo_pal == NULL) {
        _assert("smkexplo_pal != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\weapons\\explosions.c", 567);
    }
    for (i = 0; i < 16; i++) {
        explosions_dust_colors[i].r = smkexplo_pal[game_level].r;
        explosions_dust_colors[i].g = smkexplo_pal[game_level].g;
        explosions_dust_colors[i].b = smkexplo_pal[game_level].b;
        explosions_dust_colors[i].a = (uchar)(255 - i * 16);
        /* the water's colors start at the palette's entry 32 */
        explosions_water_colors[i].r = smkexplo_pal[game_level + 32].r;
        explosions_water_colors[i].g = smkexplo_pal[game_level + 32].g;
        explosions_water_colors[i].b = smkexplo_pal[game_level + 32].b;
        explosions_water_colors[i].a = (uchar)(255 - i * 16);
    }
    gsys_free(smkexplo_pal);
}
