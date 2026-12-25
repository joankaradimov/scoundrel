/* O_text.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

char *swe_text_default_font_choices[10] = {
    "^f01Font 00", "^f01Font 01", "^f01Font 02", "^f01Font 03", "^f01Font 04", "^f01Font 05", "^f01Font 06",
    "^f01Font 07", "^f01Font 08", "^f01Font 09"
};
char *swe_text_scroll_bar_choices[3] = {"^f01None", "^f01Always", "^f01Automatic"};
char *swe_text_scroll_bar_type_choices[2] = {"^f01Right Side", "^f01Left Side"};
char *swe_text_style_choices[5] = {
    "^f01Flat", "^f01Bevel Out", "^f01Bevel In", "^f01Push Button", "^f01Hilite Button"
};
char *swe_text_pointer_choices[8] = {
    "^f010: Standard", "^f011: Select", "^f012: Wait", "^f013: Custom 1", "^f014: Custom 2", "^f014: Custom 3",
    "^f014: Custom 4", "^f014: Custom 5"
};
char *swe_text_action_choices[5] = {
    "^f01None", "^f01Link", "^f01Code", "^f01Link (Immediate)", "^f01Script (Immediate)"
};
char *swe_text_hotspot_choices[3] = {"^f01Box", "^f01Poly", "^f01None"};
char *swe_text_autowrap_text_choices[2] = {"^f01Off", "^f01On"};
char *swe_text_source_type_choices[2] = {"^f01Imbedded", "^f01Database"};
char *swe_text_justify_text_choices[3] = {"^f01Left", "^f01Center", "^f01Right"};
char *swe_text_align_text_choices[3] = {"^f01Top", "^f01Middle", "^f01Bottom"};
char *swe_text_rollover_choices[2] = {"^f01None", "^f01Hilite Text"};
gui_form_item swe_text_properties_items[25] = {
    {
        .kind = 4,
        .value = &swe_text_form_dummy,
        .label = "^f01Pointer:",
        .label_x = 5,
        .label_y = 5,
        .x = 5,
        .y = 20,
        .width = 140,
        .height = 25,
        .choices = swe_text_pointer_choices,
        .num_choices = 8
    },
    {
        .kind = 4,
        .value = &swe_text_form_dummy,
        .label = "^f01Hotspot:",
        .label_x = 5,
        .label_y = 50,
        .x = 5,
        .y = 65,
        .width = 140,
        .height = 25,
        .choices = swe_text_hotspot_choices,
        .num_choices = 3
    },
    {
        .kind = 4,
        .value = &swe_text_form_dummy,
        .label = "^f01Action:",
        .label_x = 5,
        .label_y = 95,
        .x = 5,
        .y = 110,
        .width = 140,
        .height = 25,
        .choices = swe_text_action_choices,
        .num_choices = 5
    },
    {
        .kind = 4,
        .value = &swe_text_form_dummy,
        .label = "^f01Source Type:",
        .label_x = 5,
        .label_y = 140,
        .x = 5,
        .y = 155,
        .width = 140,
        .height = 25,
        .choices = swe_text_source_type_choices,
        .num_choices = 2
    },
    {
        .kind = 4,
        .value = &swe_text_form_dummy,
        .label = "^f01Rollover:",
        .label_x = 5,
        .label_y = 185,
        .x = 5,
        .y = 200,
        .width = 140,
        .height = 25,
        .choices = swe_text_rollover_choices,
        .num_choices = 2
    },
    {
        .value = &swe_text_form_dummy,
        .label = "^f01Set Action...",
        .x = 5,
        .y = 225,
        .width = 140,
        .height = 25,
        .max = 1,
        .choices = (char **)0x73
    },
    {
        .value = &swe_text_form_dummy,
        .label = "^f01Appearance...",
        .x = 5,
        .y = 255,
        .width = 140,
        .height = 25,
        .max = 1,
        .choices = (char **)0x61
    },
    {
        .value = &swe_text_form_dummy,
        .label = "^f01Animation...",
        .x = 5,
        .y = 285,
        .width = 140,
        .height = 25,
        .max = 1,
        .choices = (char **)0x6e
    },
    {
        .value = &swe_text_form_dummy,
        .label = "^f01Modify Text...",
        .x = 5,
        .y = 315,
        .width = 140,
        .height = 25,
        .max = 1,
        .choices = (char **)0x6d
    },
    {
        .value = &swe_text_form_dummy,
        .label = "^f01Modify Links...",
        .x = 5,
        .y = 345,
        .width = 140,
        .height = 25,
        .max = 1,
        .choices = (char **)0x6c
    },
    {.kind = 7, .value = &swe_text_form_dummy, .label = "", .x = 170, .y = 5, .width = 170, .height = 235},
    {
        .kind = 6,
        .value = &swe_text_form_dummy,
        .label = "^f02Border",
        .label_x = 175,
        .label_y = 8,
        .x = 175,
        .y = 8
    },
    {
        .kind = 4,
        .value = &swe_text_form_dummy,
        .label = "^f01Style:",
        .label_x = 175,
        .label_y = 23,
        .x = 175,
        .y = 40,
        .width = 140,
        .height = 25,
        .choices = swe_text_style_choices,
        .num_choices = 5
    },
    {
        .kind = 1,
        .value = &swe_text_form_dummy,
        .label = "^f01Thickness: %ld  ",
        .label_x = 175,
        .label_y = 67,
        .x = 175,
        .y = 85,
        .width = 140,
        .height = 18,
        .max = 50
    },
    {
        .kind = 1,
        .value = &swe_text_form_dummy,
        .label = "^f01Spacing: %ld  ",
        .label_x = 175,
        .label_y = 112,
        .x = 175,
        .y = 130,
        .width = 140,
        .height = 18,
        .max = 50
    },
    {
        .kind = 1,
        .value = &swe_text_form_dummy,
        .label = "R: %03ld",
        .label_x = 295,
        .label_y = 160,
        .x = 175,
        .y = 160,
        .width = 110,
        .height = 18,
        .max = 255
    },
    {
        .kind = 1,
        .value = &swe_text_form_dummy,
        .label = "G: %03ld",
        .label_x = 295,
        .label_y = 180,
        .x = 175,
        .y = 180,
        .width = 110,
        .height = 18,
        .max = 255
    },
    {
        .kind = 1,
        .value = &swe_text_form_dummy,
        .label = "B: %03ld",
        .label_x = 295,
        .label_y = 200,
        .x = 175,
        .y = 200,
        .width = 110,
        .height = 18,
        .max = 255
    },
    {
        .kind = 1,
        .value = &swe_text_form_dummy,
        .label = "A: %03ld",
        .label_x = 295,
        .label_y = 220,
        .x = 175,
        .y = 220,
        .width = 110,
        .height = 18,
        .max = 255
    },
    {.kind = 7, .value = &swe_text_form_dummy, .label = "", .x = 170, .y = 245, .width = 170, .height = 110},
    {
        .kind = 6,
        .value = &swe_text_form_dummy,
        .label = "^f02Background",
        .label_x = 175,
        .label_y = 248,
        .x = 175,
        .y = 248
    },
    {
        .kind = 1,
        .value = &swe_text_form_dummy,
        .label = "R: %03ld",
        .label_x = 295,
        .label_y = 270,
        .x = 175,
        .y = 270,
        .width = 110,
        .height = 18,
        .max = 255
    },
    {
        .kind = 1,
        .value = &swe_text_form_dummy,
        .label = "G: %03ld",
        .label_x = 295,
        .label_y = 290,
        .x = 175,
        .y = 290,
        .width = 110,
        .height = 18,
        .max = 255
    },
    {
        .kind = 1,
        .value = &swe_text_form_dummy,
        .label = "B: %03ld",
        .label_x = 295,
        .label_y = 310,
        .x = 175,
        .y = 310,
        .width = 110,
        .height = 18,
        .max = 255
    },
    {
        .kind = 1,
        .value = &swe_text_form_dummy,
        .label = "A: %03ld",
        .label_x = 295,
        .label_y = 330,
        .x = 175,
        .y = 330,
        .width = 110,
        .height = 18,
        .max = 255
    }
};
gui_form_desc swe_text_properties_form = {
    .x = 142,
    .y = 30,
    .width = 355,
    .height = 420,
    .title = "^f02Text Properties",
    .num_items = 25,
    .items = swe_text_properties_items
};
gui_form_item swe_text_appearance_items[28] = {
    {.kind = 7, .value = &swe_text_form_dummy, .label = "", .x = 180, .y = 10, .width = 170, .height = 110},
    {
        .kind = 6,
        .value = &swe_text_form_dummy,
        .label = "^f02Foreground",
        .label_x = 185,
        .label_y = 13,
        .x = 185,
        .y = 13
    },
    {
        .kind = 1,
        .value = &swe_text_form_dummy,
        .label = "R: %03ld",
        .label_x = 305,
        .label_y = 35,
        .x = 185,
        .y = 35,
        .width = 110,
        .height = 18,
        .max = 255
    },
    {
        .kind = 1,
        .value = &swe_text_form_dummy,
        .label = "G: %03ld",
        .label_x = 305,
        .label_y = 55,
        .x = 185,
        .y = 55,
        .width = 110,
        .height = 18,
        .max = 255
    },
    {
        .kind = 1,
        .value = &swe_text_form_dummy,
        .label = "B: %03ld",
        .label_x = 305,
        .label_y = 75,
        .x = 185,
        .y = 75,
        .width = 110,
        .height = 18,
        .max = 255
    },
    {
        .kind = 1,
        .value = &swe_text_form_dummy,
        .label = "A: %03ld",
        .label_x = 305,
        .label_y = 95,
        .x = 185,
        .y = 95,
        .width = 110,
        .height = 18,
        .max = 255
    },
    {.kind = 7, .value = &swe_text_form_dummy, .label = "", .x = 180, .y = 130, .width = 170, .height = 90},
    {
        .kind = 6,
        .value = &swe_text_form_dummy,
        .label = "^f02Text Links",
        .label_x = 185,
        .label_y = 133,
        .x = 185,
        .y = 133
    },
    {
        .kind = 1,
        .value = &swe_text_form_dummy,
        .label = "R: %03ld",
        .label_x = 305,
        .label_y = 155,
        .x = 185,
        .y = 155,
        .width = 110,
        .height = 18,
        .max = 255
    },
    {
        .kind = 1,
        .value = &swe_text_form_dummy,
        .label = "G: %03ld",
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
        .value = &swe_text_form_dummy,
        .label = "B: %03ld",
        .label_x = 305,
        .label_y = 195,
        .x = 185,
        .y = 195,
        .width = 110,
        .height = 18,
        .max = 255
    },
    {.kind = 7, .value = &swe_text_form_dummy, .label = "", .x = 180, .y = 230, .width = 170, .height = 90},
    {
        .kind = 6,
        .value = &swe_text_form_dummy,
        .label = "^f02Highlited Link",
        .label_x = 185,
        .label_y = 233,
        .x = 185,
        .y = 233
    },
    {
        .kind = 1,
        .value = &swe_text_form_dummy,
        .label = "R: %03ld",
        .label_x = 305,
        .label_y = 255,
        .x = 185,
        .y = 255,
        .width = 110,
        .height = 18,
        .max = 255
    },
    {
        .kind = 1,
        .value = &swe_text_form_dummy,
        .label = "G: %03ld",
        .label_x = 305,
        .label_y = 275,
        .x = 185,
        .y = 275,
        .width = 110,
        .height = 18,
        .max = 255
    },
    {
        .kind = 1,
        .value = &swe_text_form_dummy,
        .label = "B: %03ld",
        .label_x = 305,
        .label_y = 295,
        .x = 185,
        .y = 295,
        .width = 110,
        .height = 18,
        .max = 255
    },
    {
        .kind = 4,
        .value = &swe_text_form_dummy,
        .label = "^f01Justify Text",
        .label_x = 5,
        .label_y = 5,
        .x = 5,
        .y = 20,
        .width = 140,
        .height = 25,
        .max = 2,
        .flags = 2,
        .choices = swe_text_justify_text_choices,
        .num_choices = 3
    },
    {
        .kind = 4,
        .value = &swe_text_form_dummy,
        .label = "^f01Align Text",
        .label_x = 5,
        .label_y = 50,
        .x = 5,
        .y = 65,
        .width = 140,
        .height = 25,
        .max = 2,
        .flags = 2,
        .choices = swe_text_align_text_choices,
        .num_choices = 3
    },
    {
        .kind = 4,
        .value = &swe_text_form_dummy,
        .label = "^f01Autowrap Text?",
        .label_x = 5,
        .label_y = 95,
        .x = 5,
        .y = 110,
        .width = 140,
        .height = 25,
        .max = 1,
        .flags = 2,
        .choices = swe_text_autowrap_text_choices,
        .num_choices = 2
    },
    {
        .kind = 4,
        .value = &swe_text_form_dummy,
        .label = "^f01Scroll Bar",
        .label_x = 5,
        .label_y = 140,
        .x = 5,
        .y = 155,
        .width = 140,
        .height = 25,
        .max = 1,
        .flags = 2,
        .choices = swe_text_scroll_bar_choices,
        .num_choices = 3
    },
    {
        .kind = 4,
        .value = &swe_text_form_dummy,
        .label = "^f01Scroll Bar Type?",
        .label_x = 5,
        .label_y = 185,
        .x = 5,
        .y = 200,
        .width = 140,
        .height = 25,
        .max = 1,
        .choices = swe_text_scroll_bar_type_choices,
        .num_choices = 2
    },
    {
        .kind = 4,
        .value = &swe_text_form_dummy,
        .label = "^f01Default Font?",
        .label_x = 5,
        .label_y = 230,
        .x = 5,
        .y = 245,
        .width = 140,
        .height = 25,
        .max = 1,
        .choices = swe_text_default_font_choices,
        .num_choices = 10
    },
    {.kind = 7, .value = &swe_text_form_dummy, .label = "", .x = 5, .y = 275, .width = 170, .height = 110},
    {
        .kind = 6,
        .value = &swe_text_form_dummy,
        .label = "^f02Borders",
        .label_x = 10,
        .label_y = 278,
        .x = 10,
        .y = 278
    },
    {
        .kind = 1,
        .value = &swe_text_form_dummy,
        .label = "Top: %03ld",
        .label_x = 110,
        .label_y = 300,
        .x = 10,
        .y = 300,
        .width = 90,
        .height = 18,
        .max = 200
    },
    {
        .kind = 1,
        .value = &swe_text_form_dummy,
        .label = "Bot: %03ld",
        .label_x = 110,
        .label_y = 320,
        .x = 10,
        .y = 320,
        .width = 90,
        .height = 18,
        .max = 200
    },
    {
        .kind = 1,
        .value = &swe_text_form_dummy,
        .label = "Lft: %03ld",
        .label_x = 110,
        .label_y = 340,
        .x = 10,
        .y = 340,
        .width = 90,
        .height = 18,
        .max = 200
    },
    {
        .kind = 1,
        .value = &swe_text_form_dummy,
        .label = "Rgt: %03ld",
        .label_x = 110,
        .label_y = 360,
        .x = 10,
        .y = 360,
        .width = 90,
        .height = 18,
        .max = 200
    }
};
gui_form_desc swe_text_appearance_form = {
    .x = 115,
    .y = 23,
    .width = 370,
    .height = 435,
    .title = "^f02Text Appearance",
    .num_items = 28,
    .items = swe_text_appearance_items
};
gui_form_item swe_text_animation_items[12] = {
    {
        .kind = 1,
        .value = &swe_text_form_dummy,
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
        .value = &swe_text_form_dummy,
        .label = "^f01Duration (msec): %ld  ",
        .label_x = 16,
        .label_y = 55,
        .x = 16,
        .y = 73,
        .width = 140,
        .height = 20,
        .max = 10000
    },
    {.kind = 7, .value = &swe_text_form_dummy, .x = 6, .y = 5, .width = 160, .height = 95, .max = 1},
    {
        .kind = 1,
        .value = &swe_text_form_dummy,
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
        .value = &swe_text_form_dummy,
        .label = "^f01Final Opacity: %ld  ",
        .label_x = 195,
        .label_y = 55,
        .x = 195,
        .y = 73,
        .width = 140,
        .height = 20,
        .max = 255
    },
    {.kind = 7, .value = &swe_text_form_dummy, .x = 185, .y = 5, .width = 160, .height = 95, .max = 1},
    {
        .kind = 1,
        .value = &swe_text_form_dummy,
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
        .value = &swe_text_form_dummy,
        .label = "^f01Ease Out: %ld  ",
        .label_x = 16,
        .label_y = 160,
        .x = 16,
        .y = 178,
        .width = 140,
        .height = 20,
        .max = 100
    },
    {.kind = 7, .value = &swe_text_form_dummy, .x = 6, .y = 110, .width = 160, .height = 95, .max = 1},
    {
        .kind = 1,
        .value = &swe_text_form_dummy,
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
        .value = &swe_text_form_dummy,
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
    {.kind = 7, .value = &swe_text_form_dummy, .x = 185, .y = 110, .width = 160, .height = 95, .max = 1}
};
gui_form_desc swe_text_animation_form = {
    .x = 140,
    .y = 100,
    .width = 360,
    .height = 280,
    .title = "^f02Text Animation Properties",
    .num_items = 12,
    .items = swe_text_animation_items
};
LecShare_ModuleInterface swe_text_lecmodule_interface = {
    .Register = swe_TextRegister,
    .Unregister = swe_TextUnregister,
    .Startup = swe_TextStartup,
    .Shutdown = swe_TextShutdown
};
scrobject_services swe_text_interface = {
    .Describe = swe_TextDescribe,
    .Alloc = (scrobject_services_Alloc_fn *)swe_TextAlloc,
    .Free = (scrobject_services_Free_fn *)swe_TextFree,
    .Load = (scrobject_services_Load_fn *)swe_TextLoad,
    .Save = (scrobject_services_Save_fn *)swe_TextSave,
    .BeginUpdateLinks = swe_TextBeginUpdateLinks,
    .EndUpdateLinks = swe_TextEndUpdateLinks,
    .UpdateLinks = (scrobject_services_UpdateLinks_fn *)swe_TextUpdateLinks,
    .Update = (scrobject_services_Update_fn *)swe_TextUpdate,
    .Animate = (scrobject_services_Animate_fn *)swe_TextAnimate,
    .Draw = (scrobject_services_Draw_fn *)swe_TextDraw,
    .Modify = (scrobject_services_Modify_fn *)swe_TextEditText,
    .Properties = (scrobject_services_Properties_fn *)swe_TextProperties,
    .Import = swe_TextImport,
    .Export = swe_TextExport,
    .Drag = swe_TextDrag,
    .Activate = swe_TextActivate,
    .SetVal = (scrobject_services_SetVal_fn *)swe_TextSetVal,
    .GetVal = (scrobject_services_GetVal_fn *)swe_TextGetVal
};
uint swe_text_link_color = 0xffff8080u;
uint swe_text_hilite_color = 0xffffff00u;
char swe_text_line[5000];
char swe_text_token[5000];
LecShare_ServiceTable *swe_text_lecshare;
int swe_text_source_type;
char *swe_text_module_config;
swe_text *swe_text_properties_object;
int swe_text_form_dummy;
