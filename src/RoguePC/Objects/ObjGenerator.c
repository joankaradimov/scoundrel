#include "rs3d_decls.h"

/* objgenerator.c: object generators, unseen objects of a level that keep making others: copies of one level
   record (TIEs, AT-STs, yachts, shuttles, walking people), at the splines, boxes or spheres the generator's
   own record lists. The record sets how many may live at once, after how many killed ones the generator is
   done, the delay between two, and the game flag or counter the generator waits for; it also keeps the counts
   of the living and the killed. One that is deleted alive, as a TIE is when it is out of range, counts as
   neither, so that another can take its place. An object is made only where the place is out of view. */

#ifndef MSG_NEW
#define MSG_NEW 1 /* data: the level record */
#endif
#ifndef MSG_DELETE
#define MSG_DELETE 2
#endif
#ifndef MSG_UPDATE
#define MSG_UPDATE 3 /* data: the time step in seconds, a float */
#endif
#ifndef MSG_DAMAGE_REQUEST
#define MSG_DAMAGE_REQUEST 7 /* data: DAMAGE_REQUEST_MSG */
#endif
#ifndef NODE_NIL
#define NODE_NIL 0xffff
#endif
#ifndef GROUP_EFFECTS
#define GROUP_EFFECTS 10 /* index into group_ids */
#endif
#ifndef L3D_CAT_TYPE_SPLINE
#define L3D_CAT_TYPE_SPLINE 3 /* the category of a level record, as are the next */
#endif
#ifndef L3D_CAT_TYPE_BOX
#define L3D_CAT_TYPE_BOX 6
#endif
#ifndef L3D_CAT_TYPE_SPHERE
#define L3D_CAT_TYPE_SPHERE 7
#endif
#ifndef MAX_GAME_FLAGS
#define MAX_GAME_FLAGS 128
#endif
#ifndef MAX_GAME_COUNTERS
#define MAX_GAME_COUNTERS 128
#endif
#ifndef MAX_UPDATES_OUT_OF_RANGE
#define MAX_UPDATES_OUT_OF_RANGE 20
#endif
#ifndef APPEAR_RADIUS
#define APPEAR_RADIUS 2.0f /* no object is made while a sphere of this radius around its place is in view */
#endif

/* The text at an offset from the start of the record that holds the offset. */
#ifndef RECORD_TEXT
#define RECORD_TEXT(record, offset) ((char *)(record) + (offset))
#endif

/* Object handler of an object generator, which makes objects like the one its level record names, at splines,
   boxes and spheres of the level. It returns 1 for every message.
   MSG_NEW: data is the level record, an l3d_objgen.
   MSG_DELETE: puts the record back on the map grid, unless MaxObjects is above 0 and as many are killed. The
   counts of living and killed objects are the record's, so that they outlast the generator;
   ai_ReleaseL3DParam, which counts them down and up, takes one with AI->Remove or AI->Finished for killed.
   MSG_UPDATE: does nothing while the game flag the record names, if any, is not set, or the game counter it
   names, if any, is below ValidateCount. Else it deletes the generator when MaxObjects objects are killed,
   where that is above 0. With fewer than MaxAlive alive, and MaxObjects not reached by the living and the
   killed ones together, it runs the timer that AppearDelay sets after each object, and when that is out
   makes one, at the next place of the record's list or at a random one. Where the place is in view, or of
   another category, nothing is made, and the next update tries the next name or a random one again. At last
   the generator is deleted once it has been out of range for more than MAX_UPDATES_OUT_OF_RANGE of these
   updates in a row.
   MSG_DAMAGE_REQUEST: ai_HandleDamageRequest. */
