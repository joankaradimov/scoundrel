#include "rs3d_decls.h"

/* weapons.c: the shots of all craft, vehicles and turrets. weapons_Fire makes one of any weapon type, with
   the power that WeaponPowerTab has for the type and the difficulty, times a factor of the caller; lasers,
   ion shots and bombs are moved here, missiles and torpedoes by wpn_missile_Handler. A laser tests its way
   ahead only every third frame, and some types can home in on a target; a bomb falls and damages everything
   within its blast radius. The module also loads the shots' models and tables for a level or a cutscene, and
   makes the short light of an explosion. */

#ifndef NODE_NIL
#define NODE_NIL 0xffff
#endif
#ifndef OBJ_UMEM_SMALL
#define OBJ_UMEM_SMALL 0x1
#endif
#ifndef OBJ_UMEM_LARGE
#define OBJ_UMEM_LARGE 0x2
#endif
#ifndef OBJ_UMEM_OWN
#define OBJ_UMEM_OWN 0x4 /* no slot: data is left to the handler */
#endif
#ifndef OBJ_UMEM_SMALL_SIZE
#define OBJ_UMEM_SMALL_SIZE 128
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
#define MSG_DRAW 4 /* data: DRAW_MSG */
#endif
#ifndef MSG_DAMAGE
#define MSG_DAMAGE 5 /* data: DAMAGE_MSG */
#endif
#ifndef MSG_WEAPON_SET
#define MSG_WEAPON_SET 10 /* to a shot; data: MISSILE_MSG, whose Type is one of WEAPON_SET_* */
#endif
#ifndef MSG_GET_TYPE
#define MSG_GET_TYPE 11 /* data: OBJECT_TYPE_MSG, for the answer */
#endif
#ifndef MSG_DLIGHT_SET
#define MSG_DLIGHT_SET 0x1000
#endif

/* what MSG_WEAPON_SET sets (Type) */
#ifndef WEAPON_SET_TARGET
#define WEAPON_SET_TARGET 0
#endif
#ifndef WEAPON_SET_POWER
#define WEAPON_SET_POWER 1 /* multiplies it by Value */
#endif
#ifndef WEAPON_SET_RANGE
#define WEAPON_SET_RANGE 2
#endif
#ifndef WEAPON_SET_BLAST_RADIUS
#define WEAPON_SET_BLAST_RADIUS 6
#endif

/* what shots answer to MSG_GET_TYPE */
#ifndef OBJECT_TYPE_LASER
#define OBJECT_TYPE_LASER 0x1000
#endif
#ifndef OBJECT_TYPE_ION_SHOT
#define OBJECT_TYPE_ION_SHOT 0x1001
#endif
#ifndef OBJECT_TYPE_BOMB
#define OBJECT_TYPE_BOMB 0x1005
#endif
/* and what a turret of the type GTURRET_TWIN_LASER answers, the BaseType of its level record */
#ifndef L3D_TYPE_GTURRET_TWIN_LASER
#define L3D_TYPE_GTURRET_TWIN_LASER 0xd
#endif

/* indexes into group_ids */
#ifndef GROUP_HIT_TARGETS
#define GROUP_HIT_TARGETS 14
#endif

/* The weapon types. 0 to 6 are lasers, of which 1, 4 and 5 can home in on a target;
   7 has no model. */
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
#ifndef NUM_WEAPON_TYPES
#define NUM_WEAPON_TYPES 15
#endif

/* where the rows of WeaponPowerTab begin; each has a power per difficulty */
#ifndef WEAPON_POWER_LASER
#define WEAPON_POWER_LASER 0
#endif
#ifndef WEAPON_POWER_LASER_6
#define WEAPON_POWER_LASER_6 4 /* weapon type 6 */
#endif
#ifndef WEAPON_POWER_BOMB
#define WEAPON_POWER_BOMB 8
#endif
#ifndef WEAPON_POWER_MISSILE
#define WEAPON_POWER_MISSILE 12
#endif
#ifndef WEAPON_POWER_ION
#define WEAPON_POWER_ION 16
#endif
#ifndef WEAPON_POWER_TORPEDO
#define WEAPON_POWER_TORPEDO 20
#endif
#ifndef WEAPON_POWER_PLAYER_LASER
#define WEAPON_POWER_PLAYER_LASER 28
#endif
#ifndef MAX_WEAPON_POWER
#define MAX_WEAPON_POWER 65535.0f
#endif

/* the priorities of the shots' objects */
#ifndef SHOT_PRIORITY_HIGH
#define SHOT_PRIORITY_HIGH 35
#endif
#ifndef SHOT_PRIORITY_LOW
#define SHOT_PRIORITY_LOW 12
#endif

/* LASER_VARS.type: the weapon type and two flags */
#ifndef LASER_TYPE_MASK
#define LASER_TYPE_MASK 0x1f
#endif
#ifndef LASER_HIT_AT_END
#define LASER_HIT_AT_END 0x40 /* ends as at the ground when its lifetime is over, instead of shrinking */
#endif
#ifndef LASER_NO_GROUND_TEST
#define LASER_NO_GROUND_TEST 0x80
#endif

/* message_obj.flags of a laser: in which one of three frames its way is tested, 0 with neither */
#ifndef LASER_TEST_FRAME_1
#define LASER_TEST_FRAME_1 0x200
#endif
#ifndef LASER_TEST_FRAME_2
#define LASER_TEST_FRAME_2 0x400
#endif
#ifndef LASER_TEST_FRAME_MASK
#define LASER_TEST_FRAME_MASK 0x600
#endif

#ifndef NUM_LASER_SNDS
#define NUM_LASER_SNDS 4
#endif
#ifndef LASER_NO_SND
#define LASER_NO_SND 0xff /* LASER_VARS.snd_slot */
#endif
#ifndef LASER_SND_DIST
#define LASER_SND_DIST 1.5f
#endif

#ifndef SND_EMITTER_CONTINOUS
#define SND_EMITTER_CONTINOUS 0x1
#endif
#ifndef SND_EMITTER_RESTARTABLE
#define SND_EMITTER_RESTARTABLE 0x2
#endif
#ifndef SND_EMITTER_PAUSABLE
#define SND_EMITTER_PAUSABLE 0x4
#endif
#ifndef SND_EMITTER_DOPPLERFX
#define SND_EMITTER_DOPPLERFX 0x8
#endif

#ifndef DLIGHT_SET_POS
#define DLIGHT_SET_POS 0x1
#endif
#ifndef DLIGHT_RAMP
#define DLIGHT_RAMP 0x100
#endif
#ifndef DLIGHT_RAMP_ONCE
#define DLIGHT_RAMP_ONCE 0x200
#endif
#ifndef WPN_LIGHT_COLORS
#define WPN_LIGHT_COLORS 16 /* the colors of wpn_explo_colors one light runs through */
#endif
#ifndef NUM_WPN_EXPLO_COLORS
#define NUM_WPN_EXPLO_COLORS 256
#endif

