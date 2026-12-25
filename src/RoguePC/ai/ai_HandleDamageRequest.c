#include "rs3d_decls.h"

/* obj@0x403c00: the answer that the handlers of the AI objects share to a damage request (message 7): damage
   of the request's kind 1 is sent on, as MSG_DAMAGE, to the object that the request names, and a request of
   another kind does nothing. */

#ifndef NODE_NIL
#define NODE_NIL 0xffff
#endif
#ifndef MSG_DAMAGE
#define MSG_DAMAGE 5
#endif

/* Shared by the AI object handlers for message 7, whose parameter is a DAMAGE_REQUEST_MSG: for kind 1
   it sends the damage Param points to on to the object TargetID, as a damage message with no shot and
   no hit position, and returns 1. For any other kind it does nothing and returns 0. obj is not read. */
int __cdecl ai_HandleDamageRequest(message_obj *obj, void *data)
{
    DAMAGE_REQUEST_MSG *request = data;
    DAMAGE_MSG damageMsg;
    ushort *damage;
    int handled;

    switch (request->Kind) {
    case 1:
        damage = request->Param;
        /* note: ShooterID is left unset; the other senders of such a message store NODE_NIL there */
        damageMsg.ShotID = NODE_NIL;
        damageMsg.Weapon = 7;
        damageMsg.Damage = *damage;
        damageMsg.Hit = NULL;
        message_Send(request->TargetID, MSG_DAMAGE, &damageMsg);
        handled = 1;
        break;
    default:
        handled = 0;
        break;
    }
    return handled;
}
