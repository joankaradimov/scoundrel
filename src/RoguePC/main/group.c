#include "rs3d_decls.h"

/* group: the set-up of the message groups by which the game addresses its objects by kind and side, such as
   the enemy's flyers or the player: 32 empty groups, whose ids go into group_ids. It is done when a level, a
   cutscene or the showroom has set up the message nodes. */

#ifndef NUM_GROUPS
#define NUM_GROUPS 32
#endif

/* Allocates the message nodes of the scene's object groups and puts their ids in group_ids, where
   the other modules look a group up by its number. The nodes of an earlier call are not freed. */
void __cdecl group_AllocIds(void)
{
    int i;

    for (i = 0; i < NUM_GROUPS; i++) {
        group_ids[i] = message_AllocNode(NULL);
    }
}
