#include "rs3d_decls.h"

/* ai.c: what the computer-controlled objects of a level have in common, but for their movement: health,
   side, target and guns. An object type's handler sets these up in its AI_VARS record and then calls in here
   to take damage, to look for a target, to time its bursts and to aim and fire its shots. As a rule a target
   is looked for once a second, by class and in a view cone whose range is measured on the x-z plane; a
   second cone, for firing, and the test for a clear line of fire say whether a gun may shoot at it. The
   objects that chase the player find what is in their way with the ray search here (ai_ProbeRay, called by
   ai_movement.c). When an object is removed, its level record is given back here. */

#ifndef NODE_NIL
#define NODE_NIL 0xffff
#endif
#ifndef L3D_MAX_HEALTH_UNSET
#define L3D_MAX_HEALTH_UNSET (-0x7fffffff - 1)
#endif

#ifndef DEG_PER_RAD
#define DEG_PER_RAD 57.29578f
#endif
#ifndef DEG_TO_RAD
#define DEG_TO_RAD 0.017453292f
#endif

#ifndef NUM_VIEWPORTS
#define NUM_VIEWPORTS 1
#endif

/* ends a name in a list of names */
#ifndef NAME_SEPARATOR
#define NAME_SEPARATOR '|'
#endif

/* AI_VARS.Side */
#ifndef SIDE_FRIENDLY
#define SIDE_FRIENDLY 0
#endif
#ifndef SIDE_ENEMY
#define SIDE_ENEMY 1
#endif

/* message_obj.flags: 3 - the object's side, in two bits */
#ifndef OBJ_SIDE_MASK
#define OBJ_SIDE_MASK 0xc0
#endif
#ifndef OBJ_SIDE_SHIFT
#define OBJ_SIDE_SHIFT 6
#endif

/* message_obj.flags: no AI takes the object as its target */
#ifndef OBJ_UNTARGETABLE
#define OBJ_UNTARGETABLE 0x10
#endif

/* Indexes into group_ids. An object of SIDE_ENEMY is in an ENEMY group, one of any other side in a
   FRIENDLY one, but for a few kinds that are in an ENEMY one whatever their side, as a World
   Devastator (GROUP_ENEMY_FLYERS) and a shield (GROUP_ENEMY_BUILDINGS). The VEHICLES groups hold
   radar dishes and power generators too, and a flyer or a building whose side changed in the game.
   The CLASS5 groups hold the objects whose level record sets Class5Target. */
#ifndef GROUP_FRIENDLY_FLYERS
#define GROUP_FRIENDLY_FLYERS 0
#endif
#ifndef GROUP_PLAYER
#define GROUP_PLAYER 1
#endif
#ifndef GROUP_ENEMY_FLYERS
#define GROUP_ENEMY_FLYERS 5
#endif
#ifndef GROUP_ENEMY_BUILDINGS
#define GROUP_ENEMY_BUILDINGS 6
#endif
#ifndef GROUP_ENEMY_VEHICLES
#define GROUP_ENEMY_VEHICLES 7
#endif
#ifndef GROUP_FRIENDLY_BUILDINGS
#define GROUP_FRIENDLY_BUILDINGS 8
#endif
#ifndef GROUP_FRIENDLY_VEHICLES
#define GROUP_FRIENDLY_VEHICLES 9
#endif
#ifndef GROUP_FRIENDLY_CLASS5
#define GROUP_FRIENDLY_CLASS5 12
#endif
#ifndef GROUP_ENEMY_CLASS5
#define GROUP_ENEMY_CLASS5 13
#endif

/* What an AI looks for: the classes of ai_UpdateTarget and AI_TARGET. */
#ifndef TARGET_CLASS_PLAYER
#define TARGET_CLASS_PLAYER 0
#endif
#ifndef TARGET_CLASS_VEHICLES
#define TARGET_CLASS_VEHICLES 1
#endif
#ifndef TARGET_CLASS_FLYERS
#define TARGET_CLASS_FLYERS 2
#endif
#ifndef TARGET_CLASS_BUILDINGS
#define TARGET_CLASS_BUILDINGS 3
#endif
#ifndef TARGET_CLASS_ALL
#define TARGET_CLASS_ALL 4
#endif
#ifndef TARGET_CLASS_CLASS5
#define TARGET_CLASS_CLASS5 5
#endif
#ifndef TARGET_CLASS_NONE
#define TARGET_CLASS_NONE 6
#endif

/* the first four again, objects of side 0 only */
#ifndef TARGET_CLASS_PLAYER_SIDE0
#define TARGET_CLASS_PLAYER_SIDE0 7
#endif
#ifndef TARGET_CLASS_VEHICLES_SIDE0
#define TARGET_CLASS_VEHICLES_SIDE0 8
#endif
#ifndef TARGET_CLASS_FLYERS_SIDE0
#define TARGET_CLASS_FLYERS_SIDE0 9
#endif
#ifndef TARGET_CLASS_BUILDINGS_SIDE0
#define TARGET_CLASS_BUILDINGS_SIDE0 10
#endif

/* message_obj.flags */
#ifndef OBJ_NO_AUTO_AIM
#define OBJ_NO_AUTO_AIM 0x100 /* the searches for a target of auto-aiming guns and missiles pass the object over */
#endif

/* indexes into group_ids */
#ifndef GROUP_HIT_TARGETS
#define GROUP_HIT_TARGETS 14
#endif
#ifndef GROUP_LIST_END
#define GROUP_LIST_END 0xff /* ends a list of such indexes */
#endif

#ifndef MSG_WEAPON_SET
#define MSG_WEAPON_SET 10 /* to a shot; data: MISSILE_MSG */
#endif
#ifndef WEAPON_SET_RANGE
#define WEAPON_SET_RANGE 2
#endif

/* AI_GUN keeps Range and ShotSpeed in hundredths, and Spread as 127ths of the largest spread */
#ifndef GUN_UNITS
#define GUN_UNITS 100.0f
#endif
#ifndef GUN_MAX_SPREAD
#define GUN_MAX_SPREAD 45.0f /* degrees */
#endif

#ifndef MAX_RAY_HITS
#define MAX_RAY_HITS 8 /* AI_RAY_QUERY.HitIDs, HitTs */
#endif
#ifndef MAX_CONE_TARGETS
#define MAX_CONE_TARGETS 32 /* AI_CONE_QUERY.IDs */
#endif

/* ai_ProbeRay: what to test (flags), and what was hit (hitFlags) */
#ifndef PROBE_GROUND
#define PROBE_GROUND 0x1
#endif
#ifndef PROBE_OBJECTS
#define PROBE_OBJECTS 0x2
#endif

/* Sets up an AI's health from health, a table with an entry for each difficulty, and returns the
   entry of the current one. The AI of an object placed in the level keeps the pointer, so damage
   changes the table itself; its maximum is the level record's MaxHealth, which the first call for
   the record sets from the table. The AI of a generated object gets a copy of the value, and
   l3dParam (an l3d_object) is not read; the guns and the shield generator of a World Devastator are
   marked as generated too, and pass NULL there. */
int __cdecl ai_SetupHealth(AI_VARS *AI, int *health, void *l3dParam)
{
    l3d_object *l3dObj = l3dParam;

    if (AI->FromGenerator == 0) {
        AI->Health.Table = health;
        if (l3dObj->MaxHealth == L3D_MAX_HEALTH_UNSET) {
            l3dObj->MaxHealth = health[game_difficulty];
        }
        AI->MaxHealth = l3dObj->MaxHealth;
    } else {
        AI->Health.Value = health[game_difficulty];
        AI->MaxHealth = health[game_difficulty];
    }
    return health[game_difficulty];
}

/* Returns the AI's current health. */
int __cdecl ai_GetHealth(AI_VARS *AI)
{
    if (AI->FromGenerator != 0) {
        return AI->Health.Value;
    }
    return AI->Health.Table[game_difficulty];
}

