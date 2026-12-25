#include "rs3d_decls.h"

/* sfx_jens.c: special effects of hits, damage and water: smoke, fire, sparks, ion hits, bomb blasts,
   flashes, water columns and splashes, wakes and spray. Most are particle emitters or objects that end by
   themselves once they are created. sfx_jens_CreateHitEffect and sfx_jens_CreateLaserHit choose the effect
   by the weapon and by the ground that is hit, and further functions find points and directions for effects
   on an object's model box or by the camera. On level 13, Sullust, shots of the player throw up reddish
   blobs from the liquid in place of water, and sfx_jens_UpdateBlobBursts, which the power generators call,
   makes bursts of them near the camera. */

#ifndef NODE_NIL
#define NODE_NIL 0xffff
#endif
#ifndef HAL_MATERR
#define HAL_MATERR 0xffff
#endif
#ifndef TEX_ANIM_ERROR
#define TEX_ANIM_ERROR 0xffff
#endif
#ifndef OBJ_UMEM_SMALL
#define OBJ_UMEM_SMALL 0x1
#endif

#ifndef MSG_NEW
#define MSG_NEW 1
#endif
#ifndef MSG_DELETE
#define MSG_DELETE 2
#endif
#ifndef MSG_UPDATE
#define MSG_UPDATE 3 /* data: the time step in seconds, a float */
#endif
#ifndef MSG_DRAW
#define MSG_DRAW 4
#endif
#ifndef GROUP_EFFECTS
#define GROUP_EFFECTS 10
#endif

#ifndef HAL_MATERIAL_TEXTURED
#define HAL_MATERIAL_TEXTURED 0x1
#endif
#ifndef HAL_MESH_NO_FOG
#define HAL_MESH_NO_FOG 0x10000
#endif
#ifndef HAL_MESH_DITHER_SHIFT
#define HAL_MESH_DITHER_SHIFT 22 /* an index into hal_dither_modes; 0 takes the mode of the game */
#endif

#ifndef OBJ_UMEM_LARGE
#define OBJ_UMEM_LARGE 0x2
#endif
#ifndef OBJ_UMEM_OWN
#define OBJ_UMEM_OWN 0x4
#endif
#ifndef OBJ_UMEM_SMALL_SIZE
#define OBJ_UMEM_SMALL_SIZE 128
#endif

/* DAMAGE_MSG.Weapon */
#ifndef WEAPON_BOMB
#define WEAPON_BOMB 8
#endif
#ifndef WEAPON_TIE_BOMB
#define WEAPON_TIE_BOMB 9
#endif
#ifndef WEAPON_MISSILE
#define WEAPON_MISSILE 10
#endif
#ifndef WEAPON_ENEMY_MISSILE
#define WEAPON_ENEMY_MISSILE 11
#endif
#ifndef WEAPON_ION
#define WEAPON_ION 12
#endif
#ifndef WEAPON_TORPEDO
#define WEAPON_TORPEDO 13
#endif
#ifndef WEAPON_CLUSTER_MISSILE
#define WEAPON_CLUSTER_MISSILE 14
#endif
#ifndef L3D_CAT_TYPE_POINT
#define L3D_CAT_TYPE_POINT 2
#endif
#ifndef HAL_MESH_BILLBOARDS
#define HAL_MESH_BILLBOARDS 0x40000000
#endif
#ifndef SFX_SPRITE_TRANSPARENT
#define SFX_SPRITE_TRANSPARENT 0x100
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
#ifndef SHOCK_BIG
#define SHOCK_BIG 1
#endif
#ifndef SHOCK_ION_EXPLOSION
#define SHOCK_ION_EXPLOSION 3
#endif
#ifndef DLIGHT_RAMP
#define DLIGHT_RAMP 0x100
#endif
#ifndef DLIGHT_RAMP_ONCE
#define DLIGHT_RAMP_ONCE 0x200
#endif
#ifndef ION_SPARK_FRAMES
#define ION_SPARK_FRAMES 8 /* the length of explosions_iexpl2_tx */
#endif
#ifndef MIN_SPRITE_SIZE
#define MIN_SPRITE_SIZE 0.001f
#endif

/* A random number from -range up to, but not including, range. */
#ifndef RANDOM_SPREAD
#define RANDOM_SPREAD(range) (((rand() & 0x7f) - 64.0f) / (64.0f / (range)))
#endif

/* hal_mesh.format of an effect's mesh: entry 4 of hal_dither_modes, and 4 in the field 0xe000000 */
#define EFFECT_MESH_FORMAT ((4 << HAL_MESH_DITHER_SHIFT) | 0x8000000)

#ifndef PARTICLE_TRANSPARENT
#define PARTICLE_TRANSPARENT 0x1
#endif
#ifndef PARTICLE_FOLLOW_DIR
#define PARTICLE_FOLLOW_DIR 0x2
#endif
#ifndef PARTICLE_RANDOM_FLIP
#define PARTICLE_RANDOM_FLIP 0x8
#endif
#ifndef PARTICLE_ANIM_ONCE
#define PARTICLE_ANIM_ONCE 0x10
#endif
#ifndef PARTICLE_RAMP_COLORS
#define PARTICLE_RAMP_COLORS 16 /* colors of one ramp in particle_colors */
#endif
#ifndef EXPLOSION_FRAMES
#define EXPLOSION_FRAMES 20
#endif

#ifndef SFX_SPRITE_ROTATED
#define SFX_SPRITE_ROTATED 0x1
#endif
#ifndef SFX_SPRITE_COLORED
#define SFX_SPRITE_COLORED 0x200
#endif
#ifndef SHADOW_TYPE_MARK
#define SHADOW_TYPE_MARK 12
#endif
#ifndef SHOCK_EXPLOSION
#define SHOCK_EXPLOSION 2
#endif
#ifndef SHOCK_COLLAPSE
#define SHOCK_COLLAPSE 0x8000
#endif

#ifndef PI
#define PI 3.1415927f
#endif
#ifndef DEG_PER_RAD
#define DEG_PER_RAD 57.29578f
#endif

/* the kinds of sfx_jens_WaterSprayHandler's objects */
#ifndef WATER_KIND_SPRAY
#define WATER_KIND_SPRAY 0 /* rides on a parent object */
#endif
#ifndef WATER_KIND_SPLASH
#define WATER_KIND_SPLASH 1 /* spreads and keeps its height */
#endif
#ifndef WATER_KIND_COLUMN
#define WATER_KIND_COLUMN 2 /* spreads, rises and falls, and makes a shock ring */
#endif
#ifndef WATER_KIND_COLORED
#define WATER_KIND_COLORED 3 /* spreads, rises and falls, in a color of the message */
#endif

#ifndef MAX_SPLASH_BLOBS
#define MAX_SPLASH_BLOBS 7
#endif
#ifndef LEVEL_GERRARD_V
#define LEVEL_GERRARD_V 4
#endif
#ifndef LEVEL_SULLUST
#define LEVEL_SULLUST 13
#endif

/* Sets the accelerations of the module's particle forces, loads the water spray's model, puts a new
   material made from the first image of "gnrc_stuff/wtrspray_ANM" in the place of the model's own,
   starts the animation of that material's texture, and sets sfx_water_loaded. */
void __cdecl sfx_jens_InitWaterSpray(void)
{
    ushort id;
    ushort newid;
    object_inst *inst;
    hal_material_desc desc;
    hal_helper_image *anim;

    sfx_scorch_time = 0.0f;
    sfx_drop_force.positional = 0;
    sfx_drop_force.accel.x = 0.0f;
    sfx_drop_force.accel.y = 2.0f;
    sfx_drop_force.accel.z = 0.0f;
    sfx_unused_force.positional = 0;
    sfx_unused_force.accel.x = 0.0f;
    sfx_unused_force.accel.y = 1.5f;
    sfx_unused_force.accel.z = 0.0f;
    sfx_spark_force.positional = 0;
    sfx_spark_force.accel.x = 0.0f;
    sfx_spark_force.accel.y = 0.5f;
    sfx_spark_force.accel.z = 0.0f;

    if (true) { /* note: the program tests the constant 1 here */
        object_LoadHMTAndHOB("gnrc_stuff/wtrspray", NULL, 0, 0);
        inst = object_CreateInstance("wtrspray");
        id = hal_FindMaterial("waterwhite_1");
        if (id == HAL_MATERR) {
            _assert("id != HAL_MATERR", "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\sfx_jens.c", 94);
        }
        hal_DeleteMaterial(id);

        anim = data_LoadResource("gnrc_stuff/wtrspray_ANM");
        desc.flags = HAL_MATERIAL_TEXTURED;
        desc.ambient = 1.0f;
        desc.diffuse = 1.0f;
        desc.specular = 0.0f;
        desc.spec_exponent = 1;
        strcpy(desc.name, "waterwhite_1");
        hal_helper_RelocateTexInfo(&anim->info, (int)&anim->info);
        newid = hal_CreateMaterial(&desc, &anim->info, false);
        if (newid == HAL_MATERR) {
            _assert("newid != HAL_MATERR", "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\sfx_jens.c",
                    107);
        }
        gsys_free(anim);
        object_ReplaceFaceMaterial(inst->parts[0].meshes->instance_of, id, newid);
        object_FreeInstance(inst);

        id = tex_anim_Load("waterwhite_1", "gnrc_stuff/wtrspray_ANM");
        if (id == TEX_ANIM_ERROR) {
            _assert("id != TEX_ANIM_ERROR", "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\sfx_jens.c",
                    116);
        }
        tex_anim_Start(id, 12.0f, 0);
        sfx_water_loaded = true;
    } else {
        sfx_water_loaded = false;
    }
    sfx_burst_time = 0.0f;
    sfx_wake_time = 0.0f;
}

/* Creates a water spray that rides on the object parent, which has to exist, and shows while it is
   over water. scale is the size of the model, copied before the call returns. Returns the spray's
   object id, or NODE_NIL when the spray's model is not loaded. */
ushort __cdecl sfx_jens_CreateWaterSpray(ushort parent, hal_vec3 *scale)
{
    WATER_NEW_MSG new_msg;

    if (sfx_water_loaded) {
        new_msg.parent = parent;
        new_msg.scale = scale;
        new_msg.kind = WATER_KIND_SPRAY;
        return message_CreateObject(sfx_jens_WaterSprayHandler, &new_msg, OBJ_UMEM_SMALL,
                                    (char)(message_GetObject(parent)->priority + 1));
    }
    return NODE_NIL;
}

/* Object handler of the water effects; MSG_NEW takes a WATER_NEW_MSG. A WATER_KIND_SPRAY stays at
   its parent's place on the ground, pulses in height, grows to its full height over water and sinks
   to nothing over land, and ends with its parent. The other kinds stay at a point, spread and fade
   out in 1 / rate seconds; a column's height rises and falls along a sine over that time. */
