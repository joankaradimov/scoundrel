#include "rs3d_decls.h"

/* sfx_holger.c: special effects that other objects start and that then run by themselves: explosion trails,
   flying debris, shock waves, and the ribbons behind missiles and points of the player's craft. Beside them
   it has the glows, the blinking lights on models: they are no objects of their own but an sfx_glow that
   whoever has the model keeps beside it, updates and draws. Which models have them, and of what kinds, is in
   sfx_model_flags; sfx_holger_Init marks the loaded models with it. */

#ifndef NODE_NIL
#define NODE_NIL 0xffff
#endif
#ifndef OBJ_UMEM_SMALL
#define OBJ_UMEM_SMALL 0x1
#endif
#ifndef OBJ_UMEM_OWN
#define OBJ_UMEM_OWN 0x4
#endif
#ifndef MSG_NEW
#define MSG_NEW 1
#endif
#ifndef MSG_DELETE
#define MSG_DELETE 2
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
#ifndef HAL_MESH_DITHER_SHIFT
#define HAL_MESH_DITHER_SHIFT 22 /* an index into hal_dither_modes; 0 takes the mode of the game */
#endif
#ifndef HAL_MESH_DITHER_MASK
#define HAL_MESH_DITHER_MASK 0x1c00000 /* index into hal_dither_modes, 0 for the default mode */
#endif

#ifndef MSG_TRAIL_FADE_OUT
#define MSG_TRAIL_FADE_OUT 12 /* to a trail; other objects give the number other meanings */
#endif

#ifndef OBJECT_INST_KEEP_SPHERE
#define OBJECT_INST_KEEP_SPHERE 0x20
#endif
#ifndef PLAYER_CRAFT_HIDDEN
#define PLAYER_CRAFT_HIDDEN 0x100
#endif
#ifndef CAMERA_MODE_COCKPIT
#define CAMERA_MODE_COCKPIT 3
#endif

#ifndef HAL_MESH_UNLIT
#define HAL_MESH_UNLIT 0x100000
#endif
#ifndef HAL_FACE_TRANSPARENT
#define HAL_FACE_TRANSPARENT 0x2
#endif
#ifndef HAL_FACE_TEXTURED
#define HAL_FACE_TEXTURED 0x4
#endif
#ifndef HAL_FACE_QUAD
#define HAL_FACE_QUAD 0x8
#endif
#ifndef HAL_FACE_VERTEX_COLORS
#define HAL_FACE_VERTEX_COLORS 0x10
#endif
#ifndef HAL_FACE_DOUBLE_SIDED
#define HAL_FACE_DOUBLE_SIDED 0x80
#endif
#ifndef HAL_UV_ONE
#define HAL_UV_ONE 0x1000 /* 1.0 in a texture coordinate */
#endif
#ifndef TRAIL_QUAD_MODE
#define TRAIL_QUAD_MODE 0xd0c9005 /* hal_quad_gouraud in dwords: 13 long, verts at 3, colors at 9, uv at 5 */
#endif

#ifndef SFX_SPRITE_ROTATED
#define SFX_SPRITE_ROTATED 0x1
#endif
#ifndef SFX_SPRITE_TRANSPARENT
#define SFX_SPRITE_TRANSPARENT 0x100
#endif
#ifndef SFX_SPRITE_COLORED
#define SFX_SPRITE_COLORED 0x200
#endif

#ifndef TRAIL_QUADS
#define TRAIL_QUADS 7
#endif
#ifndef TRAIL_PAIRS
#define TRAIL_PAIRS 8 /* pairs of vertices, used in a ring */
#endif

/* sfx_glow.kind: an index into the sfx_glow_ tables and two flags, or no glow at all */
#ifndef GLOW_KIND_MASK
#define GLOW_KIND_MASK 0x1f
#endif
#ifndef GLOW_WIDE
#define GLOW_WIDE 0x40 /* seen from a wider angle */
#endif
#ifndef GLOW_LIST
#define GLOW_LIST 0x80 /* vars.more holds node glows */
#endif
#ifndef GLOW_NONE
#define GLOW_NONE 0xff
#endif
#ifndef MAX_LIST_GLOWS
#define MAX_LIST_GLOWS 12
#endif

/* sfx_glow.fade: the steps of the blinking */
#ifndef GLOW_ON
#define GLOW_ON 0
#endif
#ifndef GLOW_FADING_OUT
#define GLOW_FADING_OUT 1
#endif
#ifndef GLOW_OFF
#define GLOW_OFF 2
#endif
#ifndef GLOW_FADING_IN
#define GLOW_FADING_IN 3
#endif

#ifndef EFFECT_MESH_FORMAT
/* hal_mesh.format of an effect's mesh: entry 4 of hal_dither_modes, and 4 in the field 0xe000000 */
#define EFFECT_MESH_FORMAT ((4 << HAL_MESH_DITHER_SHIFT) | 0x8000000)
#endif
#ifndef PARTICLE_RAMP_COLORS
#define PARTICLE_RAMP_COLORS 16 /* colors of one ramp in particle_colors */
#endif
#ifndef EXPLOSION_FRAMES
#define EXPLOSION_FRAMES 20     /* the frames in explosions_explo_tex */
#endif
#ifndef PARTICLE_RANDOM_FLIP
#define PARTICLE_RANDOM_FLIP 0x8
#endif
#ifndef PARTICLE_ANIM_ONCE
#define PARTICLE_ANIM_ONCE 0x10
#endif
#ifndef OBJECT_ANY_MATERIAL
#define OBJECT_ANY_MATERIAL 0xffff
#endif
/* a shock wave's kind: the index of its model in sfx_shock_models, and a flag */
#ifndef SHOCK_SMALL
#define SHOCK_SMALL 0           /* "shock_sml" */
#endif
#ifndef SHOCK_BIG
#define SHOCK_BIG 1             /* "shock_big" */
#endif
#ifndef SHOCK_EXPLOSION
#define SHOCK_EXPLOSION 2       /* a sphere with the frames of explosions_explo_tex */
#endif
#ifndef SHOCK_ION_EXPLOSION
#define SHOCK_ION_EXPLOSION 3   /* a sphere with the frames of explosions_iexplo_tx */
#endif
#ifndef SHOCK_KIND_MASK
#define SHOCK_KIND_MASK 0xff
#endif
#ifndef SHOCK_COLLAPSE
#define SHOCK_COLLAPSE 0x8000   /* full size at half its time, then down to nothing */
#endif
#ifndef PI
#define PI 3.1415927f
#endif
#ifndef CUTSCENE_LOGOS
#define CUTSCENE_LOGOS 19 /* the special cutscene with the logos, as an id and in game_level */
#endif

/* Creates a particle emitter of explosion sprites at common, which follows object parent unless that
   is NODE_NIL. The sprites live life seconds and grow from size / 8 to size / 6. A positive life
   plays the first 11 explosion frames at a fixed rate under a colour ramp; a negative one, whose
   absolute value counts, spreads all 20 frames over the life and has no ramp. Returns the emitter's
   object id. */
ushort __cdecl sfx_holger_CreateExplosionTrail(ushort parent, obj_common *common, float life,
                                               float rate, float size)
{
    ushort emitter;
    particle_desc desc;
    hal_vec3 offset;

    particle_InitDesc(&desc, common, 0);
    desc.frames = explosions_explo_tex;
    desc.num_frames = 11;
    desc.frame_rate = 30 * 256;
    desc.colors = &particle_colors[PARTICLE_RAMP_COLORS];
    desc.num_colors = PARTICLE_RAMP_COLORS;
    desc.flags |= PARTICLE_RANDOM_FLIP | PARTICLE_ANIM_ONCE;
    if (life < 0.0f) {
        desc.num_frames = EXPLOSION_FRAMES;
        desc.frame_rate = 0;
        desc.colors = NULL;
        desc.num_colors = 0;
        desc.flags &= ~PARTICLE_ANIM_ONCE;
        life = -life;
    }
    desc.start_size = (ushort)(int)(size / 8.0f * 256.0f);
    desc.end_size = (ushort)(int)(size / 6.0f * 256.0f);
    desc.field_0x58 = 1.0f;
    desc.velocity.x = desc.velocity.z = 0.0f;
    desc.velocity.y = 0.0f;
    desc.spread_dir = 0;
    desc.spread_side = 0;
    desc.radius = 0.0f;
    desc.drag = 0.8f;
    desc.mesh_flags |= EFFECT_MESH_FORMAT;
    desc.rate = rate;
    desc.life = life;
    emitter = particle_CreateEmitter(&desc);
    if (parent != NODE_NIL) {
        offset.x = 0.0f;
        offset.z = 0.0f;
        offset.y = 0.0f;
        particle_FollowObject(emitter, parent, &offset, 0.0f);
    }
    return emitter;
}

