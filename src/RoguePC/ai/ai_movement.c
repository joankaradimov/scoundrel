#include "rs3d_decls.h"

/* ai_movement.c: moves the computer-controlled objects. The handler of such an object puts its AI into one
   of four modes and then calls ai_movement_Update with each time step: it follows a spline of the level,
   wanders inside a sphere or a box (the stormtroopers), or chases player 0 and dodges what its probe rays
   meet (some TIE fighters and shuttles). On a spline the path's events change the speed, make the object
   wait, set game flags and counters or send it a message, and at the spline's end its list of choices says
   which one follows, or that the path ends. The state of a movement is in the AI's record; the angles are in
   degrees and the speeds in units per second. */

/* AI_VARS.MoveMode */
#ifndef MOVE_MODE_NONE
#define MOVE_MODE_NONE 0
#endif

#ifndef OBJ_UNTARGETABLE
#define OBJ_UNTARGETABLE 0x10
#endif

#ifndef MSG_COLLISION
#define MSG_COLLISION 6 /* data: COLLISION_MSG */
#endif
#ifndef GROUP_HIT_TARGETS
#define GROUP_HIT_TARGETS 14 /* index into group_ids */
#endif

/* ai_ProbeRay's flags, and what it reports in hitFlags */
#ifndef PROBE_GROUND
#define PROBE_GROUND 0x1
#endif
#ifndef PROBE_OBJECTS
#define PROBE_OBJECTS 0x2
#endif

/* AI_VARS.MoveFlags */
#ifndef MOVE_FLAG_NO_GROUND_PROBES
#define MOVE_FLAG_NO_GROUND_PROBES 0x40
#endif
#ifndef MOVE_FLAG_NO_OBJECT_PROBES
#define MOVE_FLAG_NO_OBJECT_PROBES 0x80
#endif

/* AI_PROBE.Grid[column][row] holds the free distance in one direction, 0 to 255 for 0 to AI_PROBE.Length.
   Columns 0 to 6 are yawed by -Yaw to Yaw in steps of a third of it, 3 being straight ahead; the rows are
   pitched by Pitch, 0 and -Pitch. "Right", the side of a positive yaw, is down x dir of the object. */
#ifndef COL_LAST
#define COL_LAST 6
#endif
#ifndef ROW_UP
#define ROW_UP 0
#endif
#ifndef ROW_DOWN
#define ROW_DOWN 2
#endif
#ifndef NUM_ROWS
#define NUM_ROWS 3
#endif

/* what ai_movement_ChooseAvoidDir returns */
#ifndef DODGE_UP_RIGHT
#define DODGE_UP_RIGHT 1
#endif
#ifndef DODGE_RIGHT
#define DODGE_RIGHT 2
#endif
#ifndef DODGE_DOWN_RIGHT
#define DODGE_DOWN_RIGHT 3
#endif
#ifndef DODGE_DOWN
#define DODGE_DOWN 4
#endif
#ifndef DODGE_DOWN_LEFT
#define DODGE_DOWN_LEFT 5
#endif
#ifndef DODGE_LEFT
#define DODGE_LEFT 6
#endif
#ifndef DODGE_NONE
#define DODGE_NONE 8
#endif

#ifndef HALF_PI
#define HALF_PI 1.5707964f
#endif

#define SOURCE_FILE "D:\\Scoundrel\\Code\\RoguePC\\src\\ai\\ai_movement.c"

/* AI_VARS.MoveMode */
#ifndef MOVE_MODE_SPLINE
#define MOVE_MODE_SPLINE 1
#endif
#ifndef MOVE_MODE_WANDER_SPHERE
#define MOVE_MODE_WANDER_SPHERE 2
#endif
#ifndef MOVE_MODE_WANDER_BOX
#define MOVE_MODE_WANDER_BOX 3
#endif
#ifndef MOVE_MODE_CHASE
#define MOVE_MODE_CHASE 4
#endif

/* AI_VARS.MoveFlags */
#ifndef MOVE_FLAG_SEND_SPEED
#define MOVE_FLAG_SEND_SPEED 0x1 /* sends the object AI_EVENT_SPEED_CHANGED while its speed eases */
#endif
#ifndef MOVE_FLAG_SEND_WAIT_OVER
#define MOVE_FLAG_SEND_WAIT_OVER 0x2 /* sends the object AI_EVENT_WAIT_OVER */
#endif
#ifndef MOVE_FLAG_ON_GROUND
#define MOVE_FLAG_ON_GROUND 0x4 /* the height comes from the terrain */
#endif
#ifndef MOVE_FLAG_LEVEL
#define MOVE_FLAG_LEVEL 0x8 /* takes the path's pitch out of the orientation */
#endif
#ifndef MOVE_FLAG_ALIGN_TO_GROUND
#define MOVE_FLAG_ALIGN_TO_GROUND 0x10 /* tilts the object with the terrain's normal */
#endif

#ifndef CARDINAL_AXIS_Z
#define CARDINAL_AXIS_Z 2
#endif
#ifndef DAMAGE_ALL
#define DAMAGE_ALL 0xffff
#endif
#ifndef NODE_NIL
#define NODE_NIL 0xffff
#endif
#ifndef MSG_DAMAGE
#define MSG_DAMAGE 5 /* data: DAMAGE_MSG */
#endif
#ifndef MSG_AI_EVENT
#define MSG_AI_EVENT 9 /* data: AI_EVENT_MSG */
#endif

/* AI_EVENT_MSG.Type */
#ifndef AI_EVENT_SPEED_CHANGED
#define AI_EVENT_SPEED_CHANGED 2 /* Kind.Speed */
#endif
#ifndef AI_EVENT_WAIT_OVER
#define AI_EVENT_WAIT_OVER 3 /* no data */
#endif

/* l3d_spline_choice.Type: what follows at the end of a spline */
#ifndef SPLINE_CHOICE_REPEAT
#define SPLINE_CHOICE_REPEAT 1 /* the same spline, opt1 more times */
#endif
#ifndef SPLINE_CHOICE_IF_FLAG
#define SPLINE_CHOICE_IF_FLAG 2 /* the named spline, if game flag opt1 is opt2 */
#endif
#ifndef SPLINE_CHOICE_IF_COUNTER
#define SPLINE_CHOICE_IF_COUNTER 3 /* the named spline, if game counter opt1 is at least opt2 */
#endif
#ifndef SPLINE_CHOICE_RANDOM
#define SPLINE_CHOICE_RANDOM 4 /* one of the named splines */
#endif
#ifndef SPLINE_CHOICE_NEXT
#define SPLINE_CHOICE_NEXT 5 /* the named spline */
#endif
#ifndef SPLINE_CHOICE_END
#define SPLINE_CHOICE_END 6 /* none; AI_VARS.DestroyEvent is set if opt1 is 1 */
#endif
#ifndef SPLINE_CHOICE_WAIT
#define SPLINE_CHOICE_WAIT 7 /* the named spline, with a wait of opt1 seconds at its start */
#endif
#ifndef NUM_SPLINE_CHOICES
#define NUM_SPLINE_CHOICES 8
#endif

#ifndef MAX_GAME_COUNTERS
#define MAX_GAME_COUNTERS 128
#endif
#ifndef MAX_GAME_FLAGS
#define MAX_GAME_FLAGS 128
#endif
#ifndef LAST_GAME_SYSTEM_FLAG
#define LAST_GAME_SYSTEM_FLAG 256
#endif
#ifndef L3D_CAT_TYPE_SPHERE
#define L3D_CAT_TYPE_SPHERE 7
#endif

#ifndef PI
#define PI 3.1415927f
#endif
#ifndef DEG_PER_RAD
#define DEG_PER_RAD 57.29578f
#endif
#ifndef NO_EVENT_POS
#define NO_EVENT_POS 10.0f /* AI_SPLINE.EventPos: behind the end of any spline, which is at 1 */
#endif
#ifndef MIN_TILT_ANGLE
#define MIN_TILT_ANGLE 0.0001f /* degrees */
#endif
#ifndef MAX_TILT_SPEED
#define MAX_TILT_SPEED 30.0f /* degrees per second */
#endif

/* Puts the AI on a spline with fresh steering state: ai_movement_SetSpline with reset, whose result it
   returns. */
bool __cdecl ai_movement_StartSpline(AI_VARS *AI, l3d_spline *spline, float speed, float StartTime, float offset,
                                     float OffsetAngle, float bank)
{
    return ai_movement_SetSpline(AI, spline, speed, StartTime, offset, OffsetAngle, bank, true);
}

/* Makes the AI follow spline, whatever it did before, and places its object there. speed is in units per
   second, StartTime the seconds of the way already done; a start behind the spline's end becomes its
   beginning. bank is how strongly the object rolls in a turn. With reset the variance, the push, the turn
   and the offset start anew as well; without it offset and OffsetAngle are not read. Always returns true. */
bool __cdecl ai_movement_SetSpline(AI_VARS *AI, l3d_spline *spline, float speed, float StartTime, float offset,
                                   float OffsetAngle, float bank, bool reset)
{
    AI_SPLINE *sp;
    obj_common *common;

    AI->MoveMode = MOVE_MODE_SPLINE;
    sp = &AI->Move.Spline;
    sp->Current = spline;
    sp->Next = NULL;
    sp->Curve.NumPoints = spline->NumPoints;
    sp->Curve.Points = spline->Points;
    /* the times lie behind the last point */
    sp->Curve.Times = (float *)&spline->Points[spline->NumPoints];
    sp->Rot.x = sp->Rot.y = sp->Rot.z = 0.0f;
    sp->Laps = 0;
    sp->Down.x = sp->Down.z = 0.0f;
    sp->Down.y = 1.0f;
    sp->Speed = speed;
    sp->SpeedTo = speed;
    sp->Rate = speed / spline->Length;
    sp->WaitTime = 0.0f;
    sp->WaitFlag = 0;
    sp->WaitCounter = 0;
    sp->T = StartTime * sp->Rate;
    if (sp->T > 1.0f) {
        sp->T = 0.0f;
    }
    if (spline->NumEvents != 0) {
        sp->EventPos = spline->Events[0].SplinePos;
    } else {
        sp->EventPos = NO_EVENT_POS;
    }
    sp->EventIdx = 0;
    sp->Bank = bank;
    sp->Height = 0.0f;
    common = message_GetCommon(AI->Common_MyID);
    math_utility_PlaceOnSplineUpright(&sp->Curve, &spline->Pos, &common->pos, &sp->Rot, sp->T);
    if (reset) {
        sp->MaxVariance = 0.0f;
        sp->VarianceOverride = 0.0f;
        sp->Variance = 0.0f;
        sp->VarianceRate = 0.0f;
        sp->VarianceTime = 2.0f;
        sp->SwayBlendRate = 0.05f;
        sp->SwayAngleBlendRate = 0.022f;
        sp->Sway = 0.5f;
        sp->SwayTo = 0.5f;
        sp->SwayTimer = 0.0f;
        sp->SwayAngle = 0.0f;
        sp->SwayAngleTo = 0.0f;
        sp->SwayAngleTimer = 0.0f;
        sp->SwayDelta = 0.0f;
        sp->SwayAngleDelta = 0.0f;
        hal_quat_SetCardinalAxisAngle(&sp->Turn, CARDINAL_AXIS_Z, 0.0f); /* no turn */
        sp->LastMotion.x = 0.0f;
        sp->LastMotion.y = 0.0f;
        sp->LastMotion.z = 0.0f;
        sp->TurnLimit = 360.0f;
        sp->BankScale = 0.0f;
        sp->Offset = offset;
        sp->OffsetAngle = OffsetAngle;
        sp->Pos = common->pos;
        sp->Push = 0.0f;
    }
    sp->NoseUpRate = 0.0f;
    sp->NoseUp = 0.0f;
    return true;
}

/* Moves the AI onto another spline and keeps its variance, its push, its turn and its offset:
   ai_movement_SetSpline without reset, whose result it returns. offset and OffsetAngle have no effect. */
bool __cdecl ai_movement_SwitchSpline(AI_VARS *AI, l3d_spline *spline, float speed, float StartTime, float offset,
                                      float OffsetAngle, float bank)
{
    return ai_movement_SetSpline(AI, spline, speed, StartTime, offset, OffsetAngle, bank, false);
}

/* Sets how far the AI wanders from its spline (MaxVariance, at least 0, stored times 0.25), the bank scale of
   the wander and the limit of its turns in degrees, 0 to 360. Returns false and sets nothing while the AI
   does not follow a spline. */
bool __cdecl ai_movement_SetVariance(AI_VARS *AI, float MaxVariance, float BankScale, float TurnLimit)
{
    AI_SPLINE *sp;

    if (AI->MoveMode == MOVE_MODE_SPLINE) {
        if (!(MaxVariance >= 0.0f)) {
            _assert("MaxVariance >= 0.0f", SOURCE_FILE, 197);
        }
        if (!(TurnLimit >= 0.0f && TurnLimit <= 360.0f)) {
            _assert("(TurnLimit >= 0.0f) && (TurnLimit <= 360.0f)", SOURCE_FILE, 198);
        }
        sp = &AI->Move.Spline;
        sp->MaxVariance = MaxVariance * 0.25f;
        sp->BankScale = BankScale;
        sp->TurnLimit = TurnLimit;
        return true;
    }
    return false;
}

/* Starts a push of the object off its spline and back again, two seconds long, and gives its roll a kick.
   push is a world vector: its length is how far the push goes, and its angle comes from the two components
   across the object's direction. Nothing happens when it has none, while an earlier push runs, or while
   the AI does not follow a spline.
   note: the angle counts from the object's down, but ai_movement_FollowSpline applies it from the world's up.
   So a level object goes to the push's side, but down for a push upward and up for one downward. */
void __cdecl ai_movement_Push(AI_VARS *AI, hal_vec3 *push)
{
    AI_SPLINE *sp;
    obj_common *common;
    hal_matrix objMatrix;
    hal_matrix invMatrix;
    hal_vec3 localPush;
    float angle;
    float rollKick;

    if (AI->MoveMode == MOVE_MODE_SPLINE) {
        sp = &AI->Move.Spline;
        if (sp->Push == 0.0f) {
            common = message_GetCommon(AI->Common_MyID);
            obj_common_MakeMatrix(&objMatrix, common, 1.0f);
            hal_mtx_Invert(&invMatrix, &objMatrix);
            hal_mtx_TransformVector(&invMatrix, push, &localPush);
            if (localPush.x != 0.0f || localPush.y != 0.0f) {
                hal_vec_Normalize(&localPush);
                angle = hal_Atan2(localPush.x, localPush.y);
                rollKick = (float)(sin(angle * 2.0f) * 45.0);
                sp->PushAngle = angle * DEG_PER_RAD;
                sp->Push = hal_vec_Length(push);
                sp->PushT = 0.0f;
                sp->PushRate = 0.5f;
                sp->Rot.z += rollKick;
            }
        }
    }
}

/* Not in the original. An object that bobs adds the present height of its bobbing to its position in each frame. Where
   ai_movement_Update sets the position anew each time, that is right. Where it does not, the heights add up, and the
   more frames there are, the further the object moves. Returns what to multiply the height by: 1 in the first case,
   and the number of thirtieths of a second in the second. */
float __cdecl ai_movement_GetBobScale(AI_VARS *AI, float dt)
{
    if (AI->MoveMode == MOVE_MODE_SPLINE
        || ((AI->MoveMode == MOVE_MODE_WANDER_SPHERE || AI->MoveMode == MOVE_MODE_WANDER_BOX)
            && (AI->MoveFlags & MOVE_FLAG_ON_GROUND) != 0)) {
        return 1.0f;
    }
    return frame_time_Frames(dt);
}

/* Moves the AI's object by one time step of dt seconds, in the way its MoveMode says. In any other mode
   nothing happens. */
void __cdecl ai_movement_Update(AI_VARS *AI, float dt)
{
    switch (AI->MoveMode) {
    case MOVE_MODE_SPLINE:
        ai_movement_FollowSpline(AI, dt);
        break;
    case MOVE_MODE_WANDER_SPHERE:
        ai_movement_WanderSphere(AI, dt);
        break;
    case MOVE_MODE_WANDER_BOX:
        ai_movement_WanderBox(AI, dt);
        break;
    case MOVE_MODE_CHASE:
        ai_movement_Chase(AI, dt);
        break;
    }
}

/* Moves the AI's object along its spline by one time step of dt seconds: the wait, the speed, the end of the
   spline and the choice of the next, the place on the curve, the path event that is due, and then what is
   added to the curve (offset, push, variance, raised nose, terrain). Writes all of the object's obj_common.
   Returns true when a path event left a message in EventMsg, which has then been sent to the object; the
   terrain is left out in that step. Returns false otherwise, also at the end of the path, where it sets
   AI->Remove and leaves the object where it is. */
