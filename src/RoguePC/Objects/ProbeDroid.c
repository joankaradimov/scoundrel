#include "rs3d_decls.h"

/* probedroid.c: probe droids, which hover about inside the sphere their level record names as their home, or
   close to where they start, and shoot at what their AI finds. A droid flies from one random place to the
   next and idles in between. When its health is used up or something runs into it, it spins down and
   explodes, or splashes into water; some of the shots that finish it blow it up where it is. */

#ifndef NODE_NIL
#define NODE_NIL 0xffff
#endif

/* messages */
#ifndef MSG_NEW
#define MSG_NEW 1 /* data: the level record */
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
#ifndef MSG_COLLISION
#define MSG_COLLISION 6 /* data: COLLISION_MSG */
#endif

#ifndef SIDE_ENEMY
#define SIDE_ENEMY 1
#endif

/* indexes into group_ids */
#ifndef GROUP_FRIENDLY_FLYERS
#define GROUP_FRIENDLY_FLYERS 0
#endif
#ifndef GROUP_PLAYER
#define GROUP_PLAYER 1
#endif
#ifndef GROUP_ENEMY_FLYERS
#define GROUP_ENEMY_FLYERS 5
#endif
#ifndef GROUP_EFFECTS
#define GROUP_EFFECTS 10
#endif
#ifndef GROUP_FRIENDLY_CLASS5
#define GROUP_FRIENDLY_CLASS5 12
#endif
#ifndef GROUP_ENEMY_CLASS5
#define GROUP_ENEMY_CLASS5 13
#endif
#ifndef GROUP_HIT_TARGETS
#define GROUP_HIT_TARGETS 14
#endif
#ifndef GROUP_RADAR_FRIENDLY_FLYERS
#define GROUP_RADAR_FRIENDLY_FLYERS 24 /* in radar_blip_groups, as is the next */
#endif
#ifndef GROUP_RADAR_ENEMY_FLYERS
#define GROUP_RADAR_ENEMY_FLYERS 25
#endif

/* DROID_OBJECT_VARS.State */
#ifndef DROID_STATE_IDLE
#define DROID_STATE_IDLE 0 /* hovers in place until IdleTime reaches StateTime */
#endif
#ifndef DROID_STATE_MOVING
#define DROID_STATE_MOVING 1 /* on its way to Dest */
#endif
#ifndef DROID_STATE_FALLING
#define DROID_STATE_FALLING 2 /* spins down until it hits something */
#endif
#ifndef DROID_STATE_FALLING_TIMED
#define DROID_STATE_FALLING_TIMED 3 /* the same with half the pull; blows up after StateTime at the latest */
#endif
#ifndef DROID_STATE_EXPLODING
#define DROID_STATE_EXPLODING 4 /* the next update blows it up and deletes it */
#endif
#ifndef DROID_STATE_SPLASHING
#define DROID_STATE_SPLASHING 5 /* the same in a column of water */
#endif

/* DROID_OBJECT_VARS.Debris, read in DROID_STATE_EXPLODING */
#ifndef DROID_DEBRIS_NONE
#define DROID_DEBRIS_NONE 0
#endif
#ifndef DROID_DEBRIS_WIDE
#define DROID_DEBRIS_WIDE 1 /* up to 90 degrees off straight up */
#endif
#ifndef DROID_DEBRIS_GROUND
#define DROID_DEBRIS_GROUND 2 /* up to 30 degrees, with a shock wave */
#endif

/* weapon types */
#ifndef WEAPON_ION
#define WEAPON_ION 12
#endif

#ifndef SHOCK_BIG
#define SHOCK_BIG 1
#endif
#ifndef SHADOW_TYPE_ATST
#define SHADOW_TYPE_ATST 10 /* the AT-ST's shadow, which the probe droid has too */
#endif
#ifndef GLOW_NONE
#define GLOW_NONE 0xff
#endif
#ifndef MAX_UPDATES_OUT_OF_RANGE
#define MAX_UPDATES_OUT_OF_RANGE 20
#endif
#ifndef DEG_PER_RAD
#define DEG_PER_RAD 57.29578f
#endif

/* sound effects */
#ifndef FX_DROID_PROXIMITY
#define FX_DROID_PROXIMITY 0x1c
#endif
#ifndef FX_BLASTER
#define FX_BLASTER 0x1d /* the light guns: of the attack craft, the probe droid, the troopers and others */
#endif
#ifndef FX_DROID_ENGINE
#define FX_DROID_ENGINE 0x1e
#endif
#ifndef FX_DROID_EXPLOSION
#define FX_DROID_EXPLOSION 0x24
#endif
#ifndef FX_ARMOR_HIT
#define FX_ARMOR_HIT 0x2a /* a shot hits armor */
#endif
#ifndef FX_HULL_HIT
#define FX_HULL_HIT 0x4f /* a shot on a shuttle's or a yacht's hull; here something runs into the droid */
#endif
#ifndef FX_DROID_SPLASH
#define FX_DROID_SPLASH 0x73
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

