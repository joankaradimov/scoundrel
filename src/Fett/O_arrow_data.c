/* O_arrow.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

static byte data_670188[4];
static char data_67018c[12];

char *swe_arrow_body_type_choices[12] = {
    "^f01Up", "^f01Down", "^f01Left", "^f01Right", "^f01Left - Up", "^f01Right - Up", "^f01Left - Down",
    "^f01Right - Down", "^f01Up - Left", "^f01Down - Left", "^f01Up - Right", "^f01Down - Right"
};
char *swe_arrow_head_type_choices[2] = {"^f01None", "^f01Standard"};
gui_form_item swe_arrow_properties_items[8] = {
    {
        .kind = 4,
        .value = data_670188,
        .label = "^f01Body Type:",
        .label_x = 5,
        .label_y = 2,
        .x = 5,
        .y = 20,
        .width = 140,
        .height = 25,
        .choices = swe_arrow_body_type_choices,
        .num_choices = 12
    },
    {
        .kind = 4,
        .value = data_670188,
        .label = "^f01Head Type:",
        .label_x = 5,
        .label_y = 47,
        .x = 5,
        .y = 65,
        .width = 140,
        .height = 25,
        .choices = swe_arrow_head_type_choices,
        .num_choices = 2
    },
    {.kind = 7, .value = data_670188, .label = data_67018c, .x = 5, .y = 100, .width = 170, .height = 90},
    {.kind = 6, .value = data_670188, .label = "^f02Arrow Color", .label_x = 10, .label_y = 103, .x = 10, .y = 103},
    {
        .kind = 1,
        .value = data_670188,
        .label = "R: %03ld",
        .label_x = 130,
        .label_y = 125,
        .x = 10,
        .y = 125,
        .width = 110,
        .height = 18,
        .max = 255
    },
    {
        .kind = 1,
        .value = data_670188,
        .label = "G: %03ld",
        .label_x = 130,
        .label_y = 145,
        .x = 10,
        .y = 145,
        .width = 110,
        .height = 18,
        .max = 255
    },
    {
        .kind = 1,
        .value = data_670188,
        .label = "B: %03ld",
        .label_x = 130,
        .label_y = 165,
        .x = 10,
        .y = 165,
        .width = 110,
        .height = 18,
        .max = 255
    },
    {
        .value = data_670188,
        .label = "^f01Animation...",
        .x = 5,
        .y = 205,
        .width = 140,
        .height = 25,
        .max = 1,
        .choices = (char **)0x6e
    }
};
gui_form_desc swe_arrow_properties_form = {
    .x = 220,
    .y = 90,
    .width = 200,
    .height = 300,
    .title = "^f02Arrow Properties",
    .num_items = 8,
    .items = swe_arrow_properties_items
};
char *swe_arrow_animation_mode_choices[3] = {"^f01None", "^f01Forward", "^f01Backward"};
gui_form_item swe_arrow_animation_items[11] = {
    {
        .kind = 1,
        .value = data_670188,
        .label = "^f01Start (msec): %ld  ",
        .label_x = 16,
        .label_y = 10,
        .x = 16,
        .y = 28,
        .width = 140,
        .height = 20,
        .max = 10000
    },
    {
        .kind = 1,
        .value = data_670188,
        .label = "^f01Duration (msec): %ld  ",
        .label_x = 16,
        .label_y = 55,
        .x = 16,
        .y = 73,
        .width = 140,
        .height = 20,
        .max = 10000
    },
    {.kind = 7, .value = data_670188, .x = 6, .y = 5, .width = 160, .height = 95, .max = 1},
    {
        .kind = 1,
        .value = data_670188,
        .label = "^f01Start Opacity: %ld  ",
        .label_x = 195,
        .label_y = 10,
        .x = 195,
        .y = 28,
        .width = 140,
        .height = 20,
        .max = 255
    },
    {
        .kind = 1,
        .value = data_670188,
        .label = "^f01Final Opacity: %ld  ",
        .label_x = 195,
        .label_y = 55,
        .x = 195,
        .y = 73,
        .width = 140,
        .height = 20,
        .max = 255
    },
    {.kind = 7, .value = data_670188, .x = 185, .y = 5, .width = 160, .height = 95, .max = 1},
    {
        .kind = 1,
        .value = data_670188,
        .label = "^f01Ease In: %ld  ",
        .label_x = 16,
        .label_y = 115,
        .x = 16,
        .y = 133,
        .width = 140,
        .height = 20,
        .max = 100
    },
    {
        .kind = 1,
        .value = data_670188,
        .label = "^f01Ease Out: %ld  ",
        .label_x = 16,
        .label_y = 160,
        .x = 16,
        .y = 178,
        .width = 140,
        .height = 20,
        .max = 100
    },
    {.kind = 7, .value = data_670188, .x = 6, .y = 110, .width = 160, .height = 95, .max = 1},
    {
        .kind = 4,
        .value = data_670188,
        .label = "^f01Animation Mode:",
        .label_x = 195,
        .label_y = 115,
        .x = 195,
        .y = 133,
        .width = 140,
        .height = 25,
        .choices = swe_arrow_animation_mode_choices,
        .num_choices = 3
    },
    {.kind = 7, .value = data_670188, .x = 185, .y = 110, .width = 160, .height = 95, .max = 1}
};
gui_form_desc swe_arrow_animation_form = {
    .x = 140,
    .y = 100,
    .width = 360,
    .height = 280,
    .title = "^f02Arrow Animation Properties",
    .num_items = 11,
    .items = swe_arrow_animation_items
};
LecShare_ModuleInterface swe_arrow_lecmodule_interface = {
    .Register = swe_ArrowRegister,
    .Unregister = swe_ArrowUnregister,
    .Startup = swe_ArrowStartup,
    .Shutdown = swe_ArrowShutdown
};
scrobject_services swe_arrow_interface = {
    .Describe = swe_ArrowDescribe,
    .Alloc = swe_ArrowAlloc,
    .Free = swe_ArrowFree,
    .Load = swe_ArrowLoad,
    .Save = swe_ArrowSave,
    .BeginUpdateLinks = swe_ArrowBeginUpdateLinks,
    .EndUpdateLinks = swe_ArrowEndUpdateLinks,
    .UpdateLinks = (scrobject_services_UpdateLinks_fn *)swe_ArrowUpdateLinks,
    .Update = swe_ArrowUpdate,
    .Animate = swe_ArrowAnimate,
    .Draw = swe_ArrowDraw,
    .Modify = swe_ArrowModify,
    .Properties = swe_ArrowProperties,
    .Import = swe_ArrowImport,
    .Export = swe_ArrowExport,
    .Drag = swe_ArrowDrag,
    .Activate = swe_ArrowActivate,
    .SetVal = swe_ArrowSetVal,
    .GetVal = swe_ArrowGetVal
};
short swe_arrow_body_type_flags[12] = {257, 258, 528, 544, 1601, 1668, 1554, 1576, 2324, 2376, 2337, 2434};
LecShare_ServiceTable *swe_arrow_lecshare;
char swe_arrow_line[200];
swe_arrow *swe_arrow_properties_object;
char *swe_arrow_module_config;
