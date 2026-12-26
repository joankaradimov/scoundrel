#include "rs3d_decls.h"

/* rsmath.c: vector and matrix helpers for the cameras and the craft, and the AT-ST that the player walks in
   with a cheat. The helpers take angles in degrees; where three stand in a hal_vec3, x is the heading, y the
   pitch and z the roll. The AT-ST is the object of rsmath_FooHandler, which camera_CreateAtstPlayer creates
   in place of the chosen craft. It keeps its state in an rsFoovars and copies its place into
   players[0].craft, where the cameras and the other modules look for the player, and has a camera table of
   its own in xwing_cameras while it exists. */

#ifndef DEG_PER_RAD
#define DEG_PER_RAD 57.29578f
#endif
#ifndef DEG_TO_RAD
#define DEG_TO_RAD 0.017453292f
#endif

#ifndef NODE_NIL
#define NODE_NIL 0xffff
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
#ifndef MSG_RESTART
#define MSG_RESTART 12
#endif
#ifndef MSG_DETACH_DRAW
#define MSG_DETACH_DRAW 14 /* to a detached part; data: DRAW_MSG */
#endif
#ifndef MSG_DETACH_END
#define MSG_DETACH_END 15 /* from a detached part to its parent; data: SFX_DETACH_END_MSG */
#endif
#ifndef OBJ_UMEM_SMALL
#define OBJ_UMEM_SMALL 0x1
#endif
#ifndef OBJ_UMEM_SMALL_SIZE
#define OBJ_UMEM_SMALL_SIZE 128
#endif
#ifndef OBJ_SIDE_MASK
#define OBJ_SIDE_MASK 0xc0 /* message_obj.flags: 3 - the object's side */
#endif
#ifndef OBJ_SIDE_SHIFT
#define OBJ_SIDE_SHIFT 6
#endif
/* indexes into group_ids */
#ifndef GROUP_PLAYER
#define GROUP_PLAYER 1
#endif
#ifndef GROUP_HIT_TARGETS
#define GROUP_HIT_TARGETS 14
#endif
#ifndef GROUP_LIST_END
#define GROUP_LIST_END 0xff /* ends a list of such indexes */
#endif

#ifndef GAME_LOOP_FREEZE_PLAYER
#define GAME_LOOP_FREEZE_PLAYER 0x4 /* game_loop_flags: the craft's handler takes MSG_DELETE only */
#endif
#ifndef GAME_LOOP_REQUEST_FAIL
#define GAME_LOOP_REQUEST_FAIL 0x4 /* game_loop_pending: the bit mission_Fail sets */
#endif
#ifndef OPTION_IMMORTAL_CROSSHAIR
#define OPTION_IMMORTAL_CROSSHAIR 0x100
#endif
#ifndef OPTION_CTRL_REL
#define OPTION_CTRL_REL 0x1 /* current_game.Options: relative control, the menu text's name: the craft turns about its own axes, and KEYFN_ROLL rolls it freely */
#endif
#ifndef CAMERA_MODE_COCKPIT
#define CAMERA_MODE_COCKPIT 3
#endif
#ifndef CRAFT_XWING
#define CRAFT_XWING 0
#endif
/* player_craft.flags */
#ifndef PLAYER_CRAFT_ALIVE
#define PLAYER_CRAFT_ALIVE 0x1
#endif
#ifndef PLAYER_CRAFT_RESPAWNING
#define PLAYER_CRAFT_RESPAWNING 0x40
#endif
#ifndef PLAYER_CRAFT_NO_SHADOW
#define PLAYER_CRAFT_NO_SHADOW 0x80
#endif
#ifndef PLAYER_CRAFT_HIDDEN
#define PLAYER_CRAFT_HIDDEN 0x100
#endif

#ifndef HOB_TNODE_PIVOT
#define HOB_TNODE_PIVOT 0x1
#endif
#ifndef HOB_TNODE_SCALE
#define HOB_TNODE_SCALE 0x2
#endif
#ifndef HOB_TNODE_ROTATION
#define HOB_TNODE_ROTATION 0x4
#endif
#ifndef HOB_TNODE_OFFSET
#define HOB_TNODE_OFFSET 0x8
#endif

#ifndef ANIM_TYPE_WALK
#define ANIM_TYPE_WALK 0 /* rsFoovars.AnimationData */
#endif
#ifndef SHADOW_TYPE_ATST
#define SHADOW_TYPE_ATST 10 /* the shadow of the AT-ST, the AT-PT, the probe droid and the troopers */
#endif
#ifndef OPTION_CRAFT_ROLLS
#define OPTION_CRAFT_ROLLS 0x2000000 /* current_game.Options: craft_InitVars sets it for all but the V-wing and the speeder */
#endif
#ifndef FX_VEHICLE_EXPLOSION
#define FX_VEHICLE_EXPLOSION 0x21 /* of the walkers, the vehicles and the TIEs */
#endif
#ifndef FX_ATST_STEP_A
#define FX_ATST_STEP_A 0x5
#endif
#ifndef FX_ATST_STEP_B
#define FX_ATST_STEP_B 0x6
#endif
#ifndef FX_VEHICLE_LASER
#define FX_VEHICLE_LASER 0xd /* of the walkers, the tank droid and the trains */
#endif

/* Scales v to a length of 1, or leaves it alone when it is shorter than 0.0001. */
void __cdecl rsmath_Normalize(hal_vec3 *v)
{
    float len;

    len = hal_vec_Length(v);
    if (len >= 0.0001f) {
        v->x /= len;
        v->y /= len;
        v->z /= len;
    }
}

/* Stores v times scale in dst, which may be v. */
void __cdecl rsmath_ScaleVec(hal_vec3 *dst, float scale, hal_vec3 *v)
{
    dst->x = v->x * scale;
    dst->y = v->y * scale;
    dst->z = v->z * scale;
}