/* Takes damage off the AI's health and returns what is left, which can be negative. */
int __cdecl ai_ApplyDamage(AI_VARS *AI, int damage)
{
    if (AI->FromGenerator != 0) {
        AI->Health.Value -= damage;
        return AI->Health.Value;
    }
    AI->Health.Table[game_difficulty] -= damage;
    return AI->Health.Table[game_difficulty];
}

/* Returns how far the AI's health is below its maximum. */
int __cdecl ai_GetDamage(AI_VARS *AI)
{
    if (AI->FromGenerator != 0) {
        return AI->MaxHealth - AI->Health.Value;
    }
    return AI->MaxHealth - AI->Health.Table[game_difficulty];
}

/* Returns the AI's current health in percent of its maximum. */
float __cdecl ai_GetHealthPercent(AI_VARS *AI)
{
    float fraction;

    if (AI->FromGenerator != 0) {
        fraction = (float)AI->Health.Value / (float)AI->MaxHealth;
    } else {
        fraction = (float)AI->Health.Table[game_difficulty] / (float)AI->MaxHealth;
    }
    return fraction * 100.0f;
}

/* Returns whether target is within range of from, measured on the x-z plane, and inside the cone
   around from's direction: the cosine of the angle between the two is cosAngle or more. A target
   closer than 1.0 on that plane only has to be in front. */
bool __cdecl ai_IsInCone(obj_common *from, float range, float cosAngle, obj_common *target)
{
    hal_vec3 delta;
    float distSq;
    float cosine;
    float dot;
    float dirLen;

    delta.x = target->pos.x - from->pos.x;
    delta.y = target->pos.y - from->pos.y;
    delta.z = target->pos.z - from->pos.z;
    distSq = delta.x * delta.x + delta.z * delta.z;
    if (range * range < distSq) {
        return false;
    }

    dot = hal_vec_Dot(&from->dir, &delta);
    dirLen = hal_vec_Length(&from->dir);
    cosine = dot / (hal_vec_Length(&delta) * dirLen);
    if (distSq < 1.0f && cosine >= 0.0f) {
        return true;
    }
    if (cosine >= cosAngle) {
        return true;
    }
    return false;
}

/* Returns whether target is within range of from, measured on the x-z plane, and inside the cone
   around from's direction that cosAngle, a cosine, gives. If so, *dist gets the distance between
   the two, height included; else it is left alone. */
bool __cdecl ai_IsInConeDist(obj_common *from, float range, float cosAngle, obj_common *target,
                             float *dist)
{
    hal_vec3 delta;
    float cosine;
    float dot;
    float dirLen;

    delta.x = target->pos.x - from->pos.x;
    delta.y = target->pos.y - from->pos.y;
    delta.z = target->pos.z - from->pos.z;
    if (range * range < delta.x * delta.x + delta.z * delta.z) {
        return false;
    }

    dot = hal_vec_Dot(&from->dir, &delta);
    dirLen = hal_vec_Length(&from->dir);
    cosine = dot / (hal_vec_Length(&delta) * dirLen);
    if (cosine >= cosAngle) {
        *dist = hal_vec_Length(&delta);
        return true;
    }
    return false;
}

/* Returns whether target is within range of from, measured on the x-z plane, and inside the cone
   around from's direction that cosAngle, a cosine, gives. If so, *axis gets the axis to turn from's
   direction about toward target, of length 1, or 0 where the two are parallel; else it is left
   alone. unused is not read. */
bool __cdecl ai_IsInConeAxis(obj_common *from, float range, float cosAngle, obj_common *target,
                             int unused, hal_vec3 *axis)
{
    hal_vec3 delta;
    hal_vec3 cross;
    float cosine;
    float angle;
    float dot;
    float dirLen;

    delta.x = target->pos.x - from->pos.x;
    delta.y = target->pos.y - from->pos.y;
    delta.z = target->pos.z - from->pos.z;
    if (range * range < delta.x * delta.x + delta.z * delta.z) {
        return false;
    }

    hal_vec_Normalize(&delta);
    dot = hal_vec_Dot(&from->dir, &delta);
    dirLen = hal_vec_Length(&from->dir);
    cosine = dot / (hal_vec_Length(&delta) * dirLen);
    if (cosine >= cosAngle) {
        /* note: nothing reads the angle */
        angle = hal_Acos(cosine) * DEG_PER_RAD;
        (void)angle;
        hal_vec_Cross(&cross, &from->dir, &delta);
        if (hal_vec_Length(&cross) != 0.0f) {
            hal_vec_Normalize(&cross);
        }
        *axis = cross;
        return true;
    }
    return false;
}

/* Returns the angle in degrees between from's direction and the way to target, never negative.
   *axis gets the axis to turn about, of length 1, or 0 where the two are parallel. */
float __cdecl ai_GetTurnAngle(obj_common *from, obj_common *target, hal_vec3 *axis)
{
    hal_vec3 delta;
    hal_vec3 cross;
    float cosine;
    float angle;
    float dot;
    float dirLen;

    delta.x = target->pos.x - from->pos.x;
    delta.y = target->pos.y - from->pos.y;
    delta.z = target->pos.z - from->pos.z;

    dot = hal_vec_Dot(&from->dir, &delta);
    dirLen = hal_vec_Length(&from->dir);
    cosine = dot / (hal_vec_Length(&delta) * dirLen);
    angle = hal_Acos(cosine) * DEG_PER_RAD;

    hal_vec_Cross(&cross, &from->dir, &delta);
    if (hal_vec_Length(&cross) != 0.0f) {
        hal_vec_Normalize(&cross);
    }
    *axis = cross;
    return angle;
}

/* ai_GetTurnAngle that also stores the distance between the two in *dist. */
float __cdecl ai_GetTurnAngleDist(obj_common *from, obj_common *target, hal_vec3 *axis, float *dist)
{
    hal_vec3 delta;
    hal_vec3 cross;
    float cosine;
    float angle;
    float dot;
    float dirLen;

    delta.x = target->pos.x - from->pos.x;
    delta.y = target->pos.y - from->pos.y;
    delta.z = target->pos.z - from->pos.z;
    *dist = hal_vec_Length(&delta);

    dot = hal_vec_Dot(&from->dir, &delta);
    dirLen = hal_vec_Length(&from->dir);
    cosine = dot / (hal_vec_Length(&delta) * dirLen);
    angle = hal_Acos(cosine) * DEG_PER_RAD;

    hal_vec_Cross(&cross, &from->dir, &delta);
    if (hal_vec_Length(&cross) != 0.0f) {
        hal_vec_Normalize(&cross);
    }
    *axis = cross;
    return angle;
}

/* Returns whether the sphere of the given center and radius is in view in an active viewport. */
bool __cdecl ai_IsSphereVisible(hal_vec3 *center, float radius)
{
    int i;
    camera_viewport *viewport;
    float depth;

    for (i = 0; i < NUM_VIEWPORTS; i++) {
        viewport = &viewports[i];
        if (viewport->active && hal_IsSphereVisible(&viewport->view, NULL, center, radius, &depth)) {
            return true;
        }
    }
    return false;
}

/* Copies a name of a list into out. A list is one byte, which is skipped here, and then the names
   with a '|' between them; index counts from 0. Returns the index of the next name, or 0 after the
   last one. Returns 0 and leaves out alone when the list ends first.
   note: the end of the list is counted at its last character already. So the index behind the last
   name gives the last character of that name, where it has more than one. Where a list is one name
   of one character, index 0 finds nothing and index 1 gives the name. */
