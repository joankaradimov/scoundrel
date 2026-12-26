#include "rs3d_decls.h"

/* collide: keeps the player's craft from flying through the ground and through objects. Six points of the
   craft are swept along the way it goes in the time step, and the nearest hit turns it away or, head-on
   against something steep, stops it; an object that was hit is told so and may be damaged. Both the flying
   and the crashing craft go through it, and what a hit does to the craft itself is left to the caller. */

/* what collide_UpdateCraft returns */
#ifndef COLLIDE_NONE
#define COLLIDE_NONE 0
#endif
#ifndef COLLIDE_DEFLECTED
#define COLLIDE_DEFLECTED 1
#endif
#ifndef COLLIDE_STOPPED
#define COLLIDE_STOPPED 2
#endif

/* what a point of the craft hit: collide_hit.kind */
#ifndef COLLIDE_KIND_OBJECT
#define COLLIDE_KIND_OBJECT 0
#endif
#ifndef COLLIDE_KIND_TERRAIN
#define COLLIDE_KIND_TERRAIN 1
#endif

/* the points of the craft that are swept: collide_hit.point */
#ifndef COLLIDE_POINT_CENTER
#define COLLIDE_POINT_CENTER 0
#endif
#ifndef COLLIDE_POINT_TOP
#define COLLIDE_POINT_TOP 1
#endif
#ifndef COLLIDE_POINT_BOTTOM
#define COLLIDE_POINT_BOTTOM 2
#endif
#ifndef COLLIDE_POINT_LEFT
#define COLLIDE_POINT_LEFT 3
#endif
#ifndef COLLIDE_POINT_RIGHT
#define COLLIDE_POINT_RIGHT 4
#endif
#ifndef COLLIDE_POINT_FRONT
#define COLLIDE_POINT_FRONT 5
#endif
#ifndef COLLIDE_NUM_POINTS
#define COLLIDE_NUM_POINTS 6
#endif

#ifndef COLLIDE_MAX_TRIES
#define COLLIDE_MAX_TRIES 5
#endif
#ifndef COLLIDE_GROUPS_END
#define COLLIDE_GROUPS_END 0xffff
#endif

/* degrees per second a hit turns the craft */
#ifndef COLLIDE_PITCH_RATE
#define COLLIDE_PITCH_RATE 180.0f
#endif
#ifndef COLLIDE_YAW_RATE
#define COLLIDE_YAW_RATE 120.0f
#endif

/* this module's factor is the float just below the nearest one to 180 / pi */
#ifndef RAD_TO_DEG
#define RAD_TO_DEG 57.295776f
#endif

#ifndef NODE_NIL
#define NODE_NIL 0xffff
#endif
#ifndef MSG_DAMAGE
#define MSG_DAMAGE 5
#endif
#ifndef MSG_COLLISION
#define MSG_COLLISION 6
#endif
#ifndef MSG_GET_TYPE
#define MSG_GET_TYPE 11
#endif

/* shots answer MSG_GET_TYPE with a type from here up */
#ifndef OBJECT_TYPE_FIRST_SHOT
#define OBJECT_TYPE_FIRST_SHOT 0x1000
#endif

#ifndef CAMERA_MODE_COCKPIT
#define CAMERA_MODE_COCKPIT 3
#endif

#ifndef CRAFT_XWING
#define CRAFT_XWING 0
#endif
#ifndef CRAFT_VWING
#define CRAFT_VWING 3
#endif
#ifndef CRAFT_SPEEDER
#define CRAFT_SPEEDER 4
#endif