/* Creates a piece of flying debris at pos that moves with vel and trails explosion sprites; life,
   rate and size are its sfx_holger_CreateExplosionTrail's, and size sets the model's scale. One
   piece in four, and each with a negative size, whose absolute value counts, is a trail without the
   model, which gets life with its sign turned. The piece itself lasts up to 2 seconds, 1 without the
   model. */
void __cdecl sfx_holger_CreateDebris(hal_vec3 *pos, hal_vec3 *vel, float rate, float size,
                                     float life)
{
    DEBRIS_NEW_MSG new_msg;

    new_msg.pos = pos;
    new_msg.vel = vel;
    new_msg.life = life;
    new_msg.size = size;
    new_msg.rate = rate;
    message_CreateObject(sfx_holger_DebrisHandler, &new_msg, OBJ_UMEM_SMALL, 15);
}

/* Object handler of the debris sfx_holger_CreateDebris creates: a "debris1" model that tumbles and
   falls, or no model, which is slowed down and does not fall. Both bounce off the ground, burst on
   water and end with their life. MSG_NEW takes a DEBRIS_NEW_MSG, and makes a negative size in it
   positive. */
int __cdecl sfx_holger_DebrisHandler(message_obj *obj, ushort msg, void *data)
{
    DEBRIS_VARS *vars = obj->data;
    DEBRIS_NEW_MSG *new_msg;
    DRAW_MSG *draw;
    float dt;
    ray_hit ground;             /* the point below or above, and the normal there */
    hal_vec3 vec;
    hal_quat spin;
    float speed;
    float twice_dot;

    switch (msg) {
    case MSG_NEW:
        new_msg = data;
        vars->common.pos = *new_msg->pos;
        vars->common.vel = *new_msg->vel;
        vars->common.dir = vars->common.vel;
        /* note: clears z, though y is the vertical axis, and the test below reads it again */
        vars->common.dir.z = 0.0f;
        if (vars->common.dir.x == 0.0f && vars->common.dir.z == 0.0f) {
            vars->common.dir.x = 0.0f;
            vars->common.dir.y = 0.0f;
            vars->common.dir.z = 1.0f;
            vars->spin_rate = 360.0f;
        } else {
            vars->spin_rate = hal_vec_Normalize(&vars->common.dir) * 360.0f;
        }
        vars->common.down.x = 0.0f;
        vars->common.down.z = 0.0f;
        vars->common.down.y = 1.0f;
        obj->common = &vars->common;
        vars->spin_axis.x = -vars->common.vel.z;
        vars->spin_axis.y = 0.0f;
        vars->spin_axis.z = vars->common.vel.x;
        if (vars->spin_axis.x == 0.0f && vars->spin_axis.z == 0.0f) {
            vars->spin_axis.x = 1.0f;
        }
        hal_vec_Normalize(&vars->spin_axis);
        vars->gravity = 4.0f;
        vars->drag = 0.0f;
        vars->bounce = 0.5f;
        vars->life = 2.0f;
        vars->bounce_time = 0.0f;
        vars->scale = 0.05f * new_msg->size;
        if (vars->scale < 0.0f || (rand() & 3) == 0) {
            if (vars->scale < 0.0f) {
                new_msg->size = -new_msg->size;
            }
            vars->gravity = 0.0f;
            vars->drag = 0.8f;
            vars->inst = NULL;
            vars->life /= 2.0f;
        } else {
            vars->inst = object_CreateInstance("debris1");
        }
        message_JoinGroup(group_ids[GROUP_EFFECTS], obj);
        vars->trail = sfx_holger_CreateExplosionTrail(
            obj->id, obj->common, vars->inst == NULL ? -new_msg->life : new_msg->life,
            new_msg->rate, new_msg->size);
        break;

    case MSG_DELETE:
        if (vars->inst != NULL) {
            object_FreeInstance(vars->inst);
        }
        break;

    case MSG_UPDATE:
        dt = *(float *)data;
        /* note: MSG_NEW sets no negative life; one would not run down, but gain 1 a bounce */
        if (vars->life >= 0.0f) {
            vars->life -= dt;
            if (vars->life < 0.0f) {
                message_DeleteObject(obj->id);
                return 1;
            }
        }
        vars->bounce_time += dt;
        /* y points down: a smaller height is above the piece */
        if (hmap_GetHeight(vars->common.pos.x, vars->common.pos.z, &hmap_reserved, &ground) <
            vars->common.pos.y) {
            if (hmap_IsLiquid(vars->common.pos.x, vars->common.pos.z, NULL) == 1) {
                sfx_jens_CreateLaserHit(&vars->common.pos, &vars->common.dir, NODE_NIL, 0);
                vars->life = 0.0f;
                break;
            }
            speed = hal_vec_NormalizeCopy(&vec, &vars->common.vel);
            twice_dot = (vec.x * ground.normal.x + vec.y * ground.normal.y + vec.z * ground.normal.z) * 2.0f;
            if (twice_dot > 0.0f) {
                if (vars->bounce_time < 0.25f &&
                    vars->common.vel.x * vars->common.vel.x +
                            vars->common.vel.z * vars->common.vel.z <
                        0.040000003f) {
                    speed = 0.0f;
                }
                vars->bounce_time = 0.0f;
                speed *= vars->bounce;
                if (speed < 0.01f) {
                    vars->common.vel.z = 0.0f;
                    vars->common.vel.y = 0.0f;
                    vars->common.vel.x = 0.0f;
                } else {
                    if (vars->life < 0.0f) {
                        vars->life += 1.0f;
                        if (vars->life >= 0.0f) {
                            vars->life = 0.0f;
                            break;
                        }
                    }
                    vars->common.vel.x = (vec.x - twice_dot * ground.normal.x) * speed;
                    vars->common.vel.y = (vec.y - twice_dot * ground.normal.y) * speed;
                    vars->common.vel.z = (vec.z - twice_dot * ground.normal.z) * speed;
                }
            }
        }
        vars->common.pos.x += vars->common.vel.x * dt;
        vars->common.pos.y += vars->common.vel.y * dt;
        vars->common.pos.z += vars->common.vel.z * dt;
        vars->common.vel.y += vars->gravity * dt;
        vars->common.vel.x -= vars->common.vel.x * vars->drag * dt;
        vars->common.vel.y -= vars->common.vel.y * vars->drag * dt;
        vars->common.vel.z -= vars->common.vel.z * vars->drag * dt;
        hal_quat_SetAxisAngle(&spin, &vars->spin_axis, vars->spin_rate * dt);
        vec = vars->common.dir;
        hal_quat_RotateVector(&spin, &vec, &vars->common.dir);
        vec = vars->common.down;
        hal_quat_RotateVector(&spin, &vec, &vars->common.down);
        obj_common_Orthonormalize(&vars->common);
        break;

    case MSG_DRAW:
        draw = data;
        if (vars->inst != NULL) {
            obj_common_MakeMatrix(&vars->inst->parts[0].matrix, &vars->common, vars->scale);
            object_DrawInstance(draw->view, vars->inst, &vars->common.pos, 1.0f);
        }
        break;
    }
    return 1;
}

