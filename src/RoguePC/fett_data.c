/* fett.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

/* SCOUNDREL_DISC_CHECK=OFF makes it 0 (CMakeLists.txt) */
#ifndef CD_CHECK_ENABLED
#define CD_CHECK_ENABLED 1
#endif
byte CDCheckEnabled = CD_CHECK_ENABLED;
int FirstInitialize = 1;
int LastInputFrame = -1;
int ViewHistoryIndex = -1;
int ViewHistoryForwardLimit = -1;
int ViewHistoryNewest = -1;
int MouseOrKeyboardUsed = 1;
char ViewHistoryFiles[10][64];
char StartupViewDir[200];
int DebugBoxShown;
char StartupViewFile[64];
int EditorEnabled;
int EditMode;
int QuitRequested;
int MouseDisabled;
int mouse_deselect;
int FullRefreshCount;
bitmap *display_bitmap;
bitmap_clip_rect PendingRefresh;
int FrameCount;
int TimeMs;
int TimeFraction;
int LastTicks;
int mouse_x;
int mouse_y;
int mouse_z;
uint mouse_b;
uint prev_mouse_b;
int keyboard_key;
int keyboard_scancode;
int joystick_x;
int joystick_y;
int joystick_z;
int joystick_xrot;
int joystick_yrot;
int joystick_zrot;
int joystick_pov;
int joystick_b;
int startup_disk;
char *ViewCurrentDir;
char *ViewCurrentFile;
uint ViewFlags;
char ViewHistoryDirs[10][200];
byte DebugBoxEnabled;
int ViewHistoryOldest;
int prev_mouse_x;
int prev_mouse_y;
int prev_joystick_x;
int prev_joystick_y;
char StartupSettingsDir[1];
char StartupScriptDir[1];
int EditModePending;
filio_services *app_filio;
gui_services *app_gui;
file_services *app_file;
polyglot_services *app_polyglot;
keyboard_services *app_keyboard;
writeanim_services *app_writeanim;