int __cdecl sfx_jens_WaterSprayHandler(message_obj *obj, ushort msg, void *data)
{
    WATER_VARS *water = obj->data;
    WATER_NEW_MSG *new_msg;
    DRAW_MSG *draw;
    float *time_step;
    float dt;
    float max_scale;
    ushort watched_id;
    hal_vec3 shock_pos;
    hal_vec3 draw_scale;

    switch (msg) {
    case MSG_NEW:
        new_msg = data;
        water->parent = new_msg->parent;
        water->scale = *new_msg->scale;
        max_scale = water->scale.x > water->scale.y ? water->scale.x : water->scale.y;
        if (water->scale.z > max_scale) {
            max_scale = water->scale.z;
        }
        water->kind = (uchar)new_msg->kind;
        switch (water->kind) {
        case WATER_KIND_SPRAY:
            water->inst.normal = object_CreateInstance("wtrspray");
            if (water->inst.normal == NULL) {
                _assert("water->inst.normal != NULL",
                        "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\sfx_jens.c", 224);
            }
            object_SetMeshFormat(water->inst.normal, NULL, EFFECT_MESH_FORMAT | HAL_MESH_NO_FOG, 0);
            water->common = *message_GetCommon(water->parent);
            water->common.pos.y =
                hmap_GetHeight(water->common.pos.x, water->common.pos.z, &hmap_reserved, NULL);
            water->common.vel.x = water->common.vel.y = water->common.vel.z = 0.0f;
            water->watch_group = message_CreateWatchGroup(NODE_NIL, water->parent);
            if (water->watch_group == NODE_NIL) {
                message_DeleteObject(obj->id);
                return 1;
            }
            water->radius = water->inst.normal->obj->radius * max_scale;
            water->state.spray.slow_phase = (float)fabs(((float)(rand() & 0x7f) - 64.0f) / 64.0f);
            water->state.spray.base_height = water->scale.y;
            water->state.spray.fast_phase = (float)fabs(((float)(rand() & 0x7f) - 64.0f) / 64.0f);
            water->flag.over_water = true;
            water->state.spray.strength = 1.0f;
            break;

        case WATER_KIND_SPLASH:
        case WATER_KIND_COLUMN:
        case WATER_KIND_COLORED:
            water->inst.simple = object_CreateInstanceCopy("wtrspray");
            if (water->inst.simple == NULL) {
                _assert("water->inst.simple != NULL",
                        "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\sfx_jens.c", 248);
            }
            object_SetMeshFormat(&water->inst.simple->inst, NULL, EFFECT_MESH_FORMAT | HAL_MESH_NO_FOG, 0);
            water->common.pos = *new_msg->pos;
            water->common.dir.x = 0.0f;
            water->common.dir.y = 0.0f;
            water->common.dir.z = 1.0f;
            water->common.down.x = 0.0f;
            water->common.down.y = 1.0f;
            water->common.down.z = 0.0f;
            water->common.vel.x = water->common.vel.y = water->common.vel.z = 0.0f;
            water->grow = new_msg->grow;
            water->rate = new_msg->rate;
            water->age = 0.0f;
            if (water->kind == WATER_KIND_COLORED) {
                water->rgba = *new_msg->rgba;
            } else {
                water->rgba.r = 0xff;
                water->rgba.g = 0xff;
                water->rgba.b = 0xff;
                water->rgba.a = 0xff;
            }
            object_TintInstance(&water->inst.simple->inst, &water->rgba);
            water->watch_group = NODE_NIL;
            water->radius = water->inst.simple->inst.obj->radius * max_scale;
            if (water->kind == WATER_KIND_COLUMN || water->kind == WATER_KIND_COLORED) {
                /* the height is that of a sine, from the angle that gives the first height to PI */
                water->state.column.height = new_msg->height;
                water->state.column.angle = hal_Asin(water->scale.y / water->state.column.height);
                water->state.column.angle_sweep = PI - water->state.column.angle;
                water->flag.shock_made = false;
                water->state.column.end_size = water->scale.x + water->grow;
            }
            break;
        }
        message_JoinGroup(group_ids[GROUP_EFFECTS], obj);
        break;

    case MSG_DELETE:
        if (water->watch_group != NODE_NIL) {
            message_FreeGroup(water->watch_group);
        }
        if (water->inst.normal != NULL) {
            switch (water->kind) {
            case WATER_KIND_SPRAY:
                object_FreeInstance(water->inst.normal);
                break;
            case WATER_KIND_SPLASH:
            case WATER_KIND_COLUMN:
            case WATER_KIND_COLORED:
                object_FreeInstance(&water->inst.simple->inst);
                break;
            }
        }
        break;

    case MSG_UPDATE:
        time_step = data;
        dt = *time_step;
        switch (water->kind) {
        case WATER_KIND_SPRAY:
            watched_id = message_GetWatchedObject(water->watch_group);
            if (watched_id != NODE_NIL) {
                water->common = *message_GetCommon(water->parent);
                water->common.dir.x = 0.0f;
                water->common.dir.y = 0.0f;
                water->common.dir.z = 1.0f;
                water->common.down.x = 0.0f;
                water->common.down.y = 1.0f;
                water->common.down.z = 0.0f;
                water->common.pos.y =
                    hmap_GetHeight(water->common.pos.x, water->common.pos.z, &hmap_reserved, NULL);
                water->flag.over_water =
                    hmap_IsLiquid(water->common.pos.x, water->common.pos.z, &hmap_reserved) != 0;
                if (!water->flag.over_water) {
                    water->state.spray.strength -= dt * 2.0f;
                    if (water->state.spray.strength <= 0.0f) {
                        water->state.spray.strength = 0.0f;
                    }
                } else {
                    water->state.spray.strength += dt;
                    if (water->state.spray.strength > 1.0f) {
                        water->state.spray.strength = 1.0f;
                    }
                }
                water->state.spray.slow_phase += dt;
                if (water->state.spray.slow_phase >= 1.0f) {
                    water->state.spray.slow_phase -= 1.0f;
                }
                water->state.spray.fast_phase += dt * 1.6f;
                if (water->state.spray.fast_phase >= 1.0f) {
                    water->state.spray.fast_phase -= 1.0f;
                }
                water->scale.y =
                    (float)(water->state.spray.base_height +
                            (sin(water->state.spray.slow_phase * PI * 2.0f) + 1.0) / 2.0 *
                                ((sin(water->state.spray.fast_phase * PI * 2.0f) + 1.0) / 2.0 * 2.0));
                if (water->scale.y <= 0.0f) {
                    water->scale.y = 0.0001f;
                }
            } else {
                message_DeleteObject(obj->id);
                return 1;
            }
            break;

        case WATER_KIND_SPLASH:
        case WATER_KIND_COLUMN:
        case WATER_KIND_COLORED:
            water->age += water->rate * dt;
            if (water->age < 1.0f) {
                water->scale.x += water->grow * water->rate * dt;
                water->scale.z += water->grow * water->rate * dt;
                water->rgba.a = (uchar)(int)(255.0f - 255.0f * water->age);
                object_TintInstance(&water->inst.simple->inst, &water->rgba);
                if (water->kind == WATER_KIND_COLUMN || water->kind == WATER_KIND_COLORED) {
                    water->state.column.angle += water->state.column.angle_sweep * water->rate * dt;
                    water->scale.y =
                        (float)(sin(water->state.column.angle) * water->state.column.height);
                    if (water->scale.y <= 0.0f) {
                        water->scale.y = 0.01f;
                    }
                }
                if (water->kind == WATER_KIND_COLUMN && !water->flag.shock_made &&
                    water->age > 0.4f) {
                    water->flag.shock_made = true;
                    shock_pos.x = water->common.pos.x;
                    shock_pos.y = water->common.pos.y - water_wave_height - 0.05f;
                    shock_pos.z = water->common.pos.z;
                    sfx_holger_CreateSmallShock(&shock_pos, NULL, NULL, 0.01f,
                                                water->state.column.end_size * 0.6f,
                                                1.0f / water->rate * 2.2f);
                }
            } else {
                message_DeleteObject(obj->id);
                return 1;
            }
            break;
        }
        break;

    case MSG_DRAW:
        draw = data;
        switch (water->kind) {
        case WATER_KIND_SPRAY:
            draw_scale.x = water->scale.x;
            draw_scale.y = water->scale.y * water->state.spray.strength;
            draw_scale.z = water->scale.z;
            if (water->state.spray.strength > 0.0f) {
                obj_common_MakeMatrixPerAxis(&water->inst.normal->parts[0].matrix, &water->common,
                                             &draw_scale);
                object_DrawInstance(draw->view, water->inst.normal, &water->common.pos,
                                    water->radius);
            }
            break;
        case WATER_KIND_SPLASH:
        case WATER_KIND_COLUMN:
        case WATER_KIND_COLORED:
            obj_common_MakeMatrixPerAxis(&water->inst.simple->inst.parts[0].matrix, &water->common,
                                         &water->scale);
            object_DrawInstance(draw->view, &water->inst.simple->inst, &water->common.pos,
                                water->radius);
            break;
        }
        break;
    }
    return 1;
}

/* Creates a column of water at pos that spreads from start_size to end_size, rises from base_height
   to height, falls to nothing and fades out, all within duration seconds, with drops and a small shock
   ring; the column makes a second ring on its way. Nothing happens when the spray's model is not
   loaded. */
void __cdecl sfx_jens_CreateWaterColumn(hal_vec3 *pos, float start_size, float end_size,
                                        float base_height, float height, float duration)
{
    hal_vec3 vec; /* the column's first scale, then the ring's place */
    WATER_NEW_MSG new_msg;

    if (sfx_water_loaded) {
        new_msg.parent = NODE_NIL;
        new_msg.kind = WATER_KIND_COLUMN;
        new_msg.pos = pos;
        vec.x = start_size;
        vec.y = base_height;
        vec.z = start_size;
        new_msg.scale = &vec;
        new_msg.height = height;
        new_msg.rate = 1.0f / duration;
        new_msg.grow = end_size - start_size;
        message_CreateObject(sfx_jens_WaterSprayHandler, &new_msg, OBJ_UMEM_SMALL, 15);
        sfx_jens_CreateWaterDrops(pos, end_size * 0.75f, height * 0.4f);
        vec.x = pos->x;
        vec.y = pos->y - water_wave_height - 0.05f;
        vec.z = pos->z;
        sfx_holger_CreateSmallShock(&vec, NULL, NULL, start_size * 0.3f, end_size * 0.6f,
                                    duration * 2.2f);
    }
}

/* Creates an emitter at pos whose sprites rise, take the colors of the first ramp and grow from half
   of puff_size to one and a half times it. They are seen to rise at 0.8 times speed: the drag of 0.8
   leaves a fifth of each step, and particle.c draws its sprites four times as far out as they have
   moved. With reduced_fx size counts half. The emitter makes size * 4 sprites a second for about
   duration seconds, or without end when that comes to less than one; each lives size / speed
   seconds, so speed must not be 0. The emitter follows the object parent, and stops when that is
   gone, unless parent is NODE_NIL. Returns the emitter's id. */