/* Picks a random unit vector less than spread degrees off straight up, tilted by tilt_x degrees
   about X and then by tilt_y degrees about Y, writes it to dir and radius times it to pos. A spread
   of 0 gives straight up before the tilt. */
void __cdecl sfx_holger_GetRandomDir(hal_vec3 *pos, hal_vec3 *dir, float radius, int spread,
                                     int tilt_x, int tilt_y)
{
    hal_matrix rot;

    hal_mtx_SetRotateX(&rot, (float)(spread == 0 ? 0 : rand() % spread));
    hal_mtx_RotateY(&rot, (float)rand());
    if (tilt_x != 0) {
        hal_mtx_RotateX(&rot, (float)tilt_x);
    }
    if (tilt_y != 0) {
        hal_mtx_RotateY(&rot, (float)tilt_y);
    }
    dir->x = -rot.rot[1];
    dir->y = -rot.rot[4];
    dir->z = -rot.rot[7];
    pos->x = dir->x * radius;
    pos->y = dir->y * radius;
    pos->z = dir->z * radius;
}

/* sfx_holger_GetRandomDir with base_x degrees added to the random angle off straight up. Nothing
   calls it. */
void __cdecl sfx_holger_GetRandomDirOffset(hal_vec3 *pos, hal_vec3 *dir, float radius, int spread,
                                           int base_x, int tilt_x, int tilt_y)
{
    hal_matrix rot;

    hal_mtx_SetRotateX(&rot, (float)(base_x + (spread == 0 ? 0 : rand() % spread)));
    hal_mtx_RotateY(&rot, (float)rand());
    if (tilt_x != 0) {
        hal_mtx_RotateX(&rot, (float)tilt_x);
    }
    if (tilt_y != 0) {
        hal_mtx_RotateY(&rot, (float)tilt_y);
    }
    dir->x = -rot.rot[1];
    dir->y = -rot.rot[4];
    dir->z = -rot.rot[7];
    pos->x = dir->x * radius;
    pos->y = dir->y * radius;
    pos->z = dir->z * radius;
}

/* Multiplies v by one random factor from min to max. */
void __cdecl sfx_holger_ScaleRandom(hal_vec3 *v, float min, float max)
{
    float factor;

    factor = (float)(rand() & 0xfff) * (max - min) / 4095.0f + min;
    v->x *= factor;
    v->y *= factor;
    v->z *= factor;
}

/* Creates a shock wave at common, whose vel holds the scale of each of its axes; the other arguments
   are sfx_holger_CreateShock's. With reduced_fx set, waves of kind SHOCK_SMALL and SHOCK_BIG without
   a flag are left out, except on level 19. */
void __cdecl sfx_holger_CreateShockObject(int kind, obj_common *common, hal_rgba *color,
                                          float start_size, float end_size, float duration)
{
    SHOCK_NEW_MSG new_msg;

    if (reduced_fx && (kind == SHOCK_SMALL || kind == SHOCK_BIG) && game_level != CUTSCENE_LOGOS) {
        return;
    }
    new_msg.common = common;
    new_msg.color = color;
    new_msg.kind = kind;
    new_msg.start_size = start_size;
    new_msg.end_size = end_size;
    new_msg.duration = duration;
    message_CreateObject(sfx_holger_ShockHandler, &new_msg, OBJ_UMEM_SMALL, 15);
}

/* Object handler of the shock waves sfx_holger_CreateShockObject creates: an instance of its own of
   the kind's model that changes its size, spins about its vertical axis and fades out. MSG_NEW takes
   a SHOCK_NEW_MSG. */
int __cdecl sfx_holger_ShockHandler(message_obj *obj, ushort msg, void *data)
{
    SHOCK_VARS *vars = obj->data;
    SHOCK_NEW_MSG *new_msg;
    DRAW_MSG *draw;
    float dt;
    float scale;
    hal_vec3 draw_scale;
    hal_matrix spin;

    switch (msg) {
    case MSG_NEW:
        new_msg = data;
        vars->common = *new_msg->common;
        obj->common = &vars->common;
        vars->kind = new_msg->kind;
        vars->inst = object_CreateInstanceCopy(
            sfx_shock_models[vars->kind & SHOCK_KIND_MASK]);
        vars->inst->mesh.format =
            (vars->inst->mesh.format & ~(HAL_MESH_DITHER_MASK | 0xe000000)) | EFFECT_MESH_FORMAT;
        vars->start_size = 1.0f * new_msg->start_size;
        vars->size_range = new_msg->end_size - new_msg->start_size;
        vars->life = 1.0f;
        vars->spin_rate = 640.0f;
        vars->spin = 0.0f;
        vars->fade_rate = 1.0f / new_msg->duration;
        if (new_msg->color == NULL) {
            vars->color.r = 0xff;
            vars->color.g = 0xff;
            vars->color.b = 0xff;
        } else {
            vars->color = *new_msg->color;
        }
        message_JoinGroup(group_ids[GROUP_EFFECTS], obj);
        break;

    case MSG_DELETE:
        object_FreeInstance(&vars->inst->inst);
        break;

    case MSG_UPDATE:
        dt = *(float *)data;
        vars->life -= dt * vars->fade_rate;
        if (vars->life <= 0.0f) {
            message_DeleteObject(obj->id);
            return 1;
        }
        vars->spin += vars->spin_rate * dt;
        break;

    case MSG_DRAW:
        draw = data;
        vars->color.a = (uchar)(int)(255.0f * vars->life);
        object_TintInstance(&vars->inst->inst, &vars->color);
        if ((vars->kind & SHOCK_KIND_MASK) == SHOCK_EXPLOSION) {
            object_ReplaceFaceMaterial(&vars->inst->mesh, OBJECT_ANY_MATERIAL,
                                       explosions_explo_tex[(int)((1.0f - vars->life) *
                                                                  EXPLOSION_FRAMES)]);
        } else if ((vars->kind & SHOCK_KIND_MASK) == SHOCK_ION_EXPLOSION) {
            object_ReplaceFaceMaterial(&vars->inst->mesh, OBJECT_ANY_MATERIAL,
                                       explosions_iexplo_tx[(int)((1.0f - vars->life) * 6.0f)]);
        }
        if (!(vars->kind & SHOCK_COLLAPSE)) {
            scale = (float)(vars->start_size +
                            sin((1.0f - vars->life) * PI / 2.0f) * vars->size_range);
        } else if (vars->life > 0.5f) {
            scale = (float)(vars->start_size +
                            sin((1.0f - vars->life) * PI) * vars->size_range);
        } else {
            scale = (float)(sin((1.0f - vars->life) * PI) *
                            (vars->start_size + vars->size_range));
        }
        draw_scale.x = vars->common.vel.x * scale;
        draw_scale.y = vars->common.vel.y * scale;
        draw_scale.z = vars->common.vel.z * scale;
        obj_common_MakeMatrixPerAxis(&vars->inst->inst.parts[0].matrix, &vars->common, &draw_scale);
        hal_mtx_SetRotateY(&spin, vars->spin);
        hal_mtx_Multiply(&vars->inst->inst.parts[0].matrix, &spin,
                         &vars->inst->inst.parts[0].matrix);
        object_DrawInstance(draw->view, &vars->inst->inst, &vars->common.pos, scale * 2.0f);
        break;
    }
    return 1;
}

/* Creates a shock wave at pos, and has craft_CheckShock play the force feedback when it is near the
   player's craft. kind is a SHOCK_ kind: the wave grows from start_size to end_size over duration
   seconds, or, with SHOCK_COLLAPSE, reaches end_size at half of duration and shrinks to nothing.
   world_down is its down vector, straight down when NULL (see the note on any other); y_scale scales
   its height. The alpha of color is not used; NULL is white. */