#ifndef SFX_SPRITE_TRANSPARENT
#define SFX_SPRITE_TRANSPARENT 0x100
#endif
#ifndef SFX_SPRITE_COLORED
#define SFX_SPRITE_COLORED 0x200
#endif
#ifndef HAL_MESH_NO_FOG
#define HAL_MESH_NO_FOG 0x10000
#endif

#ifndef DEG_TO_RAD
#define DEG_TO_RAD 0.017453292f
#endif
#ifndef DEG_PER_RAD
#define DEG_PER_RAD 57.29578f
#endif
#ifndef WEAPON_LASER
#define WEAPON_LASER 0
#endif
#ifndef LEVEL_TALORAAN
#define LEVEL_TALORAAN 10 /* game_level */
#endif
#ifndef FX_IMPACT
#define FX_IMPACT 12 /* of a shot; elsewhere also of a craft on the ground */
#endif
#ifndef FX_VEHICLE_EXPLOSION
#define FX_VEHICLE_EXPLOSION 0x21 /* of the walkers, the vehicles and the TIEs */
#endif

/* Tests the way common goes in dt seconds against the objects of group, all but ignore (NODE_NIL for
   none), and returns the id of the one hit first on it, or NODE_NIL. hit must not be NULL.
   note: hit is left with the last object found on the way, which need not be the one returned. */
ushort __cdecl weapons_FindNearestHit(obj_common *common, float dt, ushort ignore, ushort group, ray_hit *hit)
{
    ushort id;
    message_obj *obj;
    ushort nearest_id;
    hal_vec3 delta;
    float nearest_t;
    message_iter iter;

    delta.x = common->vel.x * dt;
    delta.y = common->vel.y * dt;
    delta.z = common->vel.z * dt;
    nearest_t = 2.0f; /* a hit's t is 1 at most */
    nearest_id = NODE_NIL;
    for (id = message_GetFirstObject(group, &iter); id != NODE_NIL; id = message_GetNextObject(&iter)) {
        if (ignore != NODE_NIL && ignore == id) {
            continue;
        }
        obj = message_GetObject(id);
        if (obj->inst != NULL) {
            if (bound_RayHitInstance(obj->inst, &common->pos, &delta, hit)) {
                if (hit->t < nearest_t) {
                    nearest_t = hit->t;
                    nearest_id = id;
                }
            }
        }
    }
    return nearest_id;
}

/* Tests the way common goes in dt seconds against the objects of group, all but self and ignore
   (NODE_NIL for none), and returns the id of the first one in the group's order that is on it, which
   need not be the nearest, or NODE_NIL. hit, unless NULL, gets the hit. */
ushort __cdecl weapons_FindFirstHit(obj_common *common, ushort self, float dt, ushort ignore, ushort group,
                                    ray_hit *hit)
{
    ushort id;
    message_obj *obj;
    hal_vec3 delta;
    message_iter iter;

    delta.x = common->vel.x * dt;
    delta.y = common->vel.y * dt;
    delta.z = common->vel.z * dt;
    for (id = message_GetFirstObject(group, &iter); id != NODE_NIL; id = message_GetNextObject(&iter)) {
        if (id == self || (ignore != NODE_NIL && ignore == id)) {
            continue;
        }
        obj = message_GetObject(id);
        if (obj->inst != NULL) {
            if (bound_RayHitInstance(obj->inst, &common->pos, &delta, hit)) {
                return id;
            }
        }
    }
    return NODE_NIL;
}

/* Creates a light 1 above pos (y points down) that runs once through the first 16 colors of
   wpn_explo_colors, 20 a second, and is gone then. */
void __cdecl weapons_CreateExplosionLight(hal_vec3 *pos)
{
    DLIGHT_MSG light;

    light.Pos[0] = pos->x;
    light.Pos[1] = pos->y - 1.0f;
    light.Pos[2] = pos->z;
    light.Radius = 6.0f;
    light.Color.ramp = wpn_explo_colors;
    light.RampStart = 0;
    light.RampEnd = WPN_LIGHT_COLORS;
    light.RampRate = 20.0f;
    light.Flags = DLIGHT_RAMP | DLIGHT_RAMP_ONCE;
    message_CreateObject(tile_light_DLightHandler, &light, OBJ_UMEM_LARGE, 15);
}

/* As weapons_CreateExplosionLight, with the 16 colors of wpn_explo_colors from the index color on. */
void __cdecl weapons_CreateExplosionLightColor(hal_vec3 *pos, int color)
{
    DLIGHT_MSG light;

    light.Pos[0] = pos->x;
    light.Pos[1] = pos->y - 1.0f;
    light.Pos[2] = pos->z;
    light.Radius = 6.0f;
    light.Color.ramp = wpn_explo_colors;
    light.RampStart = (uchar)color;
    light.RampEnd = (uchar)(color + WPN_LIGHT_COLORS);
    light.RampRate = 20.0f;
    light.Flags = DLIGHT_RAMP | DLIGHT_RAMP_ONCE;
    message_CreateObject(tile_light_DLightHandler, &light, OBJ_UMEM_LARGE, 15);
}

/* Fires a shot of a weapon type and returns its object's id. owner is the id of who fires, launch where
   from and which way; a bomb takes its velocity from there too, the others fly at speed. A quarter of
   scale is the scale of the shot's model: scale may be NULL for the lasers and the ion shot, as if it were
   1 each way, but not for type 6 and WEAPON_CLUSTER_MISSILE; the other types do not read it. light 0 fires
   a laser without a light. The shot's power is that of WeaponPowerTab for the type and game_difficulty,
   times power; the lasers but type 6 have one row for the shots of player 0 and another for all others.
   Outside cutscenes the shots of player 0 are counted. */
