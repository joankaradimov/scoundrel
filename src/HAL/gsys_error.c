#include "rs3d_decls.h"

/* gsys_error: the error messages of GSYS, formatted into gsys_error_text and printed to stdout until the HAL
   thread has loaded the debug font, from then on to the program's log (gsys_error_log says which). */

/* Formats a GSYS error message; prints it to stdout while gsys_error_log is 0, as it is until the HAL thread has
   loaded the debug font, else to the log; returns the number of characters formatted. */
int __cdecl gsys_ErrorPrintf(char *format, ...)
{
    va_list args;
    int len;

    va_start(args, format);
    /* note: vsprintf has no limit: a message of 2048 characters or more runs on past gsys_error_text into
       gsys_error_log and beyond */
    len = vsprintf(gsys_error_text, format, args);
    va_end(args); /* leaves no instruction: the optimized code keeps the pointer in a register it never reads again */
    if (gsys_error_log == 0) {
        printf("%s", gsys_error_text);
    } else {
        log_printf("%s", gsys_error_text);
    }
    return len;
}

/* Sets whether gsys_ErrorPrintf writes to the log (non-zero) or to stdout (0). */
void __stdcall gsys_EnableErrorLog(int enable)
{
    gsys_error_log = enable;
}