void __cdecl sfx_holger_CreateShock(int kind, hal_vec3 *pos, hal_vec3 *world_down, hal_rgba *color,
                                    float start_size, float end_size, float y_scale,
                                    float duration)
{
    obj_common common;

    craft_CheckShock(NULL, pos, start_size, end_size, duration);
    common.pos = *pos;
    if (world_down != NULL) {
        common.down = *world_down;
    } else {
        common.down.x = 0.0f;
        common.down.y = 1.0f;
        common.down.z = 0.0f;
    }
    /* note: obj_common_Orthonormalize keeps the direction of dir and turns down square to it, so the
       wave stands as world_down says only where this dir is square to it already, as it is for
       straight down; the vectors tie_fighter_Die and three effects of cutscene_TriggerEffect give come
       out turned, and straight up, (0, -1, 0), would too */
    common.dir.x = 1.0f - common.down.x;
    common.dir.y = 1.0f - common.down.y;
    common.dir.z = 1.0f - common.down.z;
    common.vel.x = 1.0f;
    common.vel.y = y_scale;
    common.vel.z = 1.0f;
    obj_common_Orthonormalize(&common);
    sfx_holger_CreateShockObject(kind, &common, color, start_size, end_size, duration);
}

/* sfx_holger_CreateShock for a SHOCK_SMALL wave of unscaled height, without the force feedback. */
void __cdecl sfx_holger_CreateSmallShock(hal_vec3 *pos, hal_vec3 *world_down, hal_rgba *color,
                                         float start_size, float end_size, float duration)
{
    obj_common common;

    common.pos = *pos;
    if (world_down != NULL) {
        common.down = *world_down;
    } else {
        common.down.x = 0.0f;
        common.down.y = 1.0f;
        common.down.z = 0.0f;
    }
    common.dir.x = 1.0f - common.down.x;
    common.dir.y = 1.0f - common.down.y;
    common.dir.z = 1.0f - common.down.z;
    common.vel.x = common.vel.y = common.vel.z = 1.0f;
    obj_common_Orthonormalize(&common);
    sfx_holger_CreateShockObject(SHOCK_SMALL, &common, color, start_size, end_size, duration);
}

/* sfx_holger_CreateSmallShock for a wave that starts as good as at a point. */
void __cdecl sfx_holger_CreatePointShock(hal_vec3 *pos, hal_vec3 *world_down, hal_rgba *color,
                                              float end_size, float duration)
{
    sfx_holger_CreateSmallShock(pos, world_down, color, 0.0001f, end_size, duration);
}

/* Creates a trail that follows object parent at offset, which is in the parent's own axes. width is
   how far the trail reaches to either side, half of its breadth. The trail adds 210 / life points a
   second, life being at least 1. color NULL is half transparent white; with color_list color is the
   first of a list. Without parent_cant_die the trail watches the parent and runs out when it goes.
   Returns the trail's object id, or NODE_NIL when there is no such parent. */
ushort __cdecl sfx_holger_CreateTrail(ushort parent, float width, short life,
                                      hal_vec3 *offset, hal_rgba *color, char parent_cant_die,
                                      char color_list)
{
    message_obj *parent_obj;
    TRAIL_NEW_MSG new_msg;

    parent_obj = message_GetObject(parent);
    if (parent_obj == NULL) {
        return NODE_NIL;
    }
    new_msg.parent = parent;
    new_msg.parent_cant_die = parent_cant_die;
    new_msg.color_list = color_list;
    new_msg.offset = offset;
    new_msg.life = life;
    if (new_msg.life < 1) {
        new_msg.life = 1;
    }
    new_msg.width = width;
    new_msg.group = -1;
    new_msg.color = color;
    return message_CreateObject(sfx_holger_TrailHandler, &new_msg, OBJ_UMEM_OWN,
                                parent_obj->priority + 1);
}

/* The object handler of a trail: a ribbon of up to TRAIL_QUADS quads behind its parent object.
   MSG_NEW takes a TRAIL_NEW_MSG. Its group is the number of a point group of the parent's model, whose point
   `node` the trail follows, or negative: then the trail follows the parent's position moved by offset, along
   the parent's own axes, which has to be given. Its life is the time a point stays in the ribbon, in thirtieths of
   a second. Its color is one color, or with color_list the first of several, one for each edge from the oldest on,
   which all have the first one's alpha; the list is not copied, each draw reads it again. NULL is half
   transparent white. MSG_UPDATE takes the time step as a float,
   MSG_DRAW a DRAW_MSG. The trail deletes itself when it has faded out after MSG_TRAIL_FADE_OUT, and, unless it was
   made with parent_cant_die, a few thirtieths of a second after the parent was deleted. */