/* the most degrees a second a droid on its way turns by */
#ifndef DROID_TURN_SPEED
#define DROID_TURN_SPEED 15.0f
#endif

/* A random number from -range up to range. */
#define RANDOM_PLUS_MINUS(range) (((rand() & 0x7f) - 64.0f) / (64.0f / (range)))

/* The message handler of a probe droid, which flies about its home and shoots at what its level record has
   it look for. One that loses its health, or that something runs into, spins down and blows up or splashes
   into the water; some shots blow it up at once. Returns 1. */
int __cdecl probedroid_Handler(message_obj *obj, ushort msg, void *data)
{
    DROID_OBJECT_VARS *droid;

    droid = obj->data;
    switch (msg) {
    case MSG_NEW: {
        l3d_probedroid *l3dParam;
        char *home_name;
        l3d_sphere *home_sphere;

        l3dParam = data;
        obj->data = gsys_malloc(sizeof(DROID_OBJECT_VARS), 0);
        droid = obj->data;
        if (droid == NULL) {
            _assert("droid!=NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\ProbeDroid.c", 547);
        }
        droid->l3dParam = l3dParam;
        droid->inst = object_CreateInstance("probe_droid");
        if (droid->inst == NULL) {
            _assert("droid->inst != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\ProbeDroid.c", 552);
        }
        droid->inst->lod_dists = &probedroid_lod_dists;
        obj_common_SetAngles(&droid->common, l3dParam->rotation.x, l3dParam->rotation.y, l3dParam->rotation.z);
        droid->common.pos = l3dParam->position;
        droid->common.vel.x = droid->common.vel.y = droid->common.vel.z = 0.0001f;
        droid->scale = l3dParam->scaling.x;
        if (l3dParam->scaling.y > droid->scale) {
            droid->scale = l3dParam->scaling.y;
        }
        if (l3dParam->scaling.z > droid->scale) {
            droid->scale = l3dParam->scaling.z;
        }
        obj_common_MakeMatrix(&droid->inst->parts[0].matrix, &droid->common, droid->scale);
        obj->common = &droid->common;
        obj->inst = droid->inst;
        droid->side_node = message_JoinGroup(
            group_ids[l3dParam->Side == SIDE_ENEMY ? GROUP_ENEMY_FLYERS : GROUP_FRIENDLY_FLYERS], obj);
        if (l3dParam->Class5Target != 0) {
            droid->class5_node = message_JoinGroup(
                group_ids[l3dParam->Side == SIDE_ENEMY ? GROUP_ENEMY_CLASS5 : GROUP_FRIENDLY_CLASS5], obj);
        } else {
            droid->class5_node = NODE_NIL;
        }
        droid->hit_node = message_JoinGroup(group_ids[GROUP_HIT_TARGETS], obj);
        droid->radar_node = message_JoinGroup(
            group_ids[l3dParam->Side == SIDE_ENEMY ? GROUP_RADAR_ENEMY_FLYERS : GROUP_RADAR_FRIENDLY_FLYERS], obj);
        droid->Hover = 1.0f;
        droid->HoverRise = 0.0f;
        droid->updates_out_of_range = 0;
        droid->radius = droid->inst->obj->radius * droid->scale;
        ai_sys_Create(&droid->ai, 0, obj, probedroid_InitAI, NULL);

        /* the droid stays inside its home sphere, or near where it starts when it has none */
        home_name = (char *)l3dParam + l3dParam->HomeNameOffset;
        if (*home_name != '-' && (home_sphere = l3d_Find(home_name)) != NULL) {
            droid->home = home_sphere->Pos;
            droid->WanderRadius = home_sphere->Radius - droid->radius;
            if (droid->WanderRadius < 0.0f) {
                droid->WanderRadius = 0.0f;
            }
        } else {
            droid->home = droid->common.pos;
            droid->WanderRadius = 1.0f;
        }
        droid->shadow = shadows_Create(0.2f, 0.2f, SHADOW_TYPE_ATST);
        droid->shadow->fade_dist = 7.0f;
        droid->shadow->light_shift = 0.2f;
        probedroid_StartEngineSound(droid);
        droid->snd_on = true;
        droid->SoundTimer = 0.0f;
        sfx_holger_InitGlows(&droid->glow, droid->inst);
        break;
    }

    case MSG_DELETE:
        if (droid->snd_on == true) {
            sndRemoveEmitter(&droid->loop_snd);
        }
        if (droid->shadow != NULL) {
            gsys_free(droid->shadow);
        }
        /* note: DestroyEvent starts with its counter, where ai_ReleaseL3DParam takes a flag */
        ai_ReleaseL3DParam(droid->ai, droid->State > DROID_STATE_MOVING, (l3d_object *)droid->l3dParam, false,
                           &droid->l3dParam->DestroyEvent);
        sfx_holger_FreeGlows(&droid->glow, droid->inst);
        ai_sys_Destroy(&droid->ai);
        object_FreeInstance(droid->inst);
        break;

    case MSG_UPDATE: {
        float dt;

        dt = *(float *)data;
        trigger_UpdateSpheres(&droid->common, dt, droid->l3dParam->Spheres);
        switch (droid->State) {
        case DROID_STATE_IDLE:
            droid->IdleTime += dt;
            if (droid->IdleTime >= droid->StateTime) {
                probedroid_ChooseDestination(droid);
            }
            probedroid_UpdateMovement(droid, dt);
            probedroid_UpdateTarget(droid, dt);
            probedroid_UpdateGuns(droid, dt);
            break;

        case DROID_STATE_MOVING:
            probedroid_UpdateMovement(droid, dt);
            probedroid_UpdateProximitySound(droid, dt);
            probedroid_UpdateTarget(droid, dt);
            probedroid_UpdateGuns(droid, dt);
            break;

        case DROID_STATE_FALLING:
            probedroid_UpdateMovement(droid, dt);
            break;

        case DROID_STATE_FALLING_TIMED:
            probedroid_UpdateMovement(droid, dt);
            break;

        case DROID_STATE_EXPLODING:
            /* note: nothing has set Debris when a droid in DROID_STATE_FALLING ran into an object */
            if (droid->Debris != DROID_DEBRIS_NONE) {
                int count;
                int i;
                hal_vec3 debris_pos;
                hal_vec3 debris_vel;

                count = rand() % 3 + 2;
                for (i = 0; i < count; i++) {
                    if (droid->Debris == DROID_DEBRIS_GROUND) {
                        sfx_holger_GetRandomDir(&debris_pos, &debris_vel, droid->radius / 2.0f, 30, 0, 0);
                    } else {
                        sfx_holger_GetRandomDir(&debris_pos, &debris_vel, droid->radius / 2.0f, 90, 0, 0);
                    }
                    debris_pos.x += droid->common.pos.x;
                    debris_pos.y += droid->common.pos.y;
                    debris_pos.z += droid->common.pos.z;
                    sfx_holger_ScaleRandom(&debris_vel, 3.0f, 4.0f);
                    sfx_holger_CreateDebris(&debris_pos, &debris_vel, 60.0f, 0.8f, 0.3f);
                }
                if (droid->Debris == DROID_DEBRIS_GROUND) {
                    sfx_holger_CreatePointShock(&droid->common.pos, NULL, NULL, 0.5f, 1.0f);
                }
            }
            explosions_CreateExplosion(&droid->common.pos, droid->radius * 4.0f);
            weapons_CreateExplosionLight(&droid->common.pos);
            probedroid_PlayExplosionSound(droid);
            message_DeleteObject(obj->id);
            return 1;

        case DROID_STATE_SPLASHING: {
            int count;
            int i;
            hal_vec3 debris_pos;
            hal_vec3 debris_vel;
            float life;
            float size;
            float rate;

            count = rand() % 3 + 3;
            for (i = 0; i < count; i++) {
                sfx_holger_GetRandomDir(&debris_pos, &debris_vel, droid->radius / 2.0f, 80, 0, 0);
                debris_pos.x += droid->common.pos.x;
                debris_pos.y += droid->common.pos.y;
                debris_pos.z += droid->common.pos.z;
                sfx_holger_ScaleRandom(&debris_vel, 1.0f, 2.5f);
                life = (float)(fabs(RANDOM_PLUS_MINUS(0.2f)) + 0.2f);
                size = (float)(fabs(RANDOM_PLUS_MINUS(0.8f)) + 0.5f);
                rate = (float)(fabs(RANDOM_PLUS_MINUS(5.0f)) + 20.0f);
                sfx_holger_CreateDebris(&debris_pos, &debris_vel, rate, size, life);
                sfx_jens_CreateSparks(&debris_pos, 0.05f, 0.2f);
            }
            sfx_jens_CreateWaterColumn(&droid->common.pos, 0.05f, 0.8f, 0.8f, 1.0f, 1.0f);
            weapons_CreateExplosionLight(&droid->common.pos);
            probedroid_PlaySplashSound(droid);
            message_DeleteObject(obj->id);
            return 1;
        }
        }
        if (l3d_IsObjectInRange(&droid->common)) {
            droid->updates_out_of_range = 0;
        } else {
            droid->updates_out_of_range += (char)frame_time_Count(dt); /* the original counts each update */
            if (droid->updates_out_of_range > MAX_UPDATES_OUT_OF_RANGE) {
                message_DeleteObject(obj->id);
                return 1;
            }
        }
        ai_sys_CheckRemove(droid->ai);
        if (droid->glow.kind != GLOW_NONE) {
            sfx_holger_UpdateGlows(&droid->glow, droid->inst, *(float *)data);
        }
        break;
    }

    case MSG_DRAW: {
        DRAW_MSG *draw;
        hal_vec3 saved_pos;

        draw = data;
        /* the hovering moves only the picture; y points down */
        saved_pos = droid->common.pos;
        droid->common.pos.y += (droid->Hover - 0.5f) * -0.08f;
        if (object_DrawInstanceScaled(draw->view, droid->inst, &droid->common, droid->l3dParam->scaling.x, 0.02f)) {
            if (droid->glow.kind != GLOW_NONE) {
                sfx_holger_DrawGlows(&droid->glow, droid->inst, draw);
            }
        }
        droid->common.pos = saved_pos;
        if (droid->shadow != NULL) {
            shadows_Draw(draw->lists[1], draw->view, &droid->common, droid->shadow);
        }
        if (droid->snd_on == true) {
            sndUpdateEmitter(&droid->loop_snd, &droid->common.pos.x, &droid->common.vel.x, 110);
        }
        break;
    }

    case MSG_COLLISION: {
        COLLISION_MSG *collision;

        collision = data;
        if (droid->State != DROID_STATE_FALLING && collision->ObjectID != NODE_NIL) {
            obj_common *other;
            DAMAGE_MSG damage;

            /* away from the other object */
            other = message_GetCommon(collision->ObjectID);
            droid->common.vel.x = droid->common.pos.x - other->pos.x;
            droid->common.vel.y = droid->common.pos.y - other->pos.y;
            droid->common.vel.z = droid->common.pos.z - other->pos.z;
            hal_vec_Normalize(&droid->common.vel);
            droid->common.vel.x *= 1.5f;
            droid->common.vel.y *= 1.5f;
            droid->common.vel.z *= 1.5f;
            droid->State = DROID_STATE_FALLING;
            do {
                droid->SpinAxis.x = RANDOM_PLUS_MINUS(1.0f);
                droid->SpinAxis.y = RANDOM_PLUS_MINUS(1.0f);
                droid->SpinAxis.z = RANDOM_PLUS_MINUS(1.0f);
            } while (hal_vec_Length(&droid->SpinAxis) == 0.0f);
            hal_vec_Normalize(&droid->SpinAxis);
            droid->SpinSpeed = RANDOM_PLUS_MINUS(180.0f);
            explosions_CreateExplosion(&droid->common.pos, 0.5f);
            probedroid_PlayCollisionSound(droid);
            /* the entry of the level record that the droid's AI takes its health from: no shot counts after this */
            if (droid->l3dParam->Health[game_difficulty] > 0) {
                droid->l3dParam->Health[game_difficulty] = 0;
                message_LeaveGroup(droid->hit_node, obj);
                message_LeaveGroup(droid->radar_node, obj);
                message_LeaveGroup(droid->side_node, obj);
                if (droid->class5_node != NODE_NIL) {
                    message_LeaveGroup(droid->class5_node, obj);
                }
                message_JoinGroup(group_ids[GROUP_EFFECTS], obj);
                worldobjects_SetFlagAndModCounters(
                    droid->l3dParam->DestroyEvent.SetFlag, droid->l3dParam->DestroyEvent.SetFlag_to,
                    droid->l3dParam->DestroyEvent.ModCount, droid->l3dParam->DestroyEvent.ModAmount,
                    droid->l3dParam->DestroyEvent_ModCount2, droid->l3dParam->DestroyEvent_ModAmount2);
                ai_CountKill(obj);
                ai_MakeUntargetable(obj);
            }
            damage.ShotID = NODE_NIL;
            damage.ShooterID = NODE_NIL;
            damage.Hit = NULL;
            damage.Damage = 50;
            damage.Weapon = 7;
            message_Send(collision->ObjectID, MSG_DAMAGE, &damage);
        }
        collision->Handled = 1;
        break;
    }

    case MSG_DAMAGE: {
        DAMAGE_MSG *hit;

        hit = data;
        if (ai_GetHealth(droid->ai) > 0) {
            sfx_jens_CreateHitEffect(hit);
            probedroid_PlayHitSound(droid);
            if (ai_ApplyDamage(droid->ai, hit->Damage) <= 0) {
                if (hit->Hit != NULL) {
                    /* the normal points into the droid, so the hit pushes it away */
                    droid->common.vel.x = hit->Hit->normal.x * 1.5f;
                    droid->common.vel.y = hit->Hit->normal.y * 1.5f;
                    droid->common.vel.z = hit->Hit->normal.z * 1.5f;
                }
                do {
                    droid->SpinAxis.x = RANDOM_PLUS_MINUS(1.0f);
                    droid->SpinAxis.y = RANDOM_PLUS_MINUS(1.0f);
                    droid->SpinAxis.z = RANDOM_PLUS_MINUS(1.0f);
                } while (hal_vec_Length(&droid->SpinAxis) == 0.0f);
                hal_vec_Normalize(&droid->SpinAxis);
                droid->SpinSpeed = RANDOM_PLUS_MINUS(180.0f);
                if (droid->snd_on == true) {
                    droid->snd_on = false;
                    sndRemoveEmitter(&droid->loop_snd);
                }
                if (hit->Weapon != WEAPON_ION) {
                    switch (rand() & 3) {
                    case 0: {
                        hal_vec3 shock_down;

                        droid->State = DROID_STATE_EXPLODING;
                        droid->Debris = (uchar)(rand() & 1); /* DROID_DEBRIS_NONE or DROID_DEBRIS_WIDE */
                        sfx_jens_GetCameraTiltDir(NULL, &shock_down, 0.0f, 0, 5, true);
                        sfx_holger_CreateShock(SHOCK_BIG, &droid->common.pos, &shock_down, NULL, 0.1f, 0.5f, 0.1f,
                                               1.0f);
                        break;
                    }
                    case 1:
                        droid->State = DROID_STATE_FALLING_TIMED;
                        droid->common.vel.x *= 1.5f;
                        droid->common.vel.y *= 1.5f;
                        droid->common.vel.z *= 1.5f;
                        droid->StateTime = 0.5f;
                        explosions_CreateDefaultExplosion(&droid->common.pos);
                        probedroid_PlayExplosionSound(droid);
                        break;
                    case 2:
                        droid->State = DROID_STATE_FALLING;
                        explosions_CreateDefaultExplosion(&droid->common.pos);
                        probedroid_PlayExplosionSound(droid);
                        sfx_jens_CreateSmoke(&droid->common.pos, obj->id, 1.5f, 0.7f, 1.2f, 1.0f);
                        break;
                    case 3:
                        droid->State = DROID_STATE_FALLING;
                        explosions_CreateDefaultExplosion(&droid->common.pos);
                        probedroid_PlayExplosionSound(droid);
                        sfx_jens_CreateFire(&droid->common.pos, obj->id, 1.5f, 0.4f, 1.2f, 1.0f);
                        break;
                    }
                } else {
                    droid->State = DROID_STATE_FALLING;
                    probedroid_PlayExplosionSound(droid);
                }
                message_LeaveGroup(droid->hit_node, obj);
                message_LeaveGroup(droid->radar_node, obj);
                message_LeaveGroup(droid->side_node, obj);
                if (droid->class5_node != NODE_NIL) {
                    message_LeaveGroup(droid->class5_node, obj);
                }
                message_JoinGroup(group_ids[GROUP_EFFECTS], obj);
                worldobjects_SetFlagAndModCounters(
                    droid->l3dParam->DestroyEvent.SetFlag, droid->l3dParam->DestroyEvent.SetFlag_to,
                    droid->l3dParam->DestroyEvent.ModCount, droid->l3dParam->DestroyEvent.ModAmount,
                    droid->l3dParam->DestroyEvent_ModCount2, droid->l3dParam->DestroyEvent_ModAmount2);
                ai_CountKill(obj);
                ai_MakeUntargetable(obj);
            }
        }
        if (hit->ShotID != NODE_NIL) {
            message_DeleteObject(hit->ShotID);
        }
        break;
    }
    }
    return 1;
}

