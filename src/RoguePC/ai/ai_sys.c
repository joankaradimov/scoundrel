#include "rs3d_decls.h"

/* ai_sys.c: the memory of the AI records (AI_VARS), one for each computer-controlled object, with room
   behind it for the object type's own variables. Records are cut from blocks of UNITS_PER_BLOCK units, each
   the size of an AI_VARS; FreeList holds the blocks with a unit left, FullList the others, and a block is
   freed when its last record goes. An object's handler gets its record from ai_sys_Create and gives it back
   with ai_sys_Destroy; the game loop empties the lists when it sets a level up and frees every block when
   the level ends. */

/* AI_VARS.Side while no side is set: neither friendly nor enemy */
#ifndef SIDE_NONE
#define SIDE_NONE 3
#endif
#ifndef TARGET_CLASS_NONE
#define TARGET_CLASS_NONE 6
#endif
#ifndef MOVE_MODE_NONE
#define MOVE_MODE_NONE 0
#endif
#ifndef NODE_NIL
#define NODE_NIL 0xffff
#endif
/* gsys_malloc: a block that does not move */
#ifndef GSYS_MEM_FIXED
#define GSYS_MEM_FIXED 0x1
#endif
/* the units of a block, each of an AI_VARS' size */
#ifndef UNITS_PER_BLOCK
#define UNITS_PER_BLOCK 4
#endif

/* Empties the two block lists, without freeing what is on them, and resets the convoy, the AT-PT and
   the World Devastator modules. */
void __cdecl ai_sys_Init(void)
{
    FreeList = NULL;
    FreeList = FullList = NULL;
    convoy_Reset();
    atpt_Reset();
    worlddevastator_Reset();
}

/* Frees every block, and with them all AI records. */
void __cdecl ai_sys_FreeAll(void)
{
    ai_sys_block *block;

    while (FreeList != NULL) {
        block = FreeList;
        FreeList = FreeList->next;
        gsys_free(block);
    }
    while (FullList != NULL) {
        block = FullList;
        FullList = FullList->next;
        gsys_free(block);
    }
}

/* Gives obj an AI record with size bytes for the object type's own variables behind it, stores it in
   *ai and obj->ai, sets its common part up (no side, no movement, targeting off, no gun functions, a
   target node of its own) and calls init, if there is one, with obj, the type's variables and data.
   The rest of the record holds what the memory had. A data other than NULL is read as an object
   generator's message (OBJGEN_NEW_MSG), whose two counters the record keeps.
   note: worlddevastator_ShldGenHandler passes a record of another kind, and what that has in their place
   is taken for the counters.
   Returns true, or false, with *ai and obj->ai as they were, when ai_sys_AllocVars returns NULL. */
bool __cdecl ai_sys_Create(AI_VARS **ai, int size, message_obj *obj, ai_sys_init_fn init, void *data)
{
    AI_VARS *AiVars;
    OBJGEN_NEW_MSG *genMsg;

    AiVars = ai_sys_AllocVars(size + (int)sizeof(AI_VARS));
    if (AiVars == NULL) {
        _assert("AiVars != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\ai\\ai_sys.c", 297);
    }
    if (AiVars != NULL) {
        *ai = AiVars;
        AiVars->Common_MyID = obj->id;
        AiVars->Remove = 0;
        AiVars->Finished = 0;
        AiVars->DestroyEvent = 0;
        AiVars->Side = SIDE_NONE;
        if (data == NULL) {
            AiVars->FromGenerator = 0;
        } else {
            genMsg = data;
            AiVars->FromGenerator = 1;
            AiVars->GenAlive = genMsg->GenAlive;
            AiVars->GenKilled = genMsg->GenKilled;
        }
        AiVars->MoveMode = MOVE_MODE_NONE;
        AiVars->MoveFlags = 0;
        AiVars->Common_Target.Linked = 0;
        AiVars->Common_Target.Enabled = 0;
        AiVars->Common_Target.Name = NULL;
        AiVars->Common_Target.Class = TARGET_CLASS_NONE;
        AiVars->Common_Target.Class2 = TARGET_CLASS_NONE;
        AiVars->Common_Target.Group = message_AllocNode(obj);
        if (AiVars->Common_Target.Group == NODE_NIL) {
            _assert("AiVars->Common.Target.Group != NODE_NIL", "D:\\Scoundrel\\Code\\RoguePC\\src\\ai\\ai_sys.c", 335);
        }
        AiVars->Common_Gun0.FireFn = NULL;
        AiVars->Common_Gun1.FireFn = NULL;
        obj->ai = AiVars;
        AiVars->type_vars = AiVars + 1;
        if (init != NULL) {
            init(obj, AiVars->type_vars, data);
        }
        return true;
    }
    return false;
}

/* Allocates size bytes as consecutive units of one block and returns the first unit, with only its
   block, num_units and first_unit set. A block without a free unit left goes to FullList. Returns
   NULL when FreeList is empty (no block yet, or all of them full) and none can be allocated; when it
   has blocks without room for size and a further one cannot be allocated, only the assert catches it.
   note: size must not be above UNITS_PER_BLOCK units, which nothing tests. */
