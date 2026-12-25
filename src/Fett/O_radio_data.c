/* O_radio.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

static byte data_66edd8[4];

char *swe_radio_style_choices[4] = {"^f01Flat", "^f01Bevel Out", "^f01Bevel In", "^f01Push Button"};
char *swe_radio_pointer_choices[5] = {
    "^f010: Standard", "^f011: Select", "^f012: Wait", "^f013: Custom 1", "^f014: Custom 2"
};
gui_form_item swe_radio_properties_items[25] = {
    {
        .kind = 4,
        .value = data_66edd8,
        .label = "^f01Pointer:",
        .label_x = 5,
        .label_y = 5,
        .x = 5,
        .y = 20,
        .width = 140,
        .height = 25,
        .choices = swe_radio_pointer_choices,
        .num_choices = 5
    },
    {
        .value = data_66edd8,
        .label = "^f01Set Code...",
        .x = 5,
        .y = 80,
        .width = 140,
        .height = 25,
        .max = 1,
        .choices = (char **)0x63
    },
    {
        .value = data_66edd8,
        .label = "^f01Animation...",
        .x = 5,
        .y = 110,
        .width = 140,
        .height = 25,
        .max = 1,
        .choices = (char **)0x61
    },
    {
        .value = data_66edd8,
        .label = "^f01Mod Check Text...",
        .x = 5,
        .y = 140,
        .width = 140,
        .height = 25,
        .max = 1,
        .choices = (char **)0x6b
    },
    {
        .value = data_66edd8,
        .label = "^f01Mod Uncheck Text...",
        .x = 5,
        .y = 170,
        .width = 140,
        .height = 25,
        .max = 1,
        .choices = (char **)0x75
    },
    {.kind = 7, .value = data_66edd8, .label = "", .x = 180, .y = 5, .width = 170, .height = 235},
    {.kind = 6, .value = data_66edd8, .label = "^f02Border", .label_x = 185, .label_y = 8, .x = 185, .y = 8},
    {
        .kind = 4,
        .value = data_66edd8,
        .label = "^f01Style:",
        .label_x = 185,
        .label_y = 23,
        .x = 185,
        .y = 40,
        .width = 140,
        .height = 25,
        .choices = swe_radio_style_choices,
        .num_choices = 4
    },
    {
        .kind = 1,
        .value = data_66edd8,
        .label = "^f01Thickness: %ld  ",
        .label_x = 185,
        .label_y = 67,
        .x = 185,
        .y = 85,
        .width = 140,
        .height = 18,
        .max = 50
    },
    {
        .kind = 1,
        .value = data_66edd8,
        .label = "^f01Spacing: %ld  ",
        .label_x = 185,
        .label_y = 112,
        .x = 185,
        .y = 130,
        .width = 140,
        .height = 18,
        .max = 50
    },
    {
        .kind = 1,
        .value = data_66edd8,
        .label = "R: %03ld",
        .label_x = 305,
        .label_y = 160,
        .x = 185,
        .y = 160,
        .width = 110,
        .height = 18,
        .max = 255
    },
    {
        .kind = 1,
        .value = data_66edd8,
        .label = "G: %03ld",
        .label_x = 305,
        .label_y = 180,
        .x = 185,
        .y = 180,
        .width = 110,
        .height = 18,
        .max = 255
    },
    {
        .kind = 1,
        .value = data_66edd8,
        .label = "B: %03ld",
        .label_x = 305,
        .label_y = 200,
        .x = 185,
        .y = 200,
        .width = 110,
        .height = 18,
        .max = 255
    },
    {
        .kind = 1,
        .value = data_66edd8,
        .label = "A: %03ld",
        .label_x = 305,
        .label_y = 220,
        .x = 185,
        .y = 220,
        .width = 110,
        .height = 18,
        .max = 255
    },
    {.kind = 7, .value = data_66edd8, .label = "", .x = 180, .y = 245, .width = 170, .height = 110},
    {.kind = 6, .value = data_66edd8, .label = "^f02Background", .label_x = 185, .label_y = 248, .x = 185, .y = 248},
    {
        .kind = 1,
        .value = data_66edd8,
        .label = "R: %03ld",
        .label_x = 305,
        .label_y = 270,
        .x = 185,
        .y = 270,
        .width = 110,
        .height = 18,
        .max = 255
    },
    {
        .kind = 1,
        .value = data_66edd8,
        .label = "G: %03ld",
        .label_x = 305,
        .label_y = 290,
        .x = 185,
        .y = 290,
        .width = 110,
        .height = 18,
        .max = 255
    },
    {
        .kind = 1,
        .value = data_66edd8,
        .label = "B: %03ld",
        .label_x = 305,
        .label_y = 310,
        .x = 185,
        .y = 310,
        .width = 110,
        .height = 18,
        .max = 255
    },
    {
        .kind = 1,
        .value = data_66edd8,
        .label = "A: %03ld",
        .label_x = 305,
        .label_y = 330,
        .x = 185,
        .y = 330,
        .width = 110,
        .height = 18,
        .max = 255
    },
    {.kind = 7, .value = data_66edd8, .label = "", .x = 5, .y = 245, .width = 170, .height = 110},
    {.kind = 6, .value = data_66edd8, .label = "^f02Foreground", .label_x = 10, .label_y = 248, .x = 10, .y = 248},
    {
        .kind = 1,
        .value = data_66edd8,
        .label = "R: %03ld",
        .label_x = 130,
        .label_y = 270,
        .x = 10,
        .y = 270,
        .width = 110,
        .height = 18,
        .max = 255
    },
    {
        .kind = 1,
        .value = data_66edd8,
        .label = "G: %03ld",
        .label_x = 130,
        .label_y = 290,
        .x = 10,
        .y = 290,
        .width = 110,
        .height = 18,
        .max = 255
    },
    {
        .kind = 1,
        .value = data_66edd8,
        .label = "B: %03ld",
        .label_x = 130,
        .label_y = 310,
        .x = 10,
        .y = 310,
        .width = 110,
        .height = 18,
        .max = 255
    }
};
gui_form_desc swe_radio_properties_form = {
    .x = 130,
    .y = 30,
    .width = 380,
    .height = 420,
    .title = "^f02Radio Properties",
    .num_items = 25,
    .items = swe_radio_properties_items
};
LecShare_ModuleInterface swe_radio_lecmodule_interface = {
    .Register = swe_RadioRegister,
    .Unregister = swe_RadioUnregister,
    .Startup = swe_RadioStartup,
    .Shutdown = swe_RadioShutdown
};
scrobject_services swe_radio_interface = {
    .Describe = swe_RadioDescribe,
    .Alloc = (scrobject_services_Alloc_fn *)swe_RadioAlloc,
    .Free = (scrobject_services_Free_fn *)swe_RadioFree,
    .Load = (scrobject_services_Load_fn *)swe_RadioLoad,
    .Save = (scrobject_services_Save_fn *)swe_RadioSave,
    .BeginUpdateLinks = swe_RadioBeginUpdateLinks,
    .EndUpdateLinks = swe_RadioEndUpdateLinks,
    .UpdateLinks = (scrobject_services_UpdateLinks_fn *)swe_RadioUpdateLinks,
    .Update = (scrobject_services_Update_fn *)swe_RadioUpdate,
    .Animate = (scrobject_services_Animate_fn *)swe_RadioAnimate,
    .Draw = (scrobject_services_Draw_fn *)swe_RadioDraw,
    .Modify = (scrobject_services_Modify_fn *)swe_RadioEditText,
    .Properties = (scrobject_services_Properties_fn *)swe_RadioProperties,
    .Import = swe_RadioImport,
    .Export = swe_RadioExport,
    .Drag = swe_RadioDrag,
    .Activate = (scrobject_services_Activate_fn *)swe_RadioActivate,
    .SetVal = (scrobject_services_SetVal_fn *)swe_RadioSetVal,
    .GetVal = (scrobject_services_GetVal_fn *)swe_RadioGetVal
};
uint swe_radio_foreground_color = 0xffffffffu;
uint swe_radio_background_color = 0xff000000u;
char swe_radio_check_text[20] = "On";
char swe_radio_uncheck_text[20] = "Off";
LecShare_ServiceTable *swe_radio_lecshare;
char swe_radio_token[5000];
char swe_radio_line[5000];
char *swe_radio_module_config;
swe_radio *swe_radio_properties_object;