int __cdecl sfx_holger_TrailHandler(message_obj *obj, ushort msg, void *data)
{
    TRAIL_VARS *vars;
    TRAIL_NEW_MSG *new_msg;
    DRAW_MSG *draw;
    hal_quad_gouraud *quad;
    hal_vec3 pos;     /* the ribbon's newest point, from last_pos; then half the way from the newest to the oldest */
    hal_vec3 side;    /* from pos to the ribbon's edge; then the middle of the ribbon */
    obj_common point; /* the point followed; then distances in the vertices' units */
    int i;

    vars = obj->data;
    switch (msg) {
    case MSG_NEW:
        new_msg = data;
        vars = gsys_malloc(sizeof(TRAIL_VARS), 0);
        obj->data = vars;
        if (vars == NULL) {
            _assert("vars != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\sfx_holger.c", 662);
        }
        vars->watch_group =
            new_msg->parent_cant_die ? NODE_NIL : message_CreateWatchGroup(NODE_NIL, new_msg->parent);
        if (!new_msg->parent_cant_die && vars->watch_group == NODE_NIL) {
            _assert("((TRAIL_NEW_MSG *)msg)->parent_cant_die || vars->watch_group != NODE_NIL",
                    "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\sfx_holger.c", 667);
        }
        vars->parent = new_msg->parent;

        gsys_memcpy(&vars->mesh, &sfx_trail_mesh, sizeof(sfx_trail_model));
        vars->mesh.node.meshes = &vars->mesh.mesh;
        vars->mesh.mesh.list.face = &vars->mesh.group;
        vars->mesh.mesh.vertices = vars->verts;
        vars->mesh.group.faces = vars->mesh.quads;

        if (new_msg->color == NULL) {
            vars->color.r = vars->color.g = vars->color.b = 0xff;
            vars->color.a = 0x80;
        } else {
            vars->color = *new_msg->color;
        }
        quad = vars->mesh.quads;
        for (i = 0; i < TRAIL_QUADS; i++) {
            quad->colors[0] = vars->color;
            quad->colors[1] = vars->color;
            quad->colors[2] = vars->color;
            quad->colors[3] = vars->color;
            quad++;
        }

        vars->updated = 0;
        vars->shrink = 0;
        vars->fade = 0;
        vars->colors = new_msg->color_list ? new_msg->color : NULL;
        vars->count = 0;
        vars->segments = TRAIL_QUADS - 1;
        vars->width = new_msg->width;
        vars->group = new_msg->group;
        vars->node = new_msg->node;
        if (new_msg->offset != NULL) {
            vars->offset = *new_msg->offset;
        }
        vars->pairs_due = 0.0f;
        vars->step = 210.0f / new_msg->life;
        message_JoinGroup(group_ids[GROUP_EFFECTS], obj);
        sfx_trail_count++;
        break;

    case MSG_DELETE:
        message_FreeGroup(vars->watch_group);
        sfx_trail_count--;
        break;

    case MSG_TRAIL_FADE_OUT:
        vars->fade = 0x80;
        break;

    case MSG_UPDATE:
        /* note: only MSG_NEW writes shrink, a zero */
        if (vars->shrink != 0
            || (vars->watch_group != NODE_NIL && message_GetWatchedObject(vars->watch_group) == NODE_NIL)) {
            /* the parent is gone (or shrink is set): one segment less in 1/30 second; in the original with each
               update */
            i = vars->segments - frame_time_Count(*(float *)data);
            if (i <= 0) {
                message_DeleteObject(obj->id);
                return 1;
            }
            vars->segments = (ushort)i;
        } else {
            vars->updated = 1;
            vars->pairs_due = vars->step * *(float *)data + vars->pairs_due;
            if (vars->fade != 0) {
                float amount;

                amount = vars->fade * 2.0f * *(float *)data;
                quad = vars->mesh.quads;
                if (vars->mesh.quads[0].colors[0].a <= amount) {
                    message_DeleteObject(obj->id);
                    return 1;
                }
                for (i = TRAIL_QUADS; i > 0; i--, quad++) {
                    quad->colors[0].a = (uchar)(quad->colors[0].a - amount);
                    quad->colors[1].a = (uchar)(quad->colors[1].a - amount);
                    quad->colors[2].a = (uchar)(quad->colors[2].a - amount);
                    quad->colors[3].a = (uchar)(quad->colors[3].a - amount);
                }
            }
        }
        break;

    case MSG_DRAW:
        draw = data;
        if (vars->updated
            && (vars->watch_group == NODE_NIL || message_GetWatchedObject(vars->watch_group) != NODE_NIL)) {
            obj_common *parent;

            parent = vars->watch_group != NODE_NIL ? message_GetCommon(message_GetWatchedObject(vars->watch_group))
                                                   : message_GetCommon(vars->parent);
            if (parent != NULL) {
                hal_vec3s *vert;

                if (vars->count == 0) {
                    vars->last_pos = parent->pos;
                    hal_mtx_SetTranslate(&vars->mesh.node.matrix, vars->last_pos.x, vars->last_pos.y,
                                         vars->last_pos.z);
                }

                if (vars->group >= 0) {
                    object_inst *inst;

                    inst = vars->watch_group != NODE_NIL
                               ? message_GetObject(message_GetWatchedObject(vars->watch_group))->inst
                               : message_GetObject(vars->parent)->inst;
                    object_GetGroupPoint(inst, NULL, vars->node, &vars->group, &point, NULL, 0);
                    hal_vec_Cross(&side, &point.dir, &point.down);
                    pos = point.pos;
                } else {
                    hal_matrix parent_mtx;

                    obj_common_MakeMatrix(&parent_mtx, parent, 1.0f);
                    hal_mtx_TransformPoint(&parent_mtx, &vars->offset, &pos);
                    side.x = pos.x - viewports[0].cam->matrix.pos[0];
                    side.y = pos.y - viewports[0].cam->matrix.pos[1];
                    side.z = pos.z - viewports[0].cam->matrix.pos[2];
                    hal_vec_Cross(&side, &parent->dir, &side);
                    hal_vec_Normalize(&side);
                    if (side.x > 0.0f) {
                        side.x = -side.x;
                        side.y = -side.y;
                        side.z = -side.z;
                    }
                }

                pos.x -= vars->last_pos.x;
                pos.y -= vars->last_pos.y;
                pos.z -= vars->last_pos.z;
                if (pos.x * pos.x + pos.y * pos.y + pos.z * pos.z > 4096.0f) {
                    /* the vertices are 8.8 fixed point: move their origin to the parent before they overflow */
                    vert = vars->verts;
                    point.pos.x = (parent->pos.x - vars->last_pos.x) * 256.0f;
                    point.pos.y = (parent->pos.y - vars->last_pos.y) * 256.0f;
                    point.pos.z = (parent->pos.z - vars->last_pos.z) * 256.0f;
                    pos.x -= parent->pos.x - vars->last_pos.x;
                    pos.y -= parent->pos.y - vars->last_pos.y;
                    pos.z -= parent->pos.z - vars->last_pos.z;
                    vars->last_pos = parent->pos;
                    hal_mtx_SetTranslate(&vars->mesh.node.matrix, vars->last_pos.x, vars->last_pos.y,
                                         vars->last_pos.z);
                    for (i = TRAIL_PAIRS * 2; i > 0; i--, vert++) {
                        vert->x = (short)(vert->x - point.pos.x);
                        vert->y = (short)(vert->y - point.pos.y);
                        vert->z = (short)(vert->z - point.pos.z);
                    }
                }

                side.x *= vars->width;
                side.y *= vars->width;
                side.z *= vars->width;
                if (vars->count == 0) {
                    vert = vars->verts;
                    vert[0].x = (short)((pos.x - side.x) * 256.0f);
                    vert[0].y = (short)((pos.y - side.y) * 256.0f);
                    vert[0].z = (short)((pos.z - side.z) * 256.0f);
                    vert[1].x = (short)((pos.x + side.x) * 256.0f);
                    vert[1].y = (short)((pos.y + side.y) * 256.0f);
                    vert[1].z = (short)((pos.z + side.z) * 256.0f);
                    vars->pairs_due = 0.0f;
                    vars->count++;
                } else if (vars->pairs_due > 1.0f) {
                    /* the pairs that fell due since the last one, evenly on the way from it to pos */
                    hal_vec3s last0;
                    hal_vec3s last1;
                    float n;

                    last0 = vars->verts[(vars->count - 1) % TRAIL_PAIRS * 2];
                    last1 = vars->verts[(vars->count - 1) % TRAIL_PAIRS * 2 + 1];
                    point.dir.x = (pos.x - side.x) * 256.0f - last0.x;
                    point.dir.y = (pos.y - side.y) * 256.0f - last0.y;
                    point.dir.z = (pos.z - side.z) * 256.0f - last0.z;
                    point.down.x = (pos.x + side.x) * 256.0f - last1.x;
                    point.down.y = (pos.y + side.y) * 256.0f - last1.y;
                    point.down.z = (pos.z + side.z) * 256.0f - last1.z;
                    for (n = 1.0f; vars->pairs_due - n > 0.0f; n += 1.0f) {
                        float part;

                        part = n / vars->pairs_due;
                        vert = &vars->verts[vars->count % TRAIL_PAIRS * 2];
                        vert[0].x = (short)(last0.x + point.dir.x * part);
                        vert[0].y = (short)(last0.y + point.dir.y * part);
                        vert[0].z = (short)(last0.z + point.dir.z * part);
                        vert[1].x = (short)(last1.x + point.down.x * part);
                        vert[1].y = (short)(last1.y + point.down.y * part);
                        vert[1].z = (short)(last1.z + point.down.z * part);
                        vars->count++;
                    }
                    vars->pairs_due -= n - 1.0f;
                }

                if (vars->pairs_due > 0.0f) {
                    /* the pair at the parent, which is not counted: the next draw writes it again */
                    vert = &vars->verts[vars->count % TRAIL_PAIRS * 2];
                    vert[0].x = (short)((pos.x - side.x) * 256.0f);
                    vert[0].y = (short)((pos.y - side.y) * 256.0f);
                    vert[0].z = (short)((pos.z - side.z) * 256.0f);
                    vert[1].x = (short)((pos.x + side.x) * 256.0f);
                    vert[1].y = (short)((pos.y + side.y) * 256.0f);
                    vert[1].z = (short)((pos.z + side.z) * 256.0f);
                }
                vars->updated = 0;
            }
        }

        if (vars->count > 1 || (vars->count > 0 && vars->pairs_due > 0.0f)) {
            int num_quads;
            int pair;         /* the oldest pair drawn */
            ushort num_pairs; /* the mesh is given the vertices of one pair more */
            hal_vec3s *newest;

            if (vars->pairs_due > 0.0f) {
                num_quads = vars->count;
                if (num_quads > vars->segments + 1) {
                    num_quads = vars->segments + 1;
                }
                pair = vars->count - num_quads;
                newest = &vars->verts[vars->count % TRAIL_PAIRS * 2];
                /* note: up to 8, all the ring has, and the mesh is given one pair more: 18 vertices of 16 */
                num_pairs = vars->count;
                if (num_pairs > TRAIL_PAIRS) {
                    num_pairs = TRAIL_PAIRS;
                }
            } else {
                num_quads = vars->count - 1;
                if (num_quads > vars->segments) {
                    num_quads = vars->segments;
                }
                pair = vars->count - (num_quads + 1);
                newest = &vars->verts[(vars->count - 1) % TRAIL_PAIRS * 2];
                num_pairs = vars->count;
                if (num_pairs > TRAIL_PAIRS - 1) {
                    num_pairs = TRAIL_PAIRS - 1;
                }
            }

            pair = pair % TRAIL_PAIRS;
            pos.x = (vars->verts[pair * 2].x - newest->x) / 512.0f;
            pos.y = (vars->verts[pair * 2].y - newest->y) / 512.0f;
            pos.z = (vars->verts[pair * 2].z - newest->z) / 512.0f;
            side.x = newest->x / 256.0f + vars->last_pos.x + pos.x;
            side.y = newest->y / 256.0f + vars->last_pos.y + pos.y;
            side.z = newest->z / 256.0f + vars->last_pos.z + pos.z;
            if (hal_IsSphereVisible(draw->view, NULL, &side,
                                    (float)sqrt(pos.x * pos.x + pos.y * pos.y + pos.z * pos.z), NULL)) {
                hal_rgba *colors;
                ushort v;
                short v_step;
                int parent_id;

                quad = vars->mesh.quads;
                colors = vars->colors;
                vars->mesh.group.face_num = num_quads;
                vars->mesh.mesh.vertex_num = num_pairs * 2 + 2;
                v = HAL_UV_ONE;
                v_step = (short)(v / num_quads);
                for (; num_quads > 0; num_quads--, quad++) {
                    quad->verts[0] = (ushort)(pair * 2);
                    quad->verts[1] = (ushort)(pair * 2 + 1);
                    pair = (pair + 1) % TRAIL_PAIRS;
                    quad->verts[3] = (ushort)(pair * 2);
                    quad->verts[2] = (ushort)(pair * 2 + 1);
                    quad->uv[3] = v;
                    quad->uv[1] = v;
                    v -= v_step;
                    quad->uv[7] = v;
                    quad->uv[5] = v;
                    if (colors != NULL) {
                        quad->colors[0].r = quad->colors[1].r = colors->r;
                        quad->colors[0].g = quad->colors[1].g = colors->g;
                        quad->colors[0].b = quad->colors[1].b = colors->b;
                        colors++;
                        quad->colors[2].r = quad->colors[3].r = colors->r;
                        quad->colors[2].g = quad->colors[3].g = colors->g;
                        quad->colors[2].b = quad->colors[3].b = colors->b;
                    }
                }

                parent_id = vars->watch_group != NODE_NIL ? message_GetWatchedObject(vars->watch_group)
                                                          : vars->parent;
                /* the player's own trails are not drawn while his craft is hidden or seen from inside */
                if (parent_id == add_craft_GetPlayerID(0)
                    && ((players[0].craft.flags & PLAYER_CRAFT_HIDDEN) != 0
                        || viewports[0].cam->mode == CAMERA_MODE_COCKPIT)) {
                    break;
                }
                vars->mesh.node.next = draw->view->nodes;
                if (vars->mesh.node.next != NULL) {
                    vars->mesh.node.next->prev = &vars->mesh.node;
                }
                draw->view->nodes = &vars->mesh.node;
                vars->mesh.node.prev = NULL;
            } else {
                num_quads = 0;
            }
        }
        break;
    }
    return 1;
}