/* Stores a + v * scale in dst, which may be a or v. */
void __cdecl rsmath_AddScaledVec(hal_vec3 *dst, hal_vec3 *a, float scale, hal_vec3 *v)
{
    dst->x = v->x * scale + a->x;
    dst->y = v->y * scale + a->y;
    dst->z = v->z * scale + a->z;
}

/* Splits a matrix without a scale into its position and its angles in degrees: heading in hpr->x, pitch in
   hpr->y and roll in hpr->z, as rsmath_ComposeMatrix takes them. Where it looks straight up or down, the
   heading is 0 and the roll has the whole turn.
   note: that roll is 180 degrees off from the one rsmath_ComposeMatrix takes, so such a matrix does not come
   back: its first two columns come out negated. */
void __cdecl rsmath_DecomposeMatrix(hal_matrix *m, hal_vec3 *pos, hal_vec3 *hpr)
{
    hal_vec3 facing;
    hal_vec3 side;
    hal_vec3 flat;      /* facing without its height */
    hal_vec3 flat_side; /* the side direction there would be without a roll, as long as flat */
    float flat_len;
    float flat_side_len;
    float angle;

    pos->x = m->pos[0];
    pos->y = m->pos[1];
    pos->z = m->pos[2];
    facing.x = m->rot[2];
    facing.y = m->rot[5];
    facing.z = m->rot[8];
    side.x = m->rot[0];
    side.y = m->rot[3];
    side.z = m->rot[6];
    flat.x = facing.x;
    flat.y = 0.0f;
    flat.z = facing.z;

    flat_len = hal_vec_Length(&flat);
    if (flat_len < 0.001f) {
        angle = 90.0f - hal_Asin(-side.x) * DEG_PER_RAD;
        if ((side.z > 0.0f) == (facing.y > 0.0f)) {
            angle = -angle;
        }
        hpr->z = angle;
        hpr->x = 0.0f;
    } else {
        angle = 90.0f - hal_Asin(flat.z / flat_len) * DEG_PER_RAD;
        if (facing.x > 0.0f) {
            angle = -angle;
        }
        hpr->x = angle;
    }

    if (flat_len < 0.001f) {
        hpr->y = 90.0f;
    } else {
        angle = hal_vec_Dot(&flat, &facing) / flat_len;
        if (angle >= 1.0f) {
            hpr->y = 0.0f;
        } else {
            angle = 90.0f - hal_Asin(angle) * DEG_PER_RAD;
            hpr->y = angle;
        }
    }
    if (facing.y < 0.0f) {
        hpr->y = -hpr->y;
    }

    flat_side.x = flat.z;
    flat_side.y = 0.0f;
    flat_side.z = -flat.x;
    flat_side_len = hal_vec_Length(&flat_side);
    if (flat_len >= 0.001) {
        angle = hal_vec_Dot(&flat_side, &side) / flat_side_len;
        if (angle >= 1.0f) {
            hpr->z = 0.0f;
        } else if (angle <= -1.0f) {
            hpr->z = 180.0f;
        } else {
            hpr->z = 90.0f - hal_Asin(angle) * DEG_PER_RAD;
        }
        if (side.y > 0.0f) {
            hpr->z = -hpr->z;
        }
    }
}

/* Sets the rotation of m from angles in degrees and leaves its position alone. */
void __cdecl rsmath_SetMatrixRotation(hal_matrix *m, float heading, float pitch, float roll)
{
    float sin_heading, cos_heading;
    float sin_pitch, cos_pitch;
    float sin_roll, cos_roll;
    float cos_cos, cos_sin; /* of the heading, times cosine and sine of the roll */
    float sin_cos, sin_sin;

    rsmath_SinCos(heading, &sin_heading, &cos_heading);
    rsmath_SinCos(pitch, &sin_pitch, &cos_pitch);
    rsmath_SinCos(roll, &sin_roll, &cos_roll);
    cos_cos = cos_heading * cos_roll;
    cos_sin = cos_heading * sin_roll;
    sin_cos = sin_heading * cos_roll;
    sin_sin = sin_heading * sin_roll;
    m->rot[0] = cos_cos - sin_sin * sin_pitch;
    m->rot[3] = -sin_roll * cos_pitch;
    m->rot[6] = cos_sin * sin_pitch + sin_cos;
    m->rot[2] = -sin_heading * cos_pitch;
    m->rot[5] = sin_pitch;
    m->rot[8] = cos_heading * cos_pitch;
    m->rot[1] = sin_cos * sin_pitch + cos_sin;
    m->rot[4] = cos_roll * cos_pitch;
    m->rot[7] = sin_sin - cos_cos * sin_pitch;
}

/* Gives the sine and the cosine of an angle in degrees. */
void __cdecl rsmath_SinCos(float degrees, float *sin_out, float *cos_out)
{
    float rad;

    rad = degrees * DEG_TO_RAD;
    *cos_out = (float)cos(rad);
    *sin_out = (float)sin(rad);
}

/* Makes m the rotation of the angles, in degrees, with its position at 0. */
void __cdecl rsmath_MakeRotationMatrix(hal_matrix *m, float heading, float pitch, float roll)
{
    m->pos[0] = 0.0f;
    m->pos[1] = 0.0f;
    m->pos[2] = 0.0f;
    rsmath_SetMatrixRotation(m, heading, pitch, roll);
}

/* Builds a matrix from a position and from heading (hpr->x), pitch (hpr->y) and roll (hpr->z) in degrees. */
void __cdecl rsmath_ComposeMatrix(hal_matrix *m, hal_vec3 *pos, hal_vec3 *hpr)
{
    m->pos[0] = pos->x;
    m->pos[1] = pos->y;
    m->pos[2] = pos->z;
    rsmath_SetMatrixRotation(m, hpr->x, hpr->y, hpr->z);
}

/* Stores in hpr the angles, in degrees, at the fraction t of the way from one set to another, each worked out
   by rsmath_LerpAngle. */
