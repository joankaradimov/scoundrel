#include "rs3d_decls.h"

/* soundboxes.c: sound boxes, the areas of a level that change the music. A box watches where the player is,
   in x and z only, and sends the song manager (sm_SetBoxInfo) one request when the player gets into its
   inner part and another when he leaves the whole box; its level record names the music, the fades, how
   often the box works and the game flag or counter it waits for. When play goes on after the player's craft
   was lost, all boxes forget that he was inside. */

#ifndef NODE_NIL
#define NODE_NIL 0xffff
#endif
#ifndef MSG_NEW
#define MSG_NEW 1 /* data: the box's level record */
#endif
#ifndef MSG_UPDATE
#define MSG_UPDATE 3 /* data: the time step in seconds, a float */
#endif
#ifndef MSG_RESTART
#define MSG_RESTART 12 /* to a sound box; other objects give the number other meanings */
#endif
#ifndef GROUP_PLAYER
#define GROUP_PLAYER 1
#endif
#ifndef GROUP_SOUNDBOXES
#define GROUP_SOUNDBOXES 30
#endif
#ifndef L3D_CAT_TYPE_BOX
#define L3D_CAT_TYPE_BOX 6
#endif
#ifndef INT_MAX
#define INT_MAX 0x7fffffff
#endif
#ifndef MS_PER_SECOND
#define MS_PER_SECOND 1000.0f
#endif

/* The message handler of a sound box, a box of the level that changes the music when the player
   enters or leaves it. data is the box's level record for MSG_NEW and the time step (a float) for
   MSG_UPDATE. An update does nothing while the record's game flag has another value than it asks for
   or its game counter is too low; one that uses the box up deletes the object. MSG_RESTART has the
   box forget that the player is in it and that it waits. Always returns 1. */
int __cdecl soundboxes_Handler(message_obj *obj, ushort msg, void *data)
{
    SOUNDBOX_OBJECT_VARS *soundbox;
    l3d_soundbox *param;
    float dt;

    soundbox = obj->data;
    switch (msg) {
    case MSG_NEW:
        param = data;
        obj->common = &soundbox->common;
        soundbox->l3dParam = param;
        soundbox->common.pos.x = param->position.x;
        soundbox->common.pos.y = param->position.y;
        soundbox->common.pos.z = param->position.z;
        soundbox->Entered = false;
        soundbox->RetriggerTimer = 0.0f;
        soundbox->RetriggerWait = false;
        soundbox->field_0x0 = 0;
        soundboxes_InitInnerBox(soundbox);
        message_JoinGroup(group_ids[GROUP_SOUNDBOXES], obj);
        break;

    case MSG_UPDATE:
        dt = *(float *)data;
        param = soundbox->l3dParam;
        if (param->ValidateFlag != 0 && game_flags[param->ValidateFlag] != param->ValidateFlag_to) {
            return 1;
        }
        if (param->ValidateCounter != 0
            && game_counters[param->ValidateCounter] < param->ValidateCount) {
            return 1;
        }
        if (soundboxes_UpdateBox(soundbox, dt) == true) {
            message_DeleteObject(obj->id);
            return 1;
        }
        break;

    case MSG_RESTART:
        soundbox->Entered = false;
        soundbox->RetriggerTimer = 0.0f;
        soundbox->RetriggerWait = false;
        break;
    }
    return 1;
}

/* Compares the player's position with the box, in x and z only, and sends sm_SetBoxInfo the box's
   music request: the one for entering when the player is in the inner box and had not entered, the
   one for leaving when the player had entered and is outside the whole box. After a leave, a box with
   a RetriggerDelay does nothing for that many seconds. The inner box is the linked one, or else the
   box scaled by InnerScale. dt is the time step in seconds. Returns true when the leave was the last
   of the record's Uses (which it counts down; 0 from the start is no limit) or sm_SetBoxInfo returned
   true, which it never does. */