bool __cdecl ai_movement_FollowSpline(AI_VARS *AI, float dt)
{
    AI_SPLINE *sp = &AI->Move.Spline;
    obj_common *common = message_GetCommon(AI->Common_MyID);
    hal_vec3 prevPos = sp->Pos;
    bool waiting = false;
    bool sendEvent = false;
    AI_EVENT_MSG msg;
    hal_matrix mat;

    if (sp->WaitTime != 0.0f || sp->WaitFlag != 0 || sp->WaitCounter != 0) {
        if (sp->WaitTime > 0.0f) {
            sp->WaitTime -= dt;
            if (sp->WaitTime > 0.0f) {
                waiting = true;
                goto place;
            }
            sp->WaitTime = 0.0f;
        }
        if (sp->WaitFlag != 0 && game_flags[sp->WaitFlag] != sp->WaitFlagValue) {
            waiting = true;
            goto place;
        }
        if (sp->WaitCounter != 0 && game_counters[sp->WaitCounter] < sp->WaitCount) {
            waiting = true;
            goto place;
        }
        /* note: only here are the flag and the counter cleared; without MOVE_FLAG_SEND_WAIT_OVER they are
           tested again in each step, and the wait starts again when they change back */
        if (AI->MoveFlags & MOVE_FLAG_SEND_WAIT_OVER) {
            sp->WaitCounter = 0;
            sp->WaitFlag = 0;
            msg.Type = AI_EVENT_WAIT_OVER;
            message_Send(AI->Common_MyID, MSG_AI_EVENT, &msg);
        }
    }

    if (sp->Speed != sp->SpeedTo) {
        sp->SpeedBlend += sp->SpeedBlendRate * dt;
        if (sp->SpeedBlend >= 1.0f) {
            sp->Speed = sp->SpeedTo;
        } else {
            sp->Speed = (float)(sp->SpeedFrom + sin(sp->SpeedBlend * PI / 2.0f) * sp->SpeedDelta);
        }
        sp->Rate = sp->Speed / sp->Current->Length;
        if (AI->MoveFlags & MOVE_FLAG_SEND_SPEED) {
            msg.Type = AI_EVENT_SPEED_CHANGED;
            msg.Kind.Speed.Now = sp->Speed;
            message_Send(AI->Common_MyID, MSG_AI_EVENT, &msg);
        }
    }

    sp->T += sp->Rate * dt;
    if (sp->T > 1.0f) {
        l3d_spline *l3dsp;
        bool haveNext;
        float roll;

        sp->Laps++;
        l3dsp = sp->Current;
        if (l3dsp->EndReached_ModCount != 0) {
            if (!(l3dsp->EndReached_ModCount > 0 && l3dsp->EndReached_ModCount <= MAX_GAME_COUNTERS)) {
                _assert("l3dsp->EndReached_ModCount > 0 && l3dsp->EndReached_ModCount <= MAX_GAME_COUNTERS",
                        SOURCE_FILE, 884);
            }
            game_counters[l3dsp->EndReached_ModCount] += l3dsp->EndReached_ModAmount;
        }
        if (l3dsp->EndReached_SetFlag != 0) {
            if (!(l3dsp->EndReached_SetFlag > 0 && l3dsp->EndReached_SetFlag <= MAX_GAME_FLAGS)) {
                _assert("l3dsp->EndReached_SetFlag > 0 && l3dsp->EndReached_SetFlag <= MAX_GAME_FLAGS",
                        SOURCE_FILE, 889);
            }
            if (!(l3dsp->EndReached_SetFlag_to == 0 || l3dsp->EndReached_SetFlag_to == 1)) {
                _assert("l3dsp->EndReached_SetFlag_to == 0 || l3dsp->EndReached_SetFlag_to == 1",
                        SOURCE_FILE, 890);
            }
            game_flags[l3dsp->EndReached_SetFlag] = (byte)l3dsp->EndReached_SetFlag_to;
        }
        haveNext = ai_movement_ChooseNextSpline(AI, sp);
        if (haveNext) {
            /* the time spent behind the end goes into the next spline */
            sp->T = (sp->T - 1.0f) / sp->Rate * (sp->Speed / sp->Next->Length);
            sp->Rate = sp->Speed / sp->Next->Length;
            sp->Current = sp->Next;
            sp->Next = NULL;
            sp->Curve.NumPoints = sp->Current->NumPoints;
            sp->Curve.Points = sp->Current->Points;
            sp->Curve.Times = (float *)&sp->Current->Points[sp->Curve.NumPoints];
            roll = sp->Rot.z;
            math_utility_PlaceOnSplineUpright(&sp->Curve, &sp->Current->Pos, &sp->Pos, &sp->Rot, sp->T);
            sp->Rot.z = roll;
        } else {
            AI->Remove = 1;
            return false;
        }
        sp->EventIdx = 0;
        if (sp->Current->NumEvents != 0) {
            sp->EventPos = sp->Current->Events[0].SplinePos;
        } else {
            sp->EventPos = NO_EVENT_POS;
        }
    }

place:
    math_utility_PlaceOnSpline(&sp->Curve, &sp->Current->Pos, &sp->Pos, &sp->Rot, sp->Bank, 1.0f, sp->T);
    common->vel.x = (sp->Pos.x - prevPos.x) / dt;
    common->vel.y = (sp->Pos.y - prevPos.y) / dt;
    common->vel.z = (sp->Pos.z - prevPos.z) / dt;
    hal_mtx_SetRotateZ(&mat, sp->Rot.z);
    hal_mtx_RotateX(&mat, sp->Rot.x);
    hal_mtx_RotateY(&mat, sp->Rot.y);
    common->down.x = mat.rot[1];
    common->down.y = mat.rot[4];
    common->down.z = mat.rot[7];
    common->dir.x = mat.rot[2];
    common->dir.y = mat.rot[5];
    common->dir.z = mat.rot[8];

    if (AI->MoveFlags & MOVE_FLAG_LEVEL) {
        /* turns the object about its side axis until its direction is level
           note: only while it rolls less than 90 degrees; beyond that the turn goes the wrong way and makes
           the direction steeper */
        hal_vec3 vec;
        hal_vec3 axis;
        hal_vec3 levelDir; /* level, and against the direction while the roll is under 90 degrees */
        hal_quat quat;
        float angle;

        vec.x = 0.0f;
        vec.y = 1.0f;
        vec.z = 0.0f;
        hal_vec_Cross(&axis, &common->down, &common->dir);
        hal_vec_Cross(&levelDir, &vec, &axis);
        hal_vec_Normalize(&levelDir);
        hal_vec_Cross(&vec, &axis, &levelDir);
        hal_vec_Normalize(&vec);
        angle = hal_Asin(hal_vec_Dot(&common->dir, &vec)) * DEG_PER_RAD;
        hal_quat_SetAxisAngle(&quat, &axis, angle);
        hal_quat_RotateVector(&quat, &common->down, &vec);
        common->down = vec;
        hal_quat_RotateVector(&quat, &common->dir, &vec);
        common->dir = vec;
    }

    if (sp->T >= sp->EventPos) {
        l3d_spline *cur = sp->Current;
        /* LinkOffset counts from the start of NumLinks */
        l3d_link *link = (l3d_link *)((char *)&cur->NumLinks + cur->LinkOffset);
        l3d_sphere *sphere;

        /* note: the assert tests the link at the event's index, and the event names its link itself */
        if (!(link[sp->EventIdx].ObjectCategory == L3D_CAT_TYPE_SPHERE)) {
            _assert("link[sp->EventIdx].ObjectCategory == L3D_CAT_TYPE_SPHERE", SOURCE_FILE, 981);
        }
        sphere = l3d.dat->lists[L3D_CAT_TYPE_SPHERE].items[link[sp->Current->Events[sp->EventIdx].LinkIdx].Index];
        sendEvent = ai_movement_DoEvent(AI, sphere);
        sp->EventIdx++;
        if (sp->EventIdx < sp->Current->NumEvents) {
            sp->EventPos = sp->Current->Events[sp->EventIdx].SplinePos;
        } else {
            sp->EventPos = NO_EVENT_POS;
        }
    }

    if (sp->Offset > 0.0f) {
        hal_quat quat;
        hal_vec3 ofs;
        hal_vec3 ofsRot;

        ofs.x = 0.0f;
        ofs.y = sp->Offset * 0.25f;
        ofs.z = 0.0f;
        hal_quat_SetAxisAngle(&quat, &common->dir, -sp->OffsetAngle);
        hal_quat_RotateVector(&quat, &ofs, &ofsRot);
        common->pos.x = sp->Pos.x + ofsRot.x;
        common->pos.y = sp->Pos.y + ofsRot.y;
        common->pos.z = sp->Pos.z + ofsRot.z;
    } else {
        common->pos = sp->Pos;
    }

    if (sp->Push > 0.0f) {
        sp->PushT += dt * sp->PushRate;
        if (sp->PushT < 1.0f) {
            hal_quat quat;
            hal_vec3 pushVec;
            float groundY;

            /* out to the whole length of the push at half its time, and back */
            pushVec.x = pushVec.z = 0.0f;
            pushVec.y = (float)(-sp->Push * (1.0 - (cos(sp->PushT * 2.0f * PI) + 1.0) / 2.0));
            hal_quat_SetAxisAngle(&quat, &common->dir, sp->PushAngle);
            hal_quat_RotateVector(&quat, &pushVec, &pushVec);
            common->pos.x += pushVec.x;
            common->pos.y += pushVec.y;
            common->pos.z += pushVec.z;
            /* y grows downward: an object pushed into the ground takes the largest damage there is */
            groundY = hmap_GetHeight(common->pos.x, common->pos.z, &hmap_reserved, NULL);
            if (groundY < common->pos.y) {
                DAMAGE_MSG damage;

                damage.ShotID = NODE_NIL;
                damage.ShooterID = NODE_NIL;
                damage.Weapon = 7;
                damage.Damage = DAMAGE_ALL;
                damage.Hit = NULL;
                message_Send(AI->Common_MyID, MSG_DAMAGE, &damage);
            }
        } else {
            sp->Push = 0.0f;
        }
    }

    if (!waiting) {
        ai_movement_ApplyVariance(AI, sp, common, dt);
    }

    if (sp->NoseUp != 0.0f || sp->NoseUpRate != 0.0f) {
        hal_quat quat;
        hal_vec3 vec;

        if (sp->NoseUpRate > 0.0f) {
            sp->NoseUp += sp->NoseUpRate * dt;
            if (sp->NoseUp > 1.0f) {
                sp->NoseUp = 1.0f;
                sp->NoseUpRate = 0.0f;
            }
        } else if (sp->NoseUpRate < 0.0f) {
            sp->NoseUp += sp->NoseUpRate * dt;
            if (sp->NoseUp < 0.0f) {
                sp->NoseUp = 0.0f;
                sp->NoseUpRate = 0.0f;
            }
        }
        /* a NoseUp of 1 is 90 degrees, the other way round on an inverted spline */
        hal_vec_Cross(&vec, &common->down, &common->dir);
        if (sp->Current->Inverted == 0) {
            hal_quat_SetAxisAngle(&quat, &vec, hal_Acos((float)cos(sp->NoseUp * PI)) * DEG_PER_RAD / 2.0f);
        } else {
            hal_quat_SetAxisAngle(&quat, &vec, -hal_Acos((float)cos(sp->NoseUp * PI)) * DEG_PER_RAD / 2.0f);
        }
        hal_quat_RotateVector(&quat, &common->dir, &vec);
        common->dir = vec;
        hal_quat_RotateVector(&quat, &common->down, &vec);
        common->down = vec;
    }

    if (sendEvent) {
        message_Send(AI->Common_MyID, MSG_AI_EVENT, &EventMsg);
        return true;
    }

    if (AI->MoveFlags & MOVE_FLAG_ON_GROUND) {
        if (!(AI->MoveFlags & MOVE_FLAG_ALIGN_TO_GROUND)) {
            common->pos.y = hmap_GetHeight(common->pos.x, common->pos.z, &hmap_reserved, NULL) - sp->Height * 0.25f;
        } else {
            ray_hit ground;
            float angle;
            hal_quat quat;
            float maxAngle;
            hal_vec3 vec;

            common->pos.y =
                hmap_GetHeightSmooth(common->pos.x, common->pos.z, &hmap_reserved, &ground) - sp->Height * 0.25f;
            /* sp->Down follows the ground's normal, at MAX_TILT_SPEED at most */
            angle = hal_Acos(hal_vec_Dot(&sp->Down, &ground.normal)) * DEG_PER_RAD;
            if (angle > MIN_TILT_ANGLE) {
                maxAngle = MAX_TILT_SPEED * dt;
                if (angle > maxAngle) {
                    angle = maxAngle;
                }
                hal_vec_Cross(&vec, &sp->Down, &ground.normal);
                hal_quat_SetAxisAngleNormalized(&quat, &vec, angle);
                hal_quat_RotateVector(&quat, &sp->Down, &vec);
                sp->Down = vec;
            } else {
                sp->Down = ground.normal;
            }
            /* the object is tilted until its down is sp->Down */
            angle = hal_Acos(hal_vec_Dot(&sp->Down, &common->down)) * DEG_PER_RAD;
            if (angle > MIN_TILT_ANGLE) {
                hal_vec_Cross(&vec, &common->down, &sp->Down);
                hal_quat_SetAxisAngleNormalized(&quat, &vec, angle);
                hal_quat_RotateVector(&quat, &common->dir, &vec);
                common->dir = vec;
                hal_quat_RotateVector(&quat, &common->down, &vec);
                common->down = vec;
            }
        }
    } else if (AI->MoveFlags & MOVE_FLAG_ALIGN_TO_GROUND) {
        /* the same tilt, at the height of the spline */
        ray_hit ground;
        float angle;
        hal_quat quat;
        float maxAngle;
        hal_vec3 vec;

        hmap_GetHeightSmooth(common->pos.x, common->pos.z, &hmap_reserved, &ground);
        angle = hal_Acos(hal_vec_Dot(&sp->Down, &ground.normal)) * DEG_PER_RAD;
        if (angle > MIN_TILT_ANGLE) {
            maxAngle = MAX_TILT_SPEED * dt;
            if (angle > maxAngle) {
                angle = maxAngle;
            }
            hal_vec_Cross(&vec, &sp->Down, &ground.normal);
            hal_quat_SetAxisAngleNormalized(&quat, &vec, angle);
            hal_quat_RotateVector(&quat, &sp->Down, &vec);
            sp->Down = vec;
        } else {
            sp->Down = ground.normal;
        }
        angle = hal_Acos(hal_vec_Dot(&sp->Down, &common->down)) * DEG_PER_RAD;
        if (angle > MIN_TILT_ANGLE) {
            hal_vec_Cross(&vec, &common->down, &sp->Down);
            hal_quat_SetAxisAngleNormalized(&quat, &vec, angle);
            hal_quat_RotateVector(&quat, &common->dir, &vec);
            common->dir = vec;
            hal_quat_RotateVector(&quat, &common->down, &vec);
            common->down = vec;
        }
    }
    return false;
}

/* Chooses what follows the current spline of an AI, once its end is reached and the lap is counted: the first
   of the spline's choices that applies decides, one of an unknown type stands for the same spline again, and
   so does a list where none applies. Sets spline->Next, and for a named spline Laps to 0; the choice with a
   wait also sets WaitTime, and turns the roll by 180 degrees when the new spline is inverted. Returns false, with Next
   as it was, when the path ends here. A named spline has to exist. */
