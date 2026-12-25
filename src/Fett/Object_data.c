/* Object.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

static byte data_659980[4];

char *obj_RolloverTypeChoices[2] = {"^f01Start Only", "^f01Start-Stop"};
gui_form_item obj_ObjectSoundsItems[4] = {
    {
        .kind = 1,
        .value = data_659980,
        .label = "^f01Activate %ld:   ",
        .label_x = 5,
        .label_y = 5,
        .x = 5,
        .y = 30,
        .width = 140,
        .height = 15,
        .max = 50
    },
    {
        .kind = 1,
        .value = data_659980,
        .label = "^f01Rollover %ld:   ",
        .label_x = 5,
        .label_y = 50,
        .x = 5,
        .y = 75,
        .width = 140,
        .height = 15,
        .max = 50
    },
    {
        .kind = 1,
        .value = data_659980,
        .label = "^f01UnRollover %ld:   ",
        .label_x = 5,
        .label_y = 95,
        .x = 5,
        .y = 120,
        .width = 140,
        .height = 15,
        .max = 50
    },
    {
        .kind = 4,
        .value = data_659980,
        .label = "^f01Rollover Type:",
        .label_x = 5,
        .label_y = 140,
        .x = 5,
        .y = 155,
        .width = 140,
        .height = 25,
        .choices = obj_RolloverTypeChoices,
        .num_choices = 2
    }
};
gui_form_desc obj_ObjectSoundsForm = {
    .x = 230,
    .y = 100,
    .width = 180,
    .height = 280,
    .title = "^f02Object Sounds",
    .num_items = 4,
    .items = obj_ObjectSoundsItems
};
LecShare_ModuleInterface obj_LecModuleInterface = {
    .Register = obj_ObjectRegister,
    .Unregister = obj_ObjectUnregister,
    .Startup = obj_ObjectStartup,
    .Shutdown = obj_ObjectShutdown
};
gui_file_filter obj_LinkViewFilter = {.count = 2, .patterns = {"*.slb", "*.*"}};
int obj_LastMouseX = -1;
int obj_LastMouseY = -1;
undefined DAT_00639bce;
int obj_DragStartX;
int obj_DragStartY;
int obj_DragStartWidth;
int obj_DragStartHeight;
char obj_LastFindName[100];
LecShare_ServiceTable *obj_LecShare;
int obj_DragMouseX;
obj_object_type obj_ObjectTypes[20];
int obj_DragMouseY;
int obj_ObjectTypeKeys[20];
char *obj_ModuleConfig;
char obj_SelectItemText[200];
int obj_SelectListSelected;
int obj_DragStartHitpoly[8];
char *obj_ObjectTypeNames[20];
int obj_NumObjects;
int obj_NumObjectTypes;
swe_object *obj_CurrentObject;
swe_object *obj_HiliteObject;
int obj_Loading;
swe_object *obj_ReportUnfound;
int obj_MouseValid;
int obj_LastMouseTime;