/* Creates a trail that follows point `point` of the point group group_name of the parent's model, width to each side
   of it; life, at least 1, is the time a point stays in it, in thirtieths of a second. color NULL is half
   transparent white. parent_cant_die says that the parent outlives the
   trail, which then does not watch it. Returns the trail's object id, or NODE_NIL when the parent, its instance or
   the group is missing. */
ushort __cdecl sfx_holger_CreateNodeTrail(ushort parent, float width, short life, char *group_name, uchar point,
                                          hal_rgba *color, char parent_cant_die)
{
    message_obj *parent_obj;
    TRAIL_NEW_MSG new_msg;
    obj_common frame;
    ushort id;

    parent_obj = message_GetObject(parent);
    if (parent_obj != NULL && parent_obj->inst != NULL
        && object_GetGroupPoint(parent_obj->inst, group_name, point, &new_msg.group, &frame, NULL, 0)) {
        new_msg.node = point;
        new_msg.parent = parent;
        new_msg.parent_cant_die = parent_cant_die;
        new_msg.color_list = 0;
        new_msg.offset = NULL;
        new_msg.life = life;
        if (new_msg.life < 1) {
            new_msg.life = 1;
        }
        new_msg.width = width;
        new_msg.color = color;
        id = message_CreateObject(sfx_holger_TrailHandler, &new_msg, OBJ_UMEM_OWN, parent_obj->priority + 1);
        return id;
    }
    return NODE_NIL;
}

/* Has a trail fade out and then delete itself; does nothing for NODE_NIL. */
void __cdecl sfx_holger_FadeOutTrail(ushort trail_id)
{
    if (trail_id != NODE_NIL) {
        message_Send(trail_id, MSG_TRAIL_FADE_OUT, NULL);
    }
}

/* Adds glows of a kind (an index into the sfx_glow_ tables, GLOW_WIDE and GLOW_LIST) at the points of the model's
   point group node_name. gv->kind has to be set on entry: GLOW_NONE where there is no glow yet. point is the number
   of one point, or negative for all of them. All the points of a group with more than one, or of any group with
   GLOW_LIST in kind, go into gv's list, which is made when gv is GLOW_NONE and takes up to MAX_LIST_GLOWS; the
   function then returns true. One glow alone goes into gv itself, or into its list where it has one that
   is not full, and the function returns false. Without such a group gv becomes GLOW_NONE. */
bool __cdecl sfx_holger_AddGlow(sfx_glow *gv, object_inst *inst, char *node_name, uint kind, int point, ushort phase)
{
    int num_points;
    int index; /* of the point group; then of its points */

    num_points = object_GetPointCount(inst, node_name, &index);
    if (num_points > 0) {
        if ((num_points > 1 || (kind & GLOW_LIST) != 0) && point < 0) {
            /* note: a gv that holds one glow gets no list, and its sprite's next is taken for one */
            if (gv->kind == GLOW_NONE) {
                gv->kind = GLOW_LIST;
                gv->node = 0;
                gv->vars.more = gsys_malloc(MAX_LIST_GLOWS * sizeof(sfx_glow), 0);
                if (gv->vars.more == NULL) {
                    _assert("gv->vars.more != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\sfx_holger.c", 1187);
                }
            }
            for (index = 0; gv->node < MAX_LIST_GLOWS && index < num_points; index++, gv->node++) {
                gv->vars.more[gv->node].kind = GLOW_NONE;
                sfx_holger_AddGlow(&gv->vars.more[gv->node], inst, node_name, kind & ~GLOW_LIST, index, phase);
            }
            return true;
        }

        if (gv->kind != GLOW_NONE && (gv->kind & GLOW_LIST) != 0) {
            if (gv->node >= MAX_LIST_GLOWS) {
                return false;
            }
            gv->node++;
            gv = &gv->vars.more[gv->node - 1];
        }
        gv->kind = (uchar)kind;
        gv->fade = GLOW_ON;
        gv->phase = phase;
        gv->node = (uchar)index;
        gv->sub = (uchar)(point < 0 ? 0 : point);
        gv->slot = 0;
        gv->vars.sprite.flags = SFX_SPRITE_COLORED | SFX_SPRITE_TRANSPARENT | SFX_SPRITE_ROTATED;
        gv->vars.sprite.angle = 45.0f;
        gv->vars.sprite.pivot_y = 0;
        gv->vars.sprite.pivot_x = 0;
        gv->vars.sprite.height = sfx_glow_sizes[kind & GLOW_KIND_MASK];
        gv->vars.sprite.width = gv->vars.sprite.height;
        gv->vars.sprite.rgba = sfx_glow_colors[kind & GLOW_KIND_MASK];
        gv->vars.sprite.material = particle_mats[18];
    } else {
        /* note: a list that gv had is lost with its memory */
        gv->kind = GLOW_NONE;
    }
    return false;
}