/* Starts the droid's looping engine sound, in droid->loop_snd. */
void __cdecl probedroid_StartEngineSound(DROID_OBJECT_VARS *droid)
{
    sndAddEmitterEx(&droid->loop_snd, &droid->common.pos.x, &droid->common.vel.x, 15.0f, 0.8f,
                    SND_EMITTER_CONTINOUS | SND_EMITTER_RESTARTABLE | SND_EMITTER_PAUSABLE | SND_EMITTER_DOPPLERFX,
                    FX_DROID_ENGINE, 1, 110, 0);
}

/* Plays the sound of a hit where the droid is. */
void __cdecl probedroid_PlayHitSound(DROID_OBJECT_VARS *droid)
{
    sndAddEmitter(NULL, &droid->common.pos.x, &droid->common.vel.x, 24.0f, 0.6f, 0, FX_ARMOR_HIT, 125, 80);
}

/* Plays the sound of an explosion where the droid is. */
void __cdecl probedroid_PlayExplosionSound(DROID_OBJECT_VARS *droid)
{
    sndAddEmitter(NULL, &droid->common.pos.x, &droid->common.vel.x, 24.0f, 0.4f, 0, FX_DROID_EXPLOSION, 125, 40);
}

/* Plays the sound of the droid's crash into water. */
void __cdecl probedroid_PlaySplashSound(DROID_OBJECT_VARS *droid)
{
    sndAddEmitter(NULL, &droid->common.pos.x, &droid->common.vel.x, 20.0f, 0.4f, 0, FX_DROID_SPLASH, 125, 40);
}