ushort __cdecl weapons_Fire(int type, ushort owner, obj_common *launch, hal_vec3 *scale, short light, float speed,
                            float power)
{
    ushort tmp_id;
    WEAPON_NEW_MSG msg;

    if (!cutscene_playing && owner == add_craft_GetPlayerID(0)) {
        current_level_stats.ShotsFired++;
    }
    msg.Speed = speed;
    msg.Launch = launch;
    msg.Type = type;
    msg.Owner = owner;
    msg.Light = light;
    switch (type) {
    case WEAPON_TIE_BOMB:
        if (!cutscene_playing) {
            sm_AddActivity(250);
        }
        /* fall through */
    case WEAPON_BOMB:
        msg.Power = WeaponPowerTab[WEAPON_POWER_BOMB + game_difficulty];
        msg.Scale[0] = msg.Scale[1] = msg.Scale[2] = 0.1f;
        break;

    case 6:
        if (!cutscene_playing) {
            sm_AddActivity(250);
        }
        msg.Scale[0] = scale->x * 0.25f;
        msg.Scale[1] = scale->y * 0.25f;
        msg.Scale[2] = scale->z * 0.25f;
        msg.Power = WeaponPowerTab[WEAPON_POWER_LASER_6 + game_difficulty];
        break;

    case WEAPON_ENEMY_MISSILE:
        if (!cutscene_playing) {
            sm_AddActivity(250);
        }
        /* fall through */
    case WEAPON_MISSILE:
        msg.Power = WeaponPowerTab[WEAPON_POWER_MISSILE + game_difficulty];
        msg.Scale[0] = msg.Scale[1] = msg.Scale[2] = 0.25f;
        break;

    case WEAPON_CLUSTER_MISSILE:
        msg.Power = WeaponPowerTab[WEAPON_POWER_MISSILE + game_difficulty];
        msg.Scale[0] = scale->x * 0.25f;
        msg.Scale[1] = scale->y * 0.25f;
        msg.Scale[2] = scale->z * 0.25f;
        break;

    case WEAPON_TORPEDO:
        msg.Power = WeaponPowerTab[WEAPON_POWER_TORPEDO + game_difficulty];
        msg.Scale[0] = msg.Scale[1] = msg.Scale[2] = 0.25f;
        break;

    case WEAPON_ION:
        msg.Power = WeaponPowerTab[WEAPON_POWER_ION + game_difficulty];
        goto set_scale;

    case 2:
    case 3:
    case 4:
    case 5:
        if (!cutscene_playing) {
            sm_AddActivity(250);
        }
        /* fall through */
    default:
        if (owner == add_craft_GetPlayerID(0)) {
            msg.Power = WeaponPowerTab[WEAPON_POWER_PLAYER_LASER + game_difficulty];
        } else {
            msg.Power = WeaponPowerTab[WEAPON_POWER_LASER + game_difficulty];
        }
    set_scale:
        if (scale != NULL) {
            msg.Scale[0] = scale->x * 0.25f;
            msg.Scale[1] = scale->y * 0.25f;
            msg.Scale[2] = scale->z * 0.25f;
        } else {
            msg.Scale[0] = msg.Scale[1] = msg.Scale[2] = 0.25f;
        }
        break;
    }
    msg.Power = (ushort)(int)(msg.Power * power);
    switch (type) {
    case WEAPON_ENEMY_MISSILE:
        tmp_id = message_CreateObject(wpn_missile_Handler, &msg, OBJ_UMEM_LARGE, SHOT_PRIORITY_LOW);
        break;
    case WEAPON_MISSILE:
    case WEAPON_TORPEDO:
    case WEAPON_CLUSTER_MISSILE:
        tmp_id = message_CreateObject(wpn_missile_Handler, &msg, OBJ_UMEM_LARGE, SHOT_PRIORITY_HIGH);
        break;
    case WEAPON_TIE_BOMB:
        tmp_id = message_CreateObject(weapons_BombHandler, &msg, OBJ_UMEM_OWN, SHOT_PRIORITY_LOW);
        break;
    case WEAPON_BOMB:
        tmp_id = message_CreateObject(weapons_BombHandler, &msg, OBJ_UMEM_OWN, SHOT_PRIORITY_HIGH);
        break;
    case WEAPON_ION:
        tmp_id = message_CreateObject(weapons_LaserHandler, &msg, OBJ_UMEM_LARGE, SHOT_PRIORITY_HIGH);
        break;
    case 4:
    case 5:
        tmp_id = message_CreateObject(weapons_LaserHandler, &msg, OBJ_UMEM_OWN, SHOT_PRIORITY_LOW);
        break;
    case 1:
        tmp_id = message_CreateObject(weapons_LaserHandler, &msg, OBJ_UMEM_OWN, SHOT_PRIORITY_HIGH);
        break;
    default:
        tmp_id = message_CreateObject(weapons_LaserHandler, &msg, OBJ_UMEM_LARGE,
                                      type != WEAPON_LASER ? SHOT_PRIORITY_LOW : SHOT_PRIORITY_HIGH);
        break;
    }
    if (tmp_id == NODE_NIL) {
        _assert("tmp_id != NODE_NIL", "D:\\Scoundrel\\Code\\RoguePC\\src\\weapons\\weapons.c", 1280);
    }
    return tmp_id;
}

/* The handler of a laser or ion shot. Returns 1 always.
   MSG_NEW: data is a WEAPON_NEW_MSG. The types that can home in on a target allocate their variables;
   the others have a large slot of the object pool, which ends before LASER_VARS.target_node.
   MSG_UPDATE: moves the shot. Every third frame its way through the next three and a half is tested; what
   is hit in the first third of that gets MSG_DAMAGE at once, for the rest the test moves to one of the two next
   frames. The shot goes on then, unless the object hit deletes it or sets ShotID to NODE_NIL, which ends it
   here with an explosion. It ends at the ground too. When its lifetime is over it shrinks away, losing power, or with
   LASER_HIT_AT_END ends as at the ground.
   MSG_WEAPON_SET: data is a MISSILE_MSG.
   WEAPON_SET_TARGET makes a type that can do so turn toward the object TargetID, by MaxSpeed degrees in a
   thirtieth of a second (note: not a speed for a laser), until it is TurnRate degrees or more off the way
   it had then; a TargetID of NODE_NIL or a TurnRate of 0 ends that. WEAPON_SET_POWER multiplies the power
   by Value. WEAPON_SET_RANGE sets the lifetime to what the way Value takes, unless that is 0; a Flag other
   than 0 turns the ground test off, and 1 sets LASER_HIT_AT_END besides.
   MSG_GET_TYPE: data is an OBJECT_TYPE_MSG, whose Type is set. */