ushort __cdecl sfx_jens_CreateSmoke(hal_vec3 *pos, ushort parent, float size, float puff_size,
                                    float speed, float duration)
{
    float size_start;
    float size_end;
    particle_desc desc;
    ushort emitter;

    size_start = 1.0f * puff_size * 0.5f;
    size_end = 3.0f * puff_size * 0.5f;
    if (reduced_fx) {
        size *= 0.5f;
    }
    desc.cull_radius = 5.0f;
    desc.pos = *pos;
    desc.velocity.x = 0.0f;
    desc.velocity.y = -1.0f * speed;
    desc.velocity.z = 0.0f;
    desc.speed_random = 0.0f;
    desc.dir.x = 0.0f;
    desc.dir.y = 0.0f;
    desc.dir.z = 1.0f;
    desc.side.x = 1.0f;
    desc.side.y = 0.0f;
    desc.side.z = 0.0f;
    desc.radius = 0.1f * size * 0.25f;
    desc.spread_dir = 0;
    desc.spread_side = 0;
    desc.rate = 4.0f * size;
    desc.rate_random = 0.0f;
    desc.rate_decay = 0.0f;
    desc.life = 1.0f * size / speed;
    desc.life_random = 0.0f;
    desc.drag = 0.8f;
    desc.field_0x58 = 1.0f;
    desc.field_0x5c = 0.0f;
    desc.frames = &particle_mats[12];
    desc.num_frames = 2;
    desc.colors = particle_colors;
    desc.num_colors = PARTICLE_RAMP_COLORS;
    desc.start_size = (ushort)(int)(256.0f * size_start + 1.0f);
    desc.end_size = (ushort)(int)(256.0f * size_end + 1.0f);
    desc.count = (ushort)(int)(desc.rate * duration);
    desc.mesh_flags = EFFECT_MESH_FORMAT;
    desc.flags = PARTICLE_TRANSPARENT | PARTICLE_FOLLOW_DIR;
    emitter = particle_CreateEmitter(&desc);
    if (parent != NODE_NIL) {
        particle_FollowObject(emitter, parent, NULL, 0.0f);
    }
    return emitter;
}

/* Creates a burst of 20 water drops at pos that start upwards and are pulled down by sfx_drop_force.
   They are seen to start at about four times speed, since particle.c draws its sprites four times as
   far out as they have moved. Their size grows with the camera's distance, so that size is what they
   look like from 4.5 away. Level 4 has a color ramp of its own. Returns the emitter's id. */
ushort __cdecl sfx_jens_CreateWaterDrops(hal_vec3 *pos, float size, float speed)
{
    float size_start;
    float size_end;
    particle_desc desc;
    ushort emitter;

    size = sfx_jens_GetCameraDistance(pos) / 4.5f * size;
    size_start = 1.0f * size * 0.5f;
    size_end = 3.0f * size * 0.5f;
    desc.cull_radius = 5.0f;
    desc.pos = *pos;
    desc.velocity.x = 0.0f;
    desc.velocity.y = -1.0f * speed;
    desc.velocity.z = 0.0f;
    desc.speed_random = 0.0f;
    desc.dir.x = 0.0f;
    desc.dir.y = 0.0f;
    desc.dir.z = 1.0f;
    desc.side.x = 1.0f;
    desc.side.y = 0.0f;
    desc.side.z = 0.0f;
    desc.radius = 0.025f;
    desc.spread_dir = 30;
    desc.spread_side = 30;
    desc.rate = 60.0f;
    desc.rate_random = 0.0f;
    desc.rate_decay = 0.0f;
    desc.life = 0.5f;
    desc.life_random = 0.0f;
    desc.drag = 0.05f;
    desc.field_0x58 = 1.0f;
    desc.field_0x5c = 0.0f;
    desc.frames = &particle_mats[14];
    desc.num_frames = 1;
    switch (game_level) {
    case LEVEL_GERRARD_V:
        desc.colors = &particle_colors[3 * PARTICLE_RAMP_COLORS];
        break;
    default:
        desc.colors = &particle_colors[2 * PARTICLE_RAMP_COLORS];
        break;
    }
    desc.num_colors = PARTICLE_RAMP_COLORS;
    desc.start_size = (ushort)(int)(256.0f * size_start + 1.0f);
    desc.end_size = (ushort)(int)(256.0f * size_end + 1.0f);
    desc.count = 20;
    desc.mesh_flags = EFFECT_MESH_FORMAT;
    desc.flags = PARTICLE_TRANSPARENT | PARTICLE_FOLLOW_DIR;
    emitter = particle_CreateEmitter(&desc);
    particle_AddAttachment(emitter, &sfx_drop_force);
    return emitter;
}

/* Creates an emitter at pos that follows the object parent and leaves sprites that play the frames
   of an explosion once, 20 a second, and grow from half of puff_size to one and a half times it. It
   makes size * 4 of them a second for about duration seconds, or without end when that comes to
   less than one, and stops in any case when the parent is gone; each lives size / speed seconds,
   with 0 for speed as 1. speed does nothing else: the sprites stay where they are made. Returns the
   emitter's id, or NODE_NIL, with nothing made, when parent is NODE_NIL. */
ushort __cdecl sfx_jens_CreateFire(hal_vec3 *pos, ushort parent, float size, float puff_size,
                                   float speed, float duration)
{
    float size_start;
    float size_end;
    particle_desc desc;
    ushort emitter;

    if (parent == NODE_NIL) {
        return NODE_NIL;
    }
    size_start = 1.0f * puff_size * 0.5f;
    size_end = 3.0f * puff_size * 0.5f;
    if (speed == 0.0f) {
        speed = 1.0f;
    }
    desc.cull_radius = 5.0f;
    desc.pos = *pos;
    desc.velocity.x = 0.0f;
    desc.velocity.y = -0.0001f;
    desc.velocity.z = 0.0f;
    desc.speed_random = 0.0f;
    desc.dir.x = 0.0f;
    desc.dir.y = 0.0f;
    desc.dir.z = 1.0f;
    desc.side.x = 1.0f;
    desc.side.y = 0.0f;
    desc.side.z = 0.0f;
    desc.radius = 0.1f * size * 0.25f;
    desc.spread_dir = 0;
    desc.spread_side = 0;
    desc.rate = 4.0f * size;
    desc.rate_random = 0.0f;
    desc.rate_decay = 0.0f;
    desc.life = 1.0f * size / speed;
    desc.life_random = 0.0f;
    desc.drag = 0.8f;
    desc.field_0x58 = 1.0f;
    desc.field_0x5c = 0.0f;
    desc.frames = explosions_explo_tex;
    desc.num_frames = EXPLOSION_FRAMES;
    desc.frame_rate = 20 << 8; /* in 1/256 of a frame a second */
    desc.colors = NULL;
    desc.num_colors = 0;
    desc.start_size = (ushort)(int)(256.0f * size_start + 1.0f);
    desc.end_size = (ushort)(int)(256.0f * size_end + 1.0f);
    desc.count = (ushort)(int)(desc.rate * duration);
    desc.mesh_flags = EFFECT_MESH_FORMAT;
    desc.flags =
        PARTICLE_TRANSPARENT | PARTICLE_FOLLOW_DIR | PARTICLE_RANDOM_FLIP | PARTICLE_ANIM_ONCE;
    emitter = particle_CreateEmitter(&desc);
    if (parent != NODE_NIL) { /* note: always so here */
        particle_FollowObject(emitter, parent, NULL, 0.0f);
    }
    return emitter;
}

/* Returns the distance of pos from the first viewport's camera. */
float __cdecl sfx_jens_GetCameraDistance(hal_vec3 *pos)
{
    hal_matrix *camera_matrix = &viewports[0].cam->matrix;
    hal_vec3 delta;

    delta.x = pos->x - camera_matrix->pos[0];
    delta.y = pos->y - camera_matrix->pos[1];
    delta.z = pos->z - camera_matrix->pos[2];
    return hal_vec_Length(&delta);
}

/* Creates a burst of shrinking sparks at pos that fly in all directions and are pulled down by
   sfx_spark_force: 20, or fewer the farther beyond 6 the camera is, but one at least. They are seen to
   fly at four times speed, since particle.c draws its sprites four times as far out as they have moved.
   Their size grows with the camera's distance, so that size is what they look like from 4.5 away.
   Returns the emitter's id, or NODE_NIL, with nothing made, when pos is not in view. */
ushort __cdecl sfx_jens_CreateSparks(hal_vec3 *pos, float size, float speed)
{
    float dist;
    float size_start;
    float size_end;
    particle_desc desc;
    int count;
    ushort emitter;

    if (!sfx_jens_IsInView(pos, &dist)) {
        return NODE_NIL;
    }
    count = 20;
    if (dist > 6.0f) {
        count = (int)((float)count * 6.0f / dist);
        if (count < 1) {
            count = 1;
        }
    }
    size = dist / 4.5f * size;
    size_start = 3.0f * size * 0.5f;
    size_end = 1.0f * size * 0.0005f;
    desc.cull_radius = 5.0f;
    desc.pos = *pos;
    desc.velocity.x = 0.0f;
    desc.velocity.y = -1.0f * speed;
    desc.velocity.z = 0.0f;
    desc.speed_random = 0.0f;
    desc.dir.x = 0.0f;
    desc.dir.y = 0.0f;
    desc.dir.z = 1.0f;
    desc.side.x = 1.0f;
    desc.side.y = 0.0f;
    desc.side.z = 0.0f;
    desc.radius = 0.025f;
    desc.spread_dir = 360;
    desc.spread_side = 360;
    desc.rate = 120.0f;
    desc.rate_random = 0.0f;
    desc.rate_decay = 0.0f;
    desc.life = 1.0f;
    desc.life_random = 0.0f;
    desc.drag = 0.0f;
    desc.field_0x58 = 1.0f;
    desc.field_0x5c = 0.0f;
    desc.frames = &particle_mats[15];
    desc.num_frames = 1;
    desc.colors = &particle_colors[4 * PARTICLE_RAMP_COLORS];
    desc.num_colors = PARTICLE_RAMP_COLORS;
    desc.start_size = (ushort)(int)(256.0f * size_start + 1.0f);
    desc.end_size = (ushort)(int)(256.0f * size_end + 1.0f);
    desc.count = (ushort)count;
    desc.mesh_flags = EFFECT_MESH_FORMAT;
    desc.flags = PARTICLE_TRANSPARENT | PARTICLE_FOLLOW_DIR | PARTICLE_RANDOM_FLIP;
    emitter = particle_CreateEmitter(&desc);
    particle_AddAttachment(emitter, &sfx_spark_force);
    return emitter;
}

/* Stores the distance of pos from the first viewport's camera in *dist, and returns whether pos is
   less than 80 degrees off the camera's view direction. False for the camera's own place. */
bool __cdecl sfx_jens_IsInView(hal_vec3 *pos, float *dist)
{
    hal_matrix *camera_matrix = &viewports[0].cam->matrix;
    hal_vec3 delta;
    hal_vec3 view_dir;

    delta.x = pos->x - camera_matrix->pos[0];
    delta.y = pos->y - camera_matrix->pos[1];
    delta.z = pos->z - camera_matrix->pos[2];
    view_dir.x = camera_matrix->rot[2];
    view_dir.y = camera_matrix->rot[5];
    view_dir.z = camera_matrix->rot[8];
    *dist = hal_vec_Length(&delta);
    if (*dist > 0.0f && hal_vec_Dot(&view_dir, &delta) / *dist > 0.173648f) {
        return true;
    }
    return false;
}

/* Creates the effects of a laser shot, or of a piece of debris, that hits the surface at pos, and
   returns whether that is water. On land it is a puff of dust, and for a shot of player 0's craft
   also a mark, at most one in 0.1 seconds, and by chance debris that flies up and on along dir, or
   smoke. On water it is drops, a puff and a splash. On level 13 the player's shots throw up blobs,
   on water in the place of all that, where other shots do nothing, and on land besides the rest
   where y is 10 or more. shooter is the object id of who shot, or NODE_NIL. */
