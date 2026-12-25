/* wor.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

gui_file_filter SettingsFileFilter = {.count = 2, .patterns = {"*.set", "*.*"}};
gui_file_filter ScriptFileFilter = {.count = 4, .patterns = {"*.s", "*.c", "*.h", "*.*"}};
gui_file_filter ViewFileFilter = {.count = 2, .patterns = {"*.slb", "*.*"}};
gui_file_filter ObjectFileFilter = {.count = 2, .patterns = {"*.sob", "*.*"}};
gui_file_filter CursorFileFilter = {.current = 7, .count = 1, .patterns = {""}};
gui_file_filter FontFileFilter = {.current = 4, .count = 1, .patterns = {""}};
gui_file_filter IndexFileFilter = {.count = 2, .patterns = {"*.idx", "*.*"}};
char MessageText[200];
char FilterPatterns[20][20];
wor_state wor;
char ViewLine[200];
char ScriptDir[200];
char ScriptFile[64];
char SettingsDir[200];
char SettingsFile[64];
char ViewDir[200];
char ViewFile[64];
char ObjectDir[200];
char ObjectFile[64];
char CursorDir[200];
char CursorFile[64];
char FontDir[10][200];
char FontFile[10][64];
char FontPath[10][264];
char IndexDir[200];
char IndexFile[64];
resource_services *app_resource;