/* Plays the sound of the droid's collision with another object. */
void __cdecl probedroid_PlayCollisionSound(DROID_OBJECT_VARS *droid)
{
    sndAddEmitter(NULL, &droid->common.pos.x, &droid->common.vel.x, 24.0f, 0.6f, 0, FX_HULL_HIT, 125, 80);
}

/* Every 5 seconds, looks whether the first object of the player's group is within 10 units, and plays the
   droid's sound for that if so. */
void __cdecl probedroid_UpdateProximitySound(DROID_OBJECT_VARS *droid, float dt)
{
    ushort player_id;
    obj_common *player;
    hal_vec3 to_player;

    droid->SoundTimer -= dt;
    if (droid->SoundTimer <= 0.0f) {
        droid->SoundTimer = 5.0f;
        player_id = message_GetFirstObject(group_ids[GROUP_PLAYER], NULL);
        if (player_id != NODE_NIL) {
            player = message_GetCommon(player_id);
            to_player.x = player->pos.x - droid->common.pos.x;
            to_player.y = player->pos.y - droid->common.pos.y;
            to_player.z = player->pos.z - droid->common.pos.z;
            if (hal_vec_Length(&to_player) <= 10.0f) {
                sndAddEmitter(NULL, &droid->common.pos.x, &droid->common.vel.x, 10.0f, 0.2f, 0, FX_DROID_PROXIMITY,
                              120, 80);
            }
        }
    }
}