int __cdecl weapons_LaserHandler(message_obj *obj, ushort msg, void *data)
{
    LASER_VARS *laser;
    WEAPON_NEW_MSG *new_msg;
    ushort player_id;
    float fwd_offset;
    DLIGHT_MSG light;
    OBJECT_TYPE_MSG owner_type;
    float *dt;
    int steps;
    bool impact;
    bool hit_water;
    uint frame;
    float test_dt;
    ushort hit_id;
    ray_hit hit;
    DAMAGE_MSG damage_msg;
    hal_vec3 vec; /* the shot's place one time step back, where the effects of a hit on the ground go; then
                     the direction the sound gets, 0 */
    uint type;
    float dist;
    float listener_dist_sq;
    DRAW_MSG *draw;
    MISSILE_MSG *set_msg;
    float new_power;
    OBJECT_TYPE_MSG *type_msg;

    laser = obj->data;
    switch (msg) {
    case MSG_NEW:
        new_msg = data;
        player_id = add_craft_GetPlayerID(0);
        /* spreads the tests of the shots over the frames */
        switch (wpn_laser_phase) {
        case 1:
            obj->flags |= LASER_TEST_FRAME_1;
            break;
        case 2:
            obj->flags |= LASER_TEST_FRAME_2;
            break;
        }
        wpn_laser_phase = (byte)((wpn_laser_phase + 1) % 3);
        new_msg->Type &= LASER_TYPE_MASK;
        switch (new_msg->Type) {
        case 1:
        case 4:
        case 5:
            obj->data = gsys_malloc(sizeof(LASER_VARS), 0);
            laser = obj->data;
            if (obj->data == NULL) {
                _assert("obj->data != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\weapons\\weapons.c", 328);
            }
            break;
        default:
            if ((obj->flags & OBJ_UMEM_SMALL) && !(sizeof(LASER_VARS) <= OBJ_UMEM_SMALL_SIZE)) {
                _assert("sizeof(LASER_VARS) <= OBJ_UMEM_SMALL_SIZE",
                        "D:\\Scoundrel\\Code\\RoguePC\\src\\weapons\\weapons.c", 331);
            }
            break;
        }
        object_InitSimpleInstance(wpn_models[new_msg->Type], &laser->inst);
        if (new_msg->Owner == player_id) {
            laser->inst.inst.lod_dists = wpn_player_laser_lod_dists;
        } else {
            laser->inst.inst.lod_dists = wpn_laser_lod_dists;
        }
        laser->common = *new_msg->Launch;
        laser->common.vel.x = laser->common.dir.x * new_msg->Speed;
        laser->common.vel.y = laser->common.dir.y * new_msg->Speed;
        laser->common.vel.z = laser->common.dir.z * new_msg->Speed;
        laser->scale.x = new_msg->Scale[0];
        laser->scale.y = new_msg->Scale[1];
        laser->scale.z = new_msg->Scale[2];
        obj->common = &laser->common;
        /* starts in front of the launch point, by the model's scaled radius and the way of a 30th second */
        fwd_offset = (float)(sqrt(laser->inst.inst.obj->bound_radius2) * laser->scale.z);
        laser->common.pos.x = new_msg->Launch->pos.x + laser->common.dir.x * fwd_offset +
                              laser->common.vel.x * 1.0f / 30.0f;
        laser->common.pos.y = new_msg->Launch->pos.y + laser->common.dir.y * fwd_offset +
                              laser->common.vel.y * 1.0f / 30.0f;
        laser->common.pos.z = new_msg->Launch->pos.z + laser->common.dir.z * fwd_offset +
                              laser->common.vel.z * 1.0f / 30.0f;
        laser->power = new_msg->Power;
        laser->owner = new_msg->Owner;
        laser->age = 0.0f;
        laser->lifetime = 1.5f;
        if (laser->owner == player_id) {
            laser->lifetime = 1.875f;
        }
        laser->snd_slot = LASER_NO_SND;
        laser->type = (uchar)new_msg->Type;
        switch (laser->type) {
        case 1:
        case 4:
        case 5:
            laser->target_node = NODE_NIL;
            laser->homing = 0;
            laser->speed = new_msg->Speed;
            /* fall through */
        case 2:
        case 3:
        case 6:
            message_JoinGroup(group_ids[4], obj);
            break;
        default:
            message_JoinGroup(group_ids[3], obj);
            break;
        }
        if (game_level == LEVEL_TALORAAN) {
            new_msg->Light = 0;
        }
        if (new_msg->Light != 0) {
            /* of the shots of others, those that go up by 10 degrees or more have no light */
            if (laser->owner != player_id &&
                hal_vec_Dot(&wpn_light_axis, &laser->common.dir) <= -0.1736481f) {
                owner_type.field_0x0 = 0xffff;
                owner_type.Type = -1;
                message_Send(laser->owner, MSG_GET_TYPE, &owner_type);
                switch (owner_type.Type) {
                case L3D_TYPE_GTURRET_TWIN_LASER: /* a light at the muzzle, which does not go along */
                    weapons_CreateExplosionLightColor(&laser->common.pos, 176);
                    break;
                }
                laser->light_id = NODE_NIL;
            } else {
                light.Pos[0] = laser->common.pos.x;
                light.Pos[1] = laser->common.pos.y;
                light.Pos[2] = laser->common.pos.z;
                light.Radius = 1.3f;
                light.Color.ramp = wpn_explo_colors;
                light.RampStart = wpn_light_first_colors[laser->type];
                light.RampEnd = (uchar)(wpn_light_first_colors[laser->type] + WPN_LIGHT_COLORS);
                light.RampRate = 60.0f;
                light.Flags = DLIGHT_RAMP;
                laser->light_id = message_CreateObject(tile_light_DLightHandler, &light, OBJ_UMEM_LARGE,
                                                       (char)(obj->priority + 10));
            }
        } else {
            laser->light_id = NODE_NIL;
        }
        break;

    case MSG_DELETE:
        switch (laser->type & LASER_TYPE_MASK) {
        case 1:
        case 4:
        case 5:
            if (laser->target_node != NODE_NIL && message_GetFirstObject(laser->target_node, NULL) != NODE_NIL) {
                message_LeaveGroup(laser->target, message_GetObject(laser->target));
            }
            break;
        }
        if (laser->light_id != NODE_NIL) {
            message_DeleteObject(laser->light_id);
        }
        if (laser->snd_slot != LASER_NO_SND) {
            sndRemoveEmitter(&wpn_laser_snds[laser->snd_slot]);
            wpn_free_snd_slots[wpn_free_snd_count] = laser->snd_slot;
            wpn_free_snd_count++;
        }
        break;

    case MSG_UPDATE:
        dt = data;
        impact = false;
        hit_water = false;
        laser->age += *dt;
        if (laser->age >= laser->lifetime) {
            if (!(laser->type & LASER_HIT_AT_END)) {
                laser->type &= LASER_TYPE_MASK;
                if (laser->light_id != NODE_NIL) {
                    message_DeleteObject(laser->light_id);
                    laser->light_id = NODE_NIL;
                }
                /* the original takes this off in each frame, however short that is */
                laser->scale.z -= 0.2f * frame_time_Frames(*dt);
                for (steps = frame_time_Count(*dt); steps > 0 && laser->power > 1; steps--) {
                    laser->power--;
                }
                if (laser->scale.z <= 0.0f) {
                    message_DeleteObject(obj->id);
                    return 1;
                }
            } else {
                impact = true;
            }
        }
        if (!impact) {
            frame = game_frame_count % 3;
            if (frame == 0 && (obj->flags & LASER_TEST_FRAME_MASK) == 0) {
                test_dt = *dt * 3.5f;
                hit_id = weapons_FindNearestHit(&laser->common, test_dt,
                                                laser->age < 1.0f ? laser->owner : NODE_NIL,
                                                group_ids[GROUP_HIT_TARGETS], &hit);
                if (hit_id != NODE_NIL) {
                    if (hit.t <= 0.34f) {
                        /* hit now */
                    } else if (hit.t <= 0.67f) {
                        hit_id = NODE_NIL;
                        obj->flags |= LASER_TEST_FRAME_1;
                    } else {
                        hit_id = NODE_NIL;
                        obj->flags |= LASER_TEST_FRAME_2;
                    }
                }
            } else if (frame == 1 && (obj->flags & LASER_TEST_FRAME_MASK) == LASER_TEST_FRAME_1) {
                test_dt = *dt * 3.5f;
                hit_id = weapons_FindNearestHit(&laser->common, test_dt,
                                                laser->age < 1.0f ? laser->owner : NODE_NIL,
                                                group_ids[GROUP_HIT_TARGETS], &hit);
                if (hit_id != NODE_NIL) {
                    if (hit.t <= 0.34f) {
                        /* hit now */
                    } else if (hit.t <= 0.67f) {
                        hit_id = NODE_NIL;
                        obj->flags &= ~LASER_TEST_FRAME_1;
                        obj->flags |= LASER_TEST_FRAME_2;
                    } else {
                        hit_id = NODE_NIL;
                        obj->flags &= ~LASER_TEST_FRAME_MASK;
                    }
                }
            } else if (frame == 2 && (obj->flags & LASER_TEST_FRAME_MASK) == LASER_TEST_FRAME_2) {
                test_dt = *dt * 3.5f;
                hit_id = weapons_FindNearestHit(&laser->common, test_dt,
                                                laser->age < 1.0f ? laser->owner : NODE_NIL,
                                                group_ids[GROUP_HIT_TARGETS], &hit);
                if (hit_id != NODE_NIL) {
                    if (hit.t <= 0.34f) {
                        /* hit now */
                    } else if (hit.t <= 0.67f) {
                        hit_id = NODE_NIL;
                        obj->flags &= ~LASER_TEST_FRAME_MASK;
                    } else {
                        hit_id = NODE_NIL;
                        obj->flags |= LASER_TEST_FRAME_1;
                        obj->flags &= ~LASER_TEST_FRAME_2;
                    }
                }
            } else {
                hit_id = NODE_NIL;
            }
            if (hit_id != NODE_NIL) {
                if (laser->owner == add_craft_GetPlayerID(0)) {
                    current_level_stats.ShotsHit++;
                }
                damage_msg.ShotID = obj->id;
                damage_msg.ShooterID = laser->owner;
                damage_msg.Weapon = laser->type & LASER_TYPE_MASK;
                damage_msg.Damage = laser->power;
                damage_msg.Hit = &hit;
                message_Send(hit_id, MSG_DAMAGE, &damage_msg);
                if (damage_msg.ShotID == NODE_NIL) {
                    explosions_CreateDefaultExplosion(&hit.pos);
                    goto hit_sound;
                }
            }
            if (!(laser->type & LASER_NO_GROUND_TEST)) {
                /* y points down */
                impact = hmap_GetHeight(laser->common.pos.x, laser->common.pos.z, &hmap_reserved, NULL) <=
                         laser->common.pos.y;
            }
        }
        if (impact) {
            vec.x = laser->common.pos.x - laser->common.vel.x * *dt;
            vec.y = laser->common.pos.y - laser->common.vel.y * *dt;
            vec.z = laser->common.pos.z - laser->common.vel.z * *dt;
            hit_water = sfx_jens_CreateLaserHit(&vec, &laser->common.dir, laser->owner, 0);
        hit_sound:
            vec.x = 0.0f;
            vec.y = 0.0f;
            vec.z = 0.0f;
            if (!hit_water) {
                sndAddEmitter(NULL, &laser->common.pos.x, &vec.x, 24.0f, 0.5f, 0, FX_IMPACT, 120, 30);
            } else {
                sndAddEmitter(NULL, &laser->common.pos.x, &vec.x, 18.0f, 0.5f, 0, 116, 120, 30);
            }
            message_DeleteObject(obj->id);
            return 1;
        }
        type = laser->type & LASER_TYPE_MASK;
        if (type == 4 || type == 5 || type == 1) {
            weapons_UpdateLaserHoming(laser, *dt);
        }
        laser->common.pos.x += laser->common.vel.x * *dt;
        laser->common.pos.y += laser->common.vel.y * *dt;
        laser->common.pos.z += laser->common.vel.z * *dt;
        if (laser->light_id != NODE_NIL) {
            light.Pos[0] = laser->common.pos.x;
            light.Pos[1] = laser->common.pos.y;
            light.Pos[2] = laser->common.pos.z;
            light.Radius = 1.3f;
            light.Flags = DLIGHT_SET_POS;
            message_Send(laser->light_id, MSG_DLIGHT_SET, &light);
        }
        /* a shot near the listener has a sound of its own, if one of the emitters is free */
        dist = laser->common.pos.x - listener_pos[0];
        listener_dist_sq = dist * dist;
        dist = laser->common.pos.y - listener_pos[1];
        listener_dist_sq += dist * dist;
        dist = laser->common.pos.z - listener_pos[2];
        listener_dist_sq += dist * dist;
        if (laser->snd_slot != LASER_NO_SND) {
            if (listener_dist_sq > LASER_SND_DIST * LASER_SND_DIST) {
                sndRemoveEmitter(&wpn_laser_snds[laser->snd_slot]);
                wpn_free_snd_slots[wpn_free_snd_count] = laser->snd_slot;
                wpn_free_snd_count++;
                laser->snd_slot = LASER_NO_SND;
            } else {
                sndUpdateEmitter(&wpn_laser_snds[laser->snd_slot], &laser->common.pos.x, &laser->common.vel.x, 80);
            }
        } else if (wpn_free_snd_count > 0 && listener_dist_sq < LASER_SND_DIST * LASER_SND_DIST) {
            wpn_free_snd_count--;
            laser->snd_slot = wpn_free_snd_slots[wpn_free_snd_count];
            sndAddEmitterEx(&wpn_laser_snds[laser->snd_slot], &laser->common.pos.x, &laser->common.vel.x,
                            LASER_SND_DIST, 0.5f,
                            SND_EMITTER_CONTINOUS | SND_EMITTER_RESTARTABLE | SND_EMITTER_PAUSABLE |
                                SND_EMITTER_DOPPLERFX,
                            41, 10, 80, 20);
        }
        break;

    case MSG_DRAW:
        draw = data;
        obj_common_MakeMatrixPerAxis(&laser->inst.inst.parts[0].matrix, &laser->common, &laser->scale);
        object_DrawInstance(draw->view, &laser->inst.inst, &laser->common.pos, 1.0f);
        break;

    case MSG_WEAPON_SET:
        set_msg = data;
        switch (set_msg->Type) {
        case WEAPON_SET_POWER:
            new_power = laser->power * set_msg->Value;
            if (new_power > MAX_WEAPON_POWER) {
                new_power = MAX_WEAPON_POWER;
            }
            laser->power = (ushort)(int)new_power;
            break;

        case WEAPON_SET_RANGE:
            if (set_msg->Value != 0.0f) {
                laser->lifetime = set_msg->Value / hal_vec_Length(&laser->common.vel);
            }
            if (set_msg->Flag != 0) {
                laser->type |= LASER_NO_GROUND_TEST;
                if (set_msg->Flag == 1) {
                    laser->type |= LASER_HIT_AT_END;
                }
            }
            break;

        case WEAPON_SET_TARGET:
            type = laser->type & LASER_TYPE_MASK;
            if (type == 4 || type == 5 || type == 1) {
                laser->homing = 0;
                if (set_msg->TargetID != NODE_NIL && set_msg->TurnRate != 0.0f) {
                    if (laser->target_node == NODE_NIL) {
                        laser->target_node = message_AllocNode(obj);
                    }
                    if (laser->target_node != NODE_NIL) {
                        /* note: a target set before stays in the list */
                        laser->target =
                            message_JoinGroup(laser->target_node, message_GetObject(set_msg->TargetID));
                        if (laser->target != NODE_NIL) {
                            laser->homing = 1;
                            laser->home_dir = laser->common.dir;
                            laser->turn = (float)cos(set_msg->TurnRate * DEG_TO_RAD);
                            laser->turn_rate = set_msg->MaxSpeed;
                        }
                    }
                }
            }
            break;
        }
        break;

    case MSG_GET_TYPE:
        type_msg = data;
        type = laser->type & LASER_TYPE_MASK;
        type_msg->Type = (short)(type == WEAPON_ION ? OBJECT_TYPE_ION_SHOT : OBJECT_TYPE_LASER);
        return 1;
    }
    return 1;
}

