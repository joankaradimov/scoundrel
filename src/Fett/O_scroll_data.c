/* O_scroll.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

static byte data_66af74[4];

char *swe_scroll_bar_type_choices[3] = {"^f01Right Side", "^f01Left Side", "^f01None"};
char *swe_scroll_mode_choices[3] = {"^f01Box Hilite", "^f01No Hilite", "^f01Brighten"};
char *swe_scroll_style_choices[4] = {"^f01Flat", "^f01Bevel Out", "^f01Bevel In", "^f01Push Button"};
char *swe_scroll_pointer_choices[5] = {
    "^f010: Standard", "^f011: Select", "^f012: Wait", "^f013: Custom 1", "^f014: Custom 2"
};
char *swe_scroll_hotspot_choices[3] = {"^f01Box", "^f01Poly", "^f01None"};
char *swe_scroll_justify_scroll_choices[3] = {"^f01Left", "^f01Center", "^f01Right"};
gui_form_item swe_scroll_properties_items[27] = {
    {
        .kind = 4,
        .value = data_66af74,
        .label = "^f01Pointer:",
        .label_x = 5,
        .label_y = 5,
        .x = 5,
        .y = 20,
        .width = 170,
        .height = 25,
        .choices = swe_scroll_pointer_choices,
        .num_choices = 5
    },
    {
        .kind = 4,
        .value = data_66af74,
        .label = "^f01Hotspot:",
        .label_x = 5,
        .label_y = 50,
        .x = 5,
        .y = 65,
        .width = 170,
        .height = 25,
        .choices = swe_scroll_hotspot_choices,
        .num_choices = 3
    },
    {
        .value = data_66af74,
        .label = "^f01Edit Code...",
        .x = 5,
        .y = 100,
        .width = 170,
        .height = 25,
        .max = 1,
        .choices = (char **)0x73
    },
    {
        .value = data_66af74,
        .label = "^f01Appearance...",
        .x = 5,
        .y = 130,
        .width = 170,
        .height = 25,
        .max = 1,
        .choices = (char **)0x61
    },
    {
        .value = data_66af74,
        .label = "^f01Animation...",
        .x = 5,
        .y = 160,
        .width = 170,
        .height = 25,
        .max = 1,
        .choices = (char **)0x6e
    },
    {
        .value = data_66af74,
        .label = "^f01Set Database...",
        .x = 5,
        .y = 190,
        .width = 170,
        .height = 25,
        .max = 1,
        .choices = (char **)0x64
    },
    {.kind = 7, .value = data_66af74, .label = "", .x = 180, .y = 5, .width = 170, .height = 235},
    {.kind = 6, .value = data_66af74, .label = "^f02Border", .label_x = 185, .label_y = 8, .x = 185, .y = 8},
    {
        .kind = 4,
        .value = data_66af74,
        .label = "^f01Style:",
        .label_x = 185,
        .label_y = 23,
        .x = 185,
        .y = 40,
        .width = 140,
        .height = 25,
        .choices = swe_scroll_style_choices,
        .num_choices = 4
    },
    {
        .kind = 1,
        .value = data_66af74,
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
        .value = data_66af74,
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
        .value = data_66af74,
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
        .value = data_66af74,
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
        .value = data_66af74,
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
        .value = data_66af74,
        .label = "A: %03ld",
        .label_x = 305,
        .label_y = 220,
        .x = 185,
        .y = 220,
        .width = 110,
        .height = 18,
        .max = 255
    },
    {.kind = 7, .value = data_66af74, .label = "", .x = 180, .y = 245, .width = 170, .height = 110},
    {.kind = 6, .value = data_66af74, .label = "^f02Background", .label_x = 185, .label_y = 248, .x = 185, .y = 248},
    {
        .kind = 1,
        .value = data_66af74,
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
        .value = data_66af74,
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
        .value = data_66af74,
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
        .value = data_66af74,
        .label = "A: %03ld",
        .label_x = 305,
        .label_y = 330,
        .x = 185,
        .y = 330,
        .width = 110,
        .height = 18,
        .max = 255
    },
    {.kind = 7, .value = data_66af74, .label = "", .x = 5, .y = 245, .width = 170, .height = 110},
    {.kind = 6, .value = data_66af74, .label = "^f02Foreground", .label_x = 10, .label_y = 248, .x = 10, .y = 248},
    {
        .kind = 1,
        .value = data_66af74,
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
        .value = data_66af74,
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
        .value = data_66af74,
        .label = "B: %03ld",
        .label_x = 130,
        .label_y = 310,
        .x = 10,
        .y = 310,
        .width = 110,
        .height = 18,
        .max = 255
    },
    {
        .kind = 1,
        .value = data_66af74,
        .label = "A: %03ld",
        .label_x = 130,
        .label_y = 330,
        .x = 10,
        .y = 330,
        .width = 110,
        .height = 18,
        .max = 255
    }
};
gui_form_desc swe_scroll_properties_form = {
    .x = 137,
    .y = 30,
    .width = 365,
    .height = 420,
    .title = "^f02Scroll Properties",
    .num_items = 27,
    .items = swe_scroll_properties_items
};
gui_form_item swe_scroll_appearance_items[20] = {
    {
        .kind = 4,
        .value = data_66af74,
        .label = "^f01Justify Scroll",
        .label_x = 5,
        .label_y = 5,
        .x = 5,
        .y = 20,
        .width = 170,
        .height = 25,
        .max = 2,
        .flags = 2,
        .choices = swe_scroll_justify_scroll_choices,
        .num_choices = 3
    },
    {
        .kind = 4,
        .value = data_66af74,
        .label = "^f01Scroll Bar Type?",
        .label_x = 5,
        .label_y = 50,
        .x = 5,
        .y = 65,
        .width = 170,
        .height = 25,
        .max = 1,
        .choices = swe_scroll_bar_type_choices,
        .num_choices = 3
    },
    {
        .kind = 4,
        .value = data_66af74,
        .label = "^f01Mode",
        .label_x = 5,
        .label_y = 95,
        .x = 5,
        .y = 110,
        .width = 170,
        .height = 25,
        .max = 1,
        .choices = swe_scroll_mode_choices,
        .num_choices = 3
    },
    {.kind = 7, .value = data_66af74, .label = "", .x = 5, .y = 150, .width = 170, .height = 130},
    {.kind = 6, .value = data_66af74, .label = "^f02Borders", .label_x = 10, .label_y = 153, .x = 10, .y = 153},
    {
        .kind = 1,
        .value = data_66af74,
        .label = "Top: %03ld",
        .label_x = 110,
        .label_y = 175,
        .x = 10,
        .y = 175,
        .width = 90,
        .height = 18,
        .max = 100
    },
    {
        .kind = 1,
        .value = data_66af74,
        .label = "Bot: %03ld",
        .label_x = 110,
        .label_y = 195,
        .x = 10,
        .y = 195,
        .width = 90,
        .height = 18,
        .max = 100
    },
    {
        .kind = 1,
        .value = data_66af74,
        .label = "Lft: %03ld",
        .label_x = 110,
        .label_y = 215,
        .x = 10,
        .y = 215,
        .width = 90,
        .height = 18,
        .max = 100
    },
    {
        .kind = 1,
        .value = data_66af74,
        .label = "Rgt: %03ld",
        .label_x = 110,
        .label_y = 235,
        .x = 10,
        .y = 235,
        .width = 90,
        .height = 18,
        .max = 100
    },
    {
        .kind = 1,
        .value = data_66af74,
        .label = "Gap: %03ld",
        .label_x = 110,
        .label_y = 255,
        .x = 10,
        .y = 255,
        .width = 90,
        .height = 18,
        .max = 100
    },
    {.kind = 7, .value = data_66af74, .label = "", .x = 180, .y = 5, .width = 170, .height = 120},
    {
        .kind = 6,
        .value = data_66af74,
        .label = "^f02Hilite Foreground",
        .label_x = 185,
        .label_y = 8,
        .x = 185,
        .y = 8
    },
    {
        .kind = 1,
        .value = data_66af74,
        .label = "R: %03ld",
        .label_x = 305,
        .label_y = 30,
        .x = 185,
        .y = 30,
        .width = 110,
        .height = 18,
        .max = 255
    },
    {
        .kind = 1,
        .value = data_66af74,
        .label = "G: %03ld",
        .label_x = 305,
        .label_y = 50,
        .x = 185,
        .y = 50,
        .width = 110,
        .height = 18,
        .max = 255
    },
    {
        .kind = 1,
        .value = data_66af74,
        .label = "B: %03ld",
        .label_x = 305,
        .label_y = 70,
        .x = 185,
        .y = 70,
        .width = 110,
        .height = 18,
        .max = 255
    },
    {.kind = 7, .value = data_66af74, .label = "", .x = 180, .y = 150, .width = 170, .height = 90},
    {
        .kind = 6,
        .value = data_66af74,
        .label = "^f02Hilite Background",
        .label_x = 185,
        .label_y = 153,
        .x = 185,
        .y = 153
    },
    {
        .kind = 1,
        .value = data_66af74,
        .label = "R: %03ld",
        .label_x = 305,
        .label_y = 175,
        .x = 185,
        .y = 175,
        .width = 110,
        .height = 18,
        .max = 255
    },
    {
        .kind = 1,
        .value = data_66af74,
        .label = "G: %03ld",
        .label_x = 305,
        .label_y = 195,
        .x = 185,
        .y = 195,
        .width = 110,
        .height = 18,
        .max = 255
    },
    {
        .kind = 1,
        .value = data_66af74,
        .label = "B: %03ld",
        .label_x = 305,
        .label_y = 215,
        .x = 185,
        .y = 215,
        .width = 110,
        .height = 18,
        .max = 255
    }
};
gui_form_desc swe_scroll_appearance_form = {
    .x = 137,
    .y = 75,
    .width = 365,
    .height = 330,
    .title = "^f02Scroll Appearance",
    .num_items = 20,
    .items = swe_scroll_appearance_items
};
gui_form_item swe_scroll_animation_items[12] = {
    {
        .kind = 1,
        .value = data_66af74,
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
        .value = data_66af74,
        .label = "^f01Duration (msec): %ld  ",
        .label_x = 16,
        .label_y = 55,
        .x = 16,
        .y = 73,
        .width = 140,
        .height = 20,
        .max = 10000
    },
    {.kind = 7, .value = data_66af74, .x = 6, .y = 5, .width = 160, .height = 95, .max = 1},
    {
        .kind = 1,
        .value = data_66af74,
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
        .value = data_66af74,
        .label = "^f01Final Opacity: %ld  ",
        .label_x = 195,
        .label_y = 55,
        .x = 195,
        .y = 73,
        .width = 140,
        .height = 20,
        .max = 255
    },
    {.kind = 7, .value = data_66af74, .x = 185, .y = 5, .width = 160, .height = 95, .max = 1},
    {
        .kind = 1,
        .value = data_66af74,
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
        .value = data_66af74,
        .label = "^f01Ease Out: %ld  ",
        .label_x = 16,
        .label_y = 160,
        .x = 16,
        .y = 178,
        .width = 140,
        .height = 20,
        .max = 100
    },
    {.kind = 7, .value = data_66af74, .x = 6, .y = 110, .width = 160, .height = 95, .max = 1},
    {
        .kind = 1,
        .value = data_66af74,
        .label = "^f01Horiz Slide: %ld  ",
        .label_x = 195,
        .label_y = 115,
        .x = 195,
        .y = 133,
        .width = 140,
        .height = 20,
        .min = -1000,
        .max = 1000
    },
    {
        .kind = 1,
        .value = data_66af74,
        .label = "^f01Vert Slide: %ld  ",
        .label_x = 195,
        .label_y = 160,
        .x = 195,
        .y = 178,
        .width = 140,
        .height = 20,
        .min = -1000,
        .max = 1000
    },
    {.kind = 7, .value = data_66af74, .x = 185, .y = 110, .width = 160, .height = 95, .max = 1}
};
gui_form_desc swe_scroll_animation_form = {
    .x = 140,
    .y = 100,
    .width = 360,
    .height = 280,
    .title = "^f02Scroll Animation Properties",
    .num_items = 12,
    .items = swe_scroll_animation_items
};
LecShare_ModuleInterface swe_scroll_lecmodule_interface = {
    .Register = swe_ScrollRegister,
    .Unregister = swe_ScrollUnregister,
    .Startup = swe_ScrollStartup,
    .Shutdown = swe_ScrollShutdown
};
scrobject_services swe_scroll_interface = {
    .Describe = swe_ScrollDescribe,
    .Alloc = (scrobject_services_Alloc_fn *)swe_ScrollAlloc,
    .Free = (scrobject_services_Free_fn *)swe_ScrollFree,
    .Load = (scrobject_services_Load_fn *)swe_ScrollLoad,
    .Save = (scrobject_services_Save_fn *)swe_ScrollSave,
    .BeginUpdateLinks = swe_ScrollBeginUpdateLinks,
    .EndUpdateLinks = swe_ScrollEndUpdateLinks,
    .UpdateLinks = (scrobject_services_UpdateLinks_fn *)swe_ScrollUpdateLinks,
    .Update = (scrobject_services_Update_fn *)swe_ScrollUpdate,
    .Animate = (scrobject_services_Animate_fn *)swe_ScrollAnimate,
    .Draw = (scrobject_services_Draw_fn *)swe_ScrollDraw,
    .Modify = (scrobject_services_Modify_fn *)swe_ScrollModify,
    .Properties = (scrobject_services_Properties_fn *)swe_ScrollProperties,
    .Import = swe_ScrollImport,
    .Export = swe_ScrollExport,
    .Drag = swe_ScrollDrag,
    .Activate = (scrobject_services_Activate_fn *)swe_ScrollActivate,
    .SetVal = (scrobject_services_SetVal_fn *)swe_ScrollSetVal,
    .GetVal = (scrobject_services_GetVal_fn *)swe_ScrollGetVal
};
char swe_scroll_line[5000];
LecShare_ServiceTable *swe_scroll_lecshare;
char *swe_scroll_module_config;
swe_scroll *swe_scroll_properties_object;