/* Sets a new droid's AI up from its level record, and has the droid idle for one to three seconds first.
   vars and data are not read. */
void __cdecl probedroid_InitAI(message_obj *obj, void *vars, void *data)
{
    DROID_OBJECT_VARS *droid;
    l3d_probedroid *l3dParam;

    droid = obj->data;
    droid->State = DROID_STATE_IDLE;
    droid->IdleTime = 0.0f;
    droid->StateTime = (float)(fabs(RANDOM_PLUS_MINUS(2.0f)) + 1.0f);
    l3dParam = droid->l3dParam;
    ai_SetupHealth(droid->ai, droid->l3dParam->Health, droid->l3dParam);
    ai_SetupTargeting(droid->ai, l3dParam->ViewAngle[game_difficulty], l3dParam->ViewRange[game_difficulty],
                      l3dParam->FireAngle[game_difficulty], l3dParam->FireRange[game_difficulty]);
    ai_SetSide(droid->ai, l3dParam->Side);
    ai_SetupGun(droid->ai, l3dParam->BurstTime, l3dParam->PauseTime, l3dParam->Shots, l3dParam->Jitter,
                probedroid_FireGun, 0, 10.0f, 15.0f, l3dParam->Spread[game_difficulty]);
    ai_SetWeaponPower(droid->ai, l3dParam->WeaponPower);
}

