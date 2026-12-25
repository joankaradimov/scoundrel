#include "rs3d_decls.h"

/* sleep: the script function "sleep" of the interpreter's own table of native functions,
   script_default_natives: the calling thread gives up the rest of its time slice. Nothing calls it in this
   program, where main and fett_main configure the interpreter with rogue_script_natives in place of that
   table. */

/* The clami script native 'sleep': it raises the running thread's yield flag so the interpreter gives up the rest of the tick. */
int __cdecl sleep(clami_native_context *ctx)
{
    ctx->yield = 1;
    return 0;
}
