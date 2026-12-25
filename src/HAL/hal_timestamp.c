#include "rs3d_decls.h"

/* hal_timestamp: the CPU's time-stamp counter, read into a 64-bit stamp (hal_ReadTimeStamp) and taken as the
   cycles since such a stamp (hal_ElapsedCycles), which also takes the stamp anew. hal.c times its frames
   with it, and boot.c measures the CPU's clock. */

/* The compilers' intrinsic for the RDTSC instruction, declared as <intrin.h> declares it, since the rewrite includes
   no system header: the counter, which the instruction leaves in EDX:EAX, as one 64-bit value. MSVC and clang both
   compile a call of it to the instruction itself. */
unsigned long long __rdtsc(void);

/* Stores the CPU time-stamp counter in *stamp, preserving every register. */
/* note: the original is hand-written: it has no frame, saves EAX, EDX and ECX before its body and restores them
   before its RET, which no compiler does in a __cdecl function. None of its five callers reads EAX, EDX or ECX after
   the call before it writes the register, so the C form drops nothing a caller sees. */
void __cdecl hal_ReadTimeStamp(ulonglong *stamp)
{
    *stamp = __rdtsc();
}

/* Returns the CPU cycles since *stamp and restamps *stamp with the current time-stamp counter. */
/* note: hand-written like hal_ReadTimeStamp (EDX and ECX saved and restored around the body). It subtracts the old
   stamp from the counter in 64 bits (SUB, then SBB for the high dword) before it stores the new stamp, but it returns
   EAX alone: EDX is reused to store the new stamp and then restored to the caller's value, so the high dword of the
   difference is lost and a span of 2^32 cycles or more comes back modulo 2^32. */
uint __cdecl hal_ElapsedCycles(ulonglong *stamp)
{
    ulonglong now = __rdtsc();
    ulonglong elapsed = now - *stamp;

    *stamp = now;
    return (uint)elapsed;   /* the low dword only, as the original returns EAX alone */
}