bool __cdecl soundboxes_UpdateBox(SOUNDBOX_OBJECT_VARS *soundbox, float dt)
{
    float inner_scale;
    hal_vec3 inner_min;
    songmgr_box_request box;
    hal_vec3 next_pos;
    obj_common *player;
    hal_vec3 *player_pos;
    bool finished;
    ushort player_id;
    l3d_soundbox *param;
    message_iter iter;
    hal_vec3 *pos;
    hal_vec3 max;

    finished = false;
    if (soundbox->RetriggerWait) {
        soundbox->RetriggerTimer += dt;
        if (soundbox->RetriggerTimer < soundbox->l3dParam->RetriggerDelay) {
            return false;
        }
        soundbox->RetriggerTimer = 0.0f;
        soundbox->RetriggerWait = false;
    }

    pos = &soundbox->common.pos;
    max.x = pos->x + soundbox->l3dParam->scaling.x;
    max.z = pos->z + soundbox->l3dParam->scaling.z;
    player_id = message_GetFirstObject(group_ids[GROUP_PLAYER], &iter);
    if (player_id != NODE_NIL) {
        player = message_GetCommon(player_id);
        player_pos = &player->pos;
        /* note: nothing reads the player's next position */
        next_pos.x = player->vel.x * dt + player_pos->x;
        next_pos.y = player->vel.y * dt + player_pos->y;
        next_pos.z = player->vel.z * dt + player_pos->z;

        if (player_pos->x < pos->x || player_pos->x > max.x
            || player_pos->z < pos->z || player_pos->z > max.z) {
            if (soundbox->Entered == true) {
                soundbox->Entered = false;
                if (soundbox->l3dParam->RetriggerDelay != 0.0f) {
                    soundbox->RetriggerWait = true;
                    soundbox->RetriggerTimer = 0.0f;
                }
                param = soundbox->l3dParam;
                box.Music = (ushort)param->LeaveMusic;
                box.Choice1 = (ushort)param->Choice1;
                box.field_0x26 = 1;
                box.Fallback = (ushort)param->Fallback;
                box.FadeInTime = (ushort)(int)(param->LeaveFadeInTime * MS_PER_SECOND);
                box.FadeOutTime = (ushort)(int)(param->LeaveFadeOutTime * MS_PER_SECOND);
                box.PlayTime = 0.0f;
                box.Loops = 1;
                box.MaxLoops = 1;
                box.Interrupt = 0;
                box.Sync = false;
                box.StopPrev = false;
                box.Enter = false;
                box.BoxIndex = param->Index;
                box.field_0x10 = INT_MAX;
                box.field_0x14 = INT_MAX;
                box.field_0x18 = INT_MAX;
                box.field_0x1c = INT_MAX;
                box.LeaveTime = param->LeaveTime;
                box.FlagIndex = param->FlagIndex;
                box.FlagValue = param->FlagValue;
                box.CounterIndex = param->CounterIndex;
                box.CounterLimit = param->CounterLimit;
                box.field_0x30 = 0;
                if (soundbox->l3dParam->Uses != 0) {
                    soundbox->l3dParam->Uses--;
                    if (soundbox->l3dParam->Uses == 0) {
                        finished = true;
                        box.StopPrev = true;
                    }
                }
                if (sm_SetBoxInfo(&box) == true) {
                    finished = true;
                }
            }
        } else {
            if (!soundbox->HasInnerBox) {
                inner_scale = soundbox->l3dParam->InnerScale;
                /* note: the lower edge in z is worked out from the size in x, and the upper edges lie
                   the scaled size from the box's own corner, not from the inner one */
                inner_min.x = (soundbox->l3dParam->scaling.x
                               - soundbox->l3dParam->scaling.x * inner_scale) / 2.0f + pos->x;
                inner_min.z = (soundbox->l3dParam->scaling.x
                               - soundbox->l3dParam->scaling.x * inner_scale) / 2.0f + pos->z;
                max.x = soundbox->l3dParam->scaling.x * inner_scale + pos->x;
                max.z = soundbox->l3dParam->scaling.z * inner_scale + pos->z;
            } else {
                inner_min.x = soundbox->InnerLeft;
                inner_min.z = soundbox->InnerBottom;
                max.x = soundbox->InnerRight;
                max.z = soundbox->InnerTop;
            }
            if (player_pos->x >= inner_min.x && player_pos->x <= max.x
                && player_pos->z >= inner_min.z && player_pos->z <= max.z && !soundbox->Entered) {
                soundbox->Entered = true;
                param = soundbox->l3dParam;
                box.Music = (ushort)param->EnterMusic;
                box.Choice1 = (ushort)param->Choice1;
                box.field_0x26 = 1;
                box.Fallback = (ushort)param->Fallback;
                box.FadeInTime = (ushort)(int)(param->EnterFadeInTime * MS_PER_SECOND);
                box.FadeOutTime = (ushort)(int)(param->EnterFadeOutTime * MS_PER_SECOND);
                box.PlayTime = param->PlayTime;
                box.Loops = param->Loops;
                box.MaxLoops = param->MaxLoops;
                box.Interrupt = param->Interrupt;
                box.Sync = false;
                box.StopPrev = false;
                box.Enter = true;
                box.BoxIndex = param->Index;
                box.LeaveTime = param->LeaveTime;
                box.FlagIndex = param->FlagIndex;
                box.FlagValue = param->FlagValue;
                box.CounterIndex = param->CounterIndex;
                box.CounterLimit = param->CounterLimit;
                box.field_0x30 = 1;
                if (sm_SetBoxInfo(&box) == true) {
                    finished = true;
                }
            }
        }
    }
    return finished;
}