/* Turns a homing laser toward its target, by turn_rate degrees in a thirtieth of a second at most, and
   sets its velocity to speed along the new direction. The homing ends when the target is gone, and when
   the angle between the new direction and home_dir has a cosine of turn or less. Nothing happens to a
   laser that does not home. */
void __cdecl weapons_UpdateLaserHoming(LASER_VARS *laser, float dt)
{
    ushort id;
    message_obj *target;
    obj_common target_common;
    hal_vec3 to_target;
    hal_vec3 axis;
    hal_quat turn_quat;
    float max_turn;
    float angle; /* and the cosine at the end */

    if (laser->homing == 1) {
        id = message_GetFirstObject(laser->target_node, NULL);
        if (id != NODE_NIL) {
            target = message_GetObject(id);
            target_common = *target->common;
            if (target->inst != NULL) {
                bound_GetWorldCenter(target->inst, &target_common.pos);
            }
            to_target.x = target_common.pos.x - laser->common.pos.x;
            to_target.y = target_common.pos.y - laser->common.pos.y;
            to_target.z = target_common.pos.z - laser->common.pos.z;
            hal_vec_Cross(&axis, &laser->common.dir, &to_target);
            if (hal_vec_Length(&axis) > 1e-05f) {
                max_turn = laser->turn_rate * 30.0f * dt;
                hal_vec_Normalize(&to_target);
                angle = hal_Acos(hal_vec_Dot(&to_target, &laser->common.dir)) * DEG_PER_RAD;
                if (angle > max_turn) {
                    angle = max_turn;
                } else if (angle < -max_turn) {
                    angle = -max_turn;
                }
                hal_quat_SetAxisAngleNormalized(&turn_quat, &axis, angle);
                hal_quat_RotateVector(&turn_quat, &laser->common.dir, &to_target);
                laser->common.dir = to_target;
                hal_quat_RotateVector(&turn_quat, &laser->common.down, &to_target);
                laser->common.down = to_target;
                obj_common_Orthonormalize(&laser->common);
                angle = hal_vec_Dot(&laser->home_dir, &laser->common.dir);
                if (angle <= laser->turn) {
                    laser->homing = 0;
                }
            }
            laser->common.vel.x = laser->common.dir.x * laser->speed;
            laser->common.vel.y = laser->common.dir.y * laser->speed;
            laser->common.vel.z = laser->common.dir.z * laser->speed;
        } else {
            laser->homing = 0;
        }
    }
}