int __cdecl ai_PickEntry(char *list, int index, char *out)
{
    int entry = 0;

    while (*++list != '\0') {
        if (*list == NAME_SEPARATOR) {
            list++;
            entry++;
        } else if (list[1] == '\0') {
            entry++;
        }
        if (entry == index) {
            while (*list != '\0' && *list != NAME_SEPARATOR) {
                *out++ = *list++;
            }
            *out = '\0';
            if (*list != '\0') {
                return index + 1;
            }
            return 0;
        }
    }
    return 0;
}

/* Copies a random name of a list into out, and returns what ai_PickEntry does. The list's first
   byte is the number of its names; with 0 there, out becomes empty and the result is 0. */
int __cdecl ai_PickRandomEntry(char *list, char *out)
{
    if (*list == 0) {
        *out = '\0';
        return 0;
    }
    return ai_PickEntry(list, rand() % *list, out);
}

/* Returns false: neither parameter is read. */
bool __cdecl ai_TestSystemFlag(AI_VARS *AI, int flag)
{
    return false;
}

/* Gives back the level record of an AI object that is being removed; the result is always true.
   killed says that the object was destroyed; it counts as gone for good too when AI->Remove or
   AI->Finished is set.
   - An object placed in the level: the record, which must not be NULL, has no object any more.
     Unless the object is gone for good, the record goes back on the map grid, with savePos at the
     object's position, else at the one it has.
   - A generated object: the record has no object any more if it named this one. The generator's
     count of living objects goes down, and that of killed ones up if this one is gone for good.
   With AI->DestroyEvent set, the game flag and the counters of destroyEvent (an ai_destroy_event,
   or NULL) are changed.
   note: callers such as attackcraft_Handler pass the address of their level record's DestroyEvent,
   whose members are in another order: its ModCount and ModAmount come first, and are taken for the
   flag and its state here. */
bool __cdecl ai_ReleaseL3DParam(AI_VARS *AI, bool killed, l3d_object *l3dParam, bool savePos,
                                void *destroyEvent)
{
    ai_destroy_event *event = destroyEvent;

    if (AI->FromGenerator == 0) {
        if (l3dParam == NULL) {
            _assert("l3dParam != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\ai\\ai.c", 403);
        }
        l3dParam->ID = NODE_NIL;
        if (!killed && AI->Remove == 0 && AI->Finished == 0) {
            if (savePos == true) {
                l3dParam->position = message_GetCommon(AI->Common_MyID)->pos;
            }
            l3d_AddMapNode(l3dParam, &l3dParam->position);
        }
    } else {
        if (l3dParam->ID == AI->Common_MyID) {
            l3dParam->ID = NODE_NIL;
        }
        if (!killed && AI->Remove == 0 && AI->Finished == 0) {
            if (AI->GenAlive != NULL) {
                *AI->GenAlive -= 1;
            }
        } else {
            if (AI->GenAlive != NULL) {
                *AI->GenAlive -= 1;
            }
            if (AI->GenKilled != NULL) {
                *AI->GenKilled += 1;
            }
        }
    }

    if (AI->DestroyEvent != 0 && destroyEvent != NULL) {
        worldobjects_SetFlagAndModCounters(event->Flag, event->State, event->Counter,
                                           event->Amount, event->Counter2, event->Amount2);
    }
    return true;
}

/* Copies the position and the angles (in degrees) of the AI's object into its level record. Nothing
   happens for a generated object. */
void __cdecl ai_SaveL3DPosition(AI_VARS *AI, l3d_object *l3dParam)
{
    obj_common *common;
    float angles[3];

    if (AI->FromGenerator == 0) {
        common = message_GetCommon(AI->Common_MyID);
        obj_common_GetAngles(common, angles);
        l3dParam->position = common->pos;
        l3dParam->rotation.x = angles[0];
        l3dParam->rotation.y = angles[1];
        l3dParam->rotation.z = angles[2];
    }
}

/* Puts the AI on a side, 0 to 3, and notes it in the flags of its object. The object's groups stay
   as they are. */
void __cdecl ai_SetSide(AI_VARS *AI, int side)
{
    message_obj *obj;

    AI->Side = (short)side;
    obj = message_GetObject(AI->Common_MyID);
    obj->flags &= ~OBJ_SIDE_MASK;
    obj->flags |= (3 - side) << OBJ_SIDE_SHIFT;
}

/* Returns the side the AI is on. */
int __cdecl ai_GetSide(AI_VARS *AI)
{
    return AI->Side;
}

/* Turns on the AI's search for targets. The angles, in degrees, are between the middle and the edge
   of the cone it sees in and of the one it fires in; the ranges are in units of a quarter of the
   world's. The first search comes after a random time of less than a second. */
void __cdecl ai_SetupTargeting(AI_VARS *AI, float ViewAngle, float ViewRange, float FireAngle,
                               float FireRange)
{
    AI->Common_Target.ViewCos = (float)cos(ViewAngle * DEG_TO_RAD);
    AI->Common_Target.ViewRange = ViewRange * 0.25f;
    AI->Common_Target.FireCos = (float)cos(FireAngle * DEG_TO_RAD);
    AI->Common_Target.FireRange = FireRange * 0.25f;
    AI->Common_Target.SearchTimer = (float)(rand() % 30) * 0.033333335f;
    AI->Common_Target.Enabled = 1;
    AI->Common_Target.Side0Only = 0;
    AI->Common_Target.PlayerHold = 0;
}

/* Looks for a new target when the time since the last search, a second as a rule, is over; dt is
   the time step in seconds. Returns true when it has linked a target, the old one or another, and
   false when it has found none, when it is not yet time, or when targeting is off.
   The object that Target.Name names is taken first, wherever it is, unless it has
   OBJ_UNTARGETABLE. Else it is the nearest object of Class in the view cone, and if there is none, of
   Class2 (TARGET_CLASS_ constants; Target.Class and Target.Class2 replace the two unless they are
   TARGET_CLASS_NONE). A search that finds nothing
   drops the old target, and so does one with TARGET_CLASS_NONE as Class, whatever Class2 is.
   An AI of SIDE_ENEMY that searches for the classes ALL and CLASS5, or VEHICLES, FLYERS and
   BUILDINGS without the limit to side 0, can take the player instead, by two chances that grow with
   the difficulty. By the one, only a player in the fire cone counts, and goes before any other
   object. Else, by the other or when nothing was found, a player in the view cone is taken if nearer
   than the object found. */