bool __cdecl sfx_jens_CreateLaserHit(hal_vec3 *pos, hal_vec3 *dir, ushort shooter, int unused)
{
    int value; /* whether the surface is liquid, then the roll for debris or smoke */
    hal_vec3 debris_dir;
    hal_vec3 water_pos;

    value = hmap_IsLiquid(pos->x, pos->z, &hmap_reserved);
    if (value == 0) {
        explosions_CreateSmokeExplosion(pos, 0.5f, explosions_dust_colors);
        if (shooter == add_craft_GetPlayerID(0)) {
            if (sfx_scorch_time + 0.1f < game_time) {
                sfx_scorch_time = game_time;
                shadows_CreateFadingMark(pos->x, pos->z, 0.08f, 0.08f, SHADOW_TYPE_MARK);
            }
            value = rand() % 100;
            if (value < 2) {
                debris_dir.x = dir->x;
                debris_dir.y = -1.0f;
                debris_dir.z = dir->z;
                sfx_holger_CreateDebris(pos, &debris_dir, 20.0f, 0.5f, 0.1f);
            } else if (value < 10) {
                sfx_jens_CreateSmoke(pos, NODE_NIL, 1.2f, 0.25f, 0.8f, 0.5f);
            }
            if (game_level == LEVEL_SULLUST && pos->y >= 10.0f) {
                sfx_jens_CreateBlobSplash(pos, 0.1f, 0.4f, 1.0f);
            }
        }
        return false;
    } else if (value == 1) {
        water_pos.x = pos->x;
        water_pos.z = pos->z;
        water_pos.y =
            hmap_GetHeight(water_pos.x, water_pos.z, &hmap_reserved, NULL) - water_wave_height;
        if (game_level != LEVEL_SULLUST) {
            sfx_jens_CreateWaterDrops(&water_pos, 0.1f, 0.4f);
            explosions_CreateSmokeExplosion(&water_pos, 0.5f, explosions_water_colors);
            sfx_jens_CreateWaterSplash(&water_pos, 0.05f, 0.4f, 0.3f, 0.3f);
        } else if (shooter == add_craft_GetPlayerID(0)) {
            sfx_jens_CreateBlobSplash(pos, 0.1f, 0.4f, 1.0f);
        }
        return true;
    }
    return false;
}

/* Creates a splash of water at pos, height high, that spreads from start_size to end_size and fades
   out within duration seconds. Nothing happens when the spray's model is not loaded. */
void __cdecl sfx_jens_CreateWaterSplash(hal_vec3 *pos, float start_size, float end_size,
                                        float height, float duration)
{
    hal_vec3 scale;
    WATER_NEW_MSG new_msg;

    if (sfx_water_loaded) {
        new_msg.parent = NODE_NIL;
        new_msg.kind = WATER_KIND_SPLASH;
        new_msg.pos = pos;
        scale.x = start_size;
        scale.y = height;
        scale.z = start_size;
        new_msg.scale = &scale;
        new_msg.height = height; /* note: the handler does not read it for this kind */
        new_msg.rate = 1.0f / duration;
        new_msg.grow = end_size - start_size;
        message_CreateObject(sfx_jens_WaterSprayHandler, &new_msg, OBJ_UMEM_SMALL, 15);
    }
}

/* Throws reddish blobs up from the surface under or over pos, with a shock wave and sparks: 7, or
   fewer the farther beyond 2.5 the camera is, down to none beyond 17.5. Their size is up to 0.05
   off size, which grows with the camera's distance to look as it does from 2.5 away. */
void __cdecl sfx_jens_CreateBlobSplash(hal_vec3 *pos, float size, float unused1, float unused2)
{
    hal_rgba rgba;
    hal_rgba splash_rgba;
    BLOB_NEW_MSG new_msg;
    float scale;
    int count;
    int i;
    hal_vec3 surface_pos;

    rgba.r = 0x80;
    rgba.g = 0x30;
    rgba.b = 0x30;
    rgba.a = 0xff;
    splash_rgba.r = 0x7c;
    splash_rgba.g = 0x22;
    splash_rgba.b = 0x06;
    splash_rgba.a = 0xff;
    scale = sfx_jens_GetCameraDistance(pos) / 2.5f;
    size *= scale;
    count = (int)(scale > 0.0f ? (float)MAX_SPLASH_BLOBS / scale : 1.0f);
    if (count > MAX_SPLASH_BLOBS) {
        count = MAX_SPLASH_BLOBS;
    }
    surface_pos.x = pos->x;
    surface_pos.z = pos->z;
    surface_pos.y = hmap_GetHeight(surface_pos.x, surface_pos.z, &hmap_reserved, NULL);
    new_msg.pos = &surface_pos;
    new_msg.field_0x10 = NODE_NIL;
    new_msg.rgba = &rgba;
    new_msg.splash_rgba = &splash_rgba;
    for (i = 0; i < count; i++) {
        new_msg.size = ((float)(rand() & 0x7f) - 64.0f) / 1280.0f + size;
        if (new_msg.size <= 0.0f) {
            new_msg.size = 0.001f;
        }
        message_CreateObject(sfx_jens_BlobHandler, &new_msg, OBJ_UMEM_SMALL, 10);
    }
    sfx_holger_CreateShock(SHOCK_COLLAPSE | SHOCK_EXPLOSION, &surface_pos, NULL, &rgba, 0.05f, 0.18f,
                           0.4f, 0.5f);
    sfx_jens_CreateSparks(&surface_pos, 0.1f, 0.4f);
}

/* Object handler of a blob thrown up from a liquid; MSG_NEW takes a BLOB_NEW_MSG. The blob starts in
   a random direction less than 50 degrees off straight up and falls under gravity, a sprite turned
   along its path whose frames play once it falls. Below the surface it makes a splash in
   splash_rgba and ends. */