bool __cdecl ai_movement_ChooseNextSpline(AI_VARS *AI, AI_SPLINE *spline)
{
    char nextName[64];
    l3d_spline_choice *choice = spline->Current->Choices;
    int i;

    for (i = 0; i < NUM_SPLINE_CHOICES; i++) {
        /* NameOffset counts from the start of the spline's record */
        char *names = (char *)spline->Current + choice->NameOffset;

        switch (choice->Type) {
        case SPLINE_CHOICE_REPEAT:
            if (spline->Laps <= (int)choice->opt1) {
                spline->Next = spline->Current;
                return true;
            }
            break;
        case SPLINE_CHOICE_IF_FLAG:
            if (!(choice->opt1 >= 0.0f && choice->opt1 <= LAST_GAME_SYSTEM_FLAG)) {
                _assert("choice->opt1 >= 0 && choice->opt1 <= LAST_GAME_SYSTEM_FLAG", SOURCE_FILE, 258);
            }
            if (!(choice->opt2 == 0.0f || choice->opt2 == 1.0f)) {
                _assert("choice->opt2 == 0 || choice->opt2 == 1", SOURCE_FILE, 259);
            }
            if (ai_movement_TestFlag(AI, (int)choice->opt1) == (int)choice->opt2) {
                ai_PickEntry(names, 0, nextName);
                spline->Next = l3d_Find(nextName);
                if (!(spline->Next != NULL)) {
                    _assert("spline->Next != NULL", SOURCE_FILE, 265);
                }
                spline->Laps = 0;
                return true;
            }
            break;
        case SPLINE_CHOICE_IF_COUNTER:
            if (!(choice->opt1 >= 0.0f && choice->opt1 <= MAX_GAME_COUNTERS)) {
                _assert("choice->opt1 >= 0 && choice->opt1 <= MAX_GAME_COUNTERS", SOURCE_FILE, 272);
            }
            if ((int)choice->opt1 > 0 && game_counters[(int)choice->opt1] >= (int)choice->opt2) {
                ai_PickEntry(names, 0, nextName);
                spline->Next = l3d_Find(nextName);
                if (!(spline->Next != NULL)) {
                    _assert("spline->Next != NULL", SOURCE_FILE, 277);
                }
                spline->Laps = 0;
                return true;
            }
            break;
        case SPLINE_CHOICE_RANDOM:
            ai_PickRandomEntry(names, nextName);
            spline->Next = l3d_Find(nextName);
            if (!(spline->Next != NULL)) {
                _assert("spline->Next != NULL", SOURCE_FILE, 286);
            }
            spline->Laps = 0;
            return true;
        case SPLINE_CHOICE_NEXT:
            ai_PickEntry(names, 0, nextName);
            spline->Next = l3d_Find(nextName);
            if (!(spline->Next != NULL)) {
                _assert("spline->Next != NULL", SOURCE_FILE, 293);
            }
            spline->Laps = 0;
            return true;
        case SPLINE_CHOICE_END:
            if ((int)choice->opt1 == 1) {
                AI->DestroyEvent = 1;
            }
            return false;
        case SPLINE_CHOICE_WAIT: {
            l3d_spline *next;

            ai_PickEntry(names, 0, nextName);
            spline->Next = l3d_Find(nextName);
            if (!(spline->Next != NULL)) {
                _assert("spline->Next != NULL", SOURCE_FILE, 308);
            }
            next = spline->Next;
            spline->Laps = 0;
            spline->WaitTime = choice->opt1;
            if (next->Inverted == 1) {
                spline->Rot.z += 180.0f;
            }
            return true;
        }
        default:
            spline->Next = spline->Current;
            return true;
        }
        choice++;
    }
    spline->Next = spline->Current;
    return true;
}

/* Returns whether a game flag is set. Flag 0 always is, 1 to MAX_GAME_FLAGS are in game_flags, and the higher
   ones are the system flags, which go to ai_TestSystemFlag (false for each). flag must not be negative. */
bool __cdecl ai_movement_TestFlag(AI_VARS *AI, int flag)
{
    if (!(flag >= 0)) {
        _assert("flag >= 0", SOURCE_FILE, 223);
    }
    if (flag == 0) {
        return true;
    }
    if (flag <= MAX_GAME_FLAGS) {
        return game_flags[flag] != 0;
    }
    return ai_TestSystemFlag(AI, flag);
}

#ifndef MOVE_FLAG_NO_PACE_EVENTS
#define MOVE_FLAG_NO_PACE_EVENTS 0x20 /* a path's speed, variance and wait events change only their game flag
                                         and counter */
#endif

#ifndef DEG_TO_RAD
#define DEG_TO_RAD 0.017453292f
#endif

/* l3d_sphere.Type of the spheres that are a path's events */
#ifndef L3D_TYPE_EVENT_USER
#define L3D_TYPE_EVENT_USER 0x1a
#endif
#ifndef L3D_TYPE_EVENT_SPEED
#define L3D_TYPE_EVENT_SPEED 0x1b
#endif
#ifndef L3D_TYPE_EVENT_VARIANCE
#define L3D_TYPE_EVENT_VARIANCE 0x1c
#endif
#ifndef L3D_TYPE_EVENT_FINISH
#define L3D_TYPE_EVENT_FINISH 0x1d
#endif
#ifndef L3D_TYPE_EVENT_TARGET
#define L3D_TYPE_EVENT_TARGET 0x20
#endif
#ifndef L3D_TYPE_EVENT_WAIT
#define L3D_TYPE_EVENT_WAIT 0x22
#endif
#ifndef L3D_TYPE_EVENT_NOSE_UP
#define L3D_TYPE_EVENT_NOSE_UP 0x23
#endif
#ifndef L3D_TYPE_EVENT_COMMAND
#define L3D_TYPE_EVENT_COMMAND 0x4e
#endif

/* AI_EVENT_MSG.Type, and the member of Kind that goes with it */
#ifndef AI_EVENT_USER_PARAMS
#define AI_EVENT_USER_PARAMS 0 /* User; Data where it is only passed on */
#endif
#ifndef AI_EVENT_START_WAIT
#define AI_EVENT_START_WAIT 1 /* Wait */
#endif
#ifndef AI_EVENT_SET_WEAPON
#define AI_EVENT_SET_WEAPON 4 /* Weapon */
#endif
#ifndef AI_EVENT_COMMAND
#define AI_EVENT_COMMAND 7 /* Command */
#endif

/* The sides of a box a point is beyond */
#ifndef BOX_BELOW_X
#define BOX_BELOW_X 0x1
#endif
#ifndef BOX_ABOVE_X
#define BOX_ABOVE_X 0x2
#endif
#ifndef BOX_BELOW_Z
#define BOX_BELOW_Z 0x4
#endif
#ifndef BOX_ABOVE_Z
#define BOX_ABOVE_Z 0x8
#endif
#ifndef TURN_SHARE
#define TURN_SHARE 0.2f /* not in the original: the part of the way to a new turn that 1/30 second takes */
#endif
#ifndef SQRT_HALF
#define SQRT_HALF 0.70710677f
#endif

/* A random number from 0 to range. */
#ifndef RANDOM_UP_TO
#define RANDOM_UP_TO(range) fabs(((float)(rand() & 0x7f) - 64.0f) / (64.0f / (range)))
#endif

/* Moves the object off its spline by a swaying offset, for one step of dt seconds, and turns it with
   the motion. Variance goes to MaxVariance (or to VarianceOverride where that is not 0) at a constant
   rate. The offset is cos(Sway * PI) * Variance / 4, times a quarter of the speed: all the way to one
   side at a Sway of 0, none at 0.5, all the way to the other side at 1. It shrinks with the bank (Rot.z
   times BankScale, times a quarter of the speed), to nothing at 90 degrees and above. Sway and the
   offset's angle around dir (SwayAngle) each ease to a random value and get the next one when they are
   there, or after 120 seconds; the easing goes by calls, not by dt.
   dir and down turn toward the change of the motion since the last step, by the angle between dir and the
   motion, times a quarter of the speed. The original takes that turn at once, and only one over TurnLimit in parts;
   but each time the sway slows down or speeds up the change of the motion points the other way, and the nose jumped
   from one side to the other within one frame. Here Turn always goes to the new turn in parts, TURN_SHARE of what is
   left in 1/30 second. With all three variances 0 nothing moves, and only the last step's turn and motion (Turn,
   LastMotion) are reset: Sway, SwayAngle and their timers stay. */
void __cdecl ai_movement_ApplyVariance(AI_VARS *AI, AI_SPLINE *sp, obj_common *common, float dt)
{
    float target;

    (void)AI;

    if (sp->MaxVariance != 0.0f || sp->VarianceOverride != 0.0f || sp->Variance != 0.0f) {
        hal_quat sway_quat;
        hal_vec3 ofs;
        hal_vec3 ofs_rot;
        hal_vec3 motion;
        hal_vec3 delta;
        hal_quat turn;
        float share; /* the part of the way from the last turn to the new one */
        float length;
        float bank;
        float frames; /* how many thirtieths of a second dt is */

        if (sp->VarianceOverride != 0.0f) {
            target = sp->VarianceOverride;
        } else {
            target = sp->MaxVariance;
        }

        if (sp->Variance != target) {
            if (sp->VarianceRate == 0.0f) {
                if (sp->VarianceTime != 0.0f) {
                    sp->VarianceRate = (float)(fabs(target - sp->Variance) / sp->VarianceTime);
                } else {
                    sp->VarianceRate = 100000.0f;
                }
            }
            if (sp->Variance < target) {
                sp->Variance += sp->VarianceRate * dt;
                if (target - 0.01f < sp->Variance) {
                    sp->Variance = target;
                    sp->VarianceRate = 0.0f;
                }
            } else {
                sp->Variance -= sp->VarianceRate * dt;
                if (target + 0.01f > sp->Variance) {
                    sp->Variance = target;
                    sp->VarianceRate = 0.0f;
                }
            }
        }

        sp->SwayTimer -= dt;
        if (sp->SwayTimer <= 0.0f) {
            float range;
            float min_step;
            float step;

            sp->SwayTimer = 120.0f;
            range = 0.4f;
            min_step = 0.1f;
            step = (float)(RANDOM_UP_TO(range) + min_step);
            if (sp->SwayDelta > 0.0f) {
                sp->SwayTo -= step;
                if (sp->SwayTo < 0.0f) {
                    sp->SwayTo = 0.0f;
                }
            } else {
                sp->SwayTo += step;
                if (sp->SwayTo > 1.0f) {
                    sp->SwayTo = 1.0f;
                }
            }
            sp->SwayBlend = 0.0f;
            sp->SwayFrom = sp->Sway;
            sp->SwayDelta = sp->SwayTo - sp->SwayFrom;
        }
        if (sp->Sway != sp->SwayTo) {
            /* the original adds the whole rate in each frame, however short that is; so for the angle below */
            sp->SwayBlend = sp->Speed / 4.0f * sp->SwayBlendRate * frame_time_Frames(dt) + sp->SwayBlend;
            if (sp->SwayBlend >= 1.0f) {
                sp->Sway = sp->SwayTo;
                sp->SwayTimer = 0.0f;
            } else {
                sp->Sway = (float)(sp->SwayFrom +
                                   (1.0 - cos(sp->SwayBlend * PI)) / 2.0 * sp->SwayDelta);
            }
        } else {
            sp->SwayTimer = 0.0f;
        }

        sp->SwayAngleTimer -= dt;
        if (sp->SwayAngleTimer <= 0.0f) {
            float range;
            float min_step;
            float step;
            float end;

            sp->SwayAngleTimer = 120.0f;
            range = 170.0f;
            min_step = 10.0f;
            if (sp->SwayAngleDelta < 0.0f) {
                step = (float)(RANDOM_UP_TO(range) + min_step);
            } else {
                step = (float)-(RANDOM_UP_TO(range) + min_step);
            }
            step = sp->Speed / 4.0f * step;
            sp->SwayAngleTo = (float)fmod(sp->SwayAngle + step + 360.0f, 360.0);
            sp->SwayAngleBlend = 0.0f;
            sp->SwayAngleFrom = sp->SwayAngle;

            /* the shorter way round, with the sign that leads to SwayAngleTo */
            step = (float)fabs(sp->SwayAngleTo - sp->SwayAngleFrom);
            if (step > 180.0f) {
                step = 360.0f - step;
            }
            end = (float)fmod(sp->SwayAngleFrom + step, 360.0);
            if (sp->SwayAngleTo - 1.0f > end || sp->SwayAngleTo + 1.0f < end) {
                step *= -1.0f;
            }
            sp->SwayAngleDelta = step;
        }
        if (sp->SwayAngle != sp->SwayAngleTo) {
            sp->SwayAngleBlend += sp->SwayAngleBlendRate * frame_time_Frames(dt);
            if (sp->SwayAngleBlend >= 1.0f) {
                sp->SwayAngle = sp->SwayAngleTo;
                sp->SwayAngleTimer = 0.0f;
            } else {
                sp->SwayAngle = (float)(sp->SwayAngleFrom +
                                        (1.0 - cos(sp->SwayAngleBlend * PI)) / 2.0 * sp->SwayAngleDelta);
            }
        } else {
            sp->SwayAngleTimer = 0.0f;
        }
        sp->SwayAngle = (float)fmod(sp->SwayAngle, 360.0);

        ofs.x = 0.0f;
        ofs.y = (float)(cos(sp->Sway * PI) * sp->Variance * 0.25);
        /* note: only a positive bank ends at 90 degrees; one below -90 turns the offset to the other side */
        bank = sp->Speed / 4.0f * sp->BankScale * sp->Rot.z;
        if (bank < 90.0f) {
            ofs.y *= cos(bank * DEG_TO_RAD);
        } else {
            ofs.y = 0.0f;
        }
        ofs.y = sp->Speed / 4.0f * ofs.y;
        ofs.z = 0.0f;
        hal_quat_SetAxisAngle(&sway_quat, &common->dir, -sp->SwayAngle);
        hal_quat_RotateVector(&sway_quat, &ofs, &ofs_rot);

        common->pos.x += ofs_rot.x;
        common->pos.y += ofs_rot.y;
        common->pos.z += ofs_rot.z;

        motion.x = common->vel.x + ofs_rot.x;
        motion.y = common->vel.y + ofs_rot.y;
        motion.z = common->vel.z + ofs_rot.z;
        delta.x = motion.x - sp->LastMotion.x;
        delta.y = motion.y - sp->LastMotion.y;
        delta.z = motion.z - sp->LastMotion.z;
        /* The original sets LastMotion to motion, so that delta is the change in one frame. In a very short frame that
           is hardly more than the rounding errors of the position, and the object trembles. So LastMotion follows more
           slowly there, and delta is the change in about 1/30 second. */
        frames = frame_time_Frames(dt);
        if (frames >= 1.0f) {
            sp->LastMotion.x = motion.x;
            sp->LastMotion.y = motion.y;
            sp->LastMotion.z = motion.z;
        } else {
            sp->LastMotion.x += delta.x * frames;
            sp->LastMotion.y += delta.y * frames;
            sp->LastMotion.z += delta.z * frames;
        }

        hal_quat_SetCardinalAxisAngle(&turn, CARDINAL_AXIS_Z, 0.0f); /* no turn */
        share = TURN_SHARE;
        if (hal_vec_Length(&motion) > 1e-05f && hal_vec_Length(&delta) > 1e-05f) {
            hal_vec3 axis;
            float angle;

            hal_vec_Normalize(&motion);
            hal_vec_Normalize(&delta);
            hal_vec_Cross(&axis, &delta, &common->dir);
            angle = hal_Acos(hal_vec_Dot(&motion, &common->dir)) * DEG_PER_RAD;
            angle = sp->Speed / 4.0f * angle;
            /* note: axis is not made a unit vector, as hal_quat_SetAxisAngle wants it: the turn is smaller
               than angle where the change of the motion is not square to dir */
            hal_quat_SetAxisAngle(&turn, &axis, -angle);
            if (angle * TURN_SHARE > sp->TurnLimit) {
                share = sp->TurnLimit / angle;
            }
        }

        /* not hal_quat_Slerp, which the original takes for a turn over TurnLimit: its result is shorter than a unit
           quaternion, the more so the smaller the part is */
        if (turn.x * sp->Turn.x + turn.y * sp->Turn.y + turn.z * sp->Turn.z + turn.w * sp->Turn.w < 0.0f) {
            /* the same turn, by the quaternion that is nearer to the last one */
            turn.x = -turn.x;
            turn.y = -turn.y;
            turn.z = -turn.z;
            turn.w = -turn.w;
        }
        share = frame_time_Share(share, dt);
        turn.x = sp->Turn.x + (turn.x - sp->Turn.x) * share;
        turn.y = sp->Turn.y + (turn.y - sp->Turn.y) * share;
        turn.z = sp->Turn.z + (turn.z - sp->Turn.z) * share;
        turn.w = sp->Turn.w + (turn.w - sp->Turn.w) * share;
        length = (float)sqrt(turn.x * turn.x + turn.y * turn.y + turn.z * turn.z + turn.w * turn.w);
        turn.x /= length;
        turn.y /= length;
        turn.z /= length;
        turn.w /= length;
        sp->Turn = turn;

        hal_quat_RotateVector(&turn, &common->dir, &delta);
        common->dir = delta;
        hal_quat_RotateVector(&turn, &common->down, &delta);
        common->down = delta;
        obj_common_Orthonormalize(common);
    } else {
        hal_quat_SetCardinalAxisAngle(&sp->Turn, CARDINAL_AXIS_Z, 0.0f);
        sp->LastMotion.x = 0.0f;
        sp->LastMotion.y = 0.0f;
        sp->LastMotion.z = 0.0f;
    }
}

/* Runs a path's event, an L3D sphere, on an AI that follows a spline. Nothing happens while the
   event's flag condition or counter condition does not hold. Else the event gives its flag the value it
   names, adds to its counter, and then does what its type says. A type not listed here does no more than
   that, nor does a speed, variance or wait event of an AI that has MOVE_FLAG_NO_PACE_EVENTS.
   Returns true only for a command event: EventMsg is then ready, and the caller sends it. */