/* The fire function of the droid's gun: fires a shot from the droid at its target, off by the gun's spread,
   when the line of fire is clear. The AI has to have a target. shot is not read. Returns 0. */
int __cdecl probedroid_FireGun(message_obj *obj, int shot)
{
    hal_vec3 down = {0.0f, 1.0f, 0.0f}; /* the world's, then the shot's */
    DROID_OBJECT_VARS *droid;
    obj_common target_buf;
    obj_common *target;
    hal_vec3 dir;
    hal_vec3 side;
    obj_common muzzle;
    float ground_dist;

    droid = obj->data;
    target = ai_GetTargetCommon(droid->ai, &target_buf);
    dir.x = target->pos.x - droid->common.pos.x;
    dir.y = target->pos.y - droid->common.pos.y;
    dir.z = target->pos.z - droid->common.pos.z;
    hal_vec_Cross(&side, &down, &dir);
    hal_vec_Cross(&down, &dir, &side);
    hal_vec_Normalize(&down);
    hal_vec_Normalize(&side);
    hal_vec_Normalize(&dir);
    muzzle.dir = dir;
    muzzle.down = down;
    muzzle.pos = droid->common.pos;
    /* note: muzzle.vel is not set */
    ai_ApplySpread(droid->ai, &muzzle, false);
    if (ai_IsLineOfFireClear(droid->ai, &muzzle, 0, &ground_dist) == true) {
        ai_FireWeapon(droid->ai, 3, &muzzle, NULL, 1, 10.0f, ground_dist);
        probedroid_PlayFireSound(droid);
    }
    return 0;
}