void __cdecl rsmath_LerpHpr(hal_vec3 *from, hal_vec3 *to, float t, hal_vec3 *hpr)
{
    hpr->x = rsmath_LerpAngle(from->x, to->x, t);
    hpr->y = rsmath_LerpAngle(from->y, to->y, t);
    hpr->z = rsmath_LerpAngle(from->z, to->z, t);
}

/* Returns the angle at the fraction t of the way from one angle to another, both in degrees from -180 to 180.
   Between angles of different signs it takes the shorter way, over 0 or over 180, and the result can then lie
   beyond 180 or -180. */
float __cdecl rsmath_LerpAngle(float from, float to, float t)
{
    float angle;
    float gap; /* the way over 0 */
    float delta;

    if ((from >= 0.0f && to >= 0.0f) || (from <= 0.0f && to <= 0.0f)) {
        from += 180.0f;
        to += 180.0f;
        angle = (to - from) * t + from - 180.0f;
    } else {
        gap = (float)(fabs(from) + fabs(to));
        if (gap < 180.0f) {
            delta = gap * t;
        } else {
            delta = (360.0f - gap) * t;
        }
        if (from > 0.0f) {
            angle = gap <= 180.0f ? from - delta : from + delta;
        } else {
            angle = gap <= 180.0f ? from + delta : from - delta;
        }
    }
    (void)fmod(angle, 180.0); /* note: the result is not used, so the angle is not brought back into range */
    return angle;
}

/* Sets up the player's craft record, players[0].craft, for the AT-ST: as an X-wing with the given flags
   (PLAYER_CRAFT_*), then with a health, speeds and rates of its own, and the secondary weapon of the player's
   progress. */
void __cdecl rsmath_InitVars(rsFoovars *unused, ushort flags)
{
    player_craft *cv;

    cv = &players[0].craft;
    cv->flags = flags;
    cv->type = CRAFT_XWING;
    craft_InitVars(cv);
    cv->health = 300.0f;
    cv->max_health = cv->health;
    cv->speed = 2.625f;
    cv->target_speed = 2.625f;
    cv->accel = 0.11875f;
    cv->decel = 0.11875f;
    cv->stick_gain = 1.4f;
    cv->bank_gain = 1.8f;
    cv->field_0x104 = 15.0f;
    cv->max_altitude = 10.0f;
    cv->field_0x10c = 1.0f;
    cv->hit_roll = 0.0f;
    cv->hit_pitch = 0.0f;
    cv->roll_rate = -40.0f;
    cv->pitch_rate = -40.0f;
    cv->heading_rate = 35.0f;
    cv->max_bank = 35.0f;
    cv->max_pitch = 35.0f;
    cv->pitch_level_rate = 0.75f;
    cv->roll_level_rate = 3.0f;
    cv->hit_roll_kick = 20.0f;
    cv->hit_roll_decay = 10.0f;
    cv->field_0x144 = 60.0f;
    cv->hit_pitch_kick = 10.0f;
    cv->hit_pitch_decay = 5.0f;
    cv->field_0x154 = 40.0f;
    cv->field_0x11c = 0.0f;
    cv->steer_dead_zone = 0.2f;
    cv->pitch_dead_zone = 0.15f;
    cv->heading_delta = 0.0f;
    cv->pitch_delta = 0.0f;
    cv->roll_delta = 0.0f;
    cv->gun = 0;
    cv->fire_timer = 0.0f;
    cv->field_0x170 = 0.0f;
    cv->fire_delay = 0.0f;
    cv->linked_fire_delay = 0.0f;
    cv->field_0x174 = 0.0f;
    current_game.Options[0] &= ~OPTION_CRAFT_ROLLS; /* which craft_InitVars has set */
    cv->field_0x194 = 4;
    cv->scnd_type = weapons2_InitPlayerSlot(0);
}

/* Sets the distance, the speed limit and the offsets of the chase cameras of the first viewport that follow the
   matrix of players[0].craft; camera_UpdatePosition moves them later. foo is not read. */
void __cdecl rsmath_UpdateCamera(rsFoovars *foo, float dt)
{
    player_craft *cv;
    float dist;
    float speed_scale;

    cv = &players[0].craft;
    dist = 0.046875f;
    dist = 0.046875f; /* note: the program stores it twice too */
    if (cv->speed > 2.296875f) {
        speed_scale = cv->speed / 2.0f;
    } else {
        speed_scale = 1.0f;
    }
    speed_scale = 1.0f; /* note: the scale worked out from the speed is given up */
    camera_UpdateChase(0, dist, 0.046875f, &players[0].craft.matrix, speed_scale, dt);
}

/* Object handler of the AT-ST that the player walks in. Its place is kept in foo->common and copied into the
   craft record players[0].craft, which the cameras and the other modules read. While it exists, its own camera
   table stands in xwing_cameras and the crosshair option is off; MSG_DELETE puts both back. While
   GAME_LOOP_FREEZE_PLAYER is set only MSG_DELETE is handled. When its health is used up the head breaks off,
   and the MSG_DETACH_END the head sends at the end of its flight fails the mission. Always returns 1. */