bool __cdecl ai_movement_DoEvent(AI_VARS *AI, l3d_sphere *event)
{
    AI_EVENT_MSG msg;

    if (event->ValidateFlag != 0 && !ai_movement_TestFlag(AI, event->ValidateFlag)) {
        return false;
    }
    if (event->ValidateCounter != 0 &&
        game_counters[event->ValidateCounter] < event->ValidateCount) {
        return false;
    }

    if (event->SetFlag != 0) {
        game_flags[event->SetFlag] = (byte)event->SetFlag_to;
    }
    if (event->ModCount != 0) {
        game_counters[event->ModCount] += event->ModAmount;
    }

    switch (event->Type) {
    case L3D_TYPE_EVENT_USER:
        msg.Type = AI_EVENT_USER_PARAMS;
        msg.Kind.Data[0] = event->Data.raw[0];
        msg.Kind.Data[1] = event->Data.raw[1];
        msg.Kind.Data[2] = event->Data.raw[2];
        msg.Kind.Data[3] = event->Data.raw[3];
        msg.Kind.Data[4] = event->Data.raw[4];
        msg.Kind.Data[5] = event->Data.raw[5];
        message_Send(AI->Common_MyID, MSG_AI_EVENT, &msg);
        break;

    case L3D_TYPE_EVENT_SPEED: {
        l3d_speed *speed = &event->Data.speed;
        AI_SPLINE *sp;

        if (AI->MoveFlags & MOVE_FLAG_NO_PACE_EVENTS) {
            break;
        }
        sp = &AI->Move.Spline;
        if (speed->Relative != 0) {
            sp->SpeedTo = sp->Speed * speed->Speed;
        } else {
            sp->SpeedTo = speed->Speed;
        }
        if (sp->SpeedTo <= 0.0f) {
            sp->SpeedTo = 0.1f;
        }
        sp->SpeedFrom = sp->Speed;
        sp->SpeedDelta = sp->SpeedTo - sp->Speed;
        if (sp->SpeedDelta != 0.0f) {
            sp->SpeedBlend = 0.0f;
            if (speed->Time > 0.0f) {
                sp->SpeedBlendRate = 1.0f / speed->Time;
            } else {
                sp->Speed = sp->SpeedTo;
                sp->Rate = sp->Speed / sp->Current->Length;
            }
        }
        break;
    }

    case L3D_TYPE_EVENT_VARIANCE: {
        l3d_variance *variance = &event->Data.variance;

        if (AI->MoveFlags & MOVE_FLAG_NO_PACE_EVENTS) {
            break;
        }
        if (variance->Relative == 0) {
            AI->Move.Spline.MaxVariance = variance->MaxVariance * 0.25f;
        } else {
            AI->Move.Spline.MaxVariance =
                variance->MaxVariance * 0.25f * AI->Move.Spline.MaxVariance;
        }
        AI->Move.Spline.VarianceTime = variance->Time;
        break;
    }

    case L3D_TYPE_EVENT_FINISH:
        if (event->Data.finish.Destroy != 0) {
            AI->DestroyEvent = true;
        }
        AI->Finished = true;
        break;

    case L3D_TYPE_EVENT_TARGET: {
        l3d_target *target = &event->Data.target;
        char *name;

        AI->Common_Target.Class = (char)target->Class;
        AI->Common_Target.Class2 = (char)target->Class2;
        ai_SetWeaponPower(AI, target->Power);
        name = (char *)event + target->NameOffset;
        if (*name == '\0' || *name == '-') {
            AI->Common_Target.Name = NULL;
        } else {
            AI->Common_Target.Name = name;
        }
        AI->Common_Target.SearchTimer = 0.0f;

        msg.Type = AI_EVENT_SET_WEAPON;
        msg.Kind.Weapon.Weapon = target->Weapon;
        msg.Kind.Weapon.Power = target->Power;
        message_Send(AI->Common_MyID, MSG_AI_EVENT, &msg);
        break;
    }

    case L3D_TYPE_EVENT_WAIT: {
        l3d_wait *wait = &event->Data.wait;

        if (AI->MoveFlags & MOVE_FLAG_NO_PACE_EVENTS) {
            break;
        }
        msg.Type = AI_EVENT_START_WAIT;
        msg.Kind.Wait.Time = wait->Time;
        /* a condition that holds already is not waited for */
        if (wait->Flag != 0 && game_flags[wait->Flag] == wait->FlagValue) {
            msg.Kind.Wait.Flag = 0;
            msg.Kind.Wait.FlagValue = 0;
        } else {
            msg.Kind.Wait.Flag = (uchar)wait->Flag;
            msg.Kind.Wait.FlagValue = (uchar)wait->FlagValue;
        }
        if (wait->Counter != 0 && game_counters[wait->Counter] >= wait->Count) {
            msg.Kind.Wait.Counter = 0;
            msg.Kind.Wait.Count = 0;
        } else {
            msg.Kind.Wait.Counter = (uchar)wait->Counter;
            msg.Kind.Wait.Count = wait->Count;
        }
        if (msg.Kind.Wait.Time != 0.0f || msg.Kind.Wait.Counter != 0 || msg.Kind.Wait.Flag != 0) {
            message_Send(AI->Common_MyID, MSG_AI_EVENT, &msg);
        }
        break;
    }

    case L3D_TYPE_EVENT_NOSE_UP: {
        l3d_nupf *nupf = &event->Data.nupf;

        if (nupf->Up != 0) {
            if (nupf->Time <= 0.0f) {
                _assert("nupf->Time > 0.0f",
                        "D:\\Scoundrel\\Code\\RoguePC\\src\\ai\\ai_movement.c", 756);
            }
            AI->Move.Spline.NoseUpRate = 1.0f / nupf->Time;
            AI->Move.Spline.NoseUp = 0.0f;
        } else {
            if (nupf->Time <= 0.0f) {
                _assert("nupf->Time > 0.0f",
                        "D:\\Scoundrel\\Code\\RoguePC\\src\\ai\\ai_movement.c", 762);
            }
            AI->Move.Spline.NoseUpRate = -1.0f / nupf->Time;
            AI->Move.Spline.NoseUp = 1.0f;
        }
        break;
    }

    case L3D_TYPE_EVENT_COMMAND:
        EventMsg.Type = AI_EVENT_COMMAND;
        EventMsg.Kind.Command = (char *)event + event->Data.command.TextOffset;
        return true;
    }
    return false;
}

/* Makes an AI that follows a spline wait: for time seconds, then until game flag number flag is
   FlagValue, and until game counter number counter is count or more. A time, flag or counter of 0
   leaves that condition out. Without MOVE_FLAG_SEND_WAIT_OVER the flag and the counter stay conditions
   after that: the AI waits again whenever one of them no longer holds. Returns false, with nothing set,
   when the AI follows no spline. */
bool __cdecl ai_movement_SetWait(AI_VARS *AI, float time, uchar flag, uchar FlagValue,
                                 uchar counter, int count)
{
    switch (AI->MoveMode) {
    case MOVE_MODE_SPLINE:
        AI->Move.Spline.WaitTime = time;
        AI->Move.Spline.WaitFlag = flag;
        AI->Move.Spline.WaitFlagValue = FlagValue;
        AI->Move.Spline.WaitCounter = counter;
        AI->Move.Spline.WaitCount = count;
        break;
    default:
        return false;
    }
    return true;
}

/* Sets the bits of set in the AI's MoveFlags (MOVE_FLAG_*), then clears those of clear: a bit in both
   ends clear. */
void __cdecl ai_movement_SetFlags(AI_VARS *AI, ushort set, ushort clear)
{
    AI->MoveFlags |= set;
    AI->MoveFlags &= (ushort)~clear;
}

/* Puts the nose of an AI that follows a spline all the way up at once. Does nothing in another
   MoveMode. */
void __cdecl ai_movement_SetNoseUp(AI_VARS *AI)
{
    if (AI->MoveMode == MOVE_MODE_SPLINE) {
        AI->Move.Spline.NoseUpRate = 0.0f;
        AI->Move.Spline.NoseUp = 1.0f;
    }
}

/* Changes the speed of an AI that follows a spline to speed, or to its present speed times speed
   when relative, but to no less than MinSpeed: over time seconds, or at once when time is 0 or less.
   Does nothing in another MoveMode. */
void __cdecl ai_movement_SetSpeed(AI_VARS *AI, float speed, float MinSpeed, float time, bool relative)
{
    AI_SPLINE *sp;

    switch (AI->MoveMode) {
    case MOVE_MODE_SPLINE:
        sp = &AI->Move.Spline;
        if (relative == true) {
            sp->SpeedTo = sp->Speed * speed;
        } else {
            sp->SpeedTo = speed;
        }
        if (sp->SpeedTo < MinSpeed) {
            sp->SpeedTo = MinSpeed;
        }
        sp->SpeedFrom = sp->Speed;
        sp->SpeedDelta = sp->SpeedTo - sp->Speed;
        if (sp->SpeedDelta != 0.0f) {
            sp->SpeedBlend = 0.0f;
            if (time > 0.0f) {
                sp->SpeedBlendRate = 1.0f / time;
            } else {
                sp->Speed = sp->SpeedTo;
                sp->Rate = sp->Speed / sp->Current->Length;
            }
        }
        break;
    }
}

/* Returns the present speed of an AI that follows a spline or chases; 0 in another MoveMode, for
   the wandering ones too. */
float __cdecl ai_movement_GetSpeed(AI_VARS *AI)
{
    float speed;

    switch (AI->MoveMode) {
    case MOVE_MODE_SPLINE:
        speed = AI->Move.Spline.Speed;
        break;
    case MOVE_MODE_CHASE:
        speed = AI->Move.Chase.CurSpeed;
        break;
    default:
        speed = 0.0f;
        break;
    }
    return speed;
}

/* Ends the AI's movement: ai_movement_Update does nothing for it until a mode is set again. */
void __cdecl ai_movement_Stop(AI_VARS *AI)
{
    AI->MoveMode = MOVE_MODE_NONE;
}

/* Sets how high above the terrain, in quarters of a unit, an AI that follows a spline is held, and
   returns the height it had. It counts only with MOVE_FLAG_ON_GROUND, and starting a spline sets it to
   0. In another MoveMode this sets nothing and returns 0. */
float __cdecl ai_movement_SwapHeight(AI_VARS *AI, float Height)
{
    float old_height = 0.0f;

    if (AI->MoveMode == MOVE_MODE_SPLINE) {
        old_height = AI->Move.Spline.Height;
        AI->Move.Spline.Height = Height;
    }
    return old_height;
}

/* Makes the AI wander in an L3D sphere at speed, straight ahead until it is about to leave it. TurnRate
   is how far it turns there, in degrees in a thirtieth of a second. It makes no random turns before
   ai_movement_SetWanderSphereTurns is called. The AI's object has to have a placement. Returns true
   always. */
bool __cdecl ai_movement_StartWanderSphere(AI_VARS *AI, l3d_sphere *sphere, float speed, float TurnRate)
{
    AI_WANDER *wander;

    AI->MoveMode = MOVE_MODE_WANDER_SPHERE;
    wander = &AI->Move.Wander;
    wander->WantDir = message_GetCommon(AI->Common_MyID)->dir;
    wander->CurTurnRate = TurnRate;
    wander->TurnRate = TurnRate;
    wander->Speed = speed;
    wander->Area.Sphere = sphere;
    wander->Reached = false;
    wander->Turning = false;
    wander->Timer = 0.0f;
    wander->TimeVariance = 0.0f;
    wander->Time = 0.0f;
    wander->AngleVariance = 0.0f;
    wander->Angle = 0.0f;
    wander->RandomTurnRate = 0.0f;
    return true;
}

/* Gives an AI that wanders in a sphere random turns: the first at once, each next one Time to
   Time + TimeVariance seconds later, by Angle to Angle + AngleVariance degrees to either side, at
   TurnRate degrees in a thirtieth of a second. A Time of 0 means no random turns. Returns false, with
   nothing set, in another MoveMode. */
bool __cdecl ai_movement_SetWanderSphereTurns(AI_VARS *AI, float Time, float TimeVariance, float Angle,
                                              float AngleVariance, float TurnRate)
{
    AI_WANDER *wander;

    if (AI->MoveMode == MOVE_MODE_WANDER_SPHERE) {
        wander = &AI->Move.Wander;
        wander->Timer = 0.0f;
        wander->Time = Time;
        wander->TimeVariance = TimeVariance;
        wander->Angle = Angle;
        wander->AngleVariance = AngleVariance;
        wander->RandomTurnRate = TurnRate;
        return true;
    }
    return false;
}

/* Moves an AI that wanders in a sphere for one step of dt seconds. In the sphere it makes its random
   turns. When the place it reaches in a second is outside, it turns to its direction mirrored at the
   sphere's surface; if it is still outside after that turn and does not head well inward, it turns
   to the center. With MOVE_FLAG_ON_GROUND it turns level and takes its height from the terrain. */
void __cdecl ai_movement_WanderSphere(AI_VARS *AI, float dt)
{
    AI_WANDER *wander;
    obj_common *common;
    float look_ahead;
    hal_vec3 from_center;
    hal_vec3 vec;
    float dist;
    float angle; /* degrees */
    float max_turn;
    hal_quat quat;

    wander = &AI->Move.Wander;
    common = message_GetCommon(AI->Common_MyID);
    look_ahead = 1.0f;
    from_center.x = common->vel.x * look_ahead + common->pos.x - wander->Area.Sphere->Pos.x;
    from_center.y = common->vel.y * look_ahead + common->pos.y - wander->Area.Sphere->Pos.y;
    from_center.z = common->vel.z * look_ahead + common->pos.z - wander->Area.Sphere->Pos.z;
    dist = hal_vec_Length(&from_center);
    if (dist == 0.0f) {
        dist = 1.0f;
    }
    vec.x = from_center.x / dist;
    vec.y = from_center.y / dist;
    vec.z = from_center.z / dist;
    angle = hal_Acos(hal_vec_Dot(&vec, &common->dir)) * DEG_PER_RAD;
    dist = hal_vec_Length(&from_center);

    if (dist >= wander->Area.Sphere->Radius) {
        if (!wander->Turning) {
            if (!wander->Reached) {
                hal_quat_SetAxisAngle(&quat, &vec, 180.0f);
                hal_quat_RotateVector(&quat, &common->dir, &vec);
                wander->WantDir.x = -vec.x;
                wander->WantDir.y = -vec.y;
                wander->WantDir.z = -vec.z;
                wander->Turning = true;
                wander->Reached = false;
                wander->CurTurnRate = wander->TurnRate;
            } else if (angle < 112.5f) {
                hal_vec3 back_axis;

                hal_vec_Cross(&back_axis, &vec, &common->dir);
                hal_quat_SetAxisAngleNormalized(&quat, &back_axis, 180.0f - angle);
                hal_quat_RotateVector(&quat, &common->dir, &wander->WantDir);
                wander->Turning = true;
                wander->Reached = false;
                wander->CurTurnRate = wander->TurnRate;
            }
        } else if (wander->Area.Sphere->Radius + 0.25f <= dist) {
            /* a new turn in the next step */
            wander->Turning = false;
            wander->Reached = false;
        }
    } else {
        if (wander->Time != 0.0f) {
            wander->Timer -= dt;
            if (!wander->Turning && wander->Timer <= 0.0f) {
                wander->Timer = (float)(wander->Time + RANDOM_UP_TO(wander->TimeVariance));
                angle = (float)(wander->Angle + RANDOM_UP_TO(wander->AngleVariance));
                hal_quat_SetAxisAngle(&quat, &common->down, (rand() & 1) ? angle : -angle);
                hal_quat_RotateVector(&quat, &common->dir, &wander->WantDir);
                wander->Turning = true;
                wander->CurTurnRate = wander->RandomTurnRate;
            }
        }
        wander->Reached = false;
    }

    max_turn = wander->CurTurnRate * 30.0f * dt;
    if (AI->MoveFlags & MOVE_FLAG_ON_GROUND) {
        wander->WantDir.y = 0.0f;
        hal_vec_Normalize(&wander->WantDir);
    }
    if (wander->Turning) {
        angle = hal_Acos(hal_vec_Dot(&wander->WantDir, &common->dir)) * DEG_PER_RAD;
        if (angle > 0.01f) {
            hal_vec3 turn_axis;

            hal_vec_Cross(&turn_axis, &common->dir, &wander->WantDir);
            if (angle > max_turn) {
                angle = max_turn;
            }
            hal_quat_SetAxisAngleNormalized(&quat, &turn_axis, angle);
            hal_quat_RotateVector(&quat, &common->dir, &vec);
            common->dir = vec;
            hal_quat_RotateVector(&quat, &common->down, &vec);
            common->down = vec;
            obj_common_Orthonormalize(common);
        } else {
            common->dir = wander->WantDir;
            wander->Turning = false;
            wander->Reached = true;
        }
    }

    common->vel.x = common->dir.x * wander->Speed;
    common->vel.y = common->dir.y * wander->Speed;
    common->vel.z = common->dir.z * wander->Speed;
    common->pos.x = common->vel.x * dt + common->pos.x;
    common->pos.y = common->vel.y * dt + common->pos.y;
    common->pos.z = common->vel.z * dt + common->pos.z;
    if (AI->MoveFlags & MOVE_FLAG_ON_GROUND) {
        common->pos.y = hmap_GetHeight(common->pos.x, common->pos.z, &hmap_reserved, NULL);
    }
}