int __cdecl objgenerator_Handler(message_obj *obj, ushort msg, void *data)
{
    GEN_OBJECT_VARS *gen = obj->data;

    switch (msg) {
    case MSG_NEW: {
        l3d_objgen *l3dParam = data;

        gen->l3dParam = l3dParam;
        gen->common.pos.x = l3dParam->position.x;
        gen->common.pos.y = l3dParam->position.y;
        gen->common.pos.z = l3dParam->position.z;
        gen->common.dir.x = gen->common.dir.y = gen->common.dir.z = 0.0f;
        gen->common.vel.x = gen->common.vel.y = gen->common.vel.z = 0.0f;
        obj->common = &gen->common;
        message_JoinGroup(group_ids[GROUP_EFFECTS], obj);
        gen->OutOfRangeCount = 0;
        gen->AppearTimer = 0.0f;
        break;
    }
    case MSG_DELETE:
        gen->l3dParam->ID = NODE_NIL;
        if (gen->l3dParam->Killed < gen->l3dParam->MaxObjects || gen->l3dParam->MaxObjects <= 0) {
            l3d_AddMapNode(gen->l3dParam, &gen->l3dParam->position);
        }
        break;
    case MSG_UPDATE: {
        float dt = *(float *)data;
        char *targets;
        l3d_object *appearObj;
        OBJGEN_NEW_MSG nm;
        char appearName[256];

        if (gen->l3dParam->ValidateFlag != 0) {
            if (!(gen->l3dParam->ValidateFlag > 0 && gen->l3dParam->ValidateFlag <= MAX_GAME_FLAGS)) {
                _assert("gen->l3dParam->ValidateFlag > 0 && gen->l3dParam->ValidateFlag <= MAX_GAME_FLAGS",
                        "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\ObjGenerator.c", 135);
            }
            if (!game_flags[gen->l3dParam->ValidateFlag]) {
                return 1;
            }
        }
        if (gen->l3dParam->ValidateCounter != 0) {
            if (!(gen->l3dParam->ValidateCounter > 0 && gen->l3dParam->ValidateCounter <= MAX_GAME_COUNTERS)) {
                _assert("gen->l3dParam->ValidateCounter > 0 && gen->l3dParam->ValidateCounter <= MAX_GAME_COUNTERS",
                        "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\ObjGenerator.c", 141);
            }
            if (game_counters[gen->l3dParam->ValidateCounter] < gen->l3dParam->ValidateCount) {
                return 1;
            }
        }
        if (gen->l3dParam->Killed >= gen->l3dParam->MaxObjects && gen->l3dParam->MaxObjects > 0) {
            message_DeleteObject(obj->id);
            return 1;
        }

        if (gen->l3dParam->Alive < gen->l3dParam->MaxAlive &&
            (gen->l3dParam->Alive + gen->l3dParam->Killed < gen->l3dParam->MaxObjects ||
             gen->l3dParam->MaxObjects <= 0)) {
            if (gen->AppearTimer <= 0.0f) {
                targets = RECORD_TEXT(gen->l3dParam, gen->l3dParam->AppearNamesOffset);
                if (*targets == 0) {
                    _assert("*targets != 0", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\ObjGenerator.c", 164);
                }
                if (gen->l3dParam->AppearRandom) {
                    ai_PickRandomEntry(targets, appearName);
                } else {
                    gen->l3dParam->NextAppearIndex =
                        ai_PickEntry(targets, gen->l3dParam->NextAppearIndex, appearName);
                }

                /* note: a name that no record has is read through here, before the asserts test for it */
                appearObj = l3d_Find(appearName);
                switch (appearObj->Cat) {
                case L3D_CAT_TYPE_SPLINE:
                    nm.AppearObj = appearObj;
                    if (nm.AppearObj == NULL) {
                        _assert("nm.AppearObj != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\ObjGenerator.c",
                                176);
                    }
                    nm.AppearPos = &appearObj->position;
                    break;
                case L3D_CAT_TYPE_SPHERE:
                    nm.AppearObj = appearObj;
                    if (nm.AppearObj == NULL) {
                        _assert("nm.AppearObj != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\ObjGenerator.c",
                                183);
                    }
                    nm.AppearPos = &appearObj->position;
                    break;
                case L3D_CAT_TYPE_BOX:
                    nm.AppearObj = appearObj;
                    if (nm.AppearObj == NULL) {
                        _assert("nm.AppearObj != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\ObjGenerator.c",
                                190);
                    }
                    nm.AppearPos = &appearObj->position;
                    break;
                default:
                    /* AppearPos stays unset: without AppearObj it is not read */
                    nm.AppearObj = NULL;
                    break;
                }

                if (nm.AppearObj != NULL && !ai_IsSphereVisible(nm.AppearPos, APPEAR_RADIUS)) {
                    nm.AppearName = appearName;
                    nm.l3dCloneParam = l3d_Find(RECORD_TEXT(gen->l3dParam, gen->l3dParam->CloneNameOffset));
                    if (nm.l3dCloneParam == NULL) {
                        _assert("nm.l3dCloneParam != NULL",
                                "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\ObjGenerator.c", 203);
                    }
                    nm.GenKilled = &gen->l3dParam->Killed;
                    nm.GenAlive = &gen->l3dParam->Alive;
                    /* note: it counts as alive even where worldobjects_CreateClone makes none */
                    gen->l3dParam->Alive++;
                    worldobjects_CreateClone(&nm);
                    gen->AppearTimer = gen->l3dParam->AppearDelay;
                }
            } else {
                gen->AppearTimer -= dt;
            }
        }

        if (l3d_IsObjectInRange(&gen->common)) {
            gen->OutOfRangeCount = 0;
        } else {
            gen->OutOfRangeCount += (char)frame_time_Count(dt); /* the original counts each update */
            if (gen->OutOfRangeCount > MAX_UPDATES_OUT_OF_RANGE) {
                message_DeleteObject(obj->id);
                return 1;
            }
        }
        break;
    }
    case MSG_DAMAGE_REQUEST:
        ai_HandleDamageRequest(obj, data);
        break;
    }
    return 1;
}