bool __cdecl ai_UpdateTarget(AI_VARS *AI, int Class, int Class2, float dt)
{
    AI_TARGET *target = &AI->Common_Target;
    l3d_object *named;
    message_iter iter;
    ushort groups[8];
    int numGroups;
    int i;
    ushort targetID;
    ushort bestID;
    float dist;
    float bestDist;
    obj_common *targetCommon;
    obj_common *common;
    bool side0Only;
    bool skipPlayer;
    bool tryPlayer;
    bool fireCone;
    float coneRange;
    float coneCos;

    if (target->Enabled == 0) {
        return false;
    }
    target->SearchTimer -= dt;
    if (target->SearchTimer > 0.0f) {
        return false;
    }
    target->SearchTimer = 1.0f;

    if (target->Name != NULL) {
        named = l3d_Find(target->Name);
        if (named != NULL && named->ID != NODE_NIL
            && (message_GetObject(named->ID)->flags & OBJ_UNTARGETABLE) == 0) {
            ai_UnlinkTarget(target);
            if (ai_LinkTarget(target, named->ID) == true) {
                return true;
            }
        }
    }

    if (target->Class != TARGET_CLASS_NONE) {
        Class = target->Class;
    }
    if (target->Class2 != TARGET_CLASS_NONE) {
        Class2 = target->Class2;
    }

    for (;;) {
        numGroups = 1;
        skipPlayer = false;
        side0Only = false;
        switch (Class) {
        case TARGET_CLASS_PLAYER_SIDE0:
            side0Only = true;
            /* fall through */
        case TARGET_CLASS_PLAYER:
            groups[0] = GROUP_PLAYER;
            skipPlayer = true;
            break;
        case TARGET_CLASS_VEHICLES_SIDE0:
            skipPlayer = true;
            side0Only = true;
            /* fall through */
        case TARGET_CLASS_VEHICLES:
            if (AI->Side == SIDE_ENEMY) {
                groups[0] = GROUP_FRIENDLY_VEHICLES;
            } else {
                groups[0] = GROUP_ENEMY_VEHICLES;
            }
            break;
        case TARGET_CLASS_FLYERS_SIDE0:
            skipPlayer = true;
            side0Only = true;
            /* fall through */
        case TARGET_CLASS_FLYERS:
            if (AI->Side == SIDE_ENEMY) {
                groups[0] = GROUP_FRIENDLY_FLYERS;
            } else {
                groups[0] = GROUP_ENEMY_FLYERS;
            }
            break;
        case TARGET_CLASS_BUILDINGS_SIDE0:
            skipPlayer = true;
            side0Only = true;
            /* fall through */
        case TARGET_CLASS_BUILDINGS:
            if (AI->Side == SIDE_ENEMY) {
                groups[0] = GROUP_FRIENDLY_BUILDINGS;
            } else {
                groups[0] = GROUP_ENEMY_BUILDINGS;
            }
            break;
        case TARGET_CLASS_CLASS5:
            if (AI->Side == SIDE_ENEMY) {
                groups[0] = GROUP_FRIENDLY_CLASS5;
            } else {
                groups[0] = GROUP_ENEMY_CLASS5;
            }
            break;
        case TARGET_CLASS_ALL:
            if (AI->Side == SIDE_ENEMY) {
                groups[0] = GROUP_FRIENDLY_CLASS5;
                groups[1] = GROUP_FRIENDLY_FLYERS;
                groups[2] = GROUP_FRIENDLY_VEHICLES;
                groups[3] = GROUP_FRIENDLY_BUILDINGS;
                numGroups = 4;
            } else {
                groups[0] = GROUP_ENEMY_CLASS5;
                groups[1] = GROUP_ENEMY_FLYERS;
                groups[2] = GROUP_ENEMY_VEHICLES;
                groups[3] = GROUP_ENEMY_BUILDINGS;
                numGroups = 4;
            }
            break;
        case TARGET_CLASS_NONE:
            ai_UnlinkTarget(target);
            return false;
        }

        bestID = NODE_NIL;
        bestDist = 0.0f;
        for (i = 0; i < numGroups; i++) {
            targetID = message_GetFirstObject(group_ids[groups[i]], &iter);
            if (targetID == AI->Common_MyID) {
                _assert("TargetID != AI->Common.MyID", "D:\\Scoundrel\\Code\\RoguePC\\src\\ai\\ai.c",
                        723);
            }
            while (targetID != NODE_NIL) {
                /* note: an untargetable object ends the search of its group */
                if ((message_GetObject(targetID)->flags & OBJ_UNTARGETABLE) != 0) {
                    break;
                }
                if (!side0Only || ai_GetObjectSide(targetID) == SIDE_FRIENDLY) {
                    targetCommon = message_GetCommon(targetID);
                    coneCos = target->ViewCos;
                    coneRange = target->ViewRange;
                    common = message_GetCommon(AI->Common_MyID);
                    if (ai_IsInConeDist(common, coneRange, coneCos, targetCommon, &dist) == true
                        && (bestID == NODE_NIL || dist < bestDist)) {
                        bestDist = dist;
                        bestID = targetID;
                    }
                }
                targetID = message_GetNextObject(&iter);
            }
        }

        if (bestID != NODE_NIL || Class2 == TARGET_CLASS_NONE) {
            break;
        }
        Class = Class2;
        Class2 = TARGET_CLASS_NONE;
    }

    if (!skipPlayer && AI->Side == SIDE_ENEMY) {
        tryPlayer = fireCone = false;
        if (bestID == NODE_NIL) {
            tryPlayer = true;
        } else if (rand() % 100 < PlayerTargetChance[game_difficulty]) {
            tryPlayer = true;
        }
        if (rand() % 100 < PlayerFireConeChance[game_difficulty]) {
            /* a player in the fire cone goes before a nearer object */
            tryPlayer = true;
            fireCone = true;
            coneRange = target->FireRange;
            coneCos = target->FireCos;
        } else {
            coneRange = target->ViewRange;
            coneCos = target->ViewCos;
        }

        if (tryPlayer == true) {
            targetID = message_GetFirstObject(group_ids[GROUP_PLAYER], &iter);
            while (targetID != NODE_NIL) {
                if ((message_GetObject(targetID)->flags & OBJ_UNTARGETABLE) != 0) {
                    break;
                }
                targetCommon = message_GetCommon(targetID);
                common = message_GetCommon(AI->Common_MyID);
                if (ai_IsInConeDist(common, coneRange, coneCos, targetCommon, &dist) == true) {
                    if (fireCone == true) {
                        fireCone = false;
                        bestID = NODE_NIL;
                    }
                    if (bestID == NODE_NIL || dist < bestDist) {
                        bestDist = dist;
                        bestID = targetID;
                        side0Only = true;
                    }
                }
                targetID = message_GetNextObject(&iter);
            }
        }
    }

    /* The player stays the target for five seconds. note: PlayerHold is turned over each time, so
       after the first of these waits the next one is as long, whatever this search has chosen. */
    if (bestID == add_craft_GetPlayerID(0) || target->PlayerHold == 1) {
        target->PlayerHold = !target->PlayerHold;
        target->SearchTimer = 5.0f;
    }
    target->Side0Only = side0Only;
    ai_UnlinkTarget(target);
    if (bestID != NODE_NIL) {
        return ai_LinkTarget(target, bestID);
    }
    return false;
}

/* Drops the target, if there is one, and takes it out of the target's group, unless that group has
   no object any more. */
void __cdecl ai_UnlinkTarget(AI_TARGET *target)
{
    if (target->Linked == 1 && target->ID != NODE_NIL) {
        if (message_GetFirstObject(target->Group, NULL) != NODE_NIL) {
            message_LeaveGroup(target->Node, message_GetObject(target->Node));
        }
        target->ID = NODE_NIL;
        target->Node = NODE_NIL;
        target->Linked = 0;
    }
}

/* Makes the object id the target by adding it to the target's group. The group should be empty:
   its first object is taken for the target. Returns false for NODE_NIL, where nothing changes,
   and when the object cannot join; there is no target then. */
bool __cdecl ai_LinkTarget(AI_TARGET *target, ushort id)
{
    if (id != NODE_NIL) {
        target->Node = message_JoinGroup(target->Group, message_GetObject(id));
        if (target->Node != NODE_NIL) {
            target->ID = id;
            target->Linked = 1;
            return true;
        }
        target->ID = NODE_NIL;
        target->Linked = 0;
    }
    return false;
}

/* Returns whether the AI has a target. One that is gone or has become untargetable is dropped. */
bool __cdecl ai_HasTarget(AI_VARS *AI)
{
    AI_TARGET *target = &AI->Common_Target;
    ushort id;

    if (target->Enabled == 0 || target->Linked == 0 || target->Group == NODE_NIL
        || target->Node == NODE_NIL || target->ID == NODE_NIL) {
        return false;
    }
    id = message_GetFirstObject(target->Group, NULL);
    if (id == NODE_NIL || (message_GetObject(id)->flags & OBJ_UNTARGETABLE) != 0) {
        ai_UnlinkTarget(target);
        return false;
    }
    return true;
}

/* Returns whether the AI has a target and it is in the fire cone, within FireRange. One that is
   gone or has become untargetable is dropped. */