/* ai_movement_StartWanderSphere for an L3D box: position is its corner of the smallest coordinates,
   scaling its size. */
bool __cdecl ai_movement_StartWanderBox(AI_VARS *AI, l3d_object *box, float speed, float TurnRate)
{
    AI_WANDER *wander;

    AI->MoveMode = MOVE_MODE_WANDER_BOX;
    wander = &AI->Move.Wander;
    wander->WantDir = message_GetCommon(AI->Common_MyID)->dir;
    wander->CurTurnRate = TurnRate;
    wander->TurnRate = TurnRate;
    wander->Speed = speed;
    wander->Area.Box = box;
    wander->Reached = false;
    wander->Turning = false;
    wander->Timer = 0.0f;
    wander->TimeVariance = 0.0f;
    wander->Time = 0.0f;
    wander->AngleVariance = 0.0f;
    wander->Angle = 0.0f;
    wander->RandomTurnRate = 0.0f;
    return true;
}

/* ai_movement_SetWanderSphereTurns for an AI that wanders in a box. */
bool __cdecl ai_movement_SetWanderBoxTurns(AI_VARS *AI, float Time, float TimeVariance, float Angle,
                                           float AngleVariance, float TurnRate)
{
    AI_WANDER *wander;

    if (AI->MoveMode == MOVE_MODE_WANDER_BOX) {
        wander = &AI->Move.Wander;
        wander->Timer = 0.0f;
        wander->Time = Time;
        wander->TimeVariance = TimeVariance;
        wander->Angle = Angle;
        wander->AngleVariance = AngleVariance;
        wander->RandomTurnRate = TurnRate;
        return true;
    }
    return false;
}

/* Moves an AI that wanders in a box for one step of dt seconds, as ai_movement_WanderSphere does in a
   sphere. Only the box's four upright sides count, not its bottom and top. The direction is mirrored
   at the side, at a corner at the diagonal between two. An AI that turns while the place it reaches in
   a second is more than 0.25 outside turns to the center instead. */
void __cdecl ai_movement_WanderBox(AI_VARS *AI, float dt)
{
    AI_WANDER *wander;
    obj_common *common;
    float look_ahead;
    hal_vec3 rel; /* from the box's corner */
    hal_vec3 vec;
    uint sides;
    float angle; /* degrees */
    float max_turn;
    hal_quat quat;

    wander = &AI->Move.Wander;
    common = message_GetCommon(AI->Common_MyID);
    look_ahead = 1.0f;
    rel.x = common->vel.x * look_ahead + common->pos.x - wander->Area.Box->position.x;
    rel.y = common->vel.y * look_ahead + common->pos.y - wander->Area.Box->position.y;
    rel.z = common->vel.z * look_ahead + common->pos.z - wander->Area.Box->position.z;
    vec.x = common->pos.x - (wander->Area.Box->scaling.x / 2.0f + wander->Area.Box->position.x);
    vec.y = common->pos.y - (wander->Area.Box->scaling.y / 2.0f + wander->Area.Box->position.y);
    vec.z = common->pos.z - (wander->Area.Box->scaling.z / 2.0f + wander->Area.Box->position.z);
    hal_vec_Normalize(&vec);

    sides = 0;
    if (rel.x < 0.0f) {
        sides |= BOX_BELOW_X;
    } else if (rel.x > wander->Area.Box->scaling.x) {
        sides |= BOX_ABOVE_X;
    }
    if (rel.z < 0.0f) {
        sides |= BOX_BELOW_Z;
    } else if (rel.z > wander->Area.Box->scaling.z) {
        sides |= BOX_ABOVE_Z;
    }

    if (sides != 0) {
        hal_vec3 normal; /* into the box */

        normal.y = 0.0f;
        switch (sides) {
        case BOX_BELOW_X:
            normal.x = 1.0f;
            normal.z = 0.0f;
            break;
        case BOX_ABOVE_X:
            normal.x = -1.0f;
            normal.z = 0.0f;
            break;
        case BOX_BELOW_X | BOX_BELOW_Z:
            normal.x = normal.z = SQRT_HALF;
            break;
        case BOX_ABOVE_X | BOX_BELOW_Z:
            normal.x = -SQRT_HALF;
            normal.z = SQRT_HALF;
            break;
        case BOX_BELOW_Z:
            normal.x = 0.0f;
            normal.z = 1.0f;
            break;
        case BOX_ABOVE_Z:
            normal.x = 0.0f;
            normal.z = -1.0f;
            break;
        case BOX_BELOW_X | BOX_ABOVE_Z:
            normal.x = SQRT_HALF;
            normal.z = -SQRT_HALF;
            break;
        case BOX_ABOVE_X | BOX_ABOVE_Z:
            normal.x = normal.z = -SQRT_HALF;
            break;
        }

        angle = hal_Acos(hal_vec_Dot(&vec, &common->dir)) * DEG_PER_RAD;
        if (!wander->Turning && !wander->Reached) {
            hal_quat_SetAxisAngle(&quat, &normal, 180.0f);
            hal_quat_RotateVector(&quat, &common->dir, &vec);
            wander->WantDir.x = -vec.x;
            wander->WantDir.y = -vec.y;
            wander->WantDir.z = -vec.z;
            wander->Turning = true;
            wander->Reached = false;
            wander->CurTurnRate = wander->TurnRate;
        } else if (wander->Turning
                       ? (rel.x < -0.25f || wander->Area.Box->scaling.x + 0.25f < rel.x ||
                          rel.z < -0.25f || wander->Area.Box->scaling.z + 0.25f < rel.z)
                       : angle < 112.5f) {
            hal_vec3 back_axis;

            hal_vec_Cross(&back_axis, &vec, &common->dir);
            hal_quat_SetAxisAngleNormalized(&quat, &back_axis, 180.0f - angle);
            hal_quat_RotateVector(&quat, &common->dir, &wander->WantDir);
            wander->Turning = true;
            wander->Reached = false;
            wander->CurTurnRate = wander->TurnRate;
        }
    } else {
        if (wander->Time != 0.0f) {
            wander->Timer -= dt;
            if (!wander->Turning && wander->Timer <= 0.0f) {
                wander->Timer = (float)(wander->Time + RANDOM_UP_TO(wander->TimeVariance));
                angle = (float)(wander->Angle + RANDOM_UP_TO(wander->AngleVariance));
                hal_quat_SetAxisAngle(&quat, &common->down, (rand() & 1) ? angle : -angle);
                hal_quat_RotateVector(&quat, &common->dir, &wander->WantDir);
                wander->Turning = true;
                wander->CurTurnRate = wander->RandomTurnRate;
            }
        }
        wander->Reached = false;
    }

    max_turn = wander->CurTurnRate * 30.0f * dt;
    if (AI->MoveFlags & MOVE_FLAG_ON_GROUND) {
        wander->WantDir.y = 0.0f;
        hal_vec_Normalize(&wander->WantDir);
    }
    if (wander->Turning) {
        angle = hal_Acos(hal_vec_Dot(&wander->WantDir, &common->dir)) * DEG_PER_RAD;
        if (angle > 0.01f) {
            hal_vec3 turn_axis;

            hal_vec_Cross(&turn_axis, &common->dir, &wander->WantDir);
            if (angle > max_turn) {
                angle = max_turn;
            }
            hal_quat_SetAxisAngleNormalized(&quat, &turn_axis, angle);
            hal_quat_RotateVector(&quat, &common->dir, &vec);
            common->dir = vec;
            hal_quat_RotateVector(&quat, &common->down, &vec);
            common->down = vec;
            obj_common_Orthonormalize(common);
        } else {
            common->dir = wander->WantDir;
            wander->Turning = false;
            wander->Reached = true;
        }
    }

    common->vel.x = common->dir.x * wander->Speed;
    common->vel.y = common->dir.y * wander->Speed;
    common->vel.z = common->dir.z * wander->Speed;
    common->pos.x = common->vel.x * dt + common->pos.x;
    common->pos.y = common->vel.y * dt + common->pos.y;
    common->pos.z = common->vel.z * dt + common->pos.z;
    if (AI->MoveFlags & MOVE_FLAG_ON_GROUND) {
        common->pos.y = hmap_GetHeight(common->pos.x, common->pos.z, &hmap_reserved, NULL);
    }
}

/* AI_EVENT_MSG.Type */
#ifndef AI_EVENT_TAKE_DAMAGE
#define AI_EVENT_TAKE_DAMAGE 6 /* Kind.Damage; a TIE fighter's handler sends itself that damage, a shuttle's
                                  too unless the shuttle's Type is 2 */
#endif

/* the category of a level record */
#ifndef L3D_CAT_TYPE_BOX
#define L3D_CAT_TYPE_BOX 6
#endif

/* AI_CHASE.AreaKind */
#ifndef AREA_NONE
#define AREA_NONE 0
#endif
#ifndef AREA_BOX
#define AREA_BOX 1
#endif
#ifndef AREA_SPHERE
#define AREA_SPHERE 2
#endif

/* AI_PROBE.Grid: 255 is the whole length of a probe ray, 0 nothing */
#ifndef GRID_CLEAR
#define GRID_CLEAR 255
#endif
#ifndef GRID_SCALE
#define GRID_SCALE 255.0f
#endif
#ifndef COL_AHEAD
#define COL_AHEAD 3
#endif
#ifndef ROW_LEVEL
#define ROW_LEVEL 1
#endif

/* the first and the last direction ai_movement_ChooseAvoidDir returns; the value after them is for none */
#ifndef DODGE_UP
#define DODGE_UP 0
#endif
#ifndef DODGE_UP_LEFT
#define DODGE_UP_LEFT 7
#endif

/* how far inside the area's border the AI has to come before it counts as back inside */
#ifndef AREA_MARGIN
#define AREA_MARGIN 4.0f
#endif

/* camera.flags: one of a viewport's special cameras */
#ifndef CAMERA_SPECIAL
#define CAMERA_SPECIAL 0x10
#endif

/* Puts the AI into the chase mode, in which ai_movement_Chase flies it after player 0, and returns true.
   area names a level record, a box or a sphere, that the AI is kept inside; with an empty name, one that
   is not found or one of another category there is no such limit. The AI's home is the center of the box,
   the point half the radius above the center of the sphere, or without an area its own position.
   speed is the cruising speed. TurnRate, in degrees per second, is limited to 10 to 180. aggression, in
   tenths, shortens the probe rays and the times of the speed changes, and turns the AI faster while the
   player is behind it. */
bool __cdecl ai_movement_StartChase(AI_VARS *AI, char *area, float speed, float TurnRate, int aggression)
{
    AI_CHASE *chase;
    AI_PROBE *probe;
    void *record;
    l3d_object *box;
    l3d_sphere *sphere;

    AI->MoveMode = MOVE_MODE_CHASE;
    chase = &AI->Move.Chase;
    probe = &chase->Probe;

    if (*area == '\0') {
        goto no_area;
    }
    record = l3d_Find(area);
    if (record == NULL) {
        goto no_area;
    }
    box = record; /* the category is at the same place in a sphere's record */
    switch (box->Cat) {
    case L3D_CAT_TYPE_BOX:
        chase->AreaKind = AREA_BOX;
        chase->AreaPos = box->position;
        chase->AreaSize = box->scaling;
        chase->AreaCenter.x = box->scaling.x / 2.0f + box->position.x;
        chase->AreaCenter.y = box->scaling.y / 2.0f + box->position.y;
        chase->AreaCenter.z = box->scaling.z / 2.0f + box->position.z;
        break;
    case L3D_CAT_TYPE_SPHERE:
        sphere = record;
        chase->AreaKind = AREA_SPHERE;
        chase->AreaPos = sphere->Pos;
        chase->AreaSize.x = sphere->Radius;
        chase->AreaCenter.x = chase->AreaPos.x;
        /* y points down: the point to return to lies half the radius above the sphere's center */
        chase->AreaCenter.y = chase->AreaPos.y - chase->AreaSize.x / 2.0f;
        chase->AreaCenter.z = chase->AreaPos.z;
        break;
    default:
        goto no_area;
    }
    goto area_set;

no_area:
    chase->AreaCenter = message_GetCommon(AI->Common_MyID)->pos;
    chase->AreaPos = chase->AreaCenter;
    chase->AreaKind = AREA_NONE;

area_set:
    chase->Home.pos = chase->AreaCenter;
    chase->Home.dir.x = 0.0f;
    chase->Home.dir.y = 0.0f;
    chase->Home.dir.z = 1.0f;
    chase->Home.down.x = 0.0f;
    chase->Home.down.y = 1.0f;
    chase->Home.down.z = 0.0f;
    chase->Home.vel.x = 0.0f;
    chase->Home.vel.y = 0.0f;
    chase->Home.vel.z = 0.0f;
    chase->Avoiding = 0;
    chase->Speed = speed;
    chase->CurSpeed = speed;
    chase->SpeedGoal = speed;
    chase->AvoidSpeed = 0.0f;
    chase->FollowSpeed = 0.0f;

    if (TurnRate < 10.0f) {
        TurnRate = 10.0f;
    }
    if (TurnRate > 180.0f) {
        TurnRate = 180.0f;
    }
    chase->TurnRate = TurnRate;
    chase->CurTurnRate = TurnRate;

    chase->Caution = 1.0f - (float)aggression / 10.0f;
    if (chase->Caution < 0.1f) {
        chase->Caution = 0.1f;
    }
    chase->TurnFactor = (float)aggression / 10.0f + 1.0f;
    chase->StraightTime = 0.0f;
    chase->LastDist = 1e7f;
    chase->TargetDist = 1e7f;
    chase->Outside = 0;

    probe->Yaw = 11.25f;
    probe->Pitch = 22.5f;
    probe->Length = chase->Caution * 5.0f;
    /* note: a length just below 1.8 drops to 1.0, not to 1.8; the same for ClearDist below */
    if (probe->Length < 1.8f) {
        probe->Length = 1.0f;
    }
    probe->ClearDist = chase->Caution * 2.0f;
    if (probe->ClearDist < 1.0f) {
        probe->ClearDist = 0.4f;
    }
    chase->FollowTime = 0.0f;
    memset(probe->Grid, GRID_CLEAR, sizeof(probe->Grid));
    return true;
}

/* One step of the chase mode ai_movement_StartChase sets, dt seconds long. The AI steers for player 0, or
   for its home while the player's craft is untargetable. A way around what its probe rays meet takes the
   place of that goal, the way up from the ground the place of both, and the way back into its area the
   place of all three. The AI eases its speed towards its cruising speed or the one that the player's
   distance or an obstacle asks for, turns, moves, and rolls towards level. It turns by at most its turn
   rate, or 100 degrees per second near the ground and where the way it dodges by has not opened, and
   TurnFactor times that while the player is behind it.
   At or below the ground it sends its own object an AI event of type AI_EVENT_TAKE_DAMAGE with the
   greatest damage. It does the same above the ground when the probe ray straight ahead found an object at
   no distance, and first damages that object if the square of its bounding radius is below 3. */