/* Makes the glows that the flags of the instance's model ask for (hal_node.sfx_flags of its root, which
   sfx_holger_Init sets from sfx_model_flags), all with the same random phase. gv need not be set before; it is
   GLOW_NONE after when the model has none. Returns whether glows went into a list, not whether there are any. */
bool __cdecl sfx_holger_InitGlows(sfx_glow *gv, object_inst *inst)
{
    int listed;
    ushort phase;

    listed = 0;
    phase = (ushort)(rand() & 0x7ff);
    gv->kind = GLOW_NONE;
    if ((inst->obj->root->sfx_flags & 0xfffff) != 0) {
        if ((inst->obj->root->sfx_flags & 0x1) != 0) {
            listed |= sfx_holger_AddGlow(gv, inst, "glwa", 0, -1, phase);
        }
        if ((inst->obj->root->sfx_flags & 0x200) != 0) {
            listed |= sfx_holger_AddGlow(gv, inst, "glwa", 11, -1, phase);
        }
        if ((inst->obj->root->sfx_flags & 0x20) != 0) {
            listed |= sfx_holger_AddGlow(gv, inst, "glwa", 5, -1, phase);
        }
        if ((inst->obj->root->sfx_flags & 0x4000) != 0) {
            listed |= sfx_holger_AddGlow(gv, inst, "glwa", 15, -1, phase);
        }
        if ((inst->obj->root->sfx_flags & 0x2) != 0) {
            listed |= sfx_holger_AddGlow(gv, inst, "glwb", 3, -1, phase);
        }
        if ((inst->obj->root->sfx_flags & 0x400) != 0) {
            listed |= sfx_holger_AddGlow(gv, inst, "glwb", 12, -1, phase);
        }
        if ((inst->obj->root->sfx_flags & 0x4) != 0) {
            listed |= sfx_holger_AddGlow(gv, inst, "glwa", GLOW_LIST | 1, -1, phase);
            listed |= sfx_holger_AddGlow(gv, inst, "glwb", GLOW_LIST | 1, -1, phase);
            listed |= sfx_holger_AddGlow(gv, inst, "glwc", GLOW_LIST | 1, -1, phase);
        }
        if ((inst->obj->root->sfx_flags & 0x8) != 0) {
            listed |= sfx_holger_AddGlow(gv, inst, "glwa", 4, -1, phase);
        }
        if ((inst->obj->root->sfx_flags & 0x10) != 0) {
            listed |= sfx_holger_AddGlow(gv, inst, "glwa", 6, -1, phase);
        }
        if ((inst->obj->root->sfx_flags & 0x40) != 0) {
            listed |= sfx_holger_AddGlow(gv, inst, "glwa", 7, -1, phase);
        }
        if ((inst->obj->root->sfx_flags & 0x80) != 0) {
            listed |= sfx_holger_AddGlow(gv, inst, "glwb", 0, -1, phase);
        }
        if ((inst->obj->root->sfx_flags & 0x100) != 0) {
            listed |= sfx_holger_AddGlow(gv, inst, "glwa", GLOW_LIST | 10, -1, phase);
            listed |= sfx_holger_AddGlow(gv, inst, "glwb", GLOW_LIST | GLOW_WIDE | 9, -1, phase);
        }
        if ((inst->obj->root->sfx_flags & 0x800) != 0) {
            listed |= sfx_holger_AddGlow(gv, inst, "glwa", 12, -1, phase);
        }
        if ((inst->obj->root->sfx_flags & 0x1000) != 0) {
            listed |= sfx_holger_AddGlow(gv, inst, "glwa", 13, -1, phase);
        }
        if ((inst->obj->root->sfx_flags & 0x2000) != 0) {
            listed |= sfx_holger_AddGlow(gv, inst, "glwa", 14, -1, phase);
        }
        if ((inst->obj->root->sfx_flags & 0x8000) != 0) {
            listed |= sfx_holger_AddGlow(gv, inst, "glwa", GLOW_WIDE | 16, -1, phase);
        }
        if ((inst->obj->root->sfx_flags & 0x10000) != 0) {
            listed |= sfx_holger_AddGlow(gv, inst, "glwb", 2, -1, phase);
            listed |= sfx_holger_AddGlow(gv, inst, "glwa", 12, -1, phase);
        }
        if ((inst->obj->root->sfx_flags & 0x20000) != 0) {
            listed |= sfx_holger_AddGlow(gv, inst, "glwa", 17, -1, phase);
        }
        if ((inst->obj->root->sfx_flags & 0x40000) != 0) {
            listed |= sfx_holger_AddGlow(gv, inst, "glwa", 18, -1, phase);
        }
        if ((inst->obj->root->sfx_flags & 0x80000) != 0) {
            listed |= sfx_holger_AddGlow(gv, inst, "glwb", 18, -1, phase);
        }
        return listed > 0;
    }
    return false;
}

/* Gives back the places in sfx_glow_frames that gv, or the glows of its list, hold, and frees the list, after which
   gv is GLOW_NONE. A glow without a list stays as it is, its slot too: a second call would give that back again.
   inst is not read. */
void __cdecl sfx_holger_FreeGlows(sfx_glow *gv, object_inst *inst)
{
    int i;

    if (gv->kind != GLOW_NONE) {
        if ((gv->kind & GLOW_LIST) != 0) {
            for (i = 0; i < gv->node; i++) {
                if (gv->vars.more[i].slot > 0) {
                    sfx_glow_free_slots[sfx_glow_num_free] = gv->vars.more[i].slot;
                    sfx_glow_num_free++;
                }
            }
            gsys_free(gv->vars.more);
            gv->kind = GLOW_NONE;
        } else if (gv->slot > 0) {
            sfx_glow_free_slots[sfx_glow_num_free] = gv->slot;
            sfx_glow_num_free++;
        }
    }
}

/* Advances the blinking of a glow, or of each glow of a list, by the time step dt: phase grows at the rate that
   sfx_glow_blink_rates has for the glow's kind and step, and past 256 the next of the four steps begins.
   note: GLOW_NONE has the bit of a list too, so that a gv without a glow is taken for a list of node glows here and
   in sfx_holger_DrawGlows; neither tests for it. */
void __cdecl sfx_holger_UpdateGlows(sfx_glow *gv, object_inst *inst, float dt)
{
    int i;

    if ((gv->kind & GLOW_LIST) != 0) {
        for (i = 0; i < gv->node; i++) {
            sfx_holger_UpdateGlows(&gv->vars.more[i], inst, dt);
        }
    } else {
        /* the original drops the fraction in each frame, so that slow lamps blinked still slower with many frames */
        gv->phase = (short)(gv->phase + frame_time_Whole(sfx_glow_blink_rates[gv->kind & GLOW_KIND_MASK][gv->fade], dt));
        if (gv->phase > 256) {
            gv->phase = 0;
            gv->fade = (gv->fade + 1) & 3;
        }
    }
}

/* Puts the sprite of a glow, or of each glow of a list, at its point of the model, moved toward the camera by the
   kind's sfx_glow_offsets, and at the head of draw's sprite list, unless it is as good as transparent: its alpha
   falls with the angle between the point's direction and the camera, and with the blinking. The point's place is
   kept in sfx_glow_frames from the first call on where the instance has OBJECT_INST_KEEP_SPHERE and a slot is free,
   and worked out in each call otherwise. */