bool __cdecl ai_IsTargetInFireCone(AI_VARS *AI)
{
    AI_TARGET *target = &AI->Common_Target;
    ushort id;
    obj_common *targetCommon;
    obj_common *common;
    float cosAngle;
    float range;

    if (target->Enabled == 0 || target->Linked == 0 || target->Group == NODE_NIL
        || target->Node == NODE_NIL || target->ID == NODE_NIL) {
        return false;
    }
    id = message_GetFirstObject(target->Group, NULL);
    if (id == NODE_NIL || (message_GetObject(id)->flags & OBJ_UNTARGETABLE) != 0) {
        ai_UnlinkTarget(target);
        return false;
    }
    targetCommon = message_GetCommon(id);
    cosAngle = target->FireCos;
    range = target->FireRange;
    common = message_GetCommon(AI->Common_MyID);
    if (ai_IsInCone(common, range, cosAngle, targetCommon) == true) {
        return true;
    }
    return false;
}

/* Whether the AI has a target and it lies in the target record's view cone (ViewRange, ViewCos), as
   ai_IsInCone tests it. A target that is gone or untargetable is unlinked. */
bool __cdecl ai_IsTargetInView(AI_VARS *AI)
{
    AI_TARGET *target;
    ushort id;
    obj_common *targetCommon;

    target = &AI->Common_Target;
    if (!target->Enabled || !target->Linked || target->Group == NODE_NIL || target->Node == NODE_NIL ||
        target->ID == NODE_NIL) {
        return false;
    }
    id = message_GetFirstObject(target->Group, NULL);
    if (id == NODE_NIL || (message_GetObject(id)->flags & OBJ_UNTARGETABLE)) {
        ai_UnlinkTarget(target);
        return false;
    }
    targetCommon = message_GetCommon(id);
    if (ai_IsInCone(message_GetCommon(AI->Common_MyID), target->ViewRange, target->ViewCos, targetCommon) == true) {
        return true;
    }
    return false;
}

/* ai_IsTargetInView with a cone of the caller's: angle in degrees off the AI's direction, and a quarter
   of range as its length. */
bool __cdecl ai_IsTargetInCone(AI_VARS *AI, float range, float angle)
{
    AI_TARGET *target;
    ushort id;
    obj_common *targetCommon;
    float cosAngle;

    target = &AI->Common_Target;
    if (!target->Enabled || !target->Linked || target->Group == NODE_NIL || target->Node == NODE_NIL ||
        target->ID == NODE_NIL) {
        return false;
    }
    id = message_GetFirstObject(target->Group, NULL);
    if (id == NODE_NIL || (message_GetObject(id)->flags & OBJ_UNTARGETABLE)) {
        ai_UnlinkTarget(target);
        return false;
    }
    targetCommon = message_GetCommon(id);
    cosAngle = (float)cos(angle * DEG_TO_RAD);
    if (ai_IsInCone(message_GetCommon(AI->Common_MyID), range * 0.25f, cosAngle, targetCommon) == true) {
        return true;
    }
    return false;
}

/* Returns the placement of the AI's target. With buf not NULL and a target that has an instance, that is
   a copy in buf whose position is the center of the instance's bounding sphere; else it is the target's
   own, and buf is left alone. The AI has to have a target: an empty target group is not tested for. */
obj_common *__cdecl ai_GetTargetCommon(AI_VARS *AI, obj_common *buf)
{
    ushort grp;
    message_obj *obj;

    grp = AI->Common_Target.Group;
    if (grp == NODE_NIL) {
        _assert("grp != NODE_NIL", "D:\\Scoundrel\\Code\\RoguePC\\src\\ai\\ai.c", 966);
    }
    obj = message_GetObject(message_GetFirstObject(grp, NULL));
    if (buf == NULL || obj->inst == NULL) {
        return obj->common;
    }
    gsys_memcpy(buf, obj->common, sizeof(obj_common));
    bound_GetWorldCenter(obj->inst, &buf->pos);
    return buf;
}

/* Returns the id of the AI's target, the first object of its target group, or NODE_NIL when the group is
   empty. */
ushort __cdecl ai_GetTargetID(AI_VARS *AI)
{
    ushort grp;

    grp = AI->Common_Target.Group;
    if (grp == NODE_NIL) {
        _assert("grp != NODE_NIL", "D:\\Scoundrel\\Code\\RoguePC\\src\\ai\\ai.c", 991);
    }
    return message_GetFirstObject(grp, NULL);
}

/* Unlinks the AI's target, if it has one. */
void __cdecl ai_ClearTarget(AI_VARS *AI)
{
    ai_UnlinkTarget(&AI->Common_Target);
}

/* Makes the AI's target search and target checks refuse the object. */
void __cdecl ai_MakeUntargetable(message_obj *obj)
{
    obj->flags |= OBJ_UNTARGETABLE;
}

/* Undoes ai_MakeUntargetable. */
void __cdecl ai_MakeTargetable(message_obj *obj)
{
    obj->flags &= ~OBJ_UNTARGETABLE;
}

/* Sets a gun up, ready to begin a burst. A burst is Shots shots (0 counts as 1) spread evenly over
   BurstTime seconds, with a random time up to Jitter added to each wait; PauseTime seconds lie between two
   bursts. FireFn fires a shot (see ai_TickGun). Range is how far ai_IsLineOfFireClear looks; Spread, in
   degrees and at most 45, is what ai_ApplySpread reads. */
void __cdecl ai_InitGun(AI_GUN *gun, float BurstTime, float PauseTime, float Shots, float Jitter, ai_fire FireFn,
                        float ShotSpeed, float Range, float Spread)
{
    gun->BurstTime = BurstTime;
    gun->PauseTime = PauseTime;
    gun->Shots = (short)(int)Shots;
    if (gun->Shots == 0) {
        gun->Shots++;
    }
    gun->Jitter = Jitter;
    gun->FireFn = FireFn;
    gun->Timer = 0.0f;
    gun->Bursting = true;
    gun->ShotCount = 0;
    gun->ShotDelay = 0.0f;
    gun->SubShot = 0;
    gun->Power = 1.0f;
    gun->Range = (short)(int)(Range * GUN_UNITS);
    gun->ShotSpeed = (short)(int)(ShotSpeed * GUN_UNITS);
    if (Spread > GUN_MAX_SPREAD) {
        Spread = GUN_MAX_SPREAD;
    }
    gun->Spread = (char)(int)(Spread * (127.0f / GUN_MAX_SPREAD));
    gun->Blocked = false;
    gun->BlockDist = 0.0f;
}

/* ai_InitGun for one of the AI's own guns: gun 0, or with any other number gun 1. */
void __cdecl ai_SetupGun(AI_VARS *AI, float BurstTime, float PauseTime, float Shots, float Jitter, ai_fire FireFn,
                         int gun, float ShotSpeed, float Range, float Spread)
{
    AI_GUN *gunp;

    gunp = gun == 0 ? &AI->Common_Gun0 : &AI->Common_Gun1;
    ai_InitGun(gunp, BurstTime, PauseTime, Shots, Jitter, FireFn, ShotSpeed, Range, Spread);
}

/* Moves a gun on by dt seconds and fires when a shot is due: FireFn gets the AI's object and 0, or, for a
   shot that ai_QueueShot asked for, the number of that shot since the last regular one. A FireFn that
   returns anything but 0 is not called again. Does nothing for a gun without a FireFn. While a queued shot
   waits, no regular one is fired. */