/* The handler of a bomb, WEAPON_BOMB or WEAPON_TIE_BOMB. Returns 1 always.
   MSG_NEW: data is a WEAPON_NEW_MSG; the bomb starts with the velocity of its Launch.
   MSG_UPDATE: the bomb falls, two sprites trailing it, until it hits an object, which gets MSG_DAMAGE, or
   the ground. Either way the objects around get the blast's damage and the bomb is deleted.
   MSG_DELETE: the blast to see and hear, if the bomb hit something.
   MSG_WEAPON_SET: data is a MISSILE_MSG. WEAPON_SET_POWER multiplies the power by Value,
   WEAPON_SET_BLAST_RADIUS sets the radius to it; with one of 0 or less there is no blast damage.
   MSG_GET_TYPE: data is an OBJECT_TYPE_MSG, whose Type is set. */
int __cdecl weapons_BombHandler(message_obj *obj, ushort msg, void *data)
{
    BOMB_VARS *wv;
    WEAPON_NEW_MSG *new_msg;
    hal_vec3 snd_vel;
    float *dt_ptr;
    float dt;
    hal_vec3 delta;
    obj_common bomb_common;
    ushort hit_id;
    ray_hit hit;
    DAMAGE_MSG damage_msg;
    float ground_height;
    DRAW_MSG *draw;
    int i;
    MISSILE_MSG *set_msg;
    float new_power;
    OBJECT_TYPE_MSG *type_msg;

    wv = obj->data;
    switch (msg) {
    case MSG_NEW:
        new_msg = data;
        obj->data = gsys_malloc(sizeof(BOMB_VARS), 0);
        wv = obj->data;
        if (wv == NULL) {
            _assert("wv != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\weapons\\weapons.c", 881);
        }
        wv->sprite[0].pos[0] = wv->sprite[0].pos[1] = wv->sprite[0].pos[2] = 0;
        wv->sprite[0].pivot_x = wv->sprite[0].pivot_y = 0;
        wv->sprite[0].flags = SFX_SPRITE_TRANSPARENT | SFX_SPRITE_COLORED;
        wv->sprite[0].rgba.r = 255;
        wv->sprite[0].rgba.g = 255;
        wv->sprite[0].rgba.b = 255;
        wv->sprite[0].rgba.a = 255;
        wv->sprite[0].material = wpn_tie_bomb_mat;
        wv->sprite[0].width = wv->sprite[0].height = new_msg->Scale[0];
        wv->vel = new_msg->Launch->vel;
        wv->scale = new_msg->Scale[0];
        wv->pos.x = wv->vel.x * 1.0f / 30.0f + new_msg->Launch->pos.x;
        wv->pos.y = wv->vel.y * 1.0f / 30.0f + new_msg->Launch->pos.y;
        wv->pos.z = wv->vel.z * 1.0f / 30.0f + new_msg->Launch->pos.z;
        wv->sprite[1] = wv->sprite[0];
        wv->sprite[2] = wv->sprite[0];
        wv->trail_pos[0] = wv->pos;
        wv->trail_pos[1] = wv->pos;
        wv->trail_scale[0] = wv->scale;
        wv->trail_scale[1] = wv->scale;
        wv->sprite[1].rgba.a = 192;
        wv->sprite[2].rgba.a = 96;
        wv->sprite[1].width = wv->sprite[0].width * 1.1f;
        wv->sprite[1].height = wv->sprite[0].height * 1.1f;
        wv->sprite[2].width = wv->sprite[0].width * 1.2f;
        wv->sprite[2].height = wv->sprite[0].height * 1.2f;
        wv->power = new_msg->Power;
        wv->owner = new_msg->Owner;
        wv->age = 0.0f;
        wv->type = (uchar)new_msg->Type;
        wv->blast_radius = 2.5f;
        wv->exploded = 0;
        message_JoinGroup(group_ids[4], obj);
        break;

    case MSG_DELETE:
        if (wv->exploded != 0) {
            snd_vel.x = 0.0f;
            snd_vel.y = 0.0f;
            snd_vel.z = 0.0f;
            sfx_jens_CreateBombBlast(&wv->pos, 1.0f);
            if (wv->type == WEAPON_BOMB) {
                sndAddEmitter(NULL, &wv->pos.x, &snd_vel.x, 24.0f, 0.4f, 0, FX_VEHICLE_EXPLOSION, 120, 80);
            } else {
                sndAddEmitter(NULL, &wv->pos.x, &snd_vel.x, 24.0f, 0.4f, 0, 110, 120, 80);
            }
        }
        break;

    case MSG_UPDATE:
        dt_ptr = data;
        dt = *dt_ptr;
        wv->pos.x += wv->vel.x * dt;
        wv->pos.y += wv->vel.y * dt;
        wv->pos.z += wv->vel.z * dt;
        /* each trailing sprite comes nine tenths of the way to the one before it */
        delta.x = wv->trail_pos[0].x - wv->pos.x;
        delta.y = wv->trail_pos[0].y - wv->pos.y;
        delta.z = wv->trail_pos[0].z - wv->pos.z;
        wv->trail_pos[0].x = delta.x * 0.1f + wv->pos.x;
        wv->trail_pos[0].y = delta.y * 0.1f + wv->pos.y;
        wv->trail_pos[0].z = delta.z * 0.1f + wv->pos.z;
        delta.x = wv->trail_pos[1].x - wv->trail_pos[0].x;
        delta.y = wv->trail_pos[1].y - wv->trail_pos[0].y;
        delta.z = wv->trail_pos[1].z - wv->trail_pos[0].z;
        wv->trail_pos[1].x = delta.x * 0.1f + wv->trail_pos[0].x;
        wv->trail_pos[1].y = delta.y * 0.1f + wv->trail_pos[0].y;
        wv->trail_pos[1].z = delta.z * 0.1f + wv->trail_pos[0].z;
        wv->vel.y += 12.0f * dt;
        bomb_common.pos = wv->pos;
        bomb_common.vel = wv->vel;
        bomb_common.down.x = 0.0f;
        bomb_common.down.y = 0.0f;
        bomb_common.down.z = 0.0f;
        bomb_common.dir.x = 0.0f;
        bomb_common.dir.y = 0.0f;
        bomb_common.dir.z = 1.0f;
        /* note: nothing adds to age, so the bomb never hits its owner; the blast does not spare it */
        hit_id = weapons_FindNearestHit(&bomb_common, *dt_ptr, wv->age < 1.0f ? wv->owner : NODE_NIL,
                                        group_ids[GROUP_HIT_TARGETS], &hit);
        if (hit_id != NODE_NIL) {
            if (!cutscene_playing && wv->owner == add_craft_GetPlayerID(0)) {
                current_level_stats.ShotsHit++;
            }
            damage_msg.ShotID = obj->id;
            damage_msg.ShooterID = wv->owner;
            damage_msg.Weapon = wv->type;
            damage_msg.Damage = wv->power;
            damage_msg.Hit = &hit;
            message_Send(hit_id, MSG_DAMAGE, &damage_msg);
            wv->exploded = 1;
        } else {
            ground_height = hmap_GetHeight(wv->pos.x, wv->pos.z, &hmap_reserved, NULL);
            /* y points down */
            if (ground_height > wv->pos.y) {
                break;
            }
            wv->pos.y = ground_height;
            if (hmap_IsLiquid(wv->pos.x, wv->pos.z, &hmap_reserved) == 1) {
                sfx_jens_CreateWaterColumn(&wv->pos, 0.6f, 1.2f, 1.0f, 2.0f, 0.5f);
            }
        }
        if (wv->blast_radius > 0.0f) {
            weapons_ApplyBlastDamage(wv, hit_id);
        }
        wv->exploded = 1;
        message_DeleteObject(obj->id);
        return 1;

    case MSG_DRAW:
        draw = data;
        if (hal_IsSphereVisible(draw->view, NULL, &wv->pos, 0.5f, NULL)) {
            wv->sprite[0].pos[0] = (short)((wv->pos.x - draw->camera.pos.x) * 256.0f);
            wv->sprite[0].pos[1] = (short)((wv->pos.y - draw->camera.pos.y) * 256.0f);
            wv->sprite[0].pos[2] = (short)((wv->pos.z - draw->camera.pos.z) * 256.0f);
            wv->sprite[0].next = draw->sprites->list.sprite;
            if (wv->sprite[0].next != NULL) {
                wv->sprite[0].next->prev = &wv->sprite[0];
            }
            wv->sprite[0].prev = NULL;
            draw->sprites->list.sprite = &wv->sprite[0];
            for (i = 0; i < 2; i++) {
                wv->sprite[i + 1].pos[0] = (short)((wv->trail_pos[i].x - draw->camera.pos.x) * 256.0f);
                wv->sprite[i + 1].pos[1] = (short)((wv->trail_pos[i].y - draw->camera.pos.y) * 256.0f);
                wv->sprite[i + 1].pos[2] = (short)((wv->trail_pos[i].z - draw->camera.pos.z) * 256.0f);
                wv->sprite[i + 1].next = draw->sprites->list.sprite;
                if (wv->sprite[i + 1].next != NULL) {
                    wv->sprite[i + 1].next->prev = &wv->sprite[i + 1];
                }
                wv->sprite[i + 1].prev = NULL;
                draw->sprites->list.sprite = &wv->sprite[i + 1];
            }
        }
        break;

    case MSG_WEAPON_SET:
        set_msg = data;
        switch (set_msg->Type) {
        case WEAPON_SET_POWER:
            new_power = wv->power * set_msg->Value;
            if (new_power > MAX_WEAPON_POWER) {
                new_power = MAX_WEAPON_POWER;
            }
            wv->power = (ushort)(int)new_power;
            break;
        case WEAPON_SET_BLAST_RADIUS:
            wv->blast_radius = set_msg->Value;
            break;
        }
        break;

    case MSG_GET_TYPE:
        type_msg = data;
        type_msg->Type = OBJECT_TYPE_BOMB;
        return 1;
    }
    return 1;
}

