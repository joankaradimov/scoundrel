#include "rs3d_decls.h"

/* obj@0x584580: what the game may ask about the processor: the clock in MHz, the type and the number of
   processors, which boot.c found out at the start. PickDetailSettings chooses by the clock what the command
   line left open of the effects and the level of detail. */

/* Copies the CPU clock in MHz, the CPU type and the processor count boot.c measured into the caller's record; always returns FALSE. */
bool __fastcall gsys_GetCPUInfo(gsys_cpuinfo *info)
{
    /* the processor count is a dword; the record keeps its low byte */
    info->num_processors = (byte)boot_num_processors;
    info->cpu_type = boot_cpu_type;
    info->mhz = boot_cpu_mhz;
    info->field_0x0 = 0;
    /* note: the record is filled, yet the function returns false on its only path; neither caller reads the result */
    return false;
}