void __cdecl ai_TickGun(AI_VARS *AI, AI_GUN *gun, float dt, int unused)
{
    float tick;

    if (gun->FireFn == NULL) {
        return;
    }
    /* not in the original: with short frames a shot comes only where one of the original's frames would begin. Else
       each waits a little less, and the enemies fire faster */
    tick = frame_time_Tick(dt);
    if (tick == 0.0f && dt > 0.0f) {
        return;
    }
    dt = tick;
    gun->Timer -= dt;
    if (gun->Timer > 0.0f && !(gun->ShotDelay > 0.0f)) {
        return;
    }
    if (gun->ShotDelay > 0.0f) {
        gun->ShotDelay -= dt;
        if (gun->ShotDelay <= 0.0f && gun->Bursting) {
            gun->ShotDelay = 0.0f;
            gun->SubShot++;
            if (gun->FireFn(message_GetObject(AI->Common_MyID), gun->SubShot) != 0) {
                gun->FireFn = NULL;
            }
        }
    } else if (gun->Bursting) {
        gun->ShotDelay = 0.0f;
        gun->SubShot = 0;
        if (gun->FireFn(message_GetObject(AI->Common_MyID), 0) != 0) {
            gun->FireFn = NULL;
        }
        gun->ShotCount++;
        if (gun->ShotCount >= gun->Shots) {
            if (gun->PauseTime != 0.0f) {
                gun->Bursting = false;
                gun->Timer = gun->PauseTime;
                return;
            }
            gun->ShotCount = 0;
        }
        gun->Timer = gun->BurstTime / gun->Shots;
        if (gun->Jitter != 0.0f) {
            gun->Timer = (float)(gun->Timer + fabs(((rand() & 0x7f) - 64.0f) / (64.0f / gun->Jitter)));
        }
    } else {
        /* the pause is over: the next call begins a burst */
        gun->Timer = 0.0f;
        gun->Bursting = true;
        gun->ShotCount = 0;
        gun->ShotDelay = 0.0f;
        gun->SubShot = 0;
    }
}

/* ai_TickGun for one of the AI's own guns: gun 0, or with any other number gun 1. */
void __cdecl ai_UpdateGun(AI_VARS *AI, float dt, int unused, int gun)
{
    AI_GUN *gunp;

    gunp = gun == 0 ? &AI->Common_Gun0 : &AI->Common_Gun1;
    ai_TickGun(AI, gunp, dt, unused);
}

/* Fires a shot of a weapon type for the AI's object, with the AI's weapon power, and returns its id; pos,
   scale, light and speed are those of weapons_Fire. range is the distance to the ground as
   ai_IsLineOfFireClear gives it, which saves a laser its own tests of the ground: it ends there with a hit,
   or with 0 flies its usual way. A negative range tells the shot nothing. */
ushort __cdecl ai_FireWeapon(AI_VARS *AI, int type, obj_common *pos, hal_vec3 *scale, uchar light, float speed,
                             float range)
{
    MISSILE_MSG msg;
    ushort weaponNode;

    weaponNode = weapons_Fire(type, AI->Common_MyID, pos, scale, light, speed, ai_GetWeaponPower(AI));
    if (range >= 0.0f) {
        msg.Value = range;
        msg.Flag = range == 0.0f ? 2 : 1;
        msg.Type = WEAPON_SET_RANGE;
        message_Send(weaponNode, MSG_WEAPON_SET, &msg);
    }
    return weaponNode;
}

/* Has the gun fire one more shot of the same salvo in delay seconds, by ai_TickGun. Does nothing for a gun
   without a FireFn or between two bursts. note: a shot still waiting when the pause after a burst begins is
   never fired. */
void __cdecl ai_QueueShot(AI_GUN *gun, float delay)
{
    if (gun->FireFn != NULL && gun->Bursting) {
        gun->ShotDelay = delay;
    }
}

/* ai_QueueShot for one of the AI's own guns: gun 0, or with any other number gun 1. */
void __cdecl ai_QueueGunShot(AI_VARS *AI, float delay, int gun)
{
    AI_GUN *gunp;

    gunp = gun == 0 ? &AI->Common_Gun0 : &AI->Common_Gun1;
    ai_QueueShot(gunp, delay);
}

/* Returns the factor ai_FireWeapon gives the power of the AI's shots: gun 0's, for either gun. */
float __cdecl ai_GetWeaponPower(AI_VARS *AI)
{
    return AI->Common_Gun0.Power;
}

/* Sets the factor ai_GetWeaponPower returns. Returns true always. */
bool __cdecl ai_SetWeaponPower(AI_VARS *AI, float power)
{
    AI->Common_Gun0.Power = power;
    return true;
}

/* Turns self (dir and down) toward where a shot of the given speed meets the AI's target, by at most
   maxTurn degrees; an angle of a tenth of a degree or less is left. The AI has to have a target. */
void __cdecl ai_TurnToTarget(AI_VARS *AI, obj_common *self, float speed, float maxTurn)
{
    obj_common aim_common;
    obj_common *target;
    hal_vec3 vec; /* the point to aim at, then the axis to turn about */
    float angle;
    hal_quat rot;

    target = ai_GetTargetCommon(AI, &aim_common);
    ai_LeadTarget(self, target, speed, &vec);
    aim_common.pos.x = vec.x;
    aim_common.pos.y = vec.y;
    aim_common.pos.z = vec.z;
    angle = ai_GetTurnAngle(self, &aim_common, &vec);
    if (fabs(angle) > 0.1f) {
        if (angle > maxTurn) {
            angle = maxTurn;
        } else if (angle < -maxTurn) {
            angle = -maxTurn;
        }
        hal_quat_SetAxisAngleNormalized(&rot, &vec, angle);
        hal_quat_RotateVector(&rot, &self->dir, &self->dir);
        hal_quat_RotateVector(&rot, &self->down, &self->down);
    }
}

/* Turns c (dir and down) by a random pitch and yaw, each up to the Spread of the AI's gun 0 either way.
   keep takes the angles of the last call without it, whichever AI's that was. Does nothing when Spread
   is 0. */
void __cdecl ai_ApplySpread(AI_VARS *AI, obj_common *c, bool keep)
{
    hal_vec3 pitchAxis;
    float spread;
    hal_quat pitchRot;
    hal_quat yawRot;
    hal_quat spreadRot;

    if (AI->Common_Gun0.Spread != 0) {
        hal_vec_Cross(&pitchAxis, &c->down, &c->dir);
        if (!keep) {
            spread = AI->Common_Gun0.Spread * (GUN_MAX_SPREAD / 127.0f);
            SpreadPitch = ((rand() & 0x7f) - 64.0f) / (64.0f / spread);
            SpreadYaw = ((rand() & 0x7f) - 64.0f) / (64.0f / spread);
        }
        hal_quat_SetAxisAngle(&pitchRot, &pitchAxis, SpreadPitch);
        hal_quat_SetAxisAngle(&yawRot, &c->down, SpreadYaw);
        hal_quat_Multiply(&yawRot, &pitchRot, &spreadRot);
        hal_quat_RotateVector(&spreadRot, &c->dir, &c->dir);
        hal_quat_RotateVector(&spreadRot, &c->down, &c->down);
    }
}

/* Collects the objects of a group that the ray from from along its direction hits, q->Length long or to the
   ground, and returns their number. q gets their ids, nearest first, and in HitTs how far along q->Ray
   each is hit, as a fraction of it. q->Length has to be set, and becomes the distance to the ground when the
   ray meets it. note: only the first MAX_RAY_HITS in the group's order are taken, which need not be the
   nearest. */
int __cdecl ai_RayCastObjects(obj_common *from, ushort group, AI_RAY_QUERY *q)
{
    ushort hit;
    float tempT;
    ushort tempID;

    for (hit = ai_RayFirstHit(from, group, q); q->NumHits < MAX_RAY_HITS && hit != NODE_NIL; hit = ai_RayNextHit(q)) {
        q->HitTs[q->NumHits] = q->HitT;
        q->HitIDs[q->NumHits] = hit;
        q->NumHits++;
    }
    if (q->NumHits > 2) {
        ai_SortHits(q->HitTs, q->HitIDs, 0, q->NumHits - 1);
    } else if (q->NumHits == 2 && q->HitTs[0] > q->HitTs[1]) {
        tempT = q->HitTs[0];
        tempID = q->HitIDs[0];
        q->HitTs[0] = q->HitTs[1];
        q->HitIDs[0] = q->HitIDs[1];
        q->HitTs[1] = tempT;
        q->HitIDs[1] = tempID;
    }
    return q->NumHits;
}