/* Sends MSG_DAMAGE to the objects of GROUP_HIT_TARGETS whose centers are within a bomb's blast_radius, all
   but hit: the bomb's power at its position, falling to 0 at the radius. The message names no shot, no
   shooter and no place of the hit, and WEAPON_TIE_BOMB as the weapon for either type of bomb. */
void __cdecl weapons_ApplyBlastDamage(BOMB_VARS *wv, ushort hit)
{
    ushort id;
    object_inst *inst;
    message_iter iter;
    float dist_sq;
    hal_vec3 offset;
    DAMAGE_MSG msg;

    msg.ShotID = NODE_NIL;
    msg.ShooterID = NODE_NIL;
    msg.Weapon = WEAPON_TIE_BOMB;
    msg.Hit = NULL;
    for (id = message_GetFirstObject(group_ids[GROUP_HIT_TARGETS], &iter); id != NODE_NIL;
         id = message_GetNextObject(&iter)) {
        if (id != hit) {
            inst = message_GetObject(id)->inst;
            if (inst != NULL) {
                bound_GetWorldCenter(inst, &offset);
                offset.x -= wv->pos.x;
                offset.y -= wv->pos.y;
                offset.z -= wv->pos.z;
                dist_sq = offset.x * offset.x + offset.y * offset.y + offset.z * offset.z;
                if (dist_sq <= wv->blast_radius * wv->blast_radius) {
                    msg.Damage = (ushort)(int)(sqrt((wv->blast_radius - sqrt(dist_sq)) / wv->blast_radius) *
                                               wv->power);
                    message_Send(id, MSG_DAMAGE, &msg);
                }
            }
        }
    }
}