/* Takes the edges of the sound box's inner box from the box its level record links to, and sets
   HasInnerBox; without a link it only clears HasInnerBox. l3dParam must be set. Asserts that there is
   one link at most, that it is to a box, and that this box lies inside the record's own in x and z. */
void __cdecl soundboxes_InitInnerBox(SOUNDBOX_OBJECT_VARS *soundbox)
{
    l3d_lnk *lnk;
    l3d_soundbox *param;
    l3d_soundbox *inner;

    param = soundbox->l3dParam;
    if (param->num_lnk_InnerBoxLinks != 0) {
        if (param->num_lnk_InnerBoxLinks != 1) {
            _assert("param->num_lnk_InnerBoxLinks == 1",
                    "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\SoundBoxes.c", 272);
        }
        /* the links lie lnk_InnerBoxLinks bytes behind their count */
        lnk = (l3d_lnk *)((char *)&soundbox->l3dParam->num_lnk_InnerBoxLinks
                          + soundbox->l3dParam->lnk_InnerBoxLinks);
        if (lnk->Cat != L3D_CAT_TYPE_BOX) {
            _assert("lnk->Cat == L3D_CAT_TYPE_BOX",
                    "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\SoundBoxes.c", 274);
        }
        inner = l3d.dat->lists[L3D_CAT_TYPE_BOX].items[lnk->Index];
        soundbox->InnerLeft = inner->position.x;
        if (soundbox->InnerLeft < param->position.x) {
            _assert("soundbox->InnerLeft >= param->position.x",
                    "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\SoundBoxes.c", 277);
        }
        soundbox->InnerBottom = inner->position.z;
        if (soundbox->InnerBottom < param->position.z) {
            _assert("soundbox->InnerBottom >= param->position.z",
                    "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\SoundBoxes.c", 279);
        }
        soundbox->InnerRight = soundbox->InnerLeft + inner->scaling.x;
        if (param->position.x + param->scaling.x < soundbox->InnerRight) {
            _assert("soundbox->InnerRight <= param->position.x + param->scaling.x",
                    "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\SoundBoxes.c", 281);
        }
        soundbox->InnerTop = soundbox->InnerBottom + inner->scaling.z;
        if (param->position.z + param->scaling.z < soundbox->InnerTop) {
            _assert("soundbox->InnerTop <= param->position.z + param->scaling.z",
                    "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\SoundBoxes.c", 283);
        }
        soundbox->HasInnerBox = true;
    } else {
        soundbox->HasInnerBox = false;
    }
}

/* Has every sound box forget that the player is in it and that it waits for its RetriggerDelay. The
   uses its record has left stay as they are. */
void __cdecl soundboxes_ResetBoxes(void)
{
    message_Send(group_ids[GROUP_SOUNDBOXES], MSG_RESTART, NULL);
}