AI_VARS *__cdecl ai_sys_AllocVars(int size)
{
    int num_units;
    int free_count;
    int first_unit;
    int unit;
    ai_sys_block *node;
    ai_sys_block *last;
    AI_VARS *AiVars;

    if (FreeList == NULL) {
        FreeList = gsys_malloc(sizeof(ai_sys_block), GSYS_MEM_FIXED);
        if (FreeList == NULL) {
            _assert("FreeList != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\ai\\ai_sys.c", 53);
        }
        if (FreeList == NULL) {
            return NULL;
        }
        FreeList->prev = NULL;
        FreeList->next = NULL;
        FreeList->num_free = UNITS_PER_BLOCK;
        for (unit = 0; unit < UNITS_PER_BLOCK; unit++) {
            FreeList->unit_free[unit] = 1;
        }
    }

    num_units = (int)((size + sizeof(AI_VARS) - 1) / sizeof(AI_VARS));

    /* note: the last place where the units would fit is never tried (< for <=), so the last unit of a
       block serves only a request that starts before it, and one of a whole block always takes a new one */
    last = NULL;
    for (node = FreeList; node != NULL; node = node->next) {
        if (node->num_free >= num_units) {
            for (first_unit = 0; first_unit < UNITS_PER_BLOCK - num_units; first_unit++) {
                if (node->unit_free[first_unit] == 0) {
                    continue;
                }
                free_count = 0;
                for (unit = first_unit; unit < first_unit + num_units; unit++) {
                    if (node->unit_free[unit] == 1) {
                        free_count++;
                    }
                }
                if (free_count == num_units) {
                    goto found;
                }
            }
        }
        last = node;
    }

    node = gsys_malloc(sizeof(ai_sys_block), GSYS_MEM_FIXED);
    if (node == NULL) {
        _assert("node != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\ai\\ai_sys.c", 98);
    }
    node->num_free = UNITS_PER_BLOCK;
    for (unit = 0; unit < UNITS_PER_BLOCK; unit++) {
        node->unit_free[unit] = 1;
    }
    node->next = NULL;
    node->prev = last;
    last->next = node;
    first_unit = 0;

found:
    for (unit = first_unit; unit < first_unit + num_units; unit++) {
        node->unit_free[unit] = 0;
    }
    node->num_free -= (uchar)num_units;
    if (node->num_free == 0) {
        if (node->prev != NULL) {
            node->prev->next = node->next;
        }
        if (node->next != NULL) {
            node->next->prev = node->prev;
        }
        if (node == FreeList) {
            FreeList = FreeList->next;
        }
        node->prev = NULL;
        if (FullList != NULL) {
            node->next = FullList;
            FullList->prev = node;
        } else {
            node->next = NULL;
        }
        FullList = node;
    }

    AiVars = &node->units[first_unit];
    AiVars->block = node;
    AiVars->num_units = (uchar)num_units;
    AiVars->first_unit = (uchar)first_unit;
    return AiVars;
}

/* Clears the target of the AI record *ai and frees the record; the pointers to it keep their values.
   Always returns true. */
bool __cdecl ai_sys_Destroy(AI_VARS **ai)
{
    ai_ClearTarget(*ai);
    ai_sys_FreeVars(*ai);
    return true;
}

/* Gives an AI record's units back to their block. A block with all of its units free again is freed;
   one that was full goes back to the head of FreeList. */
void __cdecl ai_sys_FreeVars(AI_VARS *ai)
{
    ai_sys_block *node;
    ai_sys_block **list;
    bool was_full;
    int i;

    node = ai->block;
    if (node->num_free + ai->num_units == UNITS_PER_BLOCK) {
        list = node->num_free == 0 ? &FullList : &FreeList;
        if (node->prev != NULL) {
            node->prev->next = node->next;
        }
        if (node->next != NULL) {
            node->next->prev = node->prev;
        }
        if (node == *list) {
            *list = (*list)->next;
        }
        gsys_free(node);
    } else {
        was_full = node->num_free == 0;
        for (i = 0; i < ai->num_units; i++) {
            node->unit_free[ai->first_unit + i] = 1;
        }
        node->num_free += ai->num_units;
        if (was_full == true) {
            if (node->prev != NULL) {
                node->prev->next = node->next;
            }
            if (node->next != NULL) {
                node->next->prev = node->prev;
            }
            if (node == FullList) {
                FullList = FullList->next;
            }
            node->prev = NULL;
            if (FreeList != NULL) {
                node->next = FreeList;
                FreeList->prev = node;
                FreeList = node;
            } else {
                FreeList = node;
                node->next = NULL;
            }
        }
    }
}

/* Deletes the AI's object when the record's Remove flag is set. */
void __cdecl ai_sys_CheckRemove(AI_VARS *AiVars)
{
    if (AiVars->Remove != 0) {
        message_DeleteObject(AiVars->Common_MyID);
    }
}