void __cdecl ai_movement_Chase(AI_VARS *AI, float dt)
{
    AI_CHASE *chase;
    AI_PROBE *probe;
    obj_common *common;
    obj_common *target;
    object_inst *inst;
    bool chase_player;
    bool special_view;
    int sector;
    float avoid_pitch;
    float avoid_yaw;
    float ahead_scale;
    float clearance;
    float ground_y;
    float half_x;
    float half_y;
    float half_z;
    float radius;
    float area_dist;
    float turn_scale;
    float follow_dist;
    float min_dist;
    float speed;
    float steer_dist;
    float angle;
    float length;
    float damage_scale;
    hal_quat pitch_quat;
    hal_quat yaw_quat;
    hal_quat rot;
    hal_vec3 right;
    hal_vec3 dir;
    hal_vec3 vec;
    hal_vec3 turned;
    DAMAGE_MSG damage_msg;
    AI_EVENT_MSG ev;

    chase = &AI->Move.Chase;
    probe = &chase->Probe;
    common = message_GetCommon(AI->Common_MyID);

    if ((message_GetObject(add_craft_GetPlayerID(0))->flags & OBJ_UNTARGETABLE) == 0) {
        chase->Target = add_craft_GetPlayerPos(0)->pos;
        target = add_craft_GetPlayerCommon(0);
        chase_player = true;
    } else {
        target = &chase->Home;
        chase->Target = chase->Home.pos;
        chase_player = false;
    }

    /* the way around obstacles */
    ai_movement_ProbeObstacles(AI, dt);
    sector = ai_movement_ChooseAvoidDir(AI, dt, &avoid_pitch, &avoid_yaw);
    ahead_scale = 0.4f * chase->Caution;
    chase->CurTurnRate = chase->TurnRate;
    if (sector >= DODGE_UP && sector <= DODGE_UP_LEFT) {
        if (chase->Avoiding == 0) {
        start_avoiding:
            chase->Avoiding = 1;
            chase->LastSector = (sbyte)sector;
            chase->Sector = (sbyte)sector;
            chase->SameCount = 1;
            chase->OtherCount = 0;
            chase->AvoidClear = (float)probe->Grid[COL_AHEAD][ROW_LEVEL] * (probe->Length / GRID_SCALE);
            if (chase->AvoidClear < probe->ClearDist) {
                chase->AvoidSpeed = chase->CurSpeed / 3.0f;
            }
            chase->RecheckTime = 0.2f;
            chase->AvoidTime = 0.0f;
            chase->AvoidPitch = avoid_pitch;
            chase->AvoidYaw = avoid_yaw;

            hal_vec_Cross(&right, &common->down, &common->dir);
            hal_quat_SetAxisAngle(&pitch_quat, &right, avoid_pitch);
            hal_quat_SetAxisAngle(&yaw_quat, &common->down, avoid_yaw);
            hal_quat_Multiply(&yaw_quat, &pitch_quat, &rot);
            hal_quat_RotateVector(&rot, &common->dir, &dir);
            chase->AvoidPoint.x = dir.x * chase->CurSpeed * ahead_scale * chase->Caution + common->pos.x;
            chase->AvoidPoint.y = dir.y * chase->CurSpeed * ahead_scale * chase->Caution + common->pos.y;
            chase->AvoidPoint.z = dir.z * chase->CurSpeed * ahead_scale * chase->Caution + common->pos.z;
            chase->Steer = chase->AvoidPoint;
            chase->AvoidLeft = probe->Length / chase->CurSpeed;
        } else {
            chase->AvoidTime += dt;
            clearance = (float)probe->Grid[COL_AHEAD][ROW_LEVEL] * (probe->Length / GRID_SCALE);
            if (sector == chase->Sector) {
                chase->SameCount++;
                chase->RecheckTime -= dt;
                if (chase->RecheckTime <= 0.0f) {
                    chase->RecheckTime = 0.2f;
                    if (clearance > chase->AvoidClear) {
                        ahead_scale = 0.4f * chase->Caution;
                    } else {
                        ahead_scale = 1.0f * chase->Caution;
                        chase->CurTurnRate = 100.0f;
                    }
                    goto start_avoiding;
                }
                chase->OtherCount = 0;
                chase->LastSector = chase->Sector;
            } else if (sector == chase->LastSector) {
                chase->OtherCount += (short)frame_time_Count(dt); /* the original counts each frame, however short */
                if (chase->OtherCount >= 20 || clearance < 1.0f) {
                    goto start_avoiding;
                }
            } else {
                chase->LastSector = (sbyte)sector;
                chase->OtherCount = 1;
            }
        }
    } else {
        if (chase->Avoiding != 0) {
            chase->AvoidLeft -= dt;
            if (chase->AvoidLeft > 0.0f) {
                chase->AvoidPoint.x =
                    common->dir.x * chase->CurSpeed * ahead_scale * chase->Caution + common->pos.x;
                chase->AvoidPoint.y =
                    common->dir.y * chase->CurSpeed * ahead_scale * chase->Caution + common->pos.y;
                chase->AvoidPoint.z =
                    common->dir.z * chase->CurSpeed * ahead_scale * chase->Caution + common->pos.z;
                chase->Steer = chase->AvoidPoint;
            } else {
                chase->Avoiding = 0;
            }
        } else {
            chase->Steer = chase->Target;
        }
        chase->AvoidSpeed = 0.0f;
    }

    /* the way up from the ground: y points down */
    ground_y = hmap_GetHeight(common->pos.x, common->pos.z, &hmap_reserved, NULL);
    if (common->pos.y + 0.5f >= ground_y) {
        chase->Steer.x = common->pos.x;
        chase->Steer.y = ground_y - 10.0f;
        chase->Steer.z = common->pos.z;
        chase->CurTurnRate = 100.0f;
    }

    /* the way back into the area */
    if (chase->AreaKind != AREA_NONE) {
        switch (chase->AreaKind) {
        case AREA_SPHERE:
            dir.x = common->pos.x - chase->AreaPos.x;
            dir.y = common->pos.y - chase->AreaPos.y;
            dir.z = common->pos.z - chase->AreaPos.z;
            area_dist = hal_vec_Length(&dir);
            if (chase->Outside == 1) {
                radius = chase->AreaSize.x - AREA_MARGIN;
                if (radius <= 0.0f) {
                    radius = 0.5f;
                }
                if (area_dist < radius) {
                    chase->Outside = 0;
                } else {
                    chase->Steer = chase->AreaCenter;
                }
            } else if (area_dist >= chase->AreaSize.x) {
                chase->Outside = 1;
                chase->Steer = chase->AreaCenter;
            }
            break;
        case AREA_BOX:
            if (chase->Outside == 1) {
                half_x = chase->AreaSize.x / 2.0f - AREA_MARGIN;
                if (half_x <= 0.0f) {
                    half_x = 0.5f;
                }
                half_y = chase->AreaSize.y / 2.0f - AREA_MARGIN;
                if (half_y <= 0.0f) {
                    half_y = 0.5f;
                }
                half_z = chase->AreaSize.z / 2.0f - AREA_MARGIN;
                if (half_z <= 0.0f) {
                    half_z = 0.5f;
                }
                if (chase->AreaCenter.x - half_x < common->pos.x && chase->AreaCenter.x + half_x > common->pos.x &&
                    chase->AreaCenter.y - half_y < common->pos.y && chase->AreaCenter.y + half_y > common->pos.y &&
                    chase->AreaCenter.z - half_z < common->pos.z && chase->AreaCenter.z + half_z > common->pos.z) {
                    chase->Outside = 0;
                } else {
                    chase->Steer = chase->AreaCenter;
                }
            } else if (common->pos.x < chase->AreaPos.x ||
                       chase->AreaPos.x + chase->AreaSize.x < common->pos.x ||
                       common->pos.y < chase->AreaPos.y ||
                       chase->AreaPos.y + chase->AreaSize.y < common->pos.y ||
                       common->pos.z < chase->AreaPos.z ||
                       chase->AreaPos.z + chase->AreaSize.z < common->pos.z) {
                chase->Outside = 1;
                chase->Steer = chase->AreaCenter;
            }
            break;
        }
    }

    /* the speed that keeps the distance to the player; 0 asks for none */
    vec.x = chase->Target.x - common->pos.x;
    vec.y = chase->Target.y - common->pos.y;
    vec.z = chase->Target.z - common->pos.z;
    if (chase->FollowTime > 0.0f) {
        chase->FollowTime -= dt;
        if (chase->FollowTime < 0.0f) {
            chase->FollowTime = 0.0f;
        }
    }
    if (chase_player) {
        chase->TargetDist = hal_vec_Length(&vec);
        if (hal_vec_Dot(&vec, &common->dir) >= 0.0f) {
            turn_scale = 1.0f;
            follow_dist = probe->Length + 0.1f;
            special_view = viewports[0].cam->num >= 4 || (viewports[0].cam->flags & CAMERA_SPECIAL) != 0;
            if (special_view) {
                if (follow_dist < 3.0f) {
                    follow_dist = 3.0f;
                }
                if (chase->TargetDist <= follow_dist) {
                    chase->FollowSpeed = hal_vec_Length(&target->vel);
                    if (chase->Speed + 1.0f < chase->FollowSpeed) {
                        chase->FollowSpeed = chase->Speed + 1.0f;
                    }
                } else if (chase->TargetDist >= 18.0f) {
                    chase->FollowSpeed = chase->Speed + 1.0f;
                } else {
                    chase->FollowSpeed = 0.0f;
                }
            } else {
                if (chase->FollowTime > 0.0f) {
                    min_dist = 4.0f + chase->Caution;
                } else {
                    min_dist = 3.0f;
                }
                if (follow_dist < min_dist) {
                    follow_dist = min_dist;
                }
                if (chase->TargetDist <= follow_dist) {
                    chase->FollowSpeed = hal_vec_Length(&target->vel);
                    if (chase->FollowTime > 0.0f) {
                        /* note: this is about -12 times the player's speed, and the speed goal below is
                           then its least value, 1, unless an obstacle asks for more */
                        chase->FollowSpeed -= chase->FollowSpeed / 0.075f;
                    } else {
                        chase->FollowTime = 2.0f + chase->Caution;
                    }
                    if (chase->Speed + 1.0f < chase->FollowSpeed) {
                        chase->FollowSpeed = chase->Speed + 1.0f;
                    }
                } else if (chase->TargetDist >= 18.0f) {
                    chase->FollowSpeed = chase->Speed + 1.0f;
                } else if (chase->FollowTime == 0.0f) {
                    chase->FollowSpeed = 0.0f;
                } else {
                    chase->FollowTime = 0.0f;
                }
            }
        } else {
            turn_scale = chase->TurnFactor;
            chase->FollowSpeed = 0.0f;
        }
    } else {
        turn_scale = 1.0f;
        chase->TargetDist = 1e6f;
        chase->FollowSpeed = 0.0f;
    }

    /* ease the speed; a new goal is taken only once the last one is reached */
    if (chase->CurSpeed != chase->SpeedGoal) {
        chase->EaseTime -= dt;
        if (chase->EaseTime > 0.0f) {
            chase->CurSpeed = chase->EaseRate * dt + chase->CurSpeed;
        } else {
            chase->CurSpeed = chase->SpeedGoal;
        }
    } else {
        if (chase->FollowSpeed == 0.0f && chase->AvoidSpeed == 0.0f) {
            speed = 0.0f;
        } else if (chase->FollowSpeed == 0.0f && chase->AvoidSpeed != 0.0f) {
            speed = chase->AvoidSpeed;
        } else if (chase->FollowSpeed != 0.0f && chase->AvoidSpeed == 0.0f) {
            speed = chase->FollowSpeed;
        } else {
            speed = chase->AvoidSpeed > chase->FollowSpeed ? chase->AvoidSpeed : chase->FollowSpeed;
        }
        if (speed != 0.0f) {
            chase->SpeedGoal = speed;
            if (speed < 1.0f) {
                chase->SpeedGoal = 1.0f;
            }
            if (chase->SpeedGoal > chase->CurSpeed) {
                chase->EaseTime = 2.0f * chase->Caution / 2.0f;
            } else {
                chase->EaseTime = 1.0f * chase->Caution / 2.0f;
            }
            chase->EaseRate = (chase->SpeedGoal - chase->CurSpeed) / chase->EaseTime;
        } else if (chase->SpeedGoal != chase->Speed) {
            chase->SpeedGoal = chase->Speed;
            if (chase->SpeedGoal < 1.0f) {
                chase->SpeedGoal = 1.0f;
            }
            if (chase->SpeedGoal > chase->CurSpeed) {
                chase->EaseTime = 2.0f * chase->Caution / 2.0f;
            } else {
                chase->EaseTime = 1.8f * chase->Caution / 2.0f;
            }
            chase->EaseRate = (chase->SpeedGoal - chase->CurSpeed) / chase->EaseTime;
        } else {
            chase->CurSpeed = chase->SpeedGoal;
        }
    }

    /* turn towards the point to steer for */
    vec.x = chase->Steer.x - common->pos.x;
    vec.y = chase->Steer.y - common->pos.y;
    vec.z = chase->Steer.z - common->pos.z;
    steer_dist = hal_vec_Length(&vec);
    if (steer_dist != 0.0f) {
        hal_vec_Normalize(&vec);
        angle = hal_Acos(hal_vec_Dot(&vec, &common->dir)) * DEG_PER_RAD;
        if (angle != 0.0f) {
            if (chase->CurTurnRate * turn_scale * dt < angle) {
                angle = chase->CurTurnRate * turn_scale * dt;
            }
            hal_vec_Cross(&turned, &common->dir, &vec);
            hal_quat_SetAxisAngleNormalized(&rot, &turned, angle);
            hal_quat_RotateVector(&rot, &common->dir, &turned);
            common->dir = turned;
            hal_quat_RotateVector(&rot, &common->down, &turned);
            common->down = turned;
            obj_common_OrthonormalizeSnap(common);
            chase->StraightTime = 0.0f;
            chase->LastDist = steer_dist;
        } else {
            /* straight ahead: where that has lasted over half a second and the point has still got farther
               away, turn by a random angle, at most the turn rate's to either side */
            chase->StraightTime += dt;
            if (steer_dist > chase->LastDist && chase->StraightTime > 0.5f) {
                angle = ((float)(rand() & 0x7f) - 64.0f) / (64.0f / (chase->CurTurnRate * dt));
                if (dt > 0.0f) {
                    /* not in the original: many small random turns add up to less than a few large ones, and this
                       makes up for it. With frames of 1/30 second it changes nothing */
                    angle /= (float)sqrt(frame_time_Frames(dt));
                }
                hal_quat_SetAxisAngle(&rot, &common->down, angle);
                hal_quat_RotateVector(&rot, &common->dir, &turned);
                common->dir = turned;
                hal_quat_RotateVector(&rot, &common->down, &turned);
                common->down = turned;
                obj_common_OrthonormalizeSnap(common);
            }
            chase->LastDist = steer_dist;
        }
    }

    common->vel.x = common->dir.x * chase->CurSpeed;
    common->vel.y = common->dir.y * chase->CurSpeed;
    common->vel.z = common->dir.z * chase->CurSpeed;
    common->pos.x = common->vel.x * dt + common->pos.x;
    common->pos.y = common->vel.y * dt + common->pos.y;
    common->pos.z = common->vel.z * dt + common->pos.z;

    /* roll towards level, unless the AI flies straight up or down */
    vec.x = 0.0f;
    vec.y = 1.0f;
    vec.z = 0.0f;
    hal_vec_Cross(&dir, &common->down, &common->dir);
    hal_vec_Cross(&right, &vec, &common->dir);
    length = hal_vec_Length(&right);
    if (length > 1e-6f) {
        right.x /= length;
        right.y /= length;
        right.z /= length;
        hal_vec_Cross(&vec, &common->dir, &right);
        hal_vec_Normalize(&vec);
        angle = -hal_Asin(hal_vec_Dot(&dir, &vec)) * DEG_PER_RAD;
        if (chase->CurTurnRate * dt < fabs(angle)) {
            angle = chase->CurTurnRate * dt * (angle < 0.0f ? -1.0f : 1.0f);
        }
        hal_quat_SetAxisAngle(&rot, &common->dir, angle);
        hal_quat_RotateVector(&rot, &common->down, &right);
        common->down = right;
    }

    if (ground_y > common->pos.y) {
        if (probe->Grid[COL_AHEAD][ROW_LEVEL] != 0 || chase->HitID == NODE_NIL) {
            return;
        }
        inst = message_GetObject(chase->HitID)->inst;
        if (inst != NULL) {
            /* note: this takes the square of the radius for the radius */
            damage_scale = 3.0f - inst->obj->bound_radius2;
            if (damage_scale > 0.0f) {
                damage_msg.ShotID = NODE_NIL;
                damage_msg.ShooterID = NODE_NIL;
                damage_msg.Weapon = 0;
                damage_msg.Damage = (ushort)(66.666664f * damage_scale);
                damage_msg.Hit = NULL;
                message_Send(chase->HitID, MSG_DAMAGE, &damage_msg);
            }
        }
    }
    ev.Type = AI_EVENT_TAKE_DAMAGE;
    ev.Kind.Damage.ShotID = NODE_NIL;
    ev.Kind.Damage.Damage = DAMAGE_ALL;
    message_Send(AI->Common_MyID, MSG_AI_EVENT, &ev);
}

/* Fills the clearance grid of the chase form's probe record by casting rays from the AI's object; cells
   no ray reaches and no estimate covers stay GRID_CLEAR. dt is not read.
   Unless MOVE_FLAG_NO_GROUND_PROBES is set, three level rays (ahead, and yawed by two thirds of Yaw to the left
   and to the right) are tested against the ground. Where one hits, the cells around it are estimated from
   the ground's slope there; where one does not, a ray pitched down by Pitch is cast below it, and the cells
   around that one are estimated if it hits.
   Unless MOVE_FLAG_NO_OBJECT_PROBES is set, five rays (ahead, up, down, and a third of Yaw to the left and to the
   right) are then tested against the objects, each no farther than its cell already says, and shorten their
   cells. HitID gets the object that the ray ahead hit, or NODE_NIL; it is left alone when the flag is set. */