/* Loads the image of the bombs' sprites, of both types. */
void __cdecl weapons_LoadTieBombSprite(void)
{
    wpn_tie_bomb_mat = hal_helper_LoadMaterial("weapon_spr/tie_bomb", NULL, 0);
}

/* Loads what the weapons of a level need: the models of the shots, the images of the bombs and explosions,
   the colors of the lights (wpn_explo_colors) and the powers (WeaponPowerTab). The sound emitters of the
   lasers and missiles are all free afterwards. */
void __cdecl weapons_Init(void)
{
    int i;
    int handle;

    object_LoadHMTAndHOB("weapons", NULL, 0, 0);
    for (i = 0; i < NUM_WEAPON_TYPES; i++) {
        if (wpn_model_names[i] != NULL) {
            /* note: there is no test for a model that is missing */
            wpn_models[i] = object_FindObject(wpn_model_names[i]);
            wpn_models[i]->root->meshes->format |= HAL_MESH_NO_FOG;
        } else {
            wpn_models[i] = NULL;
        }
    }
    weapons_LoadTieBombSprite();
    explosions_LoadTextures();
    wpn_explo_colors = gsys_malloc(NUM_WPN_EXPLO_COLORS * sizeof(hal_rgba), 0);
    if (wpn_explo_colors == NULL) {
        _assert("wpn_explo_colors != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\weapons\\weapons.c", 1347);
    }
    handle = gsys_LoadResource(game_thread_id, NULL, game_resource_file, "lights_PAL", 1);
    gsys_GetData(game_thread_id, NULL, handle, 0, NUM_WPN_EXPLO_COLORS * sizeof(hal_rgba), wpn_explo_colors);
    gsys_UnloadResource(game_thread_id, handle);
    for (i = 0; i < NUM_LASER_SNDS; i++) {
        wpn_free_snd_slots[i] = (byte)i;
    }
    wpn_free_snd_count = NUM_LASER_SNDS;
    wpn_missile_InitSndSlots();
    WeaponPowerTab = data_LoadResource("weapon_info");
    if (WeaponPowerTab == NULL) {
        _assert("WeaponPowerTab != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\weapons\\weapons.c", 1364);
    }
    laser_homing_rate = 0.5f;
    wpn_laser_phase = 0;
}

/* Frees the two buffers of weapons_Init, WeaponPowerTab and wpn_explo_colors. note: the pointers stay. */
void __cdecl weapons_Exit(void)
{
    gsys_free(WeaponPowerTab);
    gsys_free(wpn_explo_colors);
}

/* Tests half a unit along a craft's direction against the objects of group, all but the craft itself, and
   returns whether one is hit. hit_dir then gets the normal of the hit on the first one in the group's
   order, which points into that object, and is left alone else. Nothing calls it. */
int __cdecl weapons_TestHitAhead(player_craft *cv, int unused, hal_vec3 *hit_dir, ushort group)
{
    ushort id;
    message_obj *obj;
    message_iter iter;

    wpn_hit_ahead_ray.x = cv->common.dir.x * 0.5f;
    wpn_hit_ahead_ray.y = cv->common.dir.y * 0.5f;
    wpn_hit_ahead_ray.z = cv->common.dir.z * 0.5f;
    if (wpn_hit_ahead_ray.x == 0.0f && wpn_hit_ahead_ray.y == 0.0f && wpn_hit_ahead_ray.z == 0.0f) {
        return 0;
    }
    for (id = message_GetFirstObject(group, &iter); id != NODE_NIL; id = message_GetNextObject(&iter)) {
        if (cv->obj_id == id) {
            continue;
        }
        obj = message_GetObject(id);
        if (obj->inst != NULL) {
            if (bound_RayHitInstance(obj->inst, &cv->common.pos, &wpn_hit_ahead_ray, &wpn_hit_ahead_hit)) {
                hit_dir->x = wpn_hit_ahead_hit.normal.x;
                hit_dir->y = wpn_hit_ahead_hit.normal.y;
                hit_dir->z = wpn_hit_ahead_hit.normal.z;
                return 1;
            }
        }
    }
    return 0;
}