int __cdecl sfx_jens_BlobHandler(message_obj *obj, ushort msg, void *data)
{
    BLOB_VARS *vars = obj->data;
    BLOB_NEW_MSG *new_msg;
    DRAW_MSG *draw;
    float *time_step;
    float dt;
    float angle;
    float ground_y;
    hal_matrix *camera_matrix;
    hal_vec3 vec;
    hal_vec3 side;

    switch (msg) {
    case MSG_NEW:
        new_msg = data;
        vars->sprite.flags = SFX_SPRITE_ROTATED | SFX_SPRITE_COLORED;
        vars->sprite.rgba = *new_msg->rgba;
        vars->sprite.pivot_x = vars->sprite.pivot_y = 0;
        vars->sprite.width = new_msg->size;
        vars->sprite.height = new_msg->size;
        vars->sprite.angle = 0.0f;
        vars->common.pos = *new_msg->pos;
        vars->frame = 0.0f;
        vars->splash_rgba = *new_msg->splash_rgba;
        sfx_holger_GetRandomDir(&vars->common.down, &vars->common.dir, 0.0f, 50, 0, 0);
        vars->common.down.x = 1.0f - vars->common.dir.x;
        vars->common.down.y = 1.0f - vars->common.dir.y;
        vars->common.down.z = 1.0f - vars->common.dir.z;
        obj_common_Orthonormalize(&vars->common);
        vars->common.vel = vars->common.dir;
        sfx_holger_ScaleRandom(&vars->common.vel, 0.8f, 3.5f);
        vars->field_0x64 = 0.0f;
        message_JoinGroup(group_ids[GROUP_EFFECTS], obj);
        break;

    case MSG_UPDATE:
        time_step = data;
        vec.x = 0.0f;
        vec.y = -1.0f;
        vec.z = 0.0f;
        dt = *time_step;
        vars->common.pos.x += vars->common.vel.x * dt;
        vars->common.pos.y += vars->common.vel.y * dt;
        vars->common.pos.z += vars->common.vel.z * dt;
        vars->common.vel.y += 5.0f * dt;
        hal_vec_NormalizeCopy(&vars->common.dir, &vars->common.vel);

        /* the angle between the path and straight up, to the side the camera sees it lean to */
        angle = hal_Acos(hal_vec_Dot(&vec, &vars->common.dir)) * DEG_PER_RAD;
        camera_matrix = &viewports[0].cam->matrix;
        vec.x = vars->common.pos.x - camera_matrix->pos[0];
        vec.y = vars->common.pos.y - camera_matrix->pos[1];
        vec.z = vars->common.pos.z - camera_matrix->pos[2];
        hal_vec_Cross(&side, &vec, &vars->common.dir);
        if (side.y >= 0.0f) {
            vars->sprite.angle = -angle + 45.0f;
        } else {
            vars->sprite.angle = angle + 45.0f;
        }

        if (vars->common.vel.y > 0.0f) {
            vars->frame += dt * 10.0f;
            if (vars->frame > 5.0f) {
                vars->frame = 5.0f;
            }
        }
        ground_y = hmap_GetHeight(vars->common.pos.x, vars->common.pos.z, &hmap_reserved, NULL);
        if (ground_y < vars->common.pos.y) {
            vec.x = vars->common.pos.x;
            vec.y = ground_y - 0.2f;
            vec.z = vars->common.pos.z;
            sfx_jens_CreateColorSplash(&vec, &vars->splash_rgba, 0.05f, 0.2f, 0.2f, 0.4f, 0.5f);
            message_DeleteObject(obj->id);
            return 1;
        }
        break;

    case MSG_DRAW:
        draw = data;
        if (hal_IsSphereVisible(draw->view, NULL, &vars->common.pos, 1.0f, NULL)) {
            vars->sprite.material = particle_mats[(int)vars->frame + 6];
            vars->sprite.pos[0] = (short)(int)((vars->common.pos.x - draw->camera.pos.x) * 256.0f);
            vars->sprite.pos[1] = (short)(int)((vars->common.pos.y - draw->camera.pos.y) * 256.0f);
            vars->sprite.pos[2] = (short)(int)((vars->common.pos.z - draw->camera.pos.z) * 256.0f);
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

/* Creates a column of liquid at pos in the color rgba that spreads from start_size to end_size,
   rises from base_height to height, falls to nothing and fades out, all within duration seconds. The
   alpha of rgba holds until the first MSG_UPDATE only. Nothing happens when the spray's model is not
   loaded. */
void __cdecl sfx_jens_CreateColorSplash(hal_vec3 *pos, hal_rgba *rgba, float start_size,
                                        float end_size, float base_height, float height,
                                        float duration)
{
    hal_vec3 scale;
    WATER_NEW_MSG new_msg;

    if (sfx_water_loaded) {
        new_msg.parent = NODE_NIL;
        new_msg.kind = WATER_KIND_COLORED;
        new_msg.pos = pos;
        scale.x = start_size;
        scale.y = base_height;
        scale.z = start_size;
        new_msg.scale = &scale;
        new_msg.height = height;
        new_msg.rate = 1.0f / duration;
        new_msg.grow = end_size - start_size;
        new_msg.rgba = rgba;
        message_CreateObject(sfx_jens_WaterSprayHandler, &new_msg, OBJ_UMEM_SMALL, 15);
    }
}

/* Gives the size of an object's model along the model's three axes, in world units, in size, and,
   when center is not NULL, the center of the model's box in the object's own frame. The object needs
   an instance, and for the center a placement; neither is tested. */
void __cdecl sfx_jens_GetObjectBox(ushort id, hal_vec3 *size, hal_vec3 *center)
{
    object_inst *inst;
    hal_matrix *mtx;
    hal_vec3 *bound_min;
    hal_vec3 *bound_max;
    hal_vec3 box_min;
    hal_vec3 box_max;
    hal_matrix obj_mtx;
    hal_matrix inv_mtx;

    inst = message_GetObject(id)->inst;
    mtx = &inst->parts[0].matrix;
    bound_min = &inst->obj->bound_min;
    bound_max = &inst->obj->bound_max;
    hal_mtx_TransformPoint(mtx, bound_min, &box_min);
    hal_mtx_TransformPoint(mtx, bound_max, &box_max);
    /* the length of a column of the matrix is the scale of that axis */
    size->x = (float)((bound_max->x - bound_min->x) *
                      sqrt(mtx->rot[0] * mtx->rot[0] + mtx->rot[3] * mtx->rot[3] + mtx->rot[6] * mtx->rot[6]));
    size->y = (float)((bound_max->y - bound_min->y) *
                      sqrt(mtx->rot[1] * mtx->rot[1] + mtx->rot[4] * mtx->rot[4] + mtx->rot[7] * mtx->rot[7]));
    size->z = (float)((bound_max->z - bound_min->z) *
                      sqrt(mtx->rot[2] * mtx->rot[2] + mtx->rot[5] * mtx->rot[5] + mtx->rot[8] * mtx->rot[8]));
    if (center != NULL) {
        center->x = (box_max.x - box_min.x) / 2.0f + box_min.x;
        center->y = (box_max.y - box_min.y) / 2.0f + box_min.y;
        center->z = (box_max.z - box_min.z) / 2.0f + box_min.z;
        obj_common_MakeMatrix(&obj_mtx, message_GetCommon(id), 1.0f);
        hal_mtx_Invert(&inv_mtx, &obj_mtx);
        hal_mtx_TransformPoint(&inv_mtx, center, center);
    }
}

/* Creates the effect of an ion hit: an ion explosion at pos, unless pos is NULL, which grows in half a
   second from 0.625 to 0.875 of size, at random, to 1.75 times size, and, when sparks is set, a spark of
   about size that jumps about on the object parent. parent is not used without sparks. */
void __cdecl sfx_jens_CreateIonEffect(hal_vec3 *pos, ushort parent, float size, bool sparks)
{
    SFX_ION_SPARK_NEW_MSG new_msg;

    if (pos != NULL) {
        explosions_CreateColoredIonExplosion(pos, size, size * 2.0f, NULL);
    }
    if (sparks) {
        new_msg.parent = parent;
        new_msg.spread = 0.6f;
        new_msg.size = size;
        message_CreateObject(sfx_jens_IonSparkHandler, &new_msg, OBJ_UMEM_OWN, 10);
    }
}

/* Object handler of an ion spark: an animated sprite at a random point of a side of the parent's box that
   faces the camera, the box scaled by the message's spread. It keeps its place in the parent's frame,
   fades until its age is half a second and then jumps to a new point. MSG_NEW takes a
   SFX_ION_SPARK_NEW_MSG. The object deletes itself when its parent is gone, or was not there to begin
   with. Returns 1 always. */
int __cdecl sfx_jens_IonSparkHandler(message_obj *obj, ushort msg, void *data)
{
    SFX_ION_SPARK_VARS *vars;
    SFX_ION_SPARK_NEW_MSG *new_msg;
    DRAW_MSG *draw;
    float *dt;
    ushort parent;
    obj_common *common;
    hal_matrix parent_mtx;

    vars = obj->data;
    switch (msg) {
    case MSG_NEW:
        new_msg = data;
        obj->data = gsys_malloc(sizeof(SFX_ION_SPARK_VARS), 0);
        vars = obj->data;
        if (obj->data == NULL) {
            _assert("obj->data != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\sfx_jens.c", 1183);
        }
        vars->node.child = NULL;
        vars->node.parent = NULL;
        vars->node.prev = NULL;
        vars->node.next = NULL;
        vars->node.field_0x14 = 0;
        vars->node.meshes = &vars->mesh;
        vars->mesh.instance_of = NULL;
        vars->mesh.prev = NULL;
        vars->mesh.next = NULL;
        vars->mesh.format = HAL_MESH_BILLBOARDS | EFFECT_MESH_FORMAT;
        vars->mesh.lights = NULL;
        vars->mesh.num_normals = 0;
        vars->mesh.vertex_num = 0;
        vars->mesh.list.sprite = &vars->sprite;
        vars->sprite.prev = NULL;
        vars->sprite.next = NULL;
        vars->sprite.pos[0] = vars->sprite.pos[1] = vars->sprite.pos[2] = 0;
        vars->sprite.flags = SFX_SPRITE_TRANSPARENT | SFX_SPRITE_COLORED;
        vars->sprite.flags |= rand() & (SFX_SPRITE_QUARTER_TURN | SFX_SPRITE_FLIP_U | SFX_SPRITE_FLIP_V);
        vars->sprite.rgba.b = 0xff;
        vars->sprite.rgba.g = 0xff;
        vars->sprite.rgba.r = 0xff;
        vars->sprite.rgba.a = 0xff;
        vars->alpha = 255.0f;
        vars->base_size = new_msg->size;
        vars->size = (float)((fabs(RANDOM_SPREAD(0.25f)) + 0.625) * vars->base_size);
        vars->size_rate = vars->size * 2.0f - vars->size;
        vars->sprite.width = vars->sprite.height = vars->size + 0.0001f;
        vars->sprite.material = explosions_iexpl2_tx[0];
        hal_InitMesh(&vars->mesh);
        vars->pos.x = -100.0f;
        vars->pos.y = -100.0f;
        vars->pos.z = -100.0f;
        vars->age = (float)fabs(RANDOM_SPREAD(0.4f));
        vars->frame = vars->age * 16.0f;
        vars->alpha = 255.0f - vars->age * 255.0f * 2.0f;
        vars->parent = new_msg->parent;
        vars->watch_group = message_CreateWatchGroup(NODE_NIL, new_msg->parent);
        if (vars->watch_group == NODE_NIL) {
            message_DeleteObject(obj->id);
            return 1;
        }
        vars->spread = new_msg->spread;
        message_JoinGroup(group_ids[GROUP_EFFECTS], obj);
        sfx_jens_GetRandomBoxOffset(vars->parent, &vars->offset, vars->spread);
        break;

    case MSG_DELETE:
        if (vars->watch_group != NODE_NIL) {
            message_FreeGroup(vars->watch_group);
        }
        break;

    case MSG_UPDATE:
        dt = data;
        parent = message_GetWatchedObject(vars->watch_group);
        if (parent != NODE_NIL) {
            vars->age += *dt;
            vars->frame = vars->age * 16.0f;
            vars->alpha = 255.0f - vars->age * 255.0f * 2.0f;
            /* note: this size is never drawn: the sprite takes base_size, or the new one below */
            vars->size += vars->size_rate * *dt * 2.0f;
            vars->sprite.width = vars->sprite.height = vars->base_size;
            if (vars->age <= 0.5f) {
                vars->sprite.rgba.a = (uchar)vars->alpha;
            } else {
                /* note: the sprite keeps the low alpha of the last update until the next one */
                vars->alpha = 255.0f;
                vars->age = 0.0f;
                vars->frame = 0.0f;
                sfx_jens_GetRandomBoxOffset(vars->parent, &vars->offset, vars->spread);
                vars->size = (float)((fabs(RANDOM_SPREAD(0.25f)) + 0.625) * vars->base_size);
                vars->size_rate = vars->size * 2.0f - vars->size;
                vars->sprite.width = vars->sprite.height = vars->size;
            }
            common = message_GetCommon(vars->parent);
            obj_common_MakeMatrix(&parent_mtx, common, 1.0f);
            hal_mtx_TransformPoint(&parent_mtx, &vars->offset, &vars->pos);
        } else {
            message_DeleteObject(obj->id);
            return 1;
        }
        break;

    case MSG_DRAW:
        draw = data;
        hal_mtx_SetTranslate(&vars->node.matrix, vars->pos.x, vars->pos.y, vars->pos.z);
        vars->sprite.material = explosions_iexpl2_tx[(int)vars->frame % ION_SPARK_FRAMES];
        if (hal_IsSphereVisible(draw->view, NULL, &vars->pos, 1.0f, NULL)) {
            vars->node.next = draw->view->nodes;
            if (vars->node.next != NULL) {
                draw->view->nodes->prev = &vars->node;
            }
            draw->view->nodes = &vars->node;
            vars->node.prev = NULL;
        }
        break;
    }
    return 1;
}

/* Gives in dir a direction angle degrees off an axis of the main camera: its forward axis, or, with
   around_down, its down axis. A spread other than 0 adds up to spread - 1 degrees at random and turns
   the result about the axis by a random angle. Without spread the forward axis is turned about the down
   axis, and the down axis in the plane of the two, after the camera's roll is taken out of it; there dir
   stays as it was when the camera looks straight up or down. vel, when not NULL, gets speed times dir. */
void __cdecl sfx_jens_GetCameraTiltDir(hal_vec3 *vel, hal_vec3 *dir, float speed, int spread, int angle,
                                       bool around_down)
{
    obj_common cam;
    hal_quat rot;
    hal_quat tilt_rot;
    hal_quat roll_rot;
    hal_vec3 world_down; /* then, at a right angle to the camera's direction */
    hal_vec3 axis;
    hal_vec3 vec; /* across the camera's direction and level, then its down vector without the roll */
    float len;
    float roll;

    obj_common_SetFromMatrix(&cam, &viewports[0].cam->matrix);
    if (!around_down) {
        if (spread == 0) {
            hal_quat_SetAxisAngle(&rot, &cam.down, (float)angle);
        } else {
            hal_quat_SetAxisAngle(&tilt_rot, &cam.down,
                                  (float)(angle + (spread == 0 ? 0 : rand() % spread)));
            hal_quat_SetAxisAngle(&roll_rot, &cam.dir, (float)rand());
            hal_quat_Multiply(&roll_rot, &tilt_rot, &rot);
        }
        hal_quat_RotateVector(&rot, &cam.dir, dir);
    } else if (spread == 0) {
        world_down.x = 0.0f;
        world_down.y = 1.0f;
        world_down.z = 0.0f;
        hal_vec_Cross(&axis, &cam.down, &cam.dir);
        hal_vec_Cross(&vec, &world_down, &cam.dir);
        len = hal_vec_Length(&vec);
        if (len > 1e-05f) {
            vec.x /= len;
            vec.y /= len;
            vec.z /= len;
            hal_vec_Cross(&world_down, &cam.dir, &vec);
            hal_vec_Normalize(&world_down);
            /* note: right for a roll of up to 90 degrees; of a larger one, some or all stays */
            roll = -hal_Asin(hal_vec_Dot(&axis, &world_down)) * DEG_PER_RAD;
            hal_quat_SetAxisAngle(&rot, &cam.dir, roll);
            hal_quat_RotateVector(&rot, &cam.down, &vec);
        }
        hal_vec_Cross(&axis, &vec, &cam.dir);
        if (hal_vec_Length(&axis) > 1e-05f) {
            hal_quat_SetAxisAngleNormalized(&rot, &axis, (float)angle);
            hal_quat_RotateVector(&rot, &vec, dir);
        }
    } else {
        hal_quat_SetAxisAngle(&tilt_rot, &cam.dir,
                              (float)(angle + (spread == 0 ? 0 : rand() % spread)));
        hal_quat_SetAxisAngle(&roll_rot, &cam.down, (float)rand());
        hal_quat_Multiply(&roll_rot, &tilt_rot, &rot);
        hal_quat_RotateVector(&rot, &cam.down, dir);
    }
    if (vel != NULL) {
        vel->x = dir->x * speed;
        vel->y = dir->y * speed;
        vel->z = dir->z * speed;
    }
}

/* Creates the blast of a bomb at pos: two shock waves whose sizes and durations grow with size, of which
   sfx_holger_CreateShockObject leaves out the SHOCK_BIG one with reduced_fx, except on level 19, and,
   unless pos is 2 or more above the ground, a light 2 above the ground that runs once through 16 colors
   of wpn_explo_colors. */
void __cdecl sfx_jens_CreateBombBlast(hal_vec3 *pos, float size)
{
    hal_rgba color;
    float ground_y;
    DLIGHT_MSG light;

    color.r = 231;
    color.g = 250;
    color.b = 255;
    color.a = 255;
    sfx_holger_CreateShock(SHOCK_ION_EXPLOSION, pos, NULL, &color, 0.1f * size, 0.7f * size, 0.7f * size,
                           0.37f * size);
    sfx_holger_CreateShock(SHOCK_BIG, pos, NULL, &color, 0.15f * size, 1.5f * size, 0.5f * size,
                           0.7f * size);
    ground_y = hmap_GetHeight(pos->x, pos->z, &hmap_reserved, NULL);
    /* y points down */
    if (ground_y - 2.0f < pos->y) {
        light.Pos[0] = pos->x;
        light.Pos[1] = ground_y - 2.0f;
        light.Pos[2] = pos->z;
        light.Radius = 4.0f;
        light.Color.ramp = wpn_explo_colors;
        light.RampStart = 48;
        light.RampEnd = 64;
        light.RampRate = 30.0f;
        light.Flags = DLIGHT_RAMP | DLIGHT_RAMP_ONCE;
        message_CreateObject(tile_light_DLightHandler, &light, OBJ_UMEM_LARGE, 15);
    }
}

/* Creates a flash at pos and returns the id of its object. It lasts duration seconds, or 1 where that is
   not above 0. Its width and height start at start_size and grow, slowly at first, in all by
   (end_size - start_size) times 3 * scale * x_scale and scale / 4 * y_scale. With an approach above 0 it
   moves toward the main camera, in each update by approach times the time step of the way that is left.
   It is opaque up to the fraction fade of its life, where 0 means 1/30. parent goes into the message,
   but the handler does not use it. */
ushort __cdecl sfx_jens_CreateFlash(hal_vec3 *pos, ushort parent, float start_size, float end_size,
                                    float scale, float x_scale, float y_scale, float approach, float fade,
                                    float duration)
{
    FLASH_NEW_MSG new_msg;

    new_msg.pos = pos;
    new_msg.rate = 1.0f / (duration > 0.0f ? duration : 1.0f);
    new_msg.start_size = start_size;
    new_msg.end_size = end_size;
    new_msg.parent = parent;
    new_msg.scale = scale;
    new_msg.x_scale = x_scale;
    new_msg.y_scale = y_scale;
    new_msg.approach = approach;
    new_msg.fade = fade;
    return message_CreateObject(sfx_jens_FlashHandler, &new_msg, OBJ_UMEM_SMALL, 100);
}

/* Object handler of a flash: a sprite that grows, moves toward the main camera and fades, and deletes
   itself at the end of its life. MSG_NEW takes a FLASH_NEW_MSG; sfx_jens_CreateFlash says what its
   values do. Returns 1 always. */
int __cdecl sfx_jens_FlashHandler(message_obj *obj, ushort msg, void *data)
{
    FLASH_VARS *vars;
    FLASH_NEW_MSG *new_msg;
    DRAW_MSG *draw;
    hal_matrix *cam;
    hal_vec3 to_camera;
    float dt;

    vars = obj->data;
    switch (msg) {
    case MSG_NEW:
        new_msg = data;
        vars->sprite.pos[0] = vars->sprite.pos[1] = vars->sprite.pos[2] = 0;
        vars->sprite.pivot_x = vars->sprite.pivot_y = 0;
        vars->sprite.flags = SFX_SPRITE_ROTATED | SFX_SPRITE_TRANSPARENT | SFX_SPRITE_COLORED;
        vars->sprite.rgba.r = 0xff;
        vars->sprite.rgba.g = 0xff;
        vars->sprite.rgba.b = 0xff;
        vars->sprite.rgba.a = 0xff;
        vars->sprite.angle = 0.0f;
        vars->start_size = new_msg->start_size;
        vars->scale = new_msg->scale;
        vars->sprite.material = particle_mats[16];
        vars->sprite.width = MIN_SPRITE_SIZE;
        vars->sprite.height = MIN_SPRITE_SIZE;
        vars->pos = *new_msg->pos;
        vars->age = 0.0f;
        vars->rate = new_msg->rate;
        vars->width = 1.0f;
        vars->height = 1.0f;
        vars->grow = new_msg->end_size - new_msg->start_size;
        vars->approach = new_msg->approach;
        vars->x_scale = new_msg->x_scale;
        vars->y_scale = new_msg->y_scale;
        vars->fade = new_msg->fade;
        if (vars->fade == 0.0f) {
            vars->fade = 0.033333335f;
        }
        message_JoinGroup(group_ids[GROUP_EFFECTS], obj);
        break;

    case MSG_UPDATE:
        dt = *(float *)data;
        vars->age += vars->rate * dt;
        if (vars->age < 1.0f) {
            vars->width = (float)(vars->start_size + (1.0 - cos(vars->age * PI / 2.0f)) * vars->grow *
                                                         (vars->scale * 3.0f) * vars->x_scale);
            vars->height = (float)(vars->start_size + (1.0 - cos(vars->age * PI / 2.0f)) * vars->grow *
                                                          (vars->scale / 4.0f) * vars->y_scale);
            vars->sprite.width = vars->width;
            if (vars->sprite.width < MIN_SPRITE_SIZE) {
                vars->sprite.width = MIN_SPRITE_SIZE;
            }
            vars->sprite.height = vars->height;
            if (vars->sprite.height < MIN_SPRITE_SIZE) {
                vars->sprite.height = MIN_SPRITE_SIZE;
            }
            if (vars->age > vars->fade) {
                /* note: this goes down from 255 only with a fade of 0.5; below that it starts higher, and
                   the byte takes what is left of it */
                vars->sprite.rgba.a = (uchar)(int)((1.0f - vars->age) * (1.0f / vars->fade) * 255.0f);
            }
            if (vars->approach > 0.0f) {
                cam = &viewports[0].cam->matrix;
                to_camera.x = cam->pos[0] - vars->pos.x;
                to_camera.y = cam->pos[1] - vars->pos.y;
                to_camera.z = cam->pos[2] - vars->pos.z;
                vars->pos.x += to_camera.x * vars->approach * dt;
                vars->pos.y += to_camera.y * vars->approach * dt;
                vars->pos.z += to_camera.z * vars->approach * dt;
            }
        } else {
            message_DeleteObject(obj->id);
            return 1;
        }
        break;

    case MSG_DRAW:
        draw = data;
        if (hal_IsSphereVisible(draw->view, NULL, &vars->pos,
                                vars->width > vars->height ? vars->width : vars->height, NULL)) {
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

/* Creates a flash of the usual shape at pos: it grows by 4 times (end_size - start_size) in width and
   by a third of (end_size - start_size) in height, and fades over the second half of its life. */
void __cdecl sfx_jens_CreateSimpleFlash(hal_vec3 *pos, ushort parent, float start_size, float end_size,
                                        float duration)
{
    sfx_jens_CreateFlash(pos, parent, start_size, end_size, 1.3333334f, 1.0f, 1.0f, 3.0f, 0.5f, duration);
}

/* Gives in out the point dist in front of the surface a hit was on; with a negative dist the point
   lies inside of what was hit. It goes against the normal, since the normals of
   bound_RayHitInstance point into what was hit. unused is not read. */
void __cdecl sfx_jens_GetPosInFront(ray_hit *hit, int unused, hal_vec3 *out, float dist)
{
    out->x = hit->pos.x - hit->normal.x * dist;
    out->y = hit->pos.y - hit->normal.y * dist;
    out->z = hit->pos.z - hit->normal.z * dist;
}

/* sfx_jens_GetRandomBoxPoint for the point in the world alone. Nothing calls it. */
void __cdecl sfx_jens_GetRandomBoxPos(ushort id, hal_vec3 *pos, float spread)
{
    sfx_jens_GetRandomBoxPoint(id, pos, NULL, spread);
}

/* Picks a random point on one of the three sides of an object's model box that face the main camera,
   the box being scaled by spread about its center. pos gets it in the world, and offset, when not NULL,
   in the object's frame. With the camera exactly at the object, pos is the object's position and offset
   stays as it was. */
void __cdecl sfx_jens_GetRandomBoxPoint(ushort id, hal_vec3 *pos, hal_vec3 *offset, float spread)
{
    camera *cam;
    obj_common *common;
    hal_vec3 vec; /* the direction from the camera to the object, then the size of the box */
    hal_vec3 point;
    hal_vec3 center;
    hal_matrix mtx;
    float len;
    float dir_dot;
    float down_dot;
    float side_dot;

    cam = viewports[0].cam;
    common = message_GetCommon(id);
    vec.x = common->pos.x - cam->matrix.pos[0];
    vec.y = common->pos.y - cam->matrix.pos[1];
    vec.z = common->pos.z - cam->matrix.pos[2];
    len = hal_vec_Length(&vec);
    if (len == 0.0f) {
        *pos = common->pos;
        return;
    }
    vec.x /= len;
    vec.y /= len;
    vec.z /= len;
    dir_dot = hal_vec_Dot(&common->dir, &vec);
    down_dot = hal_vec_Dot(&common->down, &vec);
    hal_vec_Cross(&point, &common->down, &common->dir);
    side_dot = hal_vec_Dot(&point, &vec);
    sfx_jens_GetObjectBox(id, &vec, &center);
    switch (rand() % 3) {
    case 0: /* the front or the back */
        point.x = RANDOM_SPREAD(vec.x * 0.5f * spread);
        point.y = RANDOM_SPREAD(vec.y * 0.5f * spread);
        if (dir_dot >= 0.0f) {
            point.z = vec.z * -0.5f * spread;
        } else {
            point.z = vec.z * 0.5f * spread;
        }
        break;
    case 1: /* the bottom or the top */
        point.x = RANDOM_SPREAD(vec.x * 0.5f * spread);
        if (down_dot >= 0.0f) {
            point.y = vec.y * -0.5f * spread;
        } else {
            point.y = vec.y * 0.5f * spread;
        }
        point.z = RANDOM_SPREAD(vec.z * 0.5f * spread);
        break;
    case 2: /* one flank or the other */
        if (side_dot >= 0.0f) {
            point.x = vec.x * -0.5f * spread;
        } else {
            point.x = vec.x * 0.5f * spread;
        }
        point.y = RANDOM_SPREAD(vec.y * 0.5f * spread);
        point.z = RANDOM_SPREAD(vec.z * 0.5f * spread);
        break;
    }
    point.x = center.x + point.x;
    point.y = center.y + point.y;
    point.z = center.z + point.z;
    if (offset != NULL) {
        offset->x = point.x;
        offset->y = point.y;
        offset->z = point.z;
    }
    obj_common_MakeMatrix(&mtx, common, 1.0f);
    hal_mtx_TransformPoint(&mtx, &point, pos);
}

/* sfx_jens_GetRandomBoxPoint for the point in the object's frame alone. */
void __cdecl sfx_jens_GetRandomBoxOffset(ushort id, hal_vec3 *offset, float spread)
{
    hal_vec3 pos;

    sfx_jens_GetRandomBoxPoint(id, &pos, offset, spread);
}

/* Gives the bottom of an object's model box, scaled by scale about the box's center, in the world:
   corner is its corner at the least x and z, edge1 the edge from there along the object's x axis and
   edge2 the one along its direction. */
void __cdecl sfx_jens_GetObjectBoxFace(ushort id, hal_vec3 *corner, hal_vec3 *edge1, hal_vec3 *edge2,
                                       float scale)
{
    hal_matrix mtx;
    hal_vec3 size;
    hal_vec3 center;
    hal_vec3 point;

    obj_common_MakeMatrix(&mtx, message_GetCommon(id), 1.0f);
    sfx_jens_GetObjectBox(id, &size, &center);
    point.x = center.x - size.x * 0.5f * scale;
    point.y = center.y + size.y * 0.5f * scale;
    point.z = center.z - size.z * 0.5f * scale;
    hal_mtx_TransformPoint(&mtx, &point, corner);
    point.x = center.x + size.x * 0.5f * scale;
    point.y = center.y + size.y * 0.5f * scale;
    point.z = center.z - size.z * 0.5f * scale;
    hal_mtx_TransformPoint(&mtx, &point, &point);
    edge1->x = point.x - corner->x;
    edge1->y = point.y - corner->y;
    edge1->z = point.z - corner->z;
    point.x = center.x - size.x * 0.5f * scale;
    point.y = center.y + size.y * 0.5f * scale;
    point.z = center.z + size.z * 0.5f * scale;
    hal_mtx_TransformPoint(&mtx, &point, &point);
    edge2->x = point.x - corner->x;
    edge2->y = point.y - corner->y;
    edge2->z = point.z - corner->z;
}

/* Creates the effect of a weapon's hit at the place the damage message gives, or, during play, 0.2 in
   front of the surface there. Nothing happens for a message without a place, or for a bomb. */
void __cdecl sfx_jens_CreateHitEffect(DAMAGE_MSG *hit)
{
    hal_vec3 pos;

    if (hit->Hit != NULL) {
        if (game_loop_state == GAME_LOOP_PLAYING) {
            sfx_jens_GetPosInFront(hit->Hit, 0, &pos, 0.2f);
        } else {
            pos = hit->Hit->pos;
        }
        switch (hit->Weapon) {
        case WEAPON_ION:
            sfx_jens_CreateIonEffect(&pos, NODE_NIL, 0.4f, false);
            break;
        case WEAPON_BOMB:
        case WEAPON_TIE_BOMB:
            break;
        case WEAPON_MISSILE:
        case WEAPON_ENEMY_MISSILE:
        case WEAPON_TORPEDO:
        case WEAPON_CLUSTER_MISSILE:
            explosions_CreateExplosion(&pos, 0.6f);
            break;
        default:
            sfx_jens_CreateSparks(&pos, 0.05f, 0.2f);
            explosions_CreateExplosion(&pos, 0.2f);
            break;
        }
    }
}

/* In level 13 alone, makes a burst now and then: when it is time, picks one of the level's points that
   lie less than 30 from the main camera and not behind it, and creates blobs, a shock wave,
   sparks, smoke, a sound and, three times in four, a piece of debris there. The more points it had to
   choose from, the sooner the next burst; with none, it looks again in the next call that finds
   game_time gone on. */
void __cdecl sfx_jens_UpdateBlobBursts(void)
{
    hal_matrix *cam;
    hal_vec3 cam_pos;
    hal_vec3 vec; /* the camera's direction, then the way from the burst to its debris, then zero */
    hal_vec3 delta;
    hal_vec3 burst_pos;
    hal_vec3 blob_pos;
    hal_vec3 debris_vel;
    l3d_object *point;
    float dist;
    uchar found[12];
    int num_found;
    int num_blobs;
    int i;
    hal_rgba rgba;
    hal_rgba splash_rgba;
    BLOB_NEW_MSG new_msg;
    float blob_size;
    float debris_size;
    float debris_life;

    if (game_level == LEVEL_SULLUST && game_time > sfx_burst_time) {
        cam = &viewports[0].cam->matrix;
        cam_pos.x = cam->pos[0];
        cam_pos.y = cam->pos[1];
        cam_pos.z = cam->pos[2];
        vec.x = cam->rot[2];
        vec.y = cam->rot[5];
        vec.z = cam->rot[8];
        i = 0;
        num_blobs = 0;
        num_found = 0;
        /* note: the test for the end of found reads num_blobs, which stays 0 here, not num_found: more
           than 12 points near the camera write past the array */
        for (; (uint)num_blobs < sizeof(found) && (uint)i < l3d.dat->lists[L3D_CAT_TYPE_POINT].count; i++) {
            point = l3d.dat->lists[L3D_CAT_TYPE_POINT].items[i];
            delta.x = point->position.x - cam_pos.x;
            delta.y = point->position.y - cam_pos.y;
            delta.z = point->position.z - cam_pos.z;
            dist = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
            if (dist < 30.0f * 30.0f) {
                dist = (float)sqrt(dist);
                if (dist > 0.0f && hal_vec_Dot(&vec, &delta) / dist >= 0.0f) {
                    found[num_found] = (uchar)i;
                    num_found++;
                }
            }
        }
        if (num_found != 0) {
            rgba.r = 242;
            rgba.g = 144;
            rgba.b = 144;
            rgba.a = 255;
            splash_rgba.r = 166;
            splash_rgba.g = 57;
            splash_rgba.b = 28;
            splash_rgba.a = 255;
            i = found[rand() % num_found];
            point = l3d.dat->lists[L3D_CAT_TYPE_POINT].items[i];
            blob_size = 0.2f;
            /* farther away: fewer blobs, but larger ones */
            dist = sfx_jens_GetCameraDistance(&point->position);
            if (dist > 4.0f) {
                dist = 4.0f;
            }
            dist /= 2.5f;
            blob_size *= dist;
            num_blobs = (int)(dist > 0.0f ? 12.0f / dist : 1.0f);
            /* note: 8 to 11 become 12 as well */
            if (num_blobs > 7) {
                num_blobs = 12;
            }
            burst_pos.x = point->position.x;
            burst_pos.z = point->position.z;
            burst_pos.y = hmap_GetHeight(burst_pos.x, burst_pos.z, &hmap_reserved, NULL);
            new_msg.field_0x10 = NODE_NIL;
            new_msg.rgba = &rgba;
            new_msg.splash_rgba = &splash_rgba;
            new_msg.pos = &blob_pos;
            blob_pos.y = burst_pos.y;
            for (i = 0; i < num_blobs; i++) {
                blob_pos.x = RANDOM_SPREAD(0.6f) + burst_pos.x;
                blob_pos.z = RANDOM_SPREAD(0.6f) + burst_pos.z;
                new_msg.size = RANDOM_SPREAD(0.1f) + blob_size;
                if (new_msg.size <= 0.0f) {
                    new_msg.size = MIN_SPRITE_SIZE;
                }
                message_CreateObject(sfx_jens_BlobHandler, &new_msg, OBJ_UMEM_SMALL, 10);
            }
            sfx_holger_CreateShock(SHOCK_COLLAPSE | SHOCK_EXPLOSION, &burst_pos, NULL, &rgba, 0.4f, 1.3f,
                                   0.4f, 0.5f);
            burst_pos.y -= 0.3f;
            sfx_jens_CreateSparks(&burst_pos, 0.2f, 0.4f);
            explosions_CreateSmokeExplosion(&burst_pos, 2.5f, explosions_water_colors);
            if (rand() & 3) {
                sfx_holger_GetRandomDir(&vec, &debris_vel, 0.6f, 40, 0, 0);
                burst_pos.x += vec.x;
                burst_pos.y += vec.y;
                burst_pos.z += vec.z;
                sfx_holger_ScaleRandom(&debris_vel, 0.5f, 1.5f);
                debris_life = RANDOM_SPREAD(0.2f) + 0.8f;
                debris_size = RANDOM_SPREAD(1.0f) + 3.0f;
                /* a negative size: the trail alone, without the model */
                sfx_holger_CreateDebris(&burst_pos, &debris_vel, 10.0f, -debris_size, debris_life);
            }
            vec.x = vec.y = vec.z = 0.0f;
            sndAddEmitter(NULL, &burst_pos.x, &vec.x, 18.0f, 0.5f, 0, 125, 90, 20);
            sfx_burst_time = (float)(game_time + (fabs(RANDOM_SPREAD(1.0f)) + 0.5) / (num_found / 3.0f));
        } else {
            sfx_burst_time = game_time;
        }
    }
}

/* Creates a white wake behind an object at common that moves, and a spray at spray_offset in the frame
   of the object parent. The wake is two models, half of width to either side, turned by yaw and tilted
   by roll degrees, the second one the other way; length scales them along their direction, duration is
   their life in seconds. Nothing happens before the water effects are loaded, with a length not above 0
   or at a stand. */
void __cdecl sfx_jens_CreateWake(ushort parent, obj_common *common, float width, float yaw, float roll,
                                 float length, float duration, hal_vec3 *spray_offset, float spray_size)
{
    WAKE_NEW_MSG new_msg;

    if (sfx_water_loaded && length > 0.0f && hal_vec_Length(&common->vel) > 0.0f) {
        new_msg.common = common;
        new_msg.spread = width / 2.0f;
        new_msg.length = length;
        new_msg.yaw = yaw;
        new_msg.roll = roll;
        new_msg.rate = 1.0f / duration;
        new_msg.parent = parent;
        new_msg.spray_offset = spray_offset;
        new_msg.spray_size = spray_size;
        new_msg.spray_speed = 0.3f;
        new_msg.rgba = &sfx_wake_rgba;
        new_msg.spray_colors = NULL;
        message_CreateObject(sfx_jens_WakeHandler, &new_msg, OBJ_UMEM_LARGE, 15);
    }
}

/* Object handler of a wake: two "wake" models, turned and tilted opposite ways, that stay where they were
   created, but for a slow sinking, while they grow and fade; the object deletes itself at the end of
   its life. MSG_NEW takes a WAKE_NEW_MSG and also starts the spray, on the object the message names as
   parent. Returns 1 always. */
int __cdecl sfx_jens_WakeHandler(message_obj *obj, ushort msg, void *data)
{
    WAKE_VARS *wake;
    WAKE_NEW_MSG *new_msg;
    DRAW_MSG *draw;
    float dt;
    hal_vec3 side;
    hal_vec3 spray_pos;
    float offset;
    hal_quat quat;
    hal_quat quat_a;
    hal_quat quat_b;

    wake = obj->data;
    switch (msg) {
    case MSG_NEW:
        new_msg = data;
        if ((obj->flags & OBJ_UMEM_SMALL) && !(sizeof(WAKE_VARS) <= OBJ_UMEM_SMALL_SIZE)) {
            _assert("sizeof(struct WAKE_VARS) <= OBJ_UMEM_SMALL_SIZE",
                    "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\sfx_jens.c", 2141);
        }
        wake->inst = &object_CreateInstanceCopy("wake")->inst;
        if (wake->inst == NULL) {
            _assert("wake->inst != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\sfx_jens.c", 2144);
        }
        object_SetMeshFormat(wake->inst, NULL, EFFECT_MESH_FORMAT | HAL_MESH_NO_FOG, 0);
        wake->inst2 = &object_CreateInstanceCopy("wake")->inst;
        if (wake->inst2 == NULL) {
            _assert("wake->inst2 != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\sfx_jens.c", 2148);
        }
        object_SetMeshFormat(wake->inst2, NULL, EFFECT_MESH_FORMAT | HAL_MESH_NO_FOG, 0);

        wake->common = *new_msg->common;
        hal_vec_Cross(&side, &wake->common.down, &wake->common.dir);
        offset = RANDOM_SPREAD(new_msg->spread);
        spray_pos.x = side.x * offset + wake->common.pos.x;
        spray_pos.y = side.y * offset + wake->common.pos.y;
        spray_pos.z = side.z * offset + wake->common.pos.z;
        sfx_jens_CreateWakeSpray(new_msg->parent, &spray_pos, new_msg->spray_offset, new_msg->spray_size,
                                 new_msg->spray_speed, new_msg->spray_colors);
        /* note: nothing reads these two again */
        wake->start_dir = wake->common.dir;
        wake->start_down = wake->common.down;

        wake->common.pos.x -= side.x * new_msg->spread;
        wake->common.pos.y -= side.y * new_msg->spread;
        wake->common.pos.z -= side.z * new_msg->spread;
        hal_quat_SetAxisAngle(&quat, &side, 5.0f);
        hal_quat_SetAxisAngle(&quat_a, &wake->common.dir, new_msg->roll);
        hal_quat_Multiply(&quat, &quat_a, &quat_b);
        quat_a = quat_b;
        hal_quat_SetAxisAngle(&quat_b, &wake->common.down, new_msg->yaw);
        hal_quat_Multiply(&quat_a, &quat_b, &quat);
        hal_quat_RotateVector(&quat, &wake->common.dir, &wake->common.dir);
        hal_quat_RotateVector(&quat, &wake->common.down, &wake->common.down);

        wake->common2 = *new_msg->common;
        wake->common2.pos.x += side.x * new_msg->spread;
        wake->common2.pos.y += side.y * new_msg->spread;
        wake->common2.pos.z += side.z * new_msg->spread;
        hal_quat_SetAxisAngle(&quat, &side, 5.0f);
        hal_quat_SetAxisAngle(&quat_a, &wake->common2.dir, -new_msg->roll);
        hal_quat_Multiply(&quat, &quat_a, &quat_b);
        quat_a = quat_b;
        hal_quat_SetAxisAngle(&quat_b, &wake->common2.down, -new_msg->yaw);
        hal_quat_Multiply(&quat_a, &quat_b, &quat);
        hal_quat_RotateVector(&quat, &wake->common2.dir, &wake->common2.dir);
        hal_quat_RotateVector(&quat, &wake->common2.down, &wake->common2.down);

        wake->rgba.r = new_msg->rgba->r;
        wake->rgba.g = new_msg->rgba->g;
        wake->rgba.b = new_msg->rgba->b;
        wake->rgba.a = 0xff;
        object_TintInstance(wake->inst, &wake->rgba);
        object_TintInstance(wake->inst2, &wake->rgba);
        wake->radius = wake->inst->obj->radius;
        wake->scale.x = 0.2f;
        wake->scale.y = 0.2f;
        wake->scale.z = 0.2f * new_msg->length;
        wake->grow[0] = 0.2f;
        wake->grow[1] = 0.2f;
        wake->grow[2] = 0.4f * new_msg->length;
        wake->age = 0.0f;
        wake->rate = new_msg->rate;
        message_JoinGroup(group_ids[GROUP_EFFECTS], obj);
        break;

    case MSG_DELETE:
        object_FreeInstance(wake->inst);
        object_FreeInstance(wake->inst2);
        break;

    case MSG_UPDATE:
        dt = *(float *)data;
        wake->age += dt * wake->rate;
        if (wake->age < 1.0f) {
            wake->rgba.a = (uchar)(255.0f - 255.0f * wake->age);
            object_TintInstance(wake->inst, &wake->rgba);
            object_TintInstance(wake->inst2, &wake->rgba);
            wake->scale.x += wake->grow[0] * dt * wake->rate;
            wake->scale.y += wake->grow[1] * dt * wake->rate;
            wake->scale.z += wake->grow[2] * dt * wake->rate;
            wake->common.pos.y += 0.2f * dt;
            wake->common2.pos.y += 0.2f * dt;
        } else {
            message_DeleteObject(obj->id);
            return 1;
        }
        break;

    case MSG_DRAW:
        draw = data;
        obj_common_MakeMatrixPerAxis(&wake->inst->parts[0].matrix, &wake->common, &wake->scale);
        object_DrawInstance(draw->view, wake->inst, &wake->common.pos, wake->radius);
        obj_common_MakeMatrixPerAxis(&wake->inst2->parts[0].matrix, &wake->common2, &wake->scale);
        object_DrawInstance(draw->view, wake->inst2, &wake->common2.pos, wake->radius);
        break;
    }
    return 1;
}

/* Creates the emitter of a wake's spray at pos, which then moves with the object Parent at offset in its
   frame, and returns the emitter's id. The drops leave upward, turned by up to 15 degrees about each of
   the emitter's two axes, and are pulled down by sfx_drop_force. They are seen to fly at four times speed,
   since particle.c draws its sprites four times as far out as they have moved. They start at half of
   size and grow to three times that. colors is a ramp of 16, or NULL for one of particle_colors: the one
   from 48 on in level 4, else the one from 32 on. */
ushort __cdecl sfx_jens_CreateWakeSpray(ushort Parent, hal_vec3 *pos, hal_vec3 *offset, float size,
                                        float speed, hal_rgba *colors)
{
    particle_desc desc;
    float start_size;
    float end_size;
    ushort emitter;

    if (Parent == NODE_NIL) {
        _assert("Parent != NODE_NIL", "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\sfx_jens.c", 2035);
    }
    start_size = 1.0f * size * 0.5f;
    end_size = 3.0f * size * 0.5f;
    desc.cull_radius = 5.0f;
    desc.pos = *pos;
    desc.velocity.x = 0.0f;
    desc.velocity.y = -1.0f * speed;
    desc.velocity.z = 0.0f;
    desc.speed_random = 0.0f;
    desc.dir.x = 0.0f;
    desc.dir.y = 0.0f;
    desc.dir.z = 1.0f;
    desc.side.x = 1.0f;
    desc.side.y = 0.0f;
    desc.side.z = 0.0f;
    desc.radius = 0.025f;
    desc.spread_dir = 30;
    desc.spread_side = 30;
    desc.rate = 10.0f;
    desc.rate_random = 0.0f;
    desc.rate_decay = 0.0f;
    desc.life = 0.5f;
    desc.life_random = 0.0f;
    desc.drag = 0.05f;
    desc.field_0x58 = 1.0f;
    desc.field_0x5c = 0.0f;
    desc.frames = &particle_mats[14];
    desc.num_frames = 1;
    if (colors == NULL) {
        switch (game_level) {
        case LEVEL_GERRARD_V:
            desc.colors = &particle_colors[48];
            break;
        default:
            desc.colors = &particle_colors[32];
            break;
        }
        desc.num_colors = PARTICLE_RAMP_COLORS;
    } else {
        desc.colors = colors;
        desc.num_colors = PARTICLE_RAMP_COLORS;
    }
    desc.start_size = (ushort)(256.0f * start_size + 1.0f);
    desc.end_size = (ushort)(256.0f * end_size + 1.0f);
    desc.count = 5;
    desc.mesh_flags = EFFECT_MESH_FORMAT;
    desc.flags = PARTICLE_TRANSPARENT | PARTICLE_FOLLOW_DIR;
    emitter = particle_CreateEmitter(&desc);
    particle_AddAttachment(emitter, &sfx_drop_force);
    particle_FollowObject(emitter, Parent, offset, 0.0f);
    return emitter;
}

/* Creates the wake of a player's craft, not more often than every 4/30 of a second, or 8/30 with
   reduced_fx: like sfx_jens_CreateWake's, but in the colors of dust where the craft is not over liquid,
   and in level 13 with blobs and sparks from the surface below, even when the craft stands still.
   Nothing happens before the water effects are loaded. */
void __cdecl sfx_jens_CreateCraftWake(ushort parent, obj_common *common, float width, float yaw, float roll,
                                      float length, float duration, hal_vec3 *spray_offset,
                                      float spray_size)
{
    WAKE_NEW_MSG new_msg;
    BLOB_NEW_MSG blob_msg;
    hal_vec3 blob_pos;
    hal_rgba rgba;
    hal_rgba splash_rgba;
    float dist;
    float blob_size;
    int liquid;
    int count;
    int i;

    if (!sfx_water_loaded || game_time < sfx_wake_time) {
        return;
    }
    sfx_wake_time = 0.033333335f * (reduced_fx ? 8.0f : 4.0f) + game_time;
    if (length > 0.0f && hal_vec_Length(&common->vel) > 0.0f) {
        liquid = hmap_IsLiquid(common->pos.x, common->pos.z, &hmap_reserved);
        if (liquid == 0) {
            new_msg.rgba = new_msg.spray_colors = explosions_dust_colors;
        } else {
            new_msg.rgba = &sfx_wake_rgba;
            new_msg.spray_colors = NULL;
        }
        new_msg.common = common;
        new_msg.spread = width / 2.0f;
        new_msg.length = length;
        new_msg.yaw = yaw;
        new_msg.roll = roll;
        new_msg.rate = 1.0f / duration;
        new_msg.parent = parent;
        new_msg.spray_offset = spray_offset;
        new_msg.spray_size = spray_size;
        new_msg.spray_speed = 0.3f;
        message_CreateObject(sfx_jens_WakeHandler, &new_msg, OBJ_UMEM_LARGE, 15);
    }
    if (game_level == LEVEL_SULLUST) {
        rgba.r = 196;
        rgba.g = 96;
        rgba.b = 96;
        rgba.a = 255;
        splash_rgba.r = 166;
        splash_rgba.g = 57;
        splash_rgba.b = 28;
        splash_rgba.a = 255;
        /* farther away: fewer blobs, but larger ones */
        dist = sfx_jens_GetCameraDistance(&common->pos) / 2.5f;
        blob_size = dist * 0.05f;
        count = (int)(dist > 0.0f ? 7.0f / dist : 1.0f);
        if (count > 7) {
            count = 7;
        }
        blob_pos.x = common->pos.x;
        blob_pos.z = common->pos.z;
        blob_pos.y = hmap_GetHeight(blob_pos.x, blob_pos.z, &hmap_reserved, NULL);
        blob_msg.pos = &blob_pos;
        blob_msg.field_0x10 = NODE_NIL;
        blob_msg.rgba = &rgba;
        blob_msg.splash_rgba = &splash_rgba;
        for (i = 0; i < count; i++) {
            blob_msg.size = RANDOM_SPREAD(0.05f) + blob_size;
            if (blob_msg.size <= 0.0f) {
                blob_msg.size = MIN_SPRITE_SIZE;
            }
            message_CreateObject(sfx_jens_BlobHandler, &blob_msg, OBJ_UMEM_SMALL, 10);
        }
        sfx_jens_CreateSparks(&blob_pos, 0.1f, 0.5f);
    }
}
