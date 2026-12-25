#include "rs3d_decls.h"

/* craft_engine_sound: the engine sound of a craft, an object of its own that each player craft creates, and
   each wingman but one that starts as a wreck. It moves a looping sound emitter with the craft, bends its
   pitch by the craft's speed and climb, and deletes itself when the craft is gone. */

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
#define MSG_UPDATE 3
#endif

/* An index into group_ids: the engine sounds, which GameLoop_Run sends MSG_UPDATE and no MSG_DRAW. */
#ifndef GROUP_ENGINE_SOUNDS
#define GROUP_ENGINE_SOUNDS 28
#endif
#ifndef CHEAT_CAR
#define CHEAT_CAR 0x2
#endif
#ifndef ENGINE_SOUND_VWING
#define ENGINE_SOUND_VWING 3
#endif
#ifndef SFX_CAR_ENGINE
#define SFX_CAR_ENGINE 120
#endif
#ifndef PLAYER_CRAFT_HIDDEN
#define PLAYER_CRAFT_HIDDEN 0x100
#endif
/* The flags of MusyX's sndAddEmitter, spelled as in its header. */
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
#ifndef PITCH_BEND_CENTER
#define PITCH_BEND_CENTER 8192.0f
#endif
#ifndef PITCH_BEND_MAX
#define PITCH_BEND_MAX 0x3fff
#endif

/* Object handler of a craft's engine sound; it returns 1 for every message.
   MSG_NEW: data points to two ushorts, the craft's object id and its index in craft_engine_sounds. It
   watches the craft and starts the emitter, or deletes itself where the craft has no object.
   MSG_UPDATE: moves the emitter with the craft and bends its pitch by the speed and the climb; while
   player 0's craft is hidden, its emitter still moves, but at volume 0 and without a new pitch. It
   deletes itself once the craft is gone.
   MSG_DELETE: frees the watch group and removes the emitter. */
int __cdecl craft_EngineSoundHandler(message_obj *obj, ushort msg, void *data)
{
    ENGINE_SOUND_VARS *esv = obj->data;
    ENGINE_SOUND_TYPE *info = esv->info;
    ushort *params;
    obj_common *common;
    ushort watched;
    ushort fxid;
    float speed;
    int pitch;

    switch (msg) {
    case MSG_NEW:
        params = data;
        esv->craft_id = params[0];
        esv->type = params[1];
        info = &craft_engine_sounds[esv->type];
        esv->info = info;
        esv->field_0x6 = 0;
        common = message_GetCommon(esv->craft_id);
        if (common == NULL) {
            /* note: MSG_DELETE then frees a group and an emitter that were never set */
            message_DeleteObject(obj->id);
            return 1;
        }
        esv->watch_group = message_CreateWatchGroup(obj->id, esv->craft_id);
        /* the cheat puts a car in the place of the player's V-wing */
        if ((current_game.Cheats[0] & CHEAT_CAR) != 0 && esv->type == ENGINE_SOUND_VWING
            && esv->craft_id == add_craft_GetPlayerID(0)) {
            fxid = SFX_CAR_ENGINE;
        } else {
            fxid = info->fxid;
        }
        sndAddEmitter(&esv->emitter, &common->pos.x, &common->vel.x, info->max_dis, info->comp,
                      SND_EMITTER_CONTINOUS | SND_EMITTER_RESTARTABLE | SND_EMITTER_PAUSABLE
                          | SND_EMITTER_DOPPLERFX,
                      fxid, info->maxvol, info->minvol);
        message_JoinGroup(group_ids[GROUP_ENGINE_SOUNDS], obj);
        break;

    case MSG_DELETE:
        message_FreeGroup(esv->watch_group);
        sndRemoveEmitter(&esv->emitter);
        break;

    case MSG_UPDATE:
        watched = message_GetWatchedObject(esv->watch_group);
        if (watched == NODE_NIL || (common = message_GetCommon(watched)) == NULL) {
            message_DeleteObject(obj->id);
            return 1;
        }
        if (watched == add_craft_GetPlayerID(0) && (players[0].craft.flags & PLAYER_CRAFT_HIDDEN) != 0) {
            sndUpdateEmitter(&esv->emitter, &common->pos.x, &common->vel.x, 0);
            break;
        }
        sndUpdateEmitter(&esv->emitter, &common->pos.x, &common->vel.x, info->maxvol);

        pitch = (int)(-common->dir.y * info->climb_pitch + PITCH_BEND_CENTER);
        speed = (float)sqrt(common->vel.x * common->vel.x + common->vel.y * common->vel.y
                            + common->vel.z * common->vel.z);
        speed = (speed + 0.5f - info->min_speed) / (info->max_speed - info->min_speed);
        pitch = (int)(pitch + info->speed_pitch * speed);
        pitch = pitch < 0 ? 0 : pitch > PITCH_BEND_MAX ? PITCH_BEND_MAX : pitch;
        sndFXPitchBend(sndEmitterVoiceID(&esv->emitter), (ushort)pitch);
        break;
    }
    return 1;
}