/* Plays the sound of the droid's gun where the droid is. */
void __cdecl probedroid_PlayFireSound(DROID_OBJECT_VARS *droid)
{
    sndAddEmitter(NULL, &droid->common.pos.x, &droid->common.vel.x, 20.0f, 0.5f, 0, FX_BLASTER, 115, 0);
}

/* Has the droid's AI look for a target, by the two classes in its level record; the search of an enemy's
   AI can take the player instead. */
void __cdecl probedroid_UpdateTarget(DROID_OBJECT_VARS *droid, float dt)
{
    ai_UpdateTarget(droid->ai, droid->l3dParam->TargetClass, droid->l3dParam->TargetClass2, dt);
}

/* Runs the droid's gun while its target is in the fire cone. */
void __cdecl probedroid_UpdateGuns(DROID_OBJECT_VARS *droid, float dt)
{
    if (ai_IsTargetInFireCone(droid->ai)) {
        ai_UpdateGun(droid->ai, dt, 0, 0);
    }
}

/* Sends the droid to a random place around its home, or, with a WanderRadius of 0, to where it is, at a
   random speed from 0.25 to 0.75. */
void __cdecl probedroid_ChooseDestination(DROID_OBJECT_VARS *droid)
{
    hal_vec3 offset;

    if (droid->WanderRadius > 0.0f) {
        offset.x = RANDOM_PLUS_MINUS(droid->WanderRadius);
        offset.y = RANDOM_PLUS_MINUS(droid->WanderRadius);
        offset.z = RANDOM_PLUS_MINUS(droid->WanderRadius);
        /* note: in a home sphere the droid's radius is off WanderRadius already. In a sphere whose
           radius is less than twice the droid's the difference is negative, and turns the offset around. */
        if (hal_vec_Length(&offset) > droid->WanderRadius - droid->radius) {
            hal_vec_Normalize(&offset);
            offset.x *= droid->WanderRadius - droid->radius;
            offset.y *= droid->WanderRadius - droid->radius;
            offset.z *= droid->WanderRadius - droid->radius;
        }
        droid->Dest.x = droid->home.x + offset.x;
        droid->Dest.y = droid->home.y + offset.y;
        droid->Dest.z = droid->home.z + offset.z;
    } else {
        droid->Dest = droid->common.pos;
    }
    droid->SpeedScale = (float)(fabs(RANDOM_PLUS_MINUS(0.5f)) + 0.25f);
    droid->State = DROID_STATE_MOVING;
}

/* Moves the droid for dt seconds. One on its way flies straight toward Dest, turning as it goes, and idles
   once it is within 0.5 of it. A falling one spins and falls faster and faster; when it hits an object or
   the ground, or its time is over, it is set to explode or splash and loses its shadow. */