void __cdecl ai_movement_ProbeObstacles(AI_VARS *AI, float dt)
{
    AI_CHASE *chase;
    AI_PROBE *probe;
    ushort myID;
    obj_common commonCopy;
    obj_common *common;
    hal_matrix objMtx;
    hal_matrix invMtx;
    bool sideReady; /* sideAxis and pitchQuat are set */
    hal_vec3 sideAxis;
    hal_quat pitchQuat;
    hal_quat yawLeft;
    hal_quat yawRight;
    hal_quat rayQuat;
    hal_vec3 rayDir;
    byte rayFlags;
    uchar hitFlags[3];
    ushort hitID;
    float groundDist[3];
    hal_vec3 groundNormal[3];
    float dist;
    int ray;

    chase = &AI->Move.Chase;
    probe = &chase->Probe;
    myID = AI->Common_MyID;
    sideReady = false;
    common = &commonCopy;
    commonCopy = *message_GetCommon(myID);
    obj_common_MakeMatrix(&objMtx, common, 1.0f);
    hal_mtx_Invert(&invMtx, &objMtx);
    memset(probe->Grid, GRID_CLEAR, sizeof(probe->Grid));

    if (!(AI->MoveFlags & MOVE_FLAG_NO_GROUND_PROBES)) {
        rayFlags = PROBE_GROUND;
        dist = ai_ProbeRay(&common->pos, &common->dir, AI->Common_MyID, &hitID, probe->Length, 0.0f,
                           &groundDist[0], &groundNormal[0], rayFlags, &hitFlags[0]);
        probe->Grid[COL_AHEAD][ROW_LEVEL] = (byte)(int)(GRID_SCALE / probe->Length * dist);
        hal_quat_SetAxisAngle(&yawLeft, &common->down, probe->Yaw * -0.6666667f);
        hal_quat_RotateVector(&yawLeft, &common->dir, &rayDir);
        dist = ai_ProbeRay(&common->pos, &rayDir, AI->Common_MyID, &hitID, probe->Length, 0.0f,
                           &groundDist[1], &groundNormal[1], rayFlags, &hitFlags[1]);
        probe->Grid[1][ROW_LEVEL] = (byte)(int)(GRID_SCALE / probe->Length * dist);
        hal_quat_SetAxisAngle(&yawRight, &common->down, probe->Yaw * 0.6666667f);
        hal_quat_RotateVector(&yawRight, &common->dir, &rayDir);
        dist = ai_ProbeRay(&common->pos, &rayDir, AI->Common_MyID, &hitID, probe->Length, 0.0f,
                           &groundDist[2], &groundNormal[2], rayFlags, &hitFlags[2]);
        probe->Grid[5][ROW_LEVEL] = (byte)(int)(GRID_SCALE / probe->Length * dist);

        for (ray = 0; ray < 3; ray++) {
            if (hitFlags[ray] & PROBE_GROUND) {
                hal_mtx_TransformVector(&invMtx, &groundNormal[ray], &groundNormal[ray]);
                ai_movement_SpreadGroundHit(ray, &groundNormal[ray], groundDist[ray], probe);
            } else {
                switch (ray) {
                case 0:
                    if (!sideReady) {
                        sideReady = true;
                        hal_vec_Cross(&sideAxis, &common->down, &common->dir);
                        hal_quat_SetAxisAngle(&pitchQuat, &sideAxis, -probe->Pitch);
                    }
                    hal_quat_RotateVector(&pitchQuat, &common->dir, &rayDir);
                    dist = ai_ProbeRay(&common->pos, &rayDir, AI->Common_MyID, &hitID, probe->Length, 0.0f,
                                       &groundDist[0], &groundNormal[0], rayFlags, &hitFlags[0]);
                    probe->Grid[COL_AHEAD][ROW_DOWN] = (byte)(int)(GRID_SCALE / probe->Length * dist);
                    if (hitFlags[ray] & PROBE_GROUND) {
                        hal_mtx_TransformVector(&invMtx, &groundNormal[ray], &groundNormal[ray]);
                        ai_movement_SpreadLowGroundHit(ray, &groundNormal[ray], groundDist[ray], probe);
                    }
                    break;
                case 1:
                    if (!sideReady) {
                        sideReady = true;
                        hal_vec_Cross(&sideAxis, &common->down, &common->dir);
                        hal_quat_SetAxisAngle(&pitchQuat, &sideAxis, -probe->Pitch);
                    }
                    hal_quat_Multiply(&yawLeft, &pitchQuat, &rayQuat);
                    hal_quat_RotateVector(&rayQuat, &common->dir, &rayDir);
                    dist = ai_ProbeRay(&common->pos, &rayDir, AI->Common_MyID, &hitID, probe->Length, 0.0f,
                                       &groundDist[1], &groundNormal[1], rayFlags, &hitFlags[1]);
                    probe->Grid[1][ROW_DOWN] = (byte)(int)(GRID_SCALE / probe->Length * dist);
                    if (hitFlags[ray] & PROBE_GROUND) {
                        hal_mtx_TransformVector(&invMtx, &groundNormal[ray], &groundNormal[ray]);
                        ai_movement_SpreadLowGroundHit(ray, &groundNormal[ray], groundDist[ray], probe);
                    }
                    break;
                case 2:
                    if (!sideReady) {
                        sideReady = true;
                        hal_vec_Cross(&sideAxis, &common->down, &common->dir);
                        hal_quat_SetAxisAngle(&pitchQuat, &sideAxis, -probe->Pitch);
                    }
                    hal_quat_Multiply(&yawRight, &pitchQuat, &rayQuat);
                    hal_quat_RotateVector(&rayQuat, &common->dir, &rayDir);
                    dist = ai_ProbeRay(&common->pos, &rayDir, AI->Common_MyID, &hitID, probe->Length, 0.0f,
                                       &groundDist[2], &groundNormal[2], rayFlags, &hitFlags[2]);
                    probe->Grid[5][ROW_DOWN] = (byte)(int)(GRID_SCALE / probe->Length * dist);
                    if (hitFlags[ray] & PROBE_GROUND) {
                        hal_mtx_TransformVector(&invMtx, &groundNormal[ray], &groundNormal[ray]);
                        ai_movement_SpreadLowGroundHit(ray, &groundNormal[ray], groundDist[ray], probe);
                    }
                    break;
                }
            }
        }
    }

    if (!(AI->MoveFlags & MOVE_FLAG_NO_OBJECT_PROBES)) {
        if (!sideReady) {
            hal_vec_Cross(&sideAxis, &common->down, &common->dir);
        }
        dist = ai_ProbeRay(&common->pos, &common->dir, AI->Common_MyID, &hitID,
                           probe->Length / GRID_SCALE * probe->Grid[COL_AHEAD][ROW_LEVEL], 0.0f,
                           NULL, NULL, PROBE_OBJECTS, &hitFlags[0]);
        if (hitFlags[0] & PROBE_OBJECTS) {
            probe->Grid[COL_AHEAD][ROW_LEVEL] = (byte)(int)(GRID_SCALE / probe->Length * dist);
            chase->HitID = hitID;
        } else {
            chase->HitID = NODE_NIL;
        }

        hal_quat_SetAxisAngle(&rayQuat, &sideAxis, probe->Pitch);
        hal_quat_RotateVector(&rayQuat, &common->dir, &rayDir);
        dist = ai_ProbeRay(&common->pos, &rayDir, AI->Common_MyID, &hitID,
                           probe->Length / GRID_SCALE * probe->Grid[COL_AHEAD][ROW_UP], 0.0f,
                           NULL, NULL, PROBE_OBJECTS, &hitFlags[0]);
        if (hitFlags[0] & PROBE_OBJECTS) {
            probe->Grid[COL_AHEAD][ROW_UP] = (byte)(int)(GRID_SCALE / probe->Length * dist);
        }

        hal_quat_SetAxisAngle(&rayQuat, &sideAxis, -probe->Pitch);
        hal_quat_RotateVector(&rayQuat, &common->dir, &rayDir);
        dist = ai_ProbeRay(&common->pos, &rayDir, AI->Common_MyID, &hitID,
                           probe->Length / GRID_SCALE * probe->Grid[COL_AHEAD][ROW_DOWN], 0.0f,
                           NULL, NULL, PROBE_OBJECTS, &hitFlags[0]);
        if (hitFlags[0] & PROBE_OBJECTS) {
            probe->Grid[COL_AHEAD][ROW_DOWN] = (byte)(int)(GRID_SCALE / probe->Length * dist);
        }

        hal_quat_SetAxisAngle(&rayQuat, &common->down, probe->Yaw * -0.33333334f);
        hal_quat_RotateVector(&rayQuat, &common->dir, &rayDir);
        dist = ai_ProbeRay(&common->pos, &rayDir, AI->Common_MyID, &hitID,
                           probe->Length / GRID_SCALE * probe->Grid[2][ROW_LEVEL], 0.0f,
                           NULL, NULL, PROBE_OBJECTS, &hitFlags[0]);
        if (hitFlags[0] & PROBE_OBJECTS) {
            probe->Grid[2][ROW_LEVEL] = (byte)(int)(GRID_SCALE / probe->Length * dist);
        }

        hal_quat_SetAxisAngle(&rayQuat, &common->down, probe->Yaw * 0.33333334f);
        hal_quat_RotateVector(&rayQuat, &common->dir, &rayDir);
        dist = ai_ProbeRay(&common->pos, &rayDir, AI->Common_MyID, &hitID,
                           probe->Length / GRID_SCALE * probe->Grid[4][ROW_LEVEL], 0.0f,
                           NULL, NULL, PROBE_OBJECTS, &hitFlags[0]);
        if (hitFlags[0] & PROBE_OBJECTS) {
            probe->Grid[4][ROW_LEVEL] = (byte)(int)(GRID_SCALE / probe->Length * dist);
        }
    }
}

/* Estimates the grid cells around a level ray that hit the ground at dist, and writes them.
   ray: 0 the ray ahead, 1 the left one (column 1), 2 the right one (column 5); nothing is written for
   another. normal is the ground's unit normal at the hit in the object's frame (x right, y down, z ahead),
   pointing into the ground as hmap_GetHeightSmooth gives it, so that z is positive where the ground rises
   ahead and x where it rises to the right. dist must not be 0.
   The steeper the ground rises, the closer the distances above and below the ray are to dist; on level
   ground they are twice dist and 0. The columns beside the ray get more or less than dist by the slope to
   the side. A level cell between two rays gets the mean of the two rays' cells instead where the other
   ray's is not GRID_CLEAR, and for the rays 1 and 2 an upper or a lower one where it is set already.
   note: the distances to the left and the right are not limited to 0 and length, so a cell can wrap. */
void __cdecl ai_movement_SpreadGroundHit(int ray, hal_vec3 *normal, float dist, AI_PROBE *probe)
{
    float length;
    float scale;
    float angle;
    float slope; /* an angle's part of a right angle */
    float highDist;
    float lowDist;
    float leftDist;
    float rightDist;
    float highLeftDist;
    float highRightDist;
    float lowLeftDist;
    float lowRightDist;

    length = probe->Length;
    scale = GRID_SCALE / length;

    angle = hal_Asin(normal->z);
    slope = angle / HALF_PI;
    highDist = (1.0f - slope) * dist + dist;
    if (highDist < 0.0f) {
        highDist = 0.0f;
    }
    if (highDist > length) {
        highDist = length;
    }
    lowDist = dist - (1.0f - slope) * dist;
    if (lowDist < 0.0f) {
        lowDist = 0.0f;
    }
    if (lowDist > length) {
        lowDist = length;
    }

    angle = hal_Asin(normal->x);
    slope = angle / HALF_PI;
    leftDist = (length - dist) * slope + dist;
    rightDist = dist - (length - dist) * slope;

    switch (ray) {
    case 0:
        probe->Grid[COL_AHEAD][ROW_UP] = (byte)(int)(highDist * scale);
        probe->Grid[COL_AHEAD][ROW_DOWN] = (byte)(int)(lowDist * scale);
        if (probe->Grid[1][ROW_LEVEL] == GRID_CLEAR) {
            probe->Grid[2][ROW_LEVEL] = (byte)(int)(leftDist * scale);
        } else {
            probe->Grid[2][ROW_LEVEL] = (byte)(int)(((float)probe->Grid[1][ROW_LEVEL]
                                                         + (float)probe->Grid[COL_AHEAD][ROW_LEVEL]) / 2.0f);
        }
        if (probe->Grid[5][ROW_LEVEL] == GRID_CLEAR) {
            probe->Grid[4][ROW_LEVEL] = (byte)(int)(rightDist * scale);
        } else {
            probe->Grid[4][ROW_LEVEL] = (byte)(int)(((float)probe->Grid[5][ROW_LEVEL]
                                                         + (float)probe->Grid[COL_AHEAD][ROW_LEVEL]) / 2.0f);
        }
        highLeftDist = leftDist / dist * highDist;
        if (highLeftDist > length) {
            highLeftDist = length;
        }
        probe->Grid[2][ROW_UP] = (byte)(int)(highLeftDist * scale);
        highRightDist = rightDist / dist * highDist;
        if (highRightDist > length) {
            highRightDist = length;
        }
        probe->Grid[4][ROW_UP] = (byte)(int)(highRightDist * scale);
        lowLeftDist = leftDist / dist * lowDist;
        if (lowLeftDist > length) {
            lowLeftDist = length;
        }
        probe->Grid[2][ROW_DOWN] = (byte)(int)(lowLeftDist * scale);
        lowRightDist = rightDist / dist * lowDist;
        if (lowRightDist > length) {
            lowRightDist = length;
        }
        probe->Grid[4][ROW_DOWN] = (byte)(int)(lowRightDist * scale);
        break;
    case 1:
        probe->Grid[1][ROW_UP] = (byte)(int)(highDist * scale);
        probe->Grid[1][ROW_DOWN] = (byte)(int)(lowDist * scale);
        if (probe->Grid[COL_AHEAD][ROW_LEVEL] == GRID_CLEAR) {
            probe->Grid[2][ROW_LEVEL] = (byte)(int)(rightDist * scale);
        } else {
            probe->Grid[2][ROW_LEVEL] = (byte)(int)(((float)probe->Grid[COL_AHEAD][ROW_LEVEL]
                                                         + (float)probe->Grid[1][ROW_LEVEL]) / 2.0f);
        }
        probe->Grid[0][ROW_LEVEL] = (byte)(int)(leftDist * scale);
        if (probe->Grid[2][ROW_UP] == GRID_CLEAR) {
            highRightDist = rightDist / dist * highDist;
            if (highRightDist > length) {
                highRightDist = length;
            }
            probe->Grid[2][ROW_UP] = (byte)(int)(highRightDist * scale);
        } else {
            probe->Grid[2][ROW_UP] = (byte)(int)(((float)probe->Grid[1][ROW_UP]
                                                         + (float)probe->Grid[COL_AHEAD][ROW_UP]) / 2.0f);
        }
        if (probe->Grid[2][ROW_DOWN] == GRID_CLEAR) {
            lowRightDist = rightDist / dist * lowDist;
            if (lowRightDist > length) {
                lowRightDist = length;
            }
            probe->Grid[2][ROW_DOWN] = (byte)(int)(lowRightDist * scale);
        } else {
            probe->Grid[2][ROW_DOWN] = (byte)(int)(((float)probe->Grid[1][ROW_DOWN]
                                                         + (float)probe->Grid[COL_AHEAD][ROW_DOWN]) / 2.0f);
        }
        highLeftDist = leftDist / dist * highDist;
        if (highLeftDist > length) {
            highLeftDist = length;
        }
        probe->Grid[0][ROW_UP] = (byte)(int)(highLeftDist * scale);
        lowLeftDist = leftDist / dist * lowDist;
        if (lowLeftDist > length) {
            lowLeftDist = length;
        }
        probe->Grid[0][ROW_DOWN] = (byte)(int)(lowLeftDist * scale);
        break;
    case 2:
        probe->Grid[5][ROW_UP] = (byte)(int)(highDist * scale);
        probe->Grid[5][ROW_DOWN] = (byte)(int)(lowDist * scale);
        if (probe->Grid[COL_AHEAD][ROW_LEVEL] == GRID_CLEAR) {
            probe->Grid[4][ROW_LEVEL] = (byte)(int)(leftDist * scale);
        } else {
            probe->Grid[4][ROW_LEVEL] = (byte)(int)(((float)probe->Grid[COL_AHEAD][ROW_LEVEL]
                                                         + (float)probe->Grid[5][ROW_LEVEL]) / 2.0f);
        }
        probe->Grid[6][ROW_LEVEL] = (byte)(int)(rightDist * scale);
        if (probe->Grid[4][ROW_UP] == GRID_CLEAR) {
            highLeftDist = leftDist / dist * highDist;
            if (highLeftDist > length) {
                highLeftDist = length;
            }
            probe->Grid[4][ROW_UP] = (byte)(int)(highLeftDist * scale);
        } else {
            probe->Grid[4][ROW_UP] = (byte)(int)(((float)probe->Grid[5][ROW_UP]
                                                         + (float)probe->Grid[COL_AHEAD][ROW_UP]) / 2.0f);
        }
        if (probe->Grid[4][ROW_DOWN] == GRID_CLEAR) {
            lowLeftDist = leftDist / dist * lowDist;
            if (lowLeftDist > length) {
                lowLeftDist = length;
            }
            probe->Grid[4][ROW_DOWN] = (byte)(int)(lowLeftDist * scale);
        } else {
            probe->Grid[4][ROW_DOWN] = (byte)(int)(((float)probe->Grid[5][ROW_DOWN]
                                                         + (float)probe->Grid[COL_AHEAD][ROW_DOWN]) / 2.0f);
        }
        highRightDist = rightDist / dist * highDist;
        if (highRightDist > length) {
            highRightDist = length;
        }
        probe->Grid[6][ROW_UP] = (byte)(int)(highRightDist * scale);
        lowRightDist = rightDist / dist * lowDist;
        if (lowRightDist > length) {
            lowRightDist = length;
        }
        probe->Grid[6][ROW_DOWN] = (byte)(int)(lowRightDist * scale);
        break;
    }
}

