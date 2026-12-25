#include "rs3d_decls.h"

/* obj@0x488860: two functions with empty bodies that the front end and the cut scenes call at their start
   and at their end. FUN_00488860 gets 1 from the front end and 2 from a cut scene; nothing shows what the
   two were for. */

/* Empty body; called with 1 while the front end starts up and with 2 while a cut-scene scene is set up. */
void __cdecl FUN_00488860(int mode)
{
    /* note: the original keeps 8 bytes for locals that it never uses, and never reads mode. Nothing shows the types of those locals, so none is declared here. */
}

/* Empty body; FUN_00488860's counterpart, called in main_frontend_Run's teardown and as cutscene_Play's last call. */
void __cdecl FUN_0048886a(void)
{
}