void __cdecl probedroid_UpdateMovement(DROID_OBJECT_VARS *droid, float dt)
{
    switch (droid->State) {
    case DROID_STATE_MOVING: {
        hal_vec3 to_dest;

        to_dest.x = droid->Dest.x - droid->common.pos.x;
        to_dest.y = droid->Dest.y - droid->common.pos.y;
        to_dest.z = droid->Dest.z - droid->common.pos.z;
        hal_vec_NormalizeCopy(&droid->common.vel, &to_dest);
        if (hal_vec_Length(&to_dest) > 0.5f) {
            hal_vec3 flat_dir;
            float angle;
            hal_quat turn;

            to_dest.y = 0.0f;
            hal_vec_Normalize(&to_dest);
            flat_dir.x = droid->common.dir.x;
            flat_dir.y = 0.0f;
            flat_dir.z = droid->common.dir.z;
            hal_vec_Normalize(&flat_dir);
            /* note: the arcsine of a dot product is 0 when the two are at a right angle, so the droid turns
               its side to where it goes, not its front */
            angle = -hal_Asin(hal_vec_Dot(&flat_dir, &to_dest)) * DEG_PER_RAD;
            if (fabs(angle) > DROID_TURN_SPEED * dt) {
                angle = (angle < 0.0f ? -1.0f : 1.0f) * DROID_TURN_SPEED * dt;
            }
            if (fabs(angle) > 0.0001f) {
                hal_quat_SetAxisAngle(&turn, &droid->common.down, angle);
                hal_quat_RotateVector(&turn, &droid->common.dir, &droid->common.dir);
                obj_common_Orthonormalize(&droid->common);
            }
            droid->common.vel.x *= droid->SpeedScale;
            droid->common.vel.y *= droid->SpeedScale;
            droid->common.vel.z *= droid->SpeedScale;
            droid->common.pos.x += droid->common.vel.x * dt;
            droid->common.pos.y += droid->common.vel.y * dt;
            droid->common.pos.z += droid->common.vel.z * dt;
        } else {
            droid->State = DROID_STATE_IDLE;
            droid->IdleTime = 0.0f;
            droid->StateTime = (float)(fabs(RANDOM_PLUS_MINUS(2.0f)) + 1.0f);
            droid->common.vel.x = 0.0f;
            droid->common.vel.y = 0.0f;
            droid->common.vel.z = 0.0f;
        }
    }
        /* fall through */
    case DROID_STATE_IDLE:
        probedroid_UpdateHover(droid, dt);
        break;

    case DROID_STATE_FALLING:
    case DROID_STATE_FALLING_TIMED: {
        hal_quat spin;
        float ground_y;

        hal_quat_SetAxisAngle(&spin, &droid->SpinAxis, droid->SpinSpeed * dt * 5.0f);
        hal_quat_RotateVector(&spin, &droid->common.dir, &droid->common.dir);
        hal_quat_RotateVector(&spin, &droid->common.down, &droid->common.down);
        if (droid->State == DROID_STATE_FALLING_TIMED) {
            droid->common.vel.y += 1.2f * dt;
            droid->StateTime -= dt;
            if (droid->StateTime <= 0.0f) {
                droid->Debris = DROID_DEBRIS_WIDE;
                goto explode;
            }
        } else {
            droid->common.vel.y += 2.2f * dt;
        }
        droid->common.pos.y += droid->common.vel.y * dt;
        droid->common.pos.x += droid->common.vel.x * dt;
        droid->common.pos.z += droid->common.vel.z * dt;
        if (ai_movement_CheckCollision(droid->ai, dt, 10) == true) {
        explode:
            droid->State = DROID_STATE_EXPLODING;
            if (droid->shadow != NULL) {
                gsys_free(droid->shadow);
                droid->shadow = NULL;
            }
        } else {
            ground_y = hmap_GetHeight(droid->common.pos.x, droid->common.pos.z, &hmap_reserved, NULL);
            if (ground_y < droid->common.pos.y) {
                droid->Debris = DROID_DEBRIS_GROUND;
                droid->common.pos.y = ground_y;
                droid->State = hmap_IsLiquid(droid->common.pos.x, droid->common.pos.z, &hmap_reserved)
                                   ? DROID_STATE_SPLASHING
                                   : DROID_STATE_EXPLODING;
                if (droid->shadow != NULL) {
                    gsys_free(droid->shadow);
                    droid->shadow = NULL;
                }
            }
        }
        break;
    }
    }
}

/* Moves droid->Hover, the height of the droid's bobbing, on by dt seconds: it sinks to nine tenths in 1/30 second until
   it is under 0.05, then grows again from 0.05, by a tenth in 1/30 second and past 0.5 by less and less, until it
   no longer grows, at about 0.65, or reaches 1. The original does not read dt and takes these steps in each call, so
   its speed is that of the frames. */
void __cdecl probedroid_UpdateHover(DROID_OBJECT_VARS *droid, float dt)
{
    if (droid->HoverRise > 0.0f) {
        if (droid->Hover > 0.5f) {
            droid->HoverRate *= frame_time_Keep(0.98f, dt);
            if (droid->HoverRate < 1.0f) {
                droid->HoverRate = 1.0f;
            }
        }
        droid->HoverRise *= frame_time_Keep(droid->HoverRate, dt);
        droid->Hover = 1.0f * droid->HoverRise;
        if (droid->HoverRate == 1.0f || droid->Hover >= 1.0f) {
            droid->HoverRise = 0.0f;
        }
    } else {
        droid->Hover *= frame_time_Keep(0.9f, dt);
        if (droid->Hover < 0.05f) {
            droid->HoverRise = 0.05f;
            droid->HoverRate = 1.1f;
        }
    }
}
