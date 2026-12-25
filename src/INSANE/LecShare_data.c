/* LecShare.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

LecShare_ServiceTable LecShare_Services = {
    .Register = LecShare_Register,
    .Unregister = LecShare_Unregister,
    .Subscribe = LecShare_Subscribe,
    .Unsubscribe = LecShare_Unsubscribe,
    .BatchSubscribe = LecShare_BatchSubscribe,
    .BatchUnsubscribe = LecShare_BatchUnsubscribe,
    .GetEntry = LecShare_GetEntry,
    .GetNumEntries = LecShare_GetNumEntries,
    .Printf = LecShare_NullPrintf
};
char LecShare_CursorName[100];
char LecShare_ConfigBuffer[8192];
LecShare_Registry LecShare_State;
int LecShare_CursorIndex;