/* Begins a ray query: the ray runs from from along its direction, q->Length long, or to the ground if it
   meets it, and q->Length becomes the distance there. Returns the id of the first object of the group that
   the ray hits, with the fraction of q->Ray in q->HitT, or NODE_NIL when it hits none. Every object of the
   group up to that one has to have an instance. ai_RayNextHit goes on. */
ushort __cdecl ai_RayFirstHit(obj_common *from, ushort group, AI_RAY_QUERY *q)
{
    ushort id;
    message_obj *obj;
    ray_hit hit;

    q->Done = 0;
    q->Origin = from->pos;
    q->HitT = 0.0f;
    q->NumHits = 0;
    q->Ray.x = from->dir.x * q->Length;
    q->Ray.y = from->dir.y * q->Length;
    q->Ray.z = from->dir.z * q->Length;
    if (hmap_CastRay(&q->Origin, &q->Ray, &hmap_reserved, &hit)) {
        q->Ray.x = hit.pos.x - q->Origin.x;
        q->Ray.y = hit.pos.y - q->Origin.y;
        q->Ray.z = hit.pos.z - q->Origin.z;
        q->Length = hit.dist;
    }
    for (id = message_GetFirstObject(group, &q->Iter); id != NODE_NIL; id = message_GetNextObject(&q->Iter)) {
        obj = message_GetObject(id);
        if (bound_RayHitInstance(obj->inst, &q->Origin, &q->Ray, &hit)) {
            q->HitT = hit.t;
            return id;
        }
    }
    q->Done = 1;
    return NODE_NIL;
}

/* Returns the next object that the ray of ai_RayFirstHit hits, with the fraction of q->Ray in q->HitT, or
   NODE_NIL when there is none left. */
ushort __cdecl ai_RayNextHit(AI_RAY_QUERY *q)
{
    ushort id;
    message_obj *obj;
    ray_hit hit;

    if (!q->Done) {
        for (id = message_GetNextObject(&q->Iter); id != NODE_NIL; id = message_GetNextObject(&q->Iter)) {
            obj = message_GetObject(id);
            if (bound_RayHitInstance(obj->inst, &q->Origin, &q->Ray, &hit)) {
                q->HitT = hit.t;
                return id;
            }
        }
        q->Done = 1;
    }
    return NODE_NIL;
}

/* Sorts the entries lo to hi of two parallel arrays by dist, smallest first (quicksort). */
void __cdecl ai_SortHits(float *dist, ushort *ids, int lo, int hi)
{
    int last; /* the last entry known to be below the pivot, which is at lo */
    int i;

    if (lo >= hi) {
        return;
    }
    ai_SwapHits(dist, ids, lo, (lo + hi) / 2);
    last = lo;
    for (i = lo + 1; i <= hi; i++) {
        if (dist[i] < dist[lo]) {
            last++;
            ai_SwapHits(dist, ids, last, i);
        }
    }
    ai_SwapHits(dist, ids, lo, last);
    ai_SortHits(dist, ids, lo, last - 1);
    ai_SortHits(dist, ids, last + 1, hi);
}

/* Swaps the entries i and j of both arrays. */
void __cdecl ai_SwapHits(float *dist, ushort *ids, int i, int j)
{
    float tempDist;
    ushort tempID;

    tempDist = dist[i];
    dist[i] = dist[j];
    dist[j] = tempDist;
    tempID = ids[i];
    ids[i] = ids[j];
    ids[j] = tempID;
}

/* Collects in q->IDs the objects inside a cone and returns their number. The cone starts at Pos along the
   unit vector Dir, Angle degrees to each side of it, from MinRange to MaxRange. Groups lists the indexes
   into group_ids to search, up to GROUP_LIST_END; IgnoreID is left out, and with SkipFlagged each object
   with OBJ_NO_AUTO_AIM. The best target comes first: the distance counts, and how far off Dir it lies.
   IDs[0] is NODE_NIL when there is none. note: the search ends at MAX_CONE_TARGETS objects, whichever they
   are. */
int __cdecl ai_FindTargetsInCone(AI_CONE_QUERY *q)
{
    int count;
    float minCos;
    int i;
    message_iter iter;
    ushort id;
    message_obj *obj;
    hal_vec3 *pos;
    hal_vec3 delta; /* the object's bounding-sphere center, then the way to it from q->Pos */
    float distSq;
    float cosine;
    float scores[MAX_CONE_TARGETS]; /* the distance and a penalty for the way off Dir; the lowest is the best */
    float tempScore;
    ushort tempID;

    count = 0;
    minCos = (float)cos(q->Angle * DEG_TO_RAD);
    q->IDs[0] = NODE_NIL;
    for (i = 0; q->Groups[i] != GROUP_LIST_END; i++) {
        for (id = message_GetFirstObject(group_ids[q->Groups[i]], &iter); id != NODE_NIL;
             id = message_GetNextObject(&iter)) {
            if (id == q->IgnoreID) {
                continue;
            }
            obj = message_GetObject(id);
            if (q->SkipFlagged && (obj->flags & OBJ_NO_AUTO_AIM)) {
                continue;
            }
            if (obj->inst != NULL) {
                bound_GetWorldCenter(obj->inst, &delta);
                pos = &delta;
            } else if (obj->common != NULL) {
                pos = &obj->common->pos;
            } else {
                continue;
            }
            delta.x = pos->x - q->Pos.x;
            delta.y = pos->y - q->Pos.y;
            delta.z = pos->z - q->Pos.z;
            distSq = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
            if (distSq <= q->MaxRange * q->MaxRange && distSq >= q->MinRange * q->MinRange) {
                cosine = hal_vec_Dot(&q->Dir, &delta);
                cosine /= hal_vec_Length(&delta);
                if (cosine >= minCos) {
                    q->IDs[count] = id;
                    scores[count] = (float)(sqrt(distSq) + (1.0f - cosine) * 100.0f);
                    count++;
                    if (count == MAX_CONE_TARGETS) {
                        goto sort;
                    }
                }
            }
        }
    }

sort:
    if (count > 2) {
        ai_SortHits(scores, q->IDs, 0, count - 1);
    } else if (count == 2 && scores[0] > scores[1]) {
        tempScore = scores[0];
        tempID = q->IDs[0];
        scores[0] = scores[1];
        q->IDs[0] = q->IDs[1];
        scores[1] = tempScore;
        q->IDs[1] = tempID;
    }
    return count;
}

/* Returns the side of an object: its AI's, or for one without an AI the side its flags give. */
int __cdecl ai_GetObjectSide(ushort id)
{
    message_obj *obj;
    AI_VARS *AI;

    obj = message_GetObject(id);
    AI = obj->ai;
    if (AI != NULL) {
        return AI->Side;
    }
    return 3 - ((obj->flags & OBJ_SIDE_MASK) >> OBJ_SIDE_SHIFT);
}

/* Whether a gun may fire from from along its direction: nothing is in the gun's range and before the ground
   but the AI's own object, or what comes first after that is a target. For an AI of SIDE_ENEMY that is an
   object of any other side, or of SIDE_FRIENDLY alone while its target record has Side0Only; for every other
   AI it is one of SIDE_ENEMY.
   gun is 0 or 1 for the AI's own guns; any other value is the address of an AI_GUN. Whether the ground is in
   range, and the distance to it or else the range, go into the gun's Blocked and BlockDist. blockDist, unless
   it is NULL, gets the distance to the ground too, but 0 when that is not in range. */
