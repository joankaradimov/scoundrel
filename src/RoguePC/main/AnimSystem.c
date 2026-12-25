#include "rs3d_decls.h"

/* animsystem.c: the skeletal animations a level has loaded, those of the AT-AT, the AT-ST and the AT-PT.
   anim_Handles keeps up to 16 sets by their resource names, so that all walkers of a kind share one that is
   read once; a set stays until the level ends. The walkers' modules attach the sets to their models with
   hal_anim_Attach. */

/* Starts the animation system for a level: resets the HAL's animations and empties every slot. */
bool __cdecl anim_Init(void)
{
    int i;

    hal_anim_Init();
    for (i = 0; i < 16; i++) {
        anim_Handles[i].asys_Handle = NULL;
    }
    return true;
}

/* Ends the animation system for a level: frees every loaded set, empties the slots and resets the
   HAL's animations. */
bool __cdecl anim_Exit(void)
{
    int i;

    for (i = 0; i < 16; i++) {
        if (anim_Handles[i].asys_Handle != NULL) {
            gsys_free(anim_Handles[i].asys_Handle);
        }
        anim_Handles[i].asys_Handle = NULL;
    }
    hal_anim_Init();
    return true;
}

/* Returns the animation set of that name, loading and relocating it into a free slot the first
   time; NULL when no slot is free. */
hal_animset * __cdecl anim_Load(char *Name)
{
    int i;
    int j;

    if (strlen(Name) >= 32) {
        _assert("strlen(Name) < 32", "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\AnimSystem.c", 104);
    }

    j = -1;
    for (i = 0; i < 16; i++) {
        if (anim_Handles[i].asys_Handle != NULL) {
            if (strcmp(anim_Handles[i].asys_Name, Name) == 0) {
                return anim_Handles[i].asys_Handle;
            }
        }
        else {
            j = i;
        }
    }

    if (j == -1) {
        _assert("j != -1", "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\AnimSystem.c", 115);
    }
    if (j == -1) {
        return NULL;
    }

    strcpy(anim_Handles[j].asys_Name, Name);
    anim_Handles[j].asys_Handle = data_LoadResource(Name);
    if (anim_Handles[j].asys_Handle == NULL) {
        _assert("anim_Handles[j].asys_Handle != NULL",
                "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\AnimSystem.c", 123);
    }
    hal_anim_RelocateSet(anim_Handles[j].asys_Handle);
    return anim_Handles[j].asys_Handle;
}