/* Does what ai_movement_SpreadGroundHit does, with the same ray, normal and dist, for a ray pitched down:
   writes the level cell above the ray, and the level and the lower cells of the columns beside it. The
   ray's own cell is the caller's to write. The mean of two columns is taken for the rays 1 and 2 only, and
   for both cells of the column between that ray and the middle at once, where the level cell straight ahead
   is not GRID_CLEAR.
   note: the distances to the left and the right are not limited to 0 and length, so a cell can wrap. */
void __cdecl ai_movement_SpreadLowGroundHit(int ray, hal_vec3 *normal, float dist, AI_PROBE *probe)
{
    float length;
    float scale;
    float angle;
    float slope; /* an angle's part of a right angle */
    float highDist;
    float leftDist;
    float rightDist;
    float highLeftDist;
    float highRightDist;
    float lowDist; /* note: worked out and limited, but not used */

    length = probe->Length;
    scale = GRID_SCALE / length;

    angle = hal_Asin(normal->z);
    slope = angle / HALF_PI;
    highDist = (1.0f - slope) * dist + dist;
    if (highDist < 0.0f) {
        highDist = 0.0f;
    }
    if (highDist > length) {
        highDist = length;
    }
    lowDist = dist - (1.0f - slope) * dist;
    if (lowDist < 0.0f) {
        lowDist = 0.0f;
    }
    if (lowDist > length) {
        lowDist = length;
    }

    angle = hal_Asin(normal->x);
    slope = angle / HALF_PI;
    leftDist = (length - dist) * slope + dist;
    rightDist = dist - (length - dist) * slope;

    switch (ray) {
    case 0:
        probe->Grid[COL_AHEAD][ROW_LEVEL] = (byte)(int)(highDist * scale);
        probe->Grid[2][ROW_DOWN] = (byte)(int)(leftDist * scale);
        probe->Grid[4][ROW_DOWN] = (byte)(int)(rightDist * scale);
        highLeftDist = leftDist / dist * highDist;
        if (highLeftDist > length) {
            highLeftDist = length;
        }
        probe->Grid[2][ROW_LEVEL] = (byte)(int)(highLeftDist * scale);
        highRightDist = rightDist / dist * highDist;
        if (highRightDist > length) {
            highRightDist = length;
        }
        probe->Grid[4][ROW_LEVEL] = (byte)(int)(highRightDist * scale);
        break;
    case 1:
        probe->Grid[1][ROW_LEVEL] = (byte)(int)(highDist * scale);
        if (probe->Grid[COL_AHEAD][ROW_LEVEL] == GRID_CLEAR) {
            probe->Grid[2][ROW_DOWN] = (byte)(int)(rightDist * scale);
            highRightDist = rightDist / dist * highDist;
            if (highRightDist > length) {
                highRightDist = length;
            }
            probe->Grid[2][ROW_LEVEL] = (byte)(int)(highRightDist * scale);
        } else {
            probe->Grid[2][ROW_LEVEL] = (byte)(int)(((float)probe->Grid[COL_AHEAD][ROW_LEVEL]
                                                         + (float)probe->Grid[1][ROW_LEVEL]) / 2.0f);
            probe->Grid[2][ROW_DOWN] = (byte)(int)(((float)probe->Grid[COL_AHEAD][ROW_DOWN]
                                                         + (float)probe->Grid[1][ROW_DOWN]) / 2.0f);
        }
        probe->Grid[0][ROW_DOWN] = (byte)(int)(leftDist * scale);
        highLeftDist = leftDist / dist * highDist;
        if (highLeftDist > length) {
            highLeftDist = length;
        }
        probe->Grid[0][ROW_LEVEL] = (byte)(int)(highLeftDist * scale);
        break;
    case 2:
        probe->Grid[5][ROW_LEVEL] = (byte)(int)(highDist * scale);
        if (probe->Grid[COL_AHEAD][ROW_LEVEL] == GRID_CLEAR) {
            probe->Grid[4][ROW_DOWN] = (byte)(int)(leftDist * scale);
            highLeftDist = leftDist / dist * highDist;
            if (highLeftDist > length) {
                highLeftDist = length;
            }
            probe->Grid[4][ROW_LEVEL] = (byte)(int)(highLeftDist * scale);
        } else {
            probe->Grid[4][ROW_LEVEL] = (byte)(int)(((float)probe->Grid[COL_AHEAD][ROW_LEVEL]
                                                         + (float)probe->Grid[5][ROW_LEVEL]) / 2.0f);
            probe->Grid[4][ROW_DOWN] = (byte)(int)(((float)probe->Grid[COL_AHEAD][ROW_DOWN]
                                                         + (float)probe->Grid[5][ROW_DOWN]) / 2.0f);
        }
        probe->Grid[6][ROW_DOWN] = (byte)(int)(rightDist * scale);
        highRightDist = rightDist / dist * highDist;
        if (highRightDist > length) {
            highRightDist = length;
        }
        probe->Grid[6][ROW_LEVEL] = (byte)(int)(highRightDist * scale);
        break;
    }
}

/* Picks the direction to dodge in from the probe record's grid, which ai_movement_ProbeObstacles filled.
   Returns DODGE_NONE, with both angles 0, while the cell straight ahead is GRID_CLEAR or its distance is
   ClearDist or more.
   Otherwise *AvoidPitch gets Pitch, 0 or -Pitch (up, level, down) and *AvoidYaw a multiple of a third of Yaw
   (positive to the right), both in degrees, and the result is their direction, one of DODGE_*; it is
   DODGE_NONE here too when both came out 0.
   On each side and in each row it looks for the column nearest to the middle that is clear for more than
   ClearDist, and for the farthest one. If the level or the upper row has a clear column, the farthest of
   the clear ones so found is taken; else the farthest cell of these two rows, and, if that is short of
   ClearDist, one of the lower row that is farther, a clear one first. rand() decides most ties. dt is not read. */
int __cdecl ai_movement_ChooseAvoidDir(AI_VARS *AI, float dt, float *AvoidPitch, float *AvoidYaw)
{
    AI_CHASE *chase;
    AI_PROBE *probe;
    float pitch;
    float yaw;
    int dodgeDir;
    int bestCol;
    int pitchDir; /* 1 up, 0 level, -1 down */
    float bestDist;
    float aheadDist;
    float dist;
    int col;
    int row;
    /* by row, for the columns left and right of the middle: the first clear one from the middle, -1 for none,
       and the farthest one, which is the middle itself where none is farther than that */
    int leftClearCol[NUM_ROWS];
    int rightClearCol[NUM_ROWS];
    float leftClearDist[NUM_ROWS];
    float rightClearDist[NUM_ROWS];
    int leftBestCol[NUM_ROWS];
    int rightBestCol[NUM_ROWS];
    float leftBestDist[NUM_ROWS];
    float rightBestDist[NUM_ROWS];

    bestCol = 0;
    pitchDir = 0;
    chase = &AI->Move.Chase;
    probe = &chase->Probe;
    pitch = 0.0f;
    yaw = 0.0f;
    dodgeDir = DODGE_NONE;
    if (probe->Grid[COL_AHEAD][ROW_LEVEL] != GRID_CLEAR
        && (aheadDist = probe->Grid[COL_AHEAD][ROW_LEVEL] / GRID_SCALE * probe->Length) < probe->ClearDist) {
        for (row = 0; row < NUM_ROWS; row++) {
            rightBestCol[row] = COL_AHEAD;
            leftBestCol[row] = COL_AHEAD;
            rightClearCol[row] = -1;
            leftClearCol[row] = -1;
        }
        leftBestDist[ROW_LEVEL] = rightBestDist[ROW_LEVEL] = leftClearDist[ROW_LEVEL] = rightClearDist[ROW_LEVEL] =
            aheadDist;
        leftBestDist[ROW_UP] = rightBestDist[ROW_UP] = leftClearDist[ROW_UP] = rightClearDist[ROW_UP] =
            probe->Grid[COL_AHEAD][ROW_UP] / GRID_SCALE * probe->Length;
        leftBestDist[ROW_DOWN] = rightBestDist[ROW_DOWN] = leftClearDist[ROW_DOWN] = rightClearDist[ROW_DOWN] =
            probe->Grid[COL_AHEAD][ROW_DOWN] / GRID_SCALE * probe->Length;

        /* from the middle outwards, col on the left and its mirror image on the right */
        for (col = COL_AHEAD - 1; col >= 0; col--) {
            for (row = 0; row < NUM_ROWS; row++) {
                dist = probe->Grid[col][row] / GRID_SCALE * probe->Length;
                if (dist > probe->ClearDist && leftClearCol[row] == -1) {
                    leftClearCol[row] = col;
                    leftClearDist[row] = dist;
                }
                if (dist > leftBestDist[row]) {
                    leftBestDist[row] = dist;
                    leftBestCol[row] = col;
                }
                dist = probe->Grid[COL_LAST - col][row] / GRID_SCALE * probe->Length;
                if (dist > probe->ClearDist && rightClearCol[row] == -1) {
                    rightClearCol[row] = COL_LAST - col;
                    rightClearDist[row] = dist;
                }
                if (dist > rightBestDist[row]) {
                    rightBestDist[row] = dist;
                    rightBestCol[row] = COL_LAST - col;
                }
            }
        }

        if (leftClearCol[ROW_LEVEL] != -1 || rightClearCol[ROW_LEVEL] != -1 || leftClearCol[ROW_UP] != -1
            || rightClearCol[ROW_UP] != -1) {
            bestDist = -1.0f;
            if (leftClearCol[ROW_LEVEL] != -1 && leftClearDist[ROW_LEVEL] > bestDist) {
                bestCol = leftClearCol[ROW_LEVEL];
                bestDist = leftClearDist[ROW_LEVEL];
                pitchDir = 0;
            }
            if (rightClearCol[ROW_LEVEL] != -1
                && (rightClearDist[ROW_LEVEL] > bestDist
                    || (rightClearDist[ROW_LEVEL] == bestDist && (rand() & 1)))) {
                bestCol = rightClearCol[ROW_LEVEL];
                bestDist = rightClearDist[ROW_LEVEL];
                pitchDir = 0;
            }
            if (leftClearCol[ROW_UP] != -1
                && (leftClearDist[ROW_UP] > bestDist
                    || (leftClearDist[ROW_UP] == bestDist && (rand() & 1)))) {
                bestCol = leftClearCol[ROW_UP];
                bestDist = leftClearDist[ROW_UP];
                pitchDir = 1;
            }
            if (rightClearCol[ROW_UP] != -1
                && (rightClearDist[ROW_UP] > bestDist
                    || (rightClearDist[ROW_UP] == bestDist && (rand() & 1)))) {
                bestCol = rightClearCol[ROW_UP];
                bestDist = rightClearDist[ROW_UP];
                pitchDir = 1;
            }
        } else {
            bestDist = -1.0f;
            if (leftBestDist[ROW_LEVEL] > bestDist) {
                bestCol = leftBestCol[ROW_LEVEL];
                bestDist = leftBestDist[ROW_LEVEL];
                pitchDir = 0;
            }
            if (rightBestDist[ROW_LEVEL] > bestDist || (rightBestDist[ROW_LEVEL] == bestDist && (rand() & 1))) {
                bestCol = rightBestCol[ROW_LEVEL];
                bestDist = rightBestDist[ROW_LEVEL];
                pitchDir = 0;
            }
            if (leftBestDist[ROW_UP] > bestDist || (leftBestDist[ROW_UP] == bestDist && (rand() & 1))) {
                bestCol = leftBestCol[ROW_UP];
                bestDist = leftBestDist[ROW_UP];
                pitchDir = 1;
            }
            if (rightBestDist[ROW_UP] > bestDist || (rightBestDist[ROW_UP] == bestDist && (rand() & 1))) {
                bestCol = rightBestCol[ROW_UP];
                bestDist = rightBestDist[ROW_UP];
                pitchDir = 1;
            }
            if (bestDist < probe->ClearDist) {
                if (leftClearCol[ROW_DOWN] != -1 && leftClearDist[ROW_DOWN] > bestDist) {
                    bestCol = leftClearCol[ROW_DOWN];
                    bestDist = leftClearDist[ROW_DOWN];
                    pitchDir = -1;
                }
                if (rightClearCol[ROW_DOWN] != -1
                    && (rightClearDist[ROW_DOWN] > bestDist
                        || (rightClearDist[ROW_DOWN] == bestDist && (rand() & 1)))) {
                    bestCol = rightClearCol[ROW_DOWN];
                    bestDist = rightClearDist[ROW_DOWN];
                    pitchDir = -1;
                }
                if (bestDist < probe->ClearDist) {
                    if (leftBestDist[ROW_DOWN] > bestDist || (leftBestDist[ROW_DOWN] == bestDist && (rand() & 1))) {
                        bestCol = leftBestCol[ROW_DOWN];
                        bestDist = leftBestDist[ROW_DOWN];
                        pitchDir = -1;
                    }
                    if (rightBestDist[ROW_DOWN] > bestDist || (rightBestDist[ROW_DOWN] == bestDist && (rand() & 1))) {
                        bestCol = rightBestCol[ROW_DOWN];
                        bestDist = rightBestDist[ROW_DOWN];
                        pitchDir = -1;
                    }
                }
            }
        }

        yaw = probe->Yaw / 3.0f * (bestCol - COL_AHEAD);
        pitch = pitchDir * probe->Pitch;
        if (pitch == 0.0f) {
            if (yaw == 0.0f) {
                dodgeDir = DODGE_NONE;
            } else if (yaw < 0.0f) {
                dodgeDir = DODGE_LEFT;
            } else {
                dodgeDir = DODGE_RIGHT;
            }
        } else if (pitch > 0.0f) {
            if (yaw == 0.0f) {
                dodgeDir = DODGE_UP;
            } else if (yaw < 0.0f) {
                dodgeDir = DODGE_UP_LEFT;
            } else {
                dodgeDir = DODGE_UP_RIGHT;
            }
        } else {
            if (yaw == 0.0f) {
                dodgeDir = DODGE_DOWN;
            } else if (yaw < 0.0f) {
                dodgeDir = DODGE_DOWN_LEFT;
            } else {
                dodgeDir = DODGE_DOWN_RIGHT;
            }
        }
    }
    *AvoidPitch = pitch;
    *AvoidYaw = yaw;
    return dodgeDir;
}

/* Tests the way the AI's object goes in dt seconds against the objects of GROUP_HIT_TARGETS, itself left out.
   Returns false when none is on it. Else it sends the first one found MSG_COLLISION with the AI's object id,
   and, unless damage is 0, MSG_DAMAGE with that damage, weapon type 7 and no shot, shooter or hit, and
   returns true. The AI's object must have a placement. */
bool __cdecl ai_movement_CheckCollision(AI_VARS *AI, float dt, int damage)
{
    bool collided;
    ushort hitID;
    COLLISION_MSG collisionMsg;
    DAMAGE_MSG damageMsg;

    collided = false;
    hitID = weapons_FindFirstHit(message_GetCommon(AI->Common_MyID), AI->Common_MyID, dt, NODE_NIL,
                                 group_ids[GROUP_HIT_TARGETS], NULL);
    if (hitID != NODE_NIL) {
        collisionMsg.ObjectID = AI->Common_MyID; /* note: Handled is not set */
        message_Send(hitID, MSG_COLLISION, &collisionMsg);
        if (damage != 0) {
            damageMsg.ShotID = NODE_NIL;
            damageMsg.ShooterID = NODE_NIL;
            damageMsg.Weapon = 7;
            damageMsg.Damage = (ushort)damage;
            damageMsg.Hit = NULL;
            message_Send(hitID, MSG_DAMAGE, &damageMsg);
        }
        collided = true;
    }
    return collided;
}