bool __cdecl ai_IsLineOfFireClear(AI_VARS *AI, obj_common *from, int gun, float *blockDist)
{
    float range;
    uchar blocked;
    AI_RAY_QUERY q;
    int numHits;
    int i;

    switch (gun) {
    case 0:
        range = AI->Common_Gun0.Range / GUN_UNITS;
        break;
    case 1:
        range = AI->Common_Gun1.Range / GUN_UNITS;
        break;
    default:
        range = ((AI_GUN *)gun)->Range / GUN_UNITS;
        break;
    }
    q.Length = range;
    blocked = false;
    numHits = ai_RayCastObjects(from, group_ids[GROUP_HIT_TARGETS], &q);
    if (q.Length != range) {
        blocked = true;
        if (blockDist != NULL) {
            *blockDist = q.Length;
        }
    } else if (blockDist != NULL) {
        *blockDist = 0.0f;
    }
    switch (gun) {
    case 0:
        AI->Common_Gun0.Blocked = blocked;
        AI->Common_Gun0.BlockDist = q.Length;
        break;
    case 1:
        AI->Common_Gun1.Blocked = blocked;
        AI->Common_Gun1.BlockDist = q.Length;
        break;
    default:
        ((AI_GUN *)gun)->Blocked = blocked;
        ((AI_GUN *)gun)->BlockDist = q.Length;
        break;
    }

    if (numHits == 0) {
        return true;
    }
    if (AI->Side == SIDE_ENEMY) {
        if (!AI->Common_Target.Side0Only) {
            for (i = 0; i < numHits; i++) {
                if (q.HitIDs[i] == AI->Common_MyID) {
                    if (i + 1 == numHits) {
                        return true;
                    }
                } else {
                    if (ai_GetObjectSide(q.HitIDs[i]) != SIDE_ENEMY) {
                        return true;
                    }
                    break;
                }
            }
        } else {
            for (i = 0; i < numHits; i++) {
                if (q.HitIDs[i] == AI->Common_MyID) {
                    if (i + 1 == numHits) {
                        return true;
                    }
                } else {
                    if (ai_GetObjectSide(q.HitIDs[i]) == SIDE_FRIENDLY) {
                        return true;
                    }
                    break;
                }
            }
        }
    } else {
        for (i = 0; i < numHits; i++) {
            if (q.HitIDs[i] == AI->Common_MyID) {
                if (i + 1 == numHits) {
                    return true;
                }
            } else {
                if (ai_GetObjectSide(q.HitIDs[i]) == SIDE_ENEMY) {
                    return true;
                }
                break;
            }
        }
    }
    return false;
}

/* ai_IsLineOfFireClear from a point ahead units before from, along its direction. */
bool __cdecl ai_IsLineOfFireClearAhead(AI_VARS *AI, obj_common *from, float ahead, int gun, float *blockDist)
{
    obj_common fromAhead;

    gsys_memcpy(&fromAhead, from, sizeof(obj_common));
    fromAhead.pos.x += fromAhead.dir.x * ahead;
    fromAhead.pos.y += fromAhead.dir.y * ahead;
    fromAhead.pos.z += fromAhead.dir.z * ahead;
    return ai_IsLineOfFireClear(AI, &fromAhead, gun, blockDist);
}

/* Stores in *aim_point where target will be after the time a shot of the given speed takes from from to where
   it is now; with a speed of 0 or less, where it is. */
void __cdecl ai_LeadTarget(obj_common *from, obj_common *target, float speed, hal_vec3 *aim_point)
{
    hal_vec3 delta;
    float dist;
    float time;

    delta.x = target->pos.x - from->pos.x;
    delta.y = target->pos.y - from->pos.y;
    delta.z = target->pos.z - from->pos.z;
    dist = hal_vec_Length(&delta);
    if (speed > 0.0f) {
        time = dist / speed;
    } else {
        time = 0.0f;
    }
    aim_point->x = target->vel.x * time + target->pos.x;
    aim_point->y = target->vel.y * time + target->pos.y;
    aim_point->z = target->vel.z * time + target->pos.z;
}

/* Casts a ray from pos along the unit vector dir, length long, and returns the distance to the nearest hit,
   or length when there is none. It ends early at a hit no farther than stopDist.
   flags: PROBE_GROUND tests the ground, PROBE_OBJECTS the objects of ProbeGroups. *hitFlags gets the same
   bits for what was hit. *hitID gets the object of the nearest hit, NODE_NIL for the ground, or ignoreID when
   nothing is hit. On a ground hit *groundNormal gets the smoothed normal there, and *groundDist, unless
   groundDist is NULL, the distance; they are left alone otherwise.
   note: ignoreID ends the walk of its group, so the objects behind it are not tested.
   note: for the groups with SphereOnly the fraction of the ray is taken for the distance, so such a hit
   counts, and is returned, as one at most a unit away. */
float __cdecl ai_ProbeRay(hal_vec3 *pos, hal_vec3 *dir, ushort ignoreID, ushort *hitID, float length, float stopDist,
                          float *groundDist, hal_vec3 *groundNormal, byte flags, uchar *hitFlags)
{
    float nearest;
    hal_vec3 ray;
    ray_hit hit;
    int i;
    message_iter iter;
    ushort id;
    message_obj *obj;
    float entry;

    nearest = length;
    *hitID = ignoreID;
    *hitFlags = 0;
    if (length == 0.0f) {
        return 0.0f;
    }
    ray.x = dir->x * length;
    ray.y = dir->y * length;
    ray.z = dir->z * length;
    if ((flags & PROBE_GROUND) && hmap_CastRay(pos, &ray, &hmap_reserved, &hit)) {
        ray.x = hit.pos.x - pos->x;
        ray.y = hit.pos.y - pos->y;
        ray.z = hit.pos.z - pos->z;
        *hitID = NODE_NIL;
        hmap_GetHeightSmooth(hit.pos.x, hit.pos.z, &hmap_reserved, &hit);
        *groundNormal = hit.normal;
        *hitFlags |= PROBE_GROUND;
        if (groundDist != NULL) {
            *groundDist = hit.dist;
        }
        nearest = hit.dist;
        if (nearest <= stopDist) {
            return nearest;
        }
    }
    if (flags & PROBE_OBJECTS) {
        for (i = 0; ProbeGroups[i].Group != GROUP_LIST_END; i++) {
            if (!ProbeGroups[i].SphereOnly) {
                for (id = message_GetFirstObject(group_ids[ProbeGroups[i].Group], &iter);
                     id != NODE_NIL && id != ignoreID; id = message_GetNextObject(&iter)) {
                    obj = message_GetObject(id);
                    if (obj->inst != NULL && bound_RayHitInstance(obj->inst, pos, &ray, &hit) && hit.dist < nearest) {
                        nearest = hit.dist;
                        *hitID = id;
                        *hitFlags |= PROBE_OBJECTS;
                        if (nearest <= stopDist) {
                            return nearest;
                        }
                    }
                }
            } else {
                for (id = message_GetFirstObject(group_ids[ProbeGroups[i].Group], &iter);
                     id != NODE_NIL && id != ignoreID; id = message_GetNextObject(&iter)) {
                    obj = message_GetObject(id);
                    if (obj->inst != NULL) {
                        entry = bound_GetRaySphereEntry(obj->inst, pos, &ray);
                        if (entry > 0.0f && entry < nearest) {
                            nearest = entry;
                            *hitID = id;
                            *hitFlags |= PROBE_OBJECTS;
                            if (nearest <= stopDist) {
                                return nearest;
                            }
                        }
                    }
                }
            }
        }
    }
    return nearest;
}

/* Adds one to the level's kills when the side in the object's flags is SIDE_ENEMY. */
void __cdecl ai_CountKill(message_obj *obj)
{
    int side;

    side = 3 - ((obj->flags & OBJ_SIDE_MASK) >> OBJ_SIDE_SHIFT);
    if (side == SIDE_ENEMY) {
        current_level_stats.Kills++;
    }
}