int __cdecl rsmath_FooHandler(message_obj *obj, ushort msg, void *param)
{
    rsFoovars *foo;
    player_craft *cv;
    shadow *new_shadow;
    ushort init_flags;
    float *dt;
    DAMAGE_MSG *hit;
    hal_vec3 spark_pos;
    hal_vec3 explode_pos;
    SFX_DETACH_NEW_MSG detach;
    SFX_DETACH_END_MSG *end;
    DRAW_MSG *draw;
    hal_matrix *mtx;
    hob_tnode *node;
    hal_matrix body_rot;
    hal_matrix anim_mtx;

    foo = obj->data;
    if (msg != MSG_DELETE && (game_loop_flags & GAME_LOOP_FREEZE_PLAYER)) {
        return 1;
    }
    cv = &players[0].craft;
    switch (msg) {
    case MSG_NEW:
        if (obj->flags & OBJ_UMEM_SMALL) {
            if (!(sizeof(rsFoovars) <= OBJ_UMEM_SMALL_SIZE)) {
                _assert("sizeof(rsFoovars) <= OBJ_UMEM_SMALL_SIZE",
                        "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\rsmath.c", 1363);
            }
        }
        foo->CamCopy = gsys_malloc(sizeof(xwing_cameras), 0);
        if (foo->CamCopy == NULL) {
            _assert("foo->CamCopy", "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\rsmath.c", 1369);
        }
        gsys_memcpy(foo->CamCopy, xwing_cameras, sizeof(xwing_cameras));
        gsys_memcpy(xwing_cameras, rsmath_cameras, sizeof(xwing_cameras));
        foo->restore_flag = (current_game.Options[0] & OPTION_IMMORTAL_CROSSHAIR) != 0;
        current_game.Options[0] &= ~OPTION_IMMORTAL_CROSSHAIR;
        cv = &players[0].craft;
        cv->inst = object_CreateInstance("atst");
        foo->inst = cv->inst;
        if (cv->inst == NULL) {
            _assert("cv->inst != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\rsmath.c", 1384);
        }
        cv->inst->lod_dists = rsmath_lod_dists;
        cv->obj_id = obj->id;
        obj->inst = cv->inst;
        obj->common = &cv->common;
        players[0].craft_id = obj->id;
        cv->player = 0;
        init_flags = PLAYER_CRAFT_ALIVE;
        craft_PlaceAtStart(cv, NULL);
        rsmath_InitVars(foo, init_flags);
        message_JoinGroup(group_ids[GROUP_PLAYER], obj);
        message_JoinGroup(group_ids[GROUP_HIT_TARGETS], obj);
        foo->scale = 1.0f / foo->inst->obj->scale * 0.2f;
        new_shadow = shadows_Create(0.18f, 0.18f, SHADOW_TYPE_ATST);
        new_shadow->fade_dist = 1.0f;
        new_shadow->dir_offset = -0.08f;
        new_shadow->light_shift = 0.0f;
        new_shadow->opacity = 0.5f;
        cv->shadow = new_shadow;
        foo->tnode_Body = object_FindTNode(foo->inst, "atst_hed", &foo->node_Body);
        if (foo->tnode_Body == NULL) {
            _assert("foo->tnode_Body != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\rsmath.c", 1417);
        }
        foo->tnode_Guns = object_FindTNode(foo->inst, "atst_chn", &foo->node_Guns);
        if (foo->tnode_Guns == NULL) {
            _assert("foo->tnode_Guns != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\rsmath.c", 1419);
        }
        foo->BodyYaw = 0.0f;
        foo->BodyPitch = 0.0f;
        foo->Speed = 0.1f;
        foo->obj_id = obj->id;
        foo->RecoilTime = 1.0f;
        foo->RecoilAmount = 0.0f;
        foo->FireDelay = 0.0f;
        foo->NextGun = 0;
        foo->TargetYaw = 0.0f;
        foo->TargetPitch = 0.0f;
        foo->BrakeTime = 0.0f;
        foo->BlockedBehind = false;
        foo->BlockedAhead = false;
        foo->StepBPlayed = true;
        foo->StepAPlayed = false;
        foo->health = 300.0f;
        foo->HeadId = NODE_NIL;
        foo->Settling = false;
        foo->field_0x9f = 0;
        foo->anim_type = ANIM_TYPE_WALK;
        foo->AnimationRate = 0.5f / foo->scale;
        foo->AnimationData[ANIM_TYPE_WALK] = anim_Load("imp_stuff/atst_walk");
        if (foo->AnimationData[ANIM_TYPE_WALK] == NULL) {
            _assert("foo->AnimationData[ANIM_TYPE_WALK] != NULL",
                    "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\rsmath.c", 1453);
        }
        foo->AnimationData[1] = NULL;
        foo->AnimationData[2] = NULL;
        foo->AnimationObjectHandle = hal_anim_Attach(foo->inst->parts[0].child, foo->AnimationData[foo->anim_type]);
        if (foo->AnimationObjectHandle == 0) {
            _assert("foo->AnimationObjectHandle != 0", "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\rsmath.c", 1457);
        }
        foo->AnimationHandle = hal_anim_Start(foo->AnimationObjectHandle, 0);
        if (foo->AnimationHandle == 0) {
            _assert("foo->AnimationHandle != 0", "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\rsmath.c", 1459);
        }
        foo->AnimationPhase = 0.0f;
        foo->AnimationDuration = 1.0f / (foo->Speed * foo->AnimationRate);
        hal_anim_SetDuration(foo->AnimationObjectHandle, foo->AnimationDuration);
        hal_anim_SetTime(foo->AnimationObjectHandle, 0.0f);
        ai_MakeTargetable(obj);
        obj->flags &= ~OBJ_SIDE_MASK;
        obj->flags |= 3 << OBJ_SIDE_SHIFT; /* side 0 */
        foo->common = cv->common;
        break;

    case MSG_RESTART:
        /* note: foo->common keeps the old place, which the next MSG_UPDATE writes over the one set here, and
           foo->health is not filled up */
        craft_PlaceAtStart(cv, &cv->common.pos);
        rsmath_InitVars(foo, PLAYER_CRAFT_RESPAWNING);
        weapons2_Reset();
        break;

    case MSG_DELETE:
        /* note: the animation slot that MSG_NEW took is not released here */
        gsys_memcpy(xwing_cameras, foo->CamCopy, sizeof(xwing_cameras));
        gsys_free(foo->CamCopy);
        if (foo->restore_flag) {
            current_game.Options[0] |= OPTION_IMMORTAL_CROSSHAIR;
        }
        gsys_free(cv->shadow);
        object_FreeInstance(cv->inst);
        weapons2_Free();
        break;

    case MSG_UPDATE:
        dt = param;
        if (foo->health > 0.0f) {
            rsmath_UpdateControls(foo, *dt);
        }
        cv->common = foo->common;
        rsmath_UpdateCamera(foo, *dt);
        break;

    case MSG_DAMAGE:
        hit = param;
        if (hit->Hit != NULL) {
            sfx_jens_GetPosInFront(hit->Hit, 0, &spark_pos, -0.1f);
            sfx_jens_CreateSparks(&spark_pos, 0.05f, 0.2f);
            explosions_CreateExplosion(&spark_pos, 0.2f);
        }
        if (foo->health > 0.0f) {
            foo->health -= hit->Damage;
            if (foo->health <= 0.0f) {
                bound_GetWorldCenter(foo->inst, &explode_pos);
                explode_pos.y -= 0.12f;
                weapons_CreateExplosionLight(&foo->common.pos);
                sfx_jens_CreateSmoke(&explode_pos, NODE_NIL, 1.2f, 0.5f, 0.6f, 10.0f);
                explosions_CreateExplosion(&explode_pos, 3.0f);
                sndAddEmitter(NULL, &foo->common.pos.x, &foo->common.vel.x, 24.0f, 0.7f, 0, FX_VEHICLE_EXPLOSION, 125, 80);
                /* the head flies up, 2.0 a second, some degrees off the camera's up axis: the call gives a
                   direction */
                sfx_jens_GetCameraTiltDir(NULL, &detach.vel, 0.0f, 5, -15, true);
                detach.vel.x *= -2.0f;
                detach.vel.y *= -2.0f;
                detach.vel.z *= -2.0f;
                detach.spin = 180.0f;
                detach.bounce = 0.5f;
                detach.offset.x = 0.0f;
                detach.offset.y = -0.05f;
                detach.offset.z = 0.0f;
                detach.gravity = 4.0f;
                detach.lifetime = -3.0f; /* three bounces */
                foo->HeadId = sfx_obj_CreateDetach(&detach, obj, "atst_hed");
            }
        }
        if (hit->ShotID != NODE_NIL) {
            message_DeleteObject(hit->ShotID);
        }
        break;

    case MSG_DETACH_END:
        end = param;
        end->id = NODE_NIL; /* the head stays where it lies */
        game_loop_pending |= GAME_LOOP_REQUEST_FAIL;
        break;

    case MSG_DRAW:
        draw = param;
        if (foo->health > 0.0f) {
            hal_anim_UpdateMatrices(foo->AnimationObjectHandle);
            mtx = &foo->tnode_Body->matrix;
            node = foo->node_Body;
            hal_mtx_SetRotateX(&body_rot, -foo->BodyPitch);
            hal_mtx_RotateY(&body_rot, foo->BodyYaw);
            gsys_memcpy(&anim_mtx, mtx, sizeof(hal_matrix));
            hal_mtx_Multiply(&anim_mtx, &body_rot, mtx);

            /* the guns' own matrix once more, with the recoil in it */
            mtx = &foo->tnode_Guns->matrix;
            node = foo->node_Guns;
            hal_mtx_SetIdentity(mtx);
            if (node->flags & HOB_TNODE_PIVOT) {
                hal_mtx_Translate(mtx, -node->pivot.x, -node->pivot.y, -node->pivot.z);
            }
            if (node->flags & HOB_TNODE_SCALE) {
                hal_mtx_Scale(mtx, node->scale.x, node->scale.y, node->scale.z);
            }
            if (node->flags & HOB_TNODE_ROTATION) {
                hal_mtx_RotateQuat(mtx, &node->rot);
            }
            hal_mtx_Translate(mtx, 0.0f, 0.0f, foo->RecoilAmount * 8.0f);
            if ((node->flags & HOB_TNODE_OFFSET) && (node->flags & HOB_TNODE_PIVOT)) {
                hal_mtx_Translate(mtx, node->offset.x + node->pivot.x, node->offset.y + node->pivot.y,
                                  node->offset.z + node->pivot.z);
            } else if ((node->flags & HOB_TNODE_OFFSET) && !(node->flags & HOB_TNODE_PIVOT)) {
                hal_mtx_Translate(mtx, node->offset.x, node->offset.y, node->offset.z);
            } else if (node->flags & HOB_TNODE_PIVOT) {
                hal_mtx_Translate(mtx, node->pivot.x, node->pivot.y, node->pivot.z);
            }
        }
        obj_common_MakeMatrix(&cv->inst->parts[0].matrix, &cv->common, 0.2f);
        obj_common_MakeMatrix(&players[0].craft.matrix, &cv->common, 1.0f);
        object_FreeBoundSphereSlot(cv->inst);
        if (!(cv->flags & PLAYER_CRAFT_HIDDEN)) {
            if (viewports[cv->player].cam->mode != CAMERA_MODE_COCKPIT) {
                object_DrawInstance(draw->view, cv->inst, &cv->common.pos, 1.0f);
                if (foo->HeadId != NODE_NIL) {
                    message_Send(foo->HeadId, MSG_DETACH_DRAW, param);
                }
                if (!(cv->flags & PLAYER_CRAFT_NO_SHADOW)) {
                    shadows_Draw(draw->lists[1], draw->view, &cv->common, cv->shadow);
                }
            }
            weapons2_Draw(0, draw, &cv->common);
        }
        break;
    }
    return 1;
}