/* Keeps a player's craft out of what it would run into in the next dt seconds. Six points of it, its
   position and the model points zt, zb, zl, zr and zf, are swept along its velocity against the
   objects of the groups in collide_group_indices and against the terrain, and the nearest hit turns
   the craft away, up to five times over; *pitch and *yaw, the caller's angles in degrees, are changed
   by the angle turned. A hit of the position or of zf on something ahead whose surface is within 15
   degrees of upright, as the craft lies, stops the craft at the hit instead, where it is the terrain
   or an object with a volume of 0.7 or more; one on such a surface that is not ahead turns nothing. A
   craft that was not stopped and would end up under the ground is put just above it and turned the
   way that moved it.
   Where the last nearest hit is an object, that object gets a collision message and, if its handler
   does not mark that as handled, a damage message. Returns COLLIDE_NONE, COLLIDE_DEFLECTED or
   COLLIDE_STOPPED; only for the last two is *contact set, to the kind of the last nearest hit. With
   dt 0 nothing happens.
   roll is never used. */
byte __cdecl collide_UpdateCraft(player_craft *cv, float dt, float *pitch, float *yaw, float *roll,
                                 byte *contact)
{
    DAMAGE_MSG damage_msg;
    COLLISION_MSG collision_msg;
    float impact;
    hal_vec3 offset;
    hal_matrix old_matrix;
    ray_hit hit;
    uint tries;
    uint point;
    uint num_hits;
    hal_matrix turn;
    uint i;
    float ground;
    ushort hit_id;
    hal_vec3 slide;
    obj_common points[COLLIDE_NUM_POINTS];
    hal_vec3 vec;
    byte result;
    collide_hit hits[2 * COLLIDE_NUM_POINTS];
    uint nearest;
    float slope_angle;
    float dir_angle;
    float lift;
    hal_vec3 side;
    hal_vec3 step;
    hal_vec3 axis;
    hal_matrix *craft_matrix;
    hal_quat rot;
    ray_hit ground_hit;

    result = COLLIDE_NONE;
    if (dt != 0.0f) {
        step.x = cv->common.vel.x * dt;
        step.y = cv->common.vel.y * dt;
        step.z = cv->common.vel.z * dt;
        if (step.x != 0.0f || step.y != 0.0f || step.z != 0.0f) {
            craft_matrix = &players[cv->player].craft.matrix;
            tries = 0;
            do {
                points[COLLIDE_POINT_CENTER] = cv->common;
                for (point = 1; point < COLLIDE_NUM_POINTS; point++) {
                    object_GetPoint(cv->inst, collide_point_names[point - 1], 0, &points[point], NULL, 0);
                }

                /* from the cockpit some craft have their front point elsewhere */
                if (viewports[0].cam->mode == CAMERA_MODE_COCKPIT) {
                    switch (cv->type) {
                    case CRAFT_XWING:
                        offset.x = offset.z = 0.0f;
                        offset.y = -8.2f;
                        break;
                    case CRAFT_VWING:
                        offset.x = offset.z = 0.0f;
                        offset.y = -1.0f;
                        break;
                    default:
                        offset.x = offset.y = offset.z = 0.0f;
                        break;
                    }
                    hal_vec_Cross(&side, &points[COLLIDE_POINT_FRONT].down, &points[COLLIDE_POINT_FRONT].dir);
                    points[COLLIDE_POINT_FRONT].pos.x += side.x * offset.x
                        + points[COLLIDE_POINT_FRONT].down.x * offset.y
                        + points[COLLIDE_POINT_FRONT].dir.x * offset.z;
                    points[COLLIDE_POINT_FRONT].pos.y += side.y * offset.x
                        + points[COLLIDE_POINT_FRONT].down.y * offset.y
                        + points[COLLIDE_POINT_FRONT].dir.y * offset.z;
                    points[COLLIDE_POINT_FRONT].pos.z += side.z * offset.x
                        + points[COLLIDE_POINT_FRONT].down.z * offset.y
                        + points[COLLIDE_POINT_FRONT].dir.z * offset.z;
                }

                num_hits = 0;
                for (point = 0; point < COLLIDE_NUM_POINTS; point++) {
                    for (i = 0; collide_group_indices[i] != COLLIDE_GROUPS_END; i++) {
                        hit_id = collide_FindFirstHit(&points[point].pos, &step, cv->obj_id, dt, &hit,
                                                      group_ids[collide_group_indices[i]]);
                        if (hit_id != NODE_NIL) {
                            break;
                        }
                    }
                    if (collide_group_indices[i] != COLLIDE_GROUPS_END) {
                        /* the loop has ended by its break, so hit_id and hit are set */
                        hits[num_hits].id = hit_id;
                        hits[num_hits].hit = hit;
                        hits[num_hits].kind = COLLIDE_KIND_OBJECT;
                        hits[num_hits].point = (byte)point;
                        num_hits++;
                    }
                }
                for (point = 0; point < COLLIDE_NUM_POINTS; point++) {
                    if (hmap_CastRay(&points[point].pos, &step, &hmap_reserved, &hits[num_hits].hit)) {
                        hits[num_hits].kind = COLLIDE_KIND_TERRAIN;
                        hits[num_hits].point = (byte)point;
                        num_hits++;
                    }
                }
                if (num_hits == 0) {
                    break;
                }

                nearest = 0;
                for (i = 1; i < num_hits; i++) {
                    if (hits[nearest].hit.t > hits[i].hit.t) {
                        nearest = i;
                    }
                }

                switch (hits[nearest].point) {
                case COLLIDE_POINT_LEFT:
                    hal_mtx_SetRotateY(&turn, COLLIDE_YAW_RATE * dt);
                    *yaw = *yaw - COLLIDE_YAW_RATE * dt;
                    if (cv->heading_delta > 0.0f) {
                        cv->heading_delta = 0.0f;
                    }
                    break;

                case COLLIDE_POINT_RIGHT:
                    hal_mtx_SetRotateY(&turn, -COLLIDE_YAW_RATE * dt);
                    *yaw = *yaw + COLLIDE_YAW_RATE * dt;
                    if (cv->heading_delta < 0.0f) {
                        cv->heading_delta = 0.0f;
                    }
                    break;

                case COLLIDE_POINT_TOP:
                    if (hits[nearest].kind == COLLIDE_KIND_TERRAIN) {
                        goto turn_from_terrain;
                    }
                    hal_mtx_SetRotateX(&turn, -COLLIDE_PITCH_RATE * dt);
                    *pitch = *pitch + COLLIDE_PITCH_RATE * dt;
                    if (cv->pitch_delta < 0.0f) {
                        cv->pitch_delta = 0.0f;
                    }
                    break;

                case COLLIDE_POINT_BOTTOM:
                    if (hits[nearest].kind == COLLIDE_KIND_TERRAIN) {
                        goto turn_from_terrain;
                    }
                    hal_mtx_SetRotateX(&turn, COLLIDE_PITCH_RATE * dt);
                    *pitch = *pitch - COLLIDE_PITCH_RATE * dt;
                    if (cv->pitch_delta > 0.0f) {
                        cv->pitch_delta = 0.0f;
                    }
                    break;

                case COLLIDE_POINT_CENTER:
                case COLLIDE_POINT_FRONT:
                    /* the normal points into what was hit */
                    slope_angle = hal_Asin(hal_vec_Dot(&cv->common.down, &hits[nearest].hit.normal)) * RAD_TO_DEG;
                    dir_angle = hal_Acos(hal_vec_Dot(&cv->common.dir, &hits[nearest].hit.normal)) * RAD_TO_DEG;
                    if (fabs(slope_angle) < 15.0) {
                        if (dir_angle < 90.0f) {
                            switch (hits[nearest].kind) {
                            case COLLIDE_KIND_OBJECT:
                                if (hits[nearest].hit.volume < 0.7f) {
                                    goto turn_away;
                                }
                                /* fall through */
                            case COLLIDE_KIND_TERRAIN:
                                cv->common.pos = hits[nearest].hit.pos;
                                cv->common.vel.x = cv->common.vel.y = cv->common.vel.z = 0.0f;
                                cv->speed = 0.0f;
                                result = COLLIDE_STOPPED;
                                goto moved;
                            }
                        }
                        hal_mtx_SetIdentity(&turn);
                    } else {
                    turn_away:
                        if (dir_angle > 90.0f) {
                            if (hits[nearest].kind == COLLIDE_KIND_TERRAIN) {
                                goto turn_from_terrain;
                            }
                            hal_mtx_SetRotateX(&turn, -COLLIDE_PITCH_RATE * dt);
                            *pitch = *pitch + COLLIDE_PITCH_RATE * dt;
                            if (cv->pitch_delta < 0.0f) {
                                cv->pitch_delta = 0.0f;
                            }
                        } else if (hits[nearest].kind == COLLIDE_KIND_TERRAIN) {
                        turn_from_terrain:
                            /* note: what the first block writes into cv->common is lost: after the
                               switch obj_common_SetFromMatrix fills pos, dir and down again */
                            if (hits[nearest].point == COLLIDE_POINT_CENTER) {
                                cv->common.pos = hits[nearest].hit.pos;
                                /* the center comes here only from its own case, which has set dir_angle */
                                if (dir_angle < 90.0f) {
                                    hal_vec_Cross(&vec, &cv->common.down, &hits[nearest].hit.normal);
                                    hal_quat_SetAxisAngleNormalized(&rot, &vec, (90.0f - dir_angle) * 1.25f);
                                    vec = cv->common.dir;
                                    hal_quat_RotateVector(&rot, &vec, &cv->common.dir);
                                    vec = cv->common.down;
                                    hal_quat_RotateVector(&rot, &vec, &cv->common.down);
                                }
                            }
                            hal_mtx_SetRotateX(&turn, COLLIDE_PITCH_RATE * dt);
                            *pitch = *pitch - COLLIDE_PITCH_RATE * dt;
                            if (cv->pitch_delta > 0.0f) {
                                cv->pitch_delta = 0.0f;
                            }
                        } else {
                            hal_mtx_SetRotateX(&turn, COLLIDE_PITCH_RATE * dt);
                            *pitch = *pitch - COLLIDE_PITCH_RATE * dt;
                            if (cv->pitch_delta > 0.0f) {
                                cv->pitch_delta = 0.0f;
                            }
                        }
                    }
                    break;
                }

                old_matrix = *craft_matrix;
                hal_mtx_Multiply(&old_matrix, &turn, craft_matrix);
                obj_common_SetFromMatrix(&cv->common, craft_matrix);
                result = COLLIDE_DEFLECTED;
                cv->common.vel.x = cv->common.dir.x * cv->speed;
                step.x = cv->common.vel.x * dt;
                cv->common.vel.y = cv->common.dir.y * cv->speed;
                step.y = cv->common.vel.y * dt;
                cv->common.vel.z = cv->common.dir.z * cv->speed;
                step.z = cv->common.vel.z * dt;
                tries++;
            } while (tries < COLLIDE_MAX_TRIES);
        }

        /* +y is down: ground above the craft's upper bound counts as being at that bound */
        ground = hmap_GetHeight(cv->common.pos.x + step.x, cv->common.pos.z + step.z, &hmap_reserved, &ground_hit);
        if (craft_GetMinY() > ground) {
            ground = craft_GetMinY();
        }
        if (cv->common.pos.y + step.y > ground) {
            vec.x = cv->common.pos.x + step.x - 0.02f * ground_hit.normal.x;
            vec.y = ground - 0.02f * ground_hit.normal.y;
            vec.z = cv->common.pos.z + step.z - 0.02f * ground_hit.normal.z;
            /* the way on is the way to that point. The original counts the whole 0.02 of the lift also in a short
               frame, in which the craft gets hardly further than that, so at a high rate it was thrown up steeply. Here
               the lift counts as in a frame of 1/30 second */
            lift = 0.02f * (1.0f - frame_time_Frames(dt));
            slide.x = vec.x - cv->common.pos.x + lift * ground_hit.normal.x;
            slide.y = vec.y - cv->common.pos.y + lift * ground_hit.normal.y;
            slide.z = vec.z - cv->common.pos.z + lift * ground_hit.normal.z;
            hal_vec_Normalize(&slide);
            cv->common.pos = vec;

            dir_angle = hal_Acos(hal_vec_Dot(&cv->common.dir, &slide)) * RAD_TO_DEG;
            hal_vec_Cross(&axis, &cv->common.dir, &slide);
            hal_quat_SetAxisAngleNormalized(&rot, &axis, dir_angle);
            vec = cv->common.dir;
            hal_quat_RotateVector(&rot, &vec, &cv->common.dir);
            vec = cv->common.down;
            hal_quat_RotateVector(&rot, &vec, &cv->common.down);
            cv->common.vel.x = cv->common.dir.x * cv->speed;
            cv->common.vel.y = cv->common.dir.y * cv->speed;
            cv->common.vel.z = cv->common.dir.z * cv->speed;
        }

    moved:
        if (result != COLLIDE_NONE) {
            /* result changes only after a hit, so nearest is set */
            *contact = hits[nearest].kind;
            if (*contact == COLLIDE_KIND_OBJECT) {
                collision_msg.ObjectID = add_craft_GetPlayerID(0);
                collision_msg.Handled = false;
                message_Send(hits[nearest].id, MSG_COLLISION, &collision_msg);
                if (!collision_msg.Handled) {
                    /* the smaller the shape, the more it takes */
                    impact = (5.0f - hits[nearest].hit.volume) * 8.0f;
                    if (impact < 6.0f) {
                        impact = 6.0f;
                    } else if (impact > 40.0f) {
                        impact = 40.0f;
                    }
                    damage_msg.ShotID = NODE_NIL;
                    damage_msg.ShooterID = NODE_NIL;
                    damage_msg.Weapon = 0;
                    /* a craft that is only turned away gives this in 1/30 second of contact, in the original in each
                       frame of it */
                    if (result != COLLIDE_STOPPED) {
                        impact *= frame_time_Frames(dt);
                        if (impact < 1.0f) {
                            impact = 1.0f;
                        }
                    }
                    damage_msg.Damage = result == COLLIDE_STOPPED ? 500 : (ushort)impact;
                    damage_msg.Hit = NULL;
                    message_Send(hits[nearest].id, MSG_DAMAGE, &damage_msg);
                }
            }
            /* note: never true, the type cannot be both */
            if (cv->type == CRAFT_SPEEDER && cv->type == CRAFT_VWING) {
                if (hal_vec_Dot(&cv->common.down, &axis_y) < 0.035f) {
                    result = COLLIDE_STOPPED;
                }
            }
        }
        obj_common_MakeMatrix(&players[cv->player].craft.matrix, &cv->common, 1.0f);
    }
    return result;
}

/* Casts the ray from origin to origin + ray against the objects of a message group, in the group's
   order, and returns the id of the first one it hits, which need not be the nearest, with the hit in
   *hit; NODE_NIL when it hits none. The object ignoreID, objects without an instance and shots are
   passed over. dt is never used. */
ushort __cdecl collide_FindFirstHit(hal_vec3 *origin, hal_vec3 *ray, ushort ignoreID, float dt, ray_hit *hit,
                                    ushort group)
{
    OBJECT_TYPE_MSG type_msg;
    message_obj *obj;
    ushort id;
    message_iter iter;

    for (id = message_GetFirstObject(group, &iter); id != NODE_NIL; id = message_GetNextObject(&iter)) {
        if (ignoreID == id) {
            continue;
        }
        obj = message_GetObject(id);
        if (obj->inst != NULL) {
            type_msg.Type = -1;
            message_Send(id, MSG_GET_TYPE, &type_msg);
            if (type_msg.Type < OBJECT_TYPE_FIRST_SHOT && bound_RayHitInstance(obj->inst, origin, ray, hit)) {
                return id;
            }
        }
    }
    return NODE_NIL;
}