void __cdecl sfx_holger_DrawGlows(sfx_glow *gv, object_inst *inst, DRAW_MSG *draw)
{
    int index; /* of the point group, or of a glow in the list */
    obj_common frame_buf;
    obj_common *frame;
    hal_vec3 delta;
    hal_vec3 view_dir;
    float alpha;
    float facing;
    float offset;

    index = gv->node;
    if ((gv->kind & GLOW_LIST) != 0) {
        for (index = 0; index < gv->node; index++) {
            sfx_holger_DrawGlows(&gv->vars.more[index], inst, draw);
        }
        return;
    }

    if (gv->slot > 0) {
        frame = &sfx_glow_frames[gv->slot];
    } else if ((inst->flags & OBJECT_INST_KEEP_SPHERE) != 0 && sfx_glow_num_free > 0) {
        sfx_glow_num_free--;
        /* note: slot 0 is handed out too, last, but reads as none: it is lost, and the place worked out again */
        gv->slot = sfx_glow_free_slots[sfx_glow_num_free];
        frame = &sfx_glow_frames[gv->slot];
        object_GetGroupPoint(inst, NULL, gv->sub, &index, frame, NULL, 0);
    } else {
        frame = &frame_buf;
        object_GetGroupPoint(inst, NULL, gv->sub, &index, frame, NULL, 0);
    }

    delta.x = frame->pos.x - draw->camera.pos.x;
    delta.y = frame->pos.y - draw->camera.pos.y;
    delta.z = frame->pos.z - draw->camera.pos.z;
    hal_vec_NormalizeCopy(&view_dir, &delta);
    alpha = -(frame->dir.x * view_dir.x + frame->dir.y * view_dir.y + frame->dir.z * view_dir.z);
    if ((gv->kind & GLOW_WIDE) == 0) {
        alpha += 0.6f;
    } else {
        alpha += 0.95f;
    }
    if (alpha < 0.0f) {
        alpha = 0.0f;
    } else if (alpha > 1.0f) {
        alpha = 1.0f;
    }

    switch (gv->fade) {
    case GLOW_ON:
        break;
    case GLOW_FADING_OUT:
        alpha = (256 - gv->phase) / 256.0f * alpha;
        break;
    case GLOW_OFF:
        alpha = 0.0f;
        break;
    case GLOW_FADING_IN:
        alpha = gv->phase / 256.0f * alpha;
        break;
    }

    gv->vars.sprite.rgba.a = (uchar)(sfx_glow_colors[gv->kind & GLOW_KIND_MASK].a * alpha);
    if (gv->vars.sprite.rgba.a < 4) {
        return;
    }

    facing = view_dir.x * draw->camera.dir.x + view_dir.y * draw->camera.dir.y + view_dir.z * draw->camera.dir.z;
    gv->vars.sprite.angle = 180.0f * facing;
    offset = sfx_glow_offsets[gv->kind & GLOW_KIND_MASK];
    gv->vars.sprite.pos[0] = (short)((delta.x - view_dir.x * offset) * 256.0f);
    gv->vars.sprite.pos[1] = (short)((delta.y - view_dir.y * offset) * 256.0f);
    gv->vars.sprite.pos[2] = (short)((delta.z - view_dir.z * offset) * 256.0f);

    gv->vars.sprite.next = draw->sprites->list.sprite;
    if (gv->vars.sprite.next != NULL) {
        gv->vars.sprite.next->prev = &gv->vars.sprite;
    }
    gv->vars.sprite.prev = NULL;
    draw->sprites->list.sprite = &gv->vars.sprite;
}

/* Loads the models of gnrc_stuff/sfx, fills sfx_trail_mesh, which each new trail copies, gives the models of
   sfx_model_flags that are loaded their glow flags, and allocates the 255 places of sfx_glow_frames with the list of
   the free ones. Each call allocates the two again and does not free those of the call before. */
void __cdecl sfx_holger_Init(void)
{
    hal_quad_gouraud *quad;
    object_inst *inst;
    ushort material;
    uint all_flags; /* note: nothing reads it */
    int i;

    object_LoadHMTAndHOB("gnrc_stuff/sfx", NULL, 0, 0);

    sfx_trail_mesh.node.next = sfx_trail_mesh.node.prev = sfx_trail_mesh.node.parent = sfx_trail_mesh.node.child =
        NULL;
    sfx_trail_mesh.node.meshes = &sfx_trail_mesh.mesh;
    sfx_trail_mesh.node.field_0x14 = 0;
    hal_mtx_SetIdentity(&sfx_trail_mesh.node.matrix);

    sfx_trail_mesh.mesh.next = sfx_trail_mesh.mesh.prev = NULL;
    sfx_trail_mesh.mesh.instance_of = NULL;
    sfx_trail_mesh.mesh.format = HAL_MESH_UNLIT;
    sfx_trail_mesh.mesh.fixed_depth = 0.0f;
    sfx_trail_mesh.mesh.lights = NULL;
    sfx_trail_mesh.mesh.vertex_num = 0;
    sfx_trail_mesh.mesh.num_normals = 0;
    sfx_trail_mesh.mesh.list.face = &sfx_trail_mesh.group;
    sfx_trail_mesh.mesh.vertices = NULL;
    sfx_trail_mesh.mesh.normals = NULL;
    hal_InitMesh(&sfx_trail_mesh.mesh);

    sfx_trail_mesh.group.next = sfx_trail_mesh.group.prev = NULL;
    sfx_trail_mesh.group.faces = sfx_trail_mesh.quads;
    sfx_trail_mesh.group.face_num = 0;

    quad = sfx_trail_mesh.quads;
    material = particle_mats[17];
    for (i = 0; i < TRAIL_QUADS; i++) {
        quad->flags = HAL_FACE_TRANSPARENT | HAL_FACE_TEXTURED | HAL_FACE_QUAD | HAL_FACE_VERTEX_COLORS
                      | HAL_FACE_DOUBLE_SIDED;
        quad->mode = TRAIL_QUAD_MODE;
        quad->material = 0;
        quad->material = (uint)material << 16;
        quad->uv[1] = quad->uv[3] = (short)((TRAIL_QUADS - i) * HAL_UV_ONE / TRAIL_QUADS);
        quad->uv[5] = quad->uv[7] = (short)((TRAIL_QUADS - i - 1) * HAL_UV_ONE / TRAIL_QUADS);
        quad->uv[0] = quad->uv[6] = 0;
        quad->uv[2] = quad->uv[4] = HAL_UV_ONE;
        quad->colors[0].r = 0xff;
        quad->colors[0].g = 0xff;
        quad->colors[0].b = 0xff;
        quad->colors[0].a = 0xff;
        quad->colors[1].r = 0xff;
        quad->colors[1].g = 0xff;
        quad->colors[1].b = 0xff;
        quad->colors[1].a = 0xff;
        quad->colors[2].r = 0xff;
        quad->colors[2].g = 0xff;
        quad->colors[2].b = 0xff;
        quad->colors[2].a = 0xff;
        quad->colors[3].r = 0xff;
        quad->colors[3].g = 0xff;
        quad->colors[3].b = 0xff;
        quad->colors[3].a = 0xff;
        quad++;
    }
    sfx_trail_count = 0;

    all_flags = 0;
    for (i = 0; sfx_model_flags[i].name != NULL; i++) {
        if (object_IsLoaded(sfx_model_flags[i].name)) {
            inst = object_CreateInstance(sfx_model_flags[i].name);
            inst->obj->root->sfx_flags |= sfx_model_flags[i].flags;
            all_flags |= sfx_model_flags[i].flags;
            object_FreeInstance(inst);
        }
    }

    /* note: the program's file still has a choice by game_level here (170 places in some levels, none in the
       others), switched off by a constant */
    sfx_glow_num_free = 255;
    if (sfx_glow_num_free > 0) {
        sfx_glow_free_slots = gsys_malloc(sfx_glow_num_free, 0);
        sfx_glow_frames = gsys_malloc(sfx_glow_num_free * sizeof(obj_common), 0);
        for (i = 0; i < sfx_glow_num_free; i++) {
            sfx_glow_free_slots[i] = (uchar)i;
        }
    }
}