/* Moves the AT-ST for one frame by the first player's controls. The stick walks and turns it. While the brakes
   are held it keeps its speed, and the stick turns the head instead; the speed stays for 0.06 seconds more when
   they are let go. With a joystick the stick turns the head on the way too, unless thrust, or roll where it gives
   speed, is held. Without a speed it first brings its legs to a stand. Plays the sounds of the steps, keeps it on
   the ground, and fires the two guns in turn. */
void __cdecl rsmath_UpdateControls(rsFoovars *foo, float dt)
{
    int player;
    float turn;
    float walk;
    float angle;
    float ground_y;
    hal_quat turn_rot;

    player = 0;
    if (!controller_IsPressed(0, KEYFN_BRAKES)) {
        turn = axis_values[0][AXISFN_TURN];
        walk = axis_values[0][AXISFN_PITCH];
        if (foo->BrakeTime == 0.0f) {
            if (fabs(turn) < 0.1f) {
                turn = 0.0f; /* note: never read again: the turn below takes the axis itself */
            }
            if (fabs(walk) < 0.1f) {
                walk = 0.0f;
            }
            foo->Speed = walk * (controller_IsPressed(0, KEYFN_THRUST) ? 5.0f : 3.0f);
            foo->Speed *= controller_IsPressed(0, KEYFN_ROLL)
                                  && ((current_game.Options[0] & OPTION_CTRL_REL) || game_loop_free_camera)
                              ? 4.0f
                              : 1.0f;
        } else {
            foo->BrakeTime -= dt;
            if (foo->BrakeTime < 0.0f) {
                foo->BrakeTime = 0.0f;
            }
        }
        if ((foo->BlockedAhead && foo->Speed > 0.0f) || (foo->BlockedBehind && foo->Speed < 0.0f)) {
            foo->Speed = 0.0f;
        } else if (foo->Speed > 0.0f && foo->BlockedBehind) {
            foo->BlockedBehind = false;
        } else if (foo->Speed < 0.0f && foo->BlockedAhead) {
            foo->BlockedAhead = false;
        }
        if (rsmath_IsBlocked(foo, dt)) {
            if (foo->Speed > 0.0f) {
                foo->BlockedAhead = true;
            } else if (foo->Speed < 0.0f) {
                foo->BlockedBehind = true;
            }
        }
        if (fabs(foo->Speed) > 0.05f) {
            /* the original turns by this angle in each frame, whatever dt is */
            angle = axis_values[0][AXISFN_TURN] * walk * frame_time_Frames(dt);
            hal_quat_SetAxisAngle(&turn_rot, &foo->common.down, angle);
            hal_quat_RotateVector(&turn_rot, &foo->common.dir, &foo->common.dir);
            hal_quat_RotateVector(&turn_rot, &foo->common.down, &foo->common.down);
            obj_common_OrthonormalizeSnap(&foo->common);
        }
        if (joystick_state[0].valid != 1
            || (controller_IsPressed(0, KEYFN_ROLL)
                && ((current_game.Options[0] & OPTION_CTRL_REL) || game_loop_free_camera))) {
            foo->TargetYaw = 0.0f;
            foo->TargetPitch = 0.0f;
        } else {
            player = 0;
            if (!controller_IsPressed(player, KEYFN_THRUST)
                && !(controller_IsPressed(player, KEYFN_ROLL)
                     && ((current_game.Options[player] & OPTION_CTRL_REL) || game_loop_free_camera))) {
                foo->TargetYaw = axis_values[player][AXISFN_TURN] * 80.0f;
                foo->TargetPitch = axis_values[player][AXISFN_PITCH] * -30.0f;
            }
        }
    } else {
        if ((foo->BlockedAhead && foo->Speed > 0.0f) || (foo->BlockedBehind && foo->Speed < 0.0f)) {
            foo->Speed = 0.0f;
        } else if (foo->Speed > 0.0f && foo->BlockedBehind) {
            foo->BlockedBehind = false;
        } else if (foo->Speed < 0.0f && foo->BlockedAhead) {
            foo->BlockedAhead = false;
        }
        if (rsmath_IsBlocked(foo, dt)) {
            if (foo->Speed > 0.0f) {
                foo->BlockedAhead = true;
            } else if (foo->Speed < 0.0f) {
                foo->BlockedBehind = true;
            }
        }
        if (foo->Settling) {
            foo->Speed = 0.0f;
        }
        foo->TargetYaw = axis_values[player][AXISFN_TURN] * 80.0f;
        foo->TargetPitch = axis_values[player][AXISFN_PITCH] * -30.0f;
        foo->BrakeTime = 0.06f;
    }

    /* standing: walk on or back to a phase the legs may rest in, one up to 0.13 or from 0.53 to 0.6 */
    if (foo->Speed == 0.0f) {
        foo->Settling = false;
        foo->BrakeTime = 0.0f;
        if (foo->AnimationPhase > 0.83f || foo->AnimationPhase < 0.36f) {
            if (foo->AnimationPhase > 0.13f && foo->AnimationPhase < 0.36f) {
                foo->Speed = -2.0f;
                foo->Settling = true;
            } else if (foo->AnimationPhase > 0.83f) {
                foo->Speed = 2.0f;
                foo->Settling = true;
            }
        } else if (foo->AnimationPhase <= 0.83f && foo->AnimationPhase > 0.6f) {
            foo->Speed = -2.0f;
            foo->Settling = true;
        } else if (foo->AnimationPhase < 0.53f) {
            foo->Speed = 2.0f;
            foo->Settling = true;
        }
    }

    /* the four sounds of a walk's round, each once */
    if (foo->Speed > 0.5f) {
        if (foo->AnimationPhase >= 0.0176f && foo->AnimationPhase < 0.16f && !foo->StepAPlayed) {
            foo->StepAPlayed = true;
            sndAddEmitter(NULL, &foo->common.pos.x, &foo->common.vel.x, 18.0f, 0.6f, 0, FX_ATST_STEP_A, 120, 50);
            foo->StepBPlayed = false;
        } else if (foo->AnimationPhase >= 0.16f && foo->AnimationPhase < 0.545f && !foo->StepBPlayed) {
            foo->StepBPlayed = true;
            sndAddEmitter(NULL, &foo->common.pos.x, &foo->common.vel.x, 16.0f, 0.5f, 0, FX_ATST_STEP_B, 120, 50);
            foo->StepAPlayed = false;
        } else if (foo->AnimationPhase >= 0.545f && foo->AnimationPhase < 0.625f && !foo->StepAPlayed) {
            foo->StepAPlayed = true;
            sndAddEmitter(NULL, &foo->common.pos.x, &foo->common.vel.x, 18.0f, 0.6f, 0, FX_ATST_STEP_A, 120, 50);
            foo->StepBPlayed = false;
        } else if (foo->AnimationPhase >= 0.625f && foo->AnimationPhase < 1.0f && !foo->StepBPlayed) {
            foo->StepBPlayed = true;
            sndAddEmitter(NULL, &foo->common.pos.x, &foo->common.vel.x, 16.0f, 0.5f, 0, FX_ATST_STEP_B, 120, 50);
            foo->StepAPlayed = false;
        }
    } else if (foo->Speed < -0.5f) {
        if (foo->AnimationPhase < 1.0f && foo->AnimationPhase > 0.625f && !foo->StepBPlayed) {
            foo->StepBPlayed = true;
            sndAddEmitter(NULL, &foo->common.pos.x, &foo->common.vel.x, 16.0f, 0.5f, 0, FX_ATST_STEP_B, 120, 50);
            foo->StepAPlayed = false;
        } else if (foo->AnimationPhase < 0.59f && foo->AnimationPhase > 0.545f && !foo->StepAPlayed) {
            foo->StepAPlayed = true;
            sndAddEmitter(NULL, &foo->common.pos.x, &foo->common.vel.x, 18.0f, 0.6f, 0, FX_ATST_STEP_A, 120, 50);
            foo->StepBPlayed = false;
        } else if (foo->AnimationPhase < 0.53f && foo->AnimationPhase > 0.16f && !foo->StepBPlayed) {
            foo->StepBPlayed = true;
            sndAddEmitter(NULL, &foo->common.pos.x, &foo->common.vel.x, 16.0f, 0.5f, 0, FX_ATST_STEP_B, 120, 50);
            foo->StepAPlayed = false;
        } else if (foo->AnimationPhase < 0.12f && foo->AnimationPhase > 0.0176f && !foo->StepAPlayed) {
            foo->StepAPlayed = true;
            sndAddEmitter(NULL, &foo->common.pos.x, &foo->common.vel.x, 18.0f, 0.6f, 0, FX_ATST_STEP_A, 120, 50);
            foo->StepBPlayed = false;
        }
    }

    if (foo->BodyYaw != foo->TargetYaw) {
        foo->BodyYaw = (foo->TargetYaw - foo->BodyYaw) * dt * 3.0f + foo->BodyYaw;
    }
    if (foo->BodyPitch != foo->TargetPitch) {
        foo->BodyPitch = (foo->TargetPitch - foo->BodyPitch) * dt * 3.0f + foo->BodyPitch;
    }

    if (foo->Speed > 0.0f) {
        foo->AnimationDuration = 1.0f / (foo->Speed * foo->AnimationRate);
        hal_anim_SetDuration(foo->AnimationObjectHandle, foo->AnimationDuration);
        foo->AnimationPhase = dt / foo->AnimationDuration + foo->AnimationPhase;
        if (foo->AnimationPhase > 1.0f) {
            foo->AnimationPhase -= 1.0f;
        }
        hal_anim_SetTime(foo->AnimationObjectHandle, foo->AnimationPhase * foo->AnimationDuration);
    } else if (foo->Speed < 0.0f) {
        foo->AnimationDuration = -1.0f / (foo->Speed * foo->AnimationRate);
        hal_anim_SetDuration(foo->AnimationObjectHandle, foo->AnimationDuration);
        foo->AnimationPhase -= dt / foo->AnimationDuration;
        if (foo->AnimationPhase < 0.0f) {
            foo->AnimationPhase += 1.0f;
        }
        hal_anim_SetTime(foo->AnimationObjectHandle, foo->AnimationPhase * foo->AnimationDuration);
    }

    foo->common.vel.x = foo->common.dir.x * foo->Speed * 0.1f;
    foo->common.vel.y = foo->common.dir.y * foo->Speed * 0.1f;
    foo->common.vel.z = foo->common.dir.z * foo->Speed * 0.1f;
    foo->common.pos.x += foo->common.vel.x * dt;
    foo->common.pos.z += foo->common.vel.z * dt;
    ground_y = hmap_GetHeight(foo->common.pos.x, foo->common.pos.z, &hmap_reserved, NULL);
    foo->common.pos.y = ground_y;

    if (foo->FireDelay != 0.0f) {
        foo->FireDelay -= frame_time_Tick(dt); /* the original: dt, so that it fires a little faster in short frames */
        if (foo->FireDelay < 0.0f) {
            foo->FireDelay = 0.0f;
        }
    }
    /* the shot of gun 1 follows that of gun 0 even when the button is up again */
    if (foo->FireDelay == 0.0f && (controller_IsPressed(player, KEYFN_FIRE_MAIN) || foo->NextGun == 1)) {
        rsmath_FireGun(foo, foo->NextGun);
        foo->NextGun ^= 1;
        foo->FireDelay = foo->NextGun != 0 ? 0.1f : 0.4f;
    }

    /* the recoil grows to its full amount in the first fifth of its time and dies away in the rest */
    if (foo->RecoilTime < 1.0f) {
        foo->RecoilTime = dt * 5.0f + foo->RecoilTime;
        if (foo->RecoilTime > 1.0f) {
            foo->RecoilTime = 1.0f;
            foo->RecoilAmount = 0.0f;
        } else if (foo->RecoilTime < 0.2f) {
            foo->RecoilAmount = foo->RecoilTime * 5.0f;
        } else {
            foo->RecoilAmount = 1.0f - (foo->RecoilTime - 0.2f) * 1.25f;
        }
    }
}

