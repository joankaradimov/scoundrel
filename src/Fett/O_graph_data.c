/* O_graph.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

char *swe_graphic_pointer_choices[8] = {
    "^f010: Standard", "^f011: Select", "^f012: Wait", "^f013: Custom 1", "^f014: Custom 2", "^f014: Custom 3",
    "^f014: Custom 4", "^f014: Custom 5"
};
char *swe_graphic_hotspot_choices[3] = {"^f01Box", "^f01Poly", "^f01None"};
char *swe_graphic_action_choices[5] = {
    "^f01None", "^f01Link", "^f01Script", "^f01Link (Immediate)", "^f01Script (Immediate)"
};
char *swe_graphic_rollover_choices[4] = {"^f01None", "^f01AltImage", "^f01Brighten", "^f01Animate"};
char *swe_graphic_transparency_choices[5] = {
    "^f01None", "^f01Simple", "^f01Imbedded straight", "^f01Premultiplied on black", "^f01Premultiplied on white"
};
char *swe_graphic_scaling_choices[3] = {"^f01None", "^f01Integer (Fast)", "^f01Smooth (Slow)"};
char *swe_graphic_pageflip_mode_choices[5] = {"^f01None", "^f01Forward", "^f01Backward", "^f01Pong", "^f01Random"};
char *swe_graphic_style_choices[5] = {
    "^f01Flat", "^f01Bevel Out", "^f01Bevel In", "^f01Push Button", "^f01Hilite Button"
};
gui_form_item swe_graphic_properties_items[25] = {
    {
        .kind = 4,
        .value = &swe_graphic_form_dummy,
        .label = "^f01Pointer:",
        .label_x = 5,
        .label_y = 5,
        .x = 5,
        .y = 20,
        .width = 140,
        .height = 25,
        .choices = swe_graphic_pointer_choices,
        .num_choices = 8
    },
    {
        .kind = 4,
        .value = &swe_graphic_form_dummy,
        .label = "^f01Hotspot:",
        .label_x = 5,
        .label_y = 50,
        .x = 5,
        .y = 65,
        .width = 140,
        .height = 25,
        .choices = swe_graphic_hotspot_choices,
        .num_choices = 3
    },
    {
        .kind = 4,
        .value = &swe_graphic_form_dummy,
        .label = "^f01Rollover:",
        .label_x = 5,
        .label_y = 95,
        .x = 5,
        .y = 110,
        .width = 140,
        .height = 25,
        .choices = swe_graphic_rollover_choices,
        .num_choices = 4
    },
    {
        .kind = 4,
        .value = &swe_graphic_form_dummy,
        .label = "^f01Activation:",
        .label_x = 5,
        .label_y = 140,
        .x = 5,
        .y = 155,
        .width = 140,
        .height = 25,
        .choices = swe_graphic_rollover_choices,
        .num_choices = 4
    },
    {
        .kind = 4,
        .value = &swe_graphic_form_dummy,
        .label = "^f01Action:",
        .label_x = 5,
        .label_y = 185,
        .x = 5,
        .y = 200,
        .width = 140,
        .height = 25,
        .choices = swe_graphic_action_choices,
        .num_choices = 5
    },
    {
        .value = &swe_graphic_form_dummy,
        .label = "^f01Set Action...",
        .x = 5,
        .y = 245,
        .width = 140,
        .height = 25,
        .max = 1,
        .choices = (char **)0x73
    },
    {
        .value = &swe_graphic_form_dummy,
        .label = "^f01Appearance...",
        .x = 5,
        .y = 275,
        .width = 140,
        .height = 25,
        .max = 1,
        .choices = (char **)0x61
    },
    {
        .value = &swe_graphic_form_dummy,
        .label = "^f01Animation...",
        .x = 5,
        .y = 305,
        .width = 140,
        .height = 25,
        .max = 1,
        .choices = (char **)0x6e
    },
    {
        .value = &swe_graphic_form_dummy,
        .label = "^f01Import Image...",
        .x = 5,
        .y = 335,
        .width = 140,
        .height = 25,
        .max = 1,
        .choices = (char **)0x69
    },
    {
        .value = &swe_graphic_form_dummy,
        .label = "^f01Modify Image...",
        .x = 5,
        .y = 365,
        .width = 140,
        .height = 25,
        .max = 1,
        .choices = (char **)0x6d
    },
    {.kind = 7, .value = &swe_graphic_form_dummy, .label = "", .x = 170, .y = 5, .width = 170, .height = 235},
    {
        .kind = 6,
        .value = &swe_graphic_form_dummy,
        .label = "^f02Border",
        .label_x = 175,
        .label_y = 8,
        .x = 175,
        .y = 8
    },
    {
        .kind = 4,
        .value = &swe_graphic_form_dummy,
        .label = "^f01Style:",
        .label_x = 175,
        .label_y = 23,
        .x = 175,
        .y = 40,
        .width = 140,
        .height = 25,
        .choices = swe_graphic_style_choices,
        .num_choices = 5
    },
    {
        .kind = 1,
        .value = &swe_graphic_form_dummy,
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
        .value = &swe_graphic_form_dummy,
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
        .value = &swe_graphic_form_dummy,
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
        .value = &swe_graphic_form_dummy,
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
        .value = &swe_graphic_form_dummy,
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
        .value = &swe_graphic_form_dummy,
        .label = "A: %03ld",
        .label_x = 295,
        .label_y = 220,
        .x = 175,
        .y = 220,
        .width = 110,
        .height = 18,
        .max = 255
    },
    {.kind = 7, .value = &swe_graphic_form_dummy, .label = "", .x = 170, .y = 245, .width = 170, .height = 110},
    {
        .kind = 6,
        .value = &swe_graphic_form_dummy,
        .label = "^f02Background",
        .label_x = 175,
        .label_y = 248,
        .x = 175,
        .y = 248
    },
    {
        .kind = 1,
        .value = &swe_graphic_form_dummy,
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
        .value = &swe_graphic_form_dummy,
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
        .value = &swe_graphic_form_dummy,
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
        .value = &swe_graphic_form_dummy,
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
gui_form_desc swe_graphic_properties_form = {
    .x = 142,
    .y = 18,
    .width = 355,
    .height = 445,
    .title = "^f02Graphic Properties",
    .num_items = 25,
    .items = swe_graphic_properties_items
};
gui_form_item swe_graphic_appearance_items[6] = {
    {
        .kind = 4,
        .value = &swe_graphic_form_dummy,
        .label = "^f01Transparency:",
        .label_x = 5,
        .label_y = 5,
        .x = 5,
        .y = 20,
        .width = 140,
        .height = 25,
        .choices = swe_graphic_transparency_choices,
        .num_choices = 5
    },
    {
        .kind = 4,
        .value = &swe_graphic_form_dummy,
        .label = "^f01Scaling:",
        .label_x = 5,
        .label_y = 50,
        .x = 5,
        .y = 65,
        .width = 140,
        .height = 25,
        .choices = swe_graphic_scaling_choices,
        .num_choices = 3
    },
    {
        .kind = 1,
        .value = &swe_graphic_form_dummy,
        .label = "^f01Opacity: %ld  ",
        .label_x = 5,
        .label_y = 95,
        .x = 5,
        .y = 110,
        .width = 140,
        .height = 20,
        .max = 255
    },
    {
        .kind = 1,
        .value = &swe_graphic_form_dummy,
        .label = "^f01Transparent Color: %ld  ",
        .label_x = 185,
        .label_y = 5,
        .x = 185,
        .y = 20,
        .width = 140,
        .height = 20,
        .max = 255
    },
    {
        .kind = 1,
        .value = &swe_graphic_form_dummy,
        .label = "^f01Briteness: %ld  ",
        .label_x = 185,
        .label_y = 50,
        .x = 185,
        .y = 65,
        .width = 140,
        .height = 20,
        .min = -100,
        .max = 100
    },
    {
        .kind = 1,
        .value = &swe_graphic_form_dummy,
        .label = "^f01Contrast: %ld  ",
        .label_x = 185,
        .label_y = 95,
        .x = 185,
        .y = 110,
        .width = 140,
        .height = 20,
        .min = -100,
        .max = 100
    }
};
gui_form_desc swe_graphic_appearance_form = {
    .x = 137,
    .y = 140,
    .width = 365,
    .height = 200,
    .title = "^f02Appearance Properties",
    .num_items = 6,
    .items = swe_graphic_appearance_items
};
gui_form_item swe_graphic_animation_items[17] = {
    {
        .kind = 1,
        .value = &swe_graphic_form_dummy,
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
        .value = &swe_graphic_form_dummy,
        .label = "^f01Duration (msec): %ld  ",
        .label_x = 16,
        .label_y = 55,
        .x = 16,
        .y = 73,
        .width = 140,
        .height = 20,
        .max = 10000
    },
    {.kind = 7, .value = &swe_graphic_form_dummy, .x = 6, .y = 5, .width = 160, .height = 95, .max = 1},
    {
        .kind = 1,
        .value = &swe_graphic_form_dummy,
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
        .value = &swe_graphic_form_dummy,
        .label = "^f01Final Opacity: %ld  ",
        .label_x = 195,
        .label_y = 55,
        .x = 195,
        .y = 73,
        .width = 140,
        .height = 20,
        .max = 255
    },
    {.kind = 7, .value = &swe_graphic_form_dummy, .x = 185, .y = 5, .width = 160, .height = 95, .max = 1},
    {
        .kind = 1,
        .value = &swe_graphic_form_dummy,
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
        .value = &swe_graphic_form_dummy,
        .label = "^f01Ease Out: %ld  ",
        .label_x = 16,
        .label_y = 160,
        .x = 16,
        .y = 178,
        .width = 140,
        .height = 20,
        .max = 100
    },
    {.kind = 7, .value = &swe_graphic_form_dummy, .x = 6, .y = 110, .width = 160, .height = 95, .max = 1},
    {
        .kind = 1,
        .value = &swe_graphic_form_dummy,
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
        .value = &swe_graphic_form_dummy,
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
    {.kind = 7, .value = &swe_graphic_form_dummy, .x = 185, .y = 110, .width = 160, .height = 95, .max = 1},
    {
        .kind = 4,
        .value = &swe_graphic_form_dummy,
        .label = "^f01Pageflip Mode",
        .label_x = 374,
        .label_y = 10,
        .x = 374,
        .y = 28,
        .width = 140,
        .height = 20,
        .choices = swe_graphic_pageflip_mode_choices,
        .num_choices = 5
    },
    {
        .kind = 1,
        .value = &swe_graphic_form_dummy,
        .label = "^f01Frame Rate (fps): %ld  ",
        .label_x = 374,
        .label_y = 55,
        .x = 374,
        .y = 73,
        .width = 140,
        .height = 20,
        .max = 30
    },
    {.kind = 7, .value = &swe_graphic_form_dummy, .x = 364, .y = 5, .width = 160, .height = 200, .max = 1},
    {
        .kind = 1,
        .value = &swe_graphic_form_dummy,
        .label = "^f01End Hold (frm): %ld  ",
        .label_x = 374,
        .label_y = 115,
        .x = 374,
        .y = 133,
        .width = 140,
        .height = 20,
        .max = 100
    },
    {
        .kind = 1,
        .value = &swe_graphic_form_dummy,
        .label = "^f01Start Hold (frm): %ld  ",
        .label_x = 374,
        .label_y = 160,
        .x = 374,
        .y = 178,
        .width = 140,
        .height = 20,
        .max = 100
    }
};
gui_form_desc swe_graphic_animation_form = {
    .x = 50,
    .y = 100,
    .width = 540,
    .height = 280,
    .title = "^f02Graphic Animation Properties",
    .num_items = 17,
    .items = swe_graphic_animation_items
};
char *swe_graphic_manipulate_choices[6] = {
    "^f01Mirror Object Horizontally", "^f01Mirror Object Vertically", "^f01Rotate Object 90 deg CW",
    "^f01Rotate Object 90 deg CCW", "CANCEL"
};
gui_file_filter swe_graphic_import_filter = {.count = 1, .patterns = {""}};
LecShare_ModuleInterface swe_graphic_lecmodule_interface = {
    .Register = swe_GraphicRegister,
    .Unregister = swe_GraphicUnregister,
    .Startup = swe_GraphicStartup,
    .Shutdown = swe_GraphicShutdown
};
scrobject_services swe_graphic_interface = {
    .Describe = swe_GraphicDescribe,
    .Alloc = (scrobject_services_Alloc_fn *)swe_GraphicAlloc,
    .Free = (scrobject_services_Free_fn *)swe_GraphicFree,
    .Load = (scrobject_services_Load_fn *)swe_GraphicLoad,
    .Save = (scrobject_services_Save_fn *)swe_GraphicSave,
    .BeginUpdateLinks = swe_GraphicBeginUpdateLinks,
    .EndUpdateLinks = swe_GraphicEndUpdateLinks,
    .UpdateLinks = (scrobject_services_UpdateLinks_fn *)swe_GraphicUpdateLinks,
    .Update = (scrobject_services_Update_fn *)swe_GraphicUpdate,
    .Animate = (scrobject_services_Animate_fn *)swe_GraphicAnimate,
    .Draw = (scrobject_services_Draw_fn *)swe_GraphicDraw,
    .Modify = (scrobject_services_Modify_fn *)swe_GraphicManipulate,
    .Properties = (scrobject_services_Properties_fn *)swe_GraphicProperties,
    .Import = (scrobject_services_Import_fn *)swe_GraphicImportBitmapImage,
    .Export = swe_GraphicExport,
    .Drag = (scrobject_services_Drag_fn *)swe_GraphicDrag,
    .Activate = swe_GraphicActivate,
    .SetVal = (scrobject_services_SetVal_fn *)swe_GraphicSetVal,
    .GetVal = swe_GraphicGetVal
};
int swe_graphic_drag_x;
int swe_graphic_drag_start_x;
LecShare_ServiceTable *swe_graphic_lecshare;
bitmap_clip_rect swe_graphic_drag_src;
int swe_graphic_drag_start_y;
swe_graphic_cache_entry swe_graphic_cache[200];
bitmap_clip_rect swe_graphic_drag_object;
char swe_graphic_import_pattern_text[20][20];
swe_graphic *swe_graphic_properties_object;
char *swe_graphic_module_config;
int swe_graphic_drag_y;
int swe_graphic_form_dummy;
char swe_graphic_import_dir[200];
char swe_graphic_import_file[64];
bitmap_color_box_entry *swe_graphic_color_table;
int swe_graphic_cache_count;
imagebank_services *app_imagebank;
