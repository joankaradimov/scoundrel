/* Gui.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

char *FileMenu[17] = {
    "^f01New View...", "^f01Load View...\t\t\t^f03(ALT+l)", "^f01Save View...\t\t\t^f03(ALT+s)", "", "^f01Edit...>>",
    ">^f01Enter Code \t\t\t^f03(ALT+e)", ">^f01Exit  Code \t\t\t^f03(ALT+x)", ">^f01Loop  Code \t\t\t^f03(ALT+p)",
    ">^f01External File...\t\t^f03(ALT+r)", "^f01Templates...>>", ">Set Underlay...\t\t\t^f03(ALT+n)",
    ">Set Overlay... \t\t\t^f03(ALT+v)", "", "^f01Reset All", "^f01Update Pal/Links \t^f03(ALT+u)",
    "^f01Dump Screen Image\t^f03(ALT+d)", "^f01Quit             \t^f03(SH+q)"
};
int FileMenuKeys[17] = {0, 16492, 16499, 0, 0, 16485, 16504, 16496, 16498, 0, 16494, 16502, 0, 0, 16501, 16484, 81};
char *ObjectMenu[38] = {
    "^f01Create New.. \t^f03(CTL+n)", "^f01Load...      \t^f03(CTL+l)", "^f01Save...      \t\t^f03(CTL+s)",
    "^f01Clone...     \t\t^f03(CTL+e)", "", "^f01Hide         \t^f03(CTL+z)", "^f01Move...      \t^f03(CTL+v)",
    "^f01Show   >>", ">^f01Show All", ">^f01Show Selected", "^f01Hold/Unhold  \t^f03(CTL+h)", "^f01Select >>",
    ">^f01Select All", ">^f01Select By Name", ">^f01Deselect All", ">^f01Deselect By Name", "",
    "^f01Delete       \t(DEL)", "^f01Rename...        \t^f03(CTL+r)", "^f01Set Slave...", "^f01Layer     >>",
    ">^f01Bring to Front  \t^f03(CTL+f)", ">^f01Send to Back    \t^f03(CTL+b)", ">^f01Up one Layer    \t^f03(CTL+u)",
    ">^f01Down one Layer  \t^f03(CTL+d)", "", "^f01Import...    \t\t^f03(CTL+i)", "^f01Export..     \t^f03(CTL+x)",
    "^f01Modify...    \t^f03(CTL+m)", "^f01Action   >>", ">^f01Clear", ">^f01Set Link... \t^f03(CTL+k)",
    ">^f01Set Code... \t^f03(CTL+c)", "^f01Properties...\t\t^f03(CTL+p)", "^f01Audio...     \t\t^f03(CTL+a)",
    "^f01Mark AutoHide  >>", ">^f01Autohide ON\t^f03(CTL+o)", ">^f01Autohide OFF\t^f03(CTL+j)"
};
int ObjectMenuKeys[38] = {
    8302, 8300, 8307, 8293, 0, 8314, 8310, 0, 0, 0, 8296, 0, 0, 0, 0, 0, 0, 339, 8306, 0, 0, 8294, 8290, 8309, 8292,
    0, 8297, 8312, 8301, 0, 0, 8299, 8291, 8304, 8289, 0, 8303, 8298
};
char *ToolsMenu[15] = {
    "Databases files...  >>", ">^f01Sort by field value...", ">", ">^f01Filter equal...", ">^f01Filter not equal...",
    ">^f01Filter less than...", ">^f01Filter greater than...", ">^f01Filter starts with...", ">",
    ">^f01Create Speed Index...", "Align Top", "Align Left", "Align Right", "Align Bottom", "Location"
};
char *ConfigMenu[19] = {
    "^f01Load Configuration...", "^f01Save Configuration...", "", "^f01Fonts >>", ">^f01Load...", ">^f01Free",
    ">^f01Free All", ">^f01View...", "^f01Cursors >>", ">^f01Load...", ">^f01Free", "^f01Link Index >>",
    ">^f01Load...", ">^f01Free", ">^f01Edit...", "", "^f01Toggle Editing Mode \t\t^f03(TB)",
    "^f01Toggle Debug        \t^f03(ALT+t)", "^f01Toggle Scripts      \t^f03(CTL+t)"
};
int ConfigMenuKeys[19] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 9, 16500, 8308};
gui_file_filter DatabaseFileFilter = {.count = 2, .patterns = {"*.csv", "*.*"}};
char ChooseRecordText[101];
dbs_database *ChooseDatabase;
char ChooseFieldText[101];
int ToolsMenuKeys[15];
void *MenuBarWindow;
void *EditorWindow;
void *EditorFont;
char EditorWindowTitle[1];
char MenuBarTitle[1];