/* Fires a shot from the model's point "a" (gun 0) or "b" (any other gun) and starts the recoil. The shot turns
   by up to 3.5 degrees toward where the best target within 6 degrees and 15.0 will be. Always returns 0. */
int __cdecl rsmath_FireGun(rsFoovars *foo, int gun)
{
    hal_vec3 shot_scale;
    uchar groups[2];
    AI_CONE_QUERY query;
    obj_common muzzle;
    obj_common target;
    message_obj *target_obj;
    hal_vec3 vec; /* where the target will be, then the axis to turn about */
    float turn;
    float max_turn;
    hal_quat turn_rot;

    shot_scale.x = 1.0f;
    shot_scale.y = 1.0f;
    shot_scale.z = 1.5f;
    groups[0] = GROUP_HIT_TARGETS;
    groups[1] = GROUP_LIST_END;
    if (gun == 0) {
        object_GetPoint(foo->inst, "a", 0, &muzzle, NULL, 0);
        foo->RecoilTime = 0.0f;
    } else {
        object_GetPoint(foo->inst, "b", 0, &muzzle, NULL, 0);
        foo->RecoilTime = 0.0f;
    }
    muzzle.pos.x -= muzzle.dir.x * 0.2f;
    muzzle.pos.y -= muzzle.dir.y * 0.2f;
    muzzle.pos.z -= muzzle.dir.z * 0.2f;
    query.Pos = muzzle.pos;
    query.Dir = muzzle.dir;
    query.Angle = 6.0f;
    query.MaxRange = 15.0f;
    query.MinRange = 0.0f;
    query.Groups = groups;
    query.IgnoreID = foo->obj_id;
    query.SkipFlagged = false;
    if (ai_FindTargetsInCone(&query) == 0) {
        weapons_Fire(3, foo->obj_id, &muzzle, &shot_scale, 1, 10.0f, 1.0f);
    } else {
        max_turn = 3.5f;
        target_obj = message_GetObject(query.IDs[0]);
        if (target_obj->inst == NULL) {
            target = *target_obj->common;
        } else {
            target = *target_obj->common;
            bound_GetWorldCenter(target_obj->inst, &target.pos);
        }
        ai_LeadTarget(&muzzle, &target, 10.0f, &vec);
        target.pos = vec;
        turn = ai_GetTurnAngle(&muzzle, &target, &vec);
        if (fabs(turn) > 0.01f) {
            if (turn > max_turn) {
                turn = max_turn;
            } else if (turn < -max_turn) {
                turn = -max_turn;
            }
            hal_quat_SetAxisAngleNormalized(&turn_rot, &vec, turn);
            hal_quat_RotateVector(&turn_rot, &muzzle.dir, &muzzle.dir);
            hal_quat_RotateVector(&turn_rot, &muzzle.down, &muzzle.down);
        }
        weapons_Fire(3, foo->obj_id, &muzzle, &shot_scale, 1, 10.0f, 1.0f);
    }
    sndAddEmitter(NULL, &foo->common.pos.x, &foo->common.vel.x, 20.0f, 0.4f, 0, FX_VEHICLE_LASER, 120, 40);
    return 0;
}

/* Returns whether the way is blocked, ahead or, with a speed below 0, behind: the point 1.0 away is off the
   map or on liquid, or a ray of 0.2 that way, from 0.12 above its place, hits an object of GROUP_HIT_TARGETS
   other than the AT-ST itself. dt is not read. */
bool __cdecl rsmath_IsBlocked(rsFoovars *foo, float dt)
{
    hal_vec3 probe;
    hal_vec3 ray;
    float outside;
    float ground_y;
    message_iter iter;
    ushort id;
    message_obj *other;
    ray_hit hit;

    if (foo->Speed >= 0.0f) {
        probe.x = foo->common.dir.x * 1.0f + foo->common.pos.x;
        probe.z = foo->common.dir.z * 1.0f + foo->common.pos.z;
    } else {
        probe.x = foo->common.dir.x * -1.0f + foo->common.pos.x;
        probe.z = foo->common.dir.z * -1.0f + foo->common.pos.z;
    }
    outside = 0.0f;
    if (probe.x < world_hmap.min_x) {
        outside = world_hmap.min_x - probe.x;
    }
    if (probe.x > world_hmap.max_x) {
        outside = probe.x - world_hmap.max_x;
    }
    if (probe.z < world_hmap.min_z) {
        outside = world_hmap.min_z - probe.z;
    }
    if (probe.z > world_hmap.max_z) {
        outside = probe.z - world_hmap.max_z;
    }
    if (outside > 0.0f) {
        return true;
    }
    if (hmap_IsLiquid(probe.x, probe.z, &hmap_reserved) == 1) {
        return true;
    }
    ground_y = hmap_GetHeight(probe.x, probe.z, &hmap_reserved, NULL);
    if (ground_y < 0.8f) {
        /* note: the program compares the height and does nothing with the answer */
    }

    probe = foo->common.pos;
    probe.y -= 0.12f;
    ray.x = foo->common.dir.x * 0.2f;
    ray.y = foo->common.dir.y * 0.2f;
    ray.z = foo->common.dir.z * 0.2f;
    if (foo->Speed < 0.0f) {
        ray.x = -ray.x;
        ray.y = -ray.y;
        ray.z = -ray.z;
    }
    for (id = message_GetFirstObject(group_ids[GROUP_HIT_TARGETS], &iter); id != NODE_NIL;
         id = message_GetNextObject(&iter)) {
        if (id == foo->obj_id) {
            continue;
        }
        other = message_GetObject(id);
        if (other->inst != NULL) {
            if (bound_RayHitInstance(other->inst, &probe, &ray, &hit)) {
                return true;
            }
        }
    }
    return false;
}
