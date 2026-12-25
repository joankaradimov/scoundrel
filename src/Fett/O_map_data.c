/* O_map.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

static byte data_66c568[4];

char *swe_map_style_choices[4] = {"^f01Flat", "^f01Bevel Out", "^f01Bevel In", "^f01Push Button"};
char *swe_mapnode_justify_text_choices[3] = {"^f01Left", "^f01Center", "^f01Right"};
gui_form_item swe_mapnode_properties_items[22] = {
    {
        .value = data_66c568,
        .label = "^f01Rename...",
        .label_x = 120,
        .label_y = 102,
        .x = 5,
        .y = 180,
        .width = 140,
        .height = 25,
        .max = 1,
        .choices = (char **)0x72
    },
    {
        .value = data_66c568,
        .label = "^f01Alias...",
        .label_x = 120,
        .label_y = 102,
        .x = 5,
        .y = 210,
        .width = 140,
        .height = 25,
        .max = 1,
        .choices = (char **)0x72
    },
    {
        .value = data_66c568,
        .label = "^f01Add Link...",
        .label_x = 120,
        .label_y = 102,
        .x = 5,
        .y = 240,
        .width = 140,
        .height = 25,
        .max = 1,
        .choices = (char **)0x61
    },
    {
        .value = data_66c568,
        .label = "^f01Delete Link...",
        .label_x = 120,
        .label_y = 157,
        .x = 5,
        .y = 270,
        .width = 140,
        .height = 25,
        .max = 1,
        .choices = (char **)0x64
    },
    {
        .kind = 2,
        .value = data_66c568,
        .label = "^f01Justify Text",
        .label_x = 5,
        .label_y = 7,
        .x = 5,
        .y = 5,
        .width = 140,
        .height = 77,
        .max = 2,
        .flags = 2,
        .choices = swe_mapnode_justify_text_choices,
        .num_choices = 3
    },
    {
        .kind = 1,
        .value = data_66c568,
        .label = "^f01Text X Offset: %ld pixels  ",
        .label_x = 5,
        .label_y = 95,
        .x = 5,
        .y = 110,
        .width = 140,
        .height = 20,
        .min = -25,
        .max = 25
    },
    {
        .kind = 1,
        .value = data_66c568,
        .label = "^f01Text Y Offset: %ld pixels  ",
        .label_x = 5,
        .label_y = 130,
        .x = 5,
        .y = 145,
        .width = 140,
        .height = 20,
        .min = -25,
        .max = 25
    },
    {.kind = 7, .value = data_66c568, .label = "", .x = 180, .y = 10, .width = 170, .height = 90},
    {.kind = 6, .value = data_66c568, .label = "^f02Text", .label_x = 185, .label_y = 13, .x = 185, .y = 13},
    {
        .kind = 1,
        .value = data_66c568,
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
        .value = data_66c568,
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
        .value = data_66c568,
        .label = "B: %03ld",
        .label_x = 305,
        .label_y = 75,
        .x = 185,
        .y = 75,
        .width = 110,
        .height = 18,
        .max = 255
    },
    {.kind = 7, .value = data_66c568, .label = "", .x = 180, .y = 210, .width = 170, .height = 90},
    {.kind = 6, .value = data_66c568, .label = "^f02Node Color", .label_x = 185, .label_y = 213, .x = 185, .y = 213},
    {
        .kind = 1,
        .value = data_66c568,
        .label = "R: %03ld",
        .label_x = 305,
        .label_y = 235,
        .x = 185,
        .y = 235,
        .width = 110,
        .height = 18,
        .max = 255
    },
    {
        .kind = 1,
        .value = data_66c568,
        .label = "G: %03ld",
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
        .value = data_66c568,
        .label = "B: %03ld",
        .label_x = 305,
        .label_y = 275,
        .x = 185,
        .y = 275,
        .width = 110,
        .height = 18,
        .max = 255
    },
    {.kind = 7, .value = data_66c568, .label = "", .x = 180, .y = 110, .width = 170, .height = 90},
    {.kind = 6, .value = data_66c568, .label = "^f02Link Color", .label_x = 185, .label_y = 113, .x = 185, .y = 113},
    {
        .kind = 1,
        .value = data_66c568,
        .label = "R: %03ld",
        .label_x = 305,
        .label_y = 135,
        .x = 185,
        .y = 135,
        .width = 110,
        .height = 18,
        .max = 255
    },
    {
        .kind = 1,
        .value = data_66c568,
        .label = "G: %03ld",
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
        .value = data_66c568,
        .label = "B: %03ld",
        .label_x = 305,
        .label_y = 175,
        .x = 185,
        .y = 175,
        .width = 110,
        .height = 18,
        .max = 255
    }
};
gui_form_desc swe_mapnode_properties_form = {
    .x = 130,
    .y = 55,
    .width = 380,
    .height = 370,
    .title = "^f02MapNode Properties",
    .num_items = 22,
    .items = swe_mapnode_properties_items
};
gui_form_item swe_map_properties_items[43] = {
    {
        .value = data_66c568,
        .label = "^f01Set Map...",
        .x = 360,
        .y = 250,
        .width = 140,
        .height = 25,
        .max = 1,
        .choices = (char **)0x73
    },
    {
        .value = data_66c568,
        .label = "^f01Set Node...",
        .x = 360,
        .y = 280,
        .width = 140,
        .height = 25,
        .max = 1,
        .choices = (char **)0x6e
    },
    {
        .value = data_66c568,
        .label = "^f01Animation...",
        .x = 360,
        .y = 310,
        .width = 140,
        .height = 25,
        .max = 1,
        .choices = (char **)0x61
    },
    {.kind = 7, .value = data_66c568, .label = "", .x = 5, .y = 5, .width = 170, .height = 90},
    {.kind = 6, .value = data_66c568, .label = "^f02Text", .label_x = 10, .label_y = 8, .x = 10, .y = 8},
    {
        .kind = 1,
        .value = data_66c568,
        .label = "R: %03ld",
        .label_x = 130,
        .label_y = 30,
        .x = 10,
        .y = 30,
        .width = 110,
        .height = 18,
        .max = 255
    },
    {
        .kind = 1,
        .value = data_66c568,
        .label = "G: %03ld",
        .label_x = 130,
        .label_y = 50,
        .x = 10,
        .y = 50,
        .width = 110,
        .height = 18,
        .max = 255
    },
    {
        .kind = 1,
        .value = data_66c568,
        .label = "B: %03ld",
        .label_x = 130,
        .label_y = 70,
        .x = 10,
        .y = 70,
        .width = 110,
        .height = 18,
        .max = 255
    },
    {.kind = 7, .value = data_66c568, .label = "", .x = 180, .y = 5, .width = 170, .height = 90},
    {
        .kind = 6,
        .value = data_66c568,
        .label = "^f02Highlighted Text",
        .label_x = 185,
        .label_y = 8,
        .x = 185,
        .y = 8
    },
    {
        .kind = 1,
        .value = data_66c568,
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
        .value = data_66c568,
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
        .value = data_66c568,
        .label = "B: %03ld",
        .label_x = 305,
        .label_y = 70,
        .x = 185,
        .y = 70,
        .width = 110,
        .height = 18,
        .max = 255
    },
    {.kind = 7, .value = data_66c568, .label = "", .x = 5, .y = 100, .width = 170, .height = 90},
    {.kind = 6, .value = data_66c568, .label = "^f02Nodes", .label_x = 10, .label_y = 103, .x = 10, .y = 103},
    {
        .kind = 1,
        .value = data_66c568,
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
        .value = data_66c568,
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
        .value = data_66c568,
        .label = "B: %03ld",
        .label_x = 130,
        .label_y = 165,
        .x = 10,
        .y = 165,
        .width = 110,
        .height = 18,
        .max = 255
    },
    {.kind = 7, .value = data_66c568, .label = "", .x = 180, .y = 100, .width = 170, .height = 90},
    {
        .kind = 6,
        .value = data_66c568,
        .label = "^f02Highlighted Nodes",
        .label_x = 185,
        .label_y = 103,
        .x = 185,
        .y = 103
    },
    {
        .kind = 1,
        .value = data_66c568,
        .label = "R: %03ld",
        .label_x = 305,
        .label_y = 125,
        .x = 185,
        .y = 125,
        .width = 110,
        .height = 18,
        .max = 255
    },
    {
        .kind = 1,
        .value = data_66c568,
        .label = "G: %03ld",
        .label_x = 305,
        .label_y = 145,
        .x = 185,
        .y = 145,
        .width = 110,
        .height = 18,
        .max = 255
    },
    {
        .kind = 1,
        .value = data_66c568,
        .label = "B: %03ld",
        .label_x = 305,
        .label_y = 165,
        .x = 185,
        .y = 165,
        .width = 110,
        .height = 18,
        .max = 255
    },
    {.kind = 7, .value = data_66c568, .label = "", .x = 5, .y = 195, .width = 170, .height = 110},
    {.kind = 6, .value = data_66c568, .label = "^f02Links", .label_x = 10, .label_y = 198, .x = 10, .y = 198},
    {
        .kind = 1,
        .value = data_66c568,
        .label = "R: %03ld",
        .label_x = 130,
        .label_y = 220,
        .x = 10,
        .y = 220,
        .width = 110,
        .height = 18,
        .max = 255
    },
    {
        .kind = 1,
        .value = data_66c568,
        .label = "G: %03ld",
        .label_x = 130,
        .label_y = 240,
        .x = 10,
        .y = 240,
        .width = 110,
        .height = 18,
        .max = 255
    },
    {
        .kind = 1,
        .value = data_66c568,
        .label = "B: %03ld",
        .label_x = 130,
        .label_y = 260,
        .x = 10,
        .y = 260,
        .width = 110,
        .height = 18,
        .max = 255
    },
    {.kind = 7, .value = data_66c568, .label = "", .x = 355, .y = 5, .width = 170, .height = 235},
    {.kind = 6, .value = data_66c568, .label = "^f02Border", .label_x = 360, .label_y = 8, .x = 360, .y = 8},
    {
        .kind = 4,
        .value = data_66c568,
        .label = "^f01Style:",
        .label_x = 360,
        .label_y = 23,
        .x = 360,
        .y = 40,
        .width = 140,
        .height = 25,
        .choices = swe_map_style_choices,
        .num_choices = 4
    },
    {
        .kind = 1,
        .value = data_66c568,
        .label = "^f01Thickness: %ld  ",
        .label_x = 360,
        .label_y = 67,
        .x = 360,
        .y = 85,
        .width = 140,
        .height = 18,
        .max = 50
    },
    {
        .kind = 1,
        .value = data_66c568,
        .label = "^f01Spacing: %ld  ",
        .label_x = 360,
        .label_y = 112,
        .x = 360,
        .y = 130,
        .width = 140,
        .height = 18,
        .max = 50
    },
    {
        .kind = 1,
        .value = data_66c568,
        .label = "R: %03ld",
        .label_x = 480,
        .label_y = 160,
        .x = 360,
        .y = 160,
        .width = 110,
        .height = 18,
        .max = 255
    },
    {
        .kind = 1,
        .value = data_66c568,
        .label = "G: %03ld",
        .label_x = 480,
        .label_y = 180,
        .x = 360,
        .y = 180,
        .width = 110,
        .height = 18,
        .max = 255
    },
    {
        .kind = 1,
        .value = data_66c568,
        .label = "B: %03ld",
        .label_x = 480,
        .label_y = 200,
        .x = 360,
        .y = 200,
        .width = 110,
        .height = 18,
        .max = 255
    },
    {
        .kind = 1,
        .value = data_66c568,
        .label = "A: %03ld",
        .label_x = 480,
        .label_y = 220,
        .x = 360,
        .y = 220,
        .width = 110,
        .height = 18,
        .max = 255
    },
    {.kind = 7, .value = data_66c568, .label = "", .x = 180, .y = 195, .width = 170, .height = 110},
    {.kind = 6, .value = data_66c568, .label = "^f02Background", .label_x = 185, .label_y = 198, .x = 185, .y = 198},
    {
        .kind = 1,
        .value = data_66c568,
        .label = "R: %03ld",
        .label_x = 305,
        .label_y = 220,
        .x = 185,
        .y = 220,
        .width = 110,
        .height = 18,
        .max = 255
    },
    {
        .kind = 1,
        .value = data_66c568,
        .label = "G: %03ld",
        .label_x = 305,
        .label_y = 240,
        .x = 185,
        .y = 240,
        .width = 110,
        .height = 18,
        .max = 255
    },
    {
        .kind = 1,
        .value = data_66c568,
        .label = "B: %03ld",
        .label_x = 305,
        .label_y = 260,
        .x = 185,
        .y = 260,
        .width = 110,
        .height = 18,
        .max = 255
    },
    {
        .kind = 1,
        .value = data_66c568,
        .label = "A: %03ld",
        .label_x = 305,
        .label_y = 280,
        .x = 185,
        .y = 280,
        .width = 110,
        .height = 18,
        .max = 255
    }
};
gui_form_desc swe_map_properties_form = {
    .x = 50,
    .y = 40,
    .width = 540,
    .height = 400,
    .title = "^f02MapNode Properties",
    .num_items = 43,
    .items = swe_map_properties_items
};
gui_form_item swe_map_animation_items[12] = {
    {
        .kind = 1,
        .value = data_66c568,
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
        .value = data_66c568,
        .label = "^f01Duration (msec): %ld  ",
        .label_x = 16,
        .label_y = 55,
        .x = 16,
        .y = 73,
        .width = 140,
        .height = 20,
        .max = 10000
    },
    {.kind = 7, .value = data_66c568, .x = 6, .y = 5, .width = 160, .height = 95, .max = 1},
    {
        .kind = 1,
        .value = data_66c568,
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
        .value = data_66c568,
        .label = "^f01Final Opacity: %ld  ",
        .label_x = 195,
        .label_y = 55,
        .x = 195,
        .y = 73,
        .width = 140,
        .height = 20,
        .max = 255
    },
    {.kind = 7, .value = data_66c568, .x = 185, .y = 5, .width = 160, .height = 95, .max = 1},
    {
        .kind = 1,
        .value = data_66c568,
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
        .value = data_66c568,
        .label = "^f01Ease Out: %ld  ",
        .label_x = 16,
        .label_y = 160,
        .x = 16,
        .y = 178,
        .width = 140,
        .height = 20,
        .max = 100
    },
    {.kind = 7, .value = data_66c568, .x = 6, .y = 110, .width = 160, .height = 95, .max = 1},
    {
        .kind = 1,
        .value = data_66c568,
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
        .value = data_66c568,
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
    {.kind = 7, .value = data_66c568, .x = 185, .y = 110, .width = 160, .height = 95, .max = 1}
};
gui_form_desc swe_map_animation_form = {
    .x = 140,
    .y = 100,
    .width = 360,
    .height = 280,
    .title = "^f02Map Animation Properties",
    .num_items = 12,
    .items = swe_map_animation_items
};
LecShare_ModuleInterface swe_mapnode_lecmodule_interface = {
    .Register = swe_MapNodeRegister,
    .Unregister = swe_MapNodeUnregister,
    .Startup = swe_MapNodeStartup,
    .Shutdown = swe_MapNodeShutdown
};
scrobject_services swe_mapnode_node_interface = {
    .Describe = swe_MapNodeDescribe,
    .Alloc = (scrobject_services_Alloc_fn *)swe_MapNodeAlloc,
    .Free = (scrobject_services_Free_fn *)swe_MapNodeFree,
    .Load = (scrobject_services_Load_fn *)swe_MapNodeLoad,
    .Save = (scrobject_services_Save_fn *)swe_MapNodeSave,
    .BeginUpdateLinks = swe_MapNodeBeginUpdateLinks,
    .EndUpdateLinks = swe_MapNodeEndUpdateLinks,
    .UpdateLinks = (scrobject_services_UpdateLinks_fn *)swe_MapNodeUpdateLinks,
    .Update = (scrobject_services_Update_fn *)swe_MapNodeUpdate,
    .Animate = (scrobject_services_Animate_fn *)swe_MapNodeAnimate,
    .Draw = (scrobject_services_Draw_fn *)swe_MapNodeDraw,
    .Modify = (scrobject_services_Modify_fn *)swe_MapNodeRename,
    .Properties = (scrobject_services_Properties_fn *)swe_MapNodeProperties,
    .Import = swe_MapNodeImport,
    .Export = swe_MapNodeExport,
    .Drag = swe_MapNodeDrag,
    .Activate = swe_MapNodeActivate,
    .SetVal = swe_MapNodeSetVal,
    .GetVal = swe_MapNodeGetVal
};
scrobject_services swe_mapnode_map_interface = {
    .Describe = swe_MapDescribe,
    .Alloc = (scrobject_services_Alloc_fn *)swe_MapAlloc,
    .Free = (scrobject_services_Free_fn *)swe_MapFree,
    .Load = (scrobject_services_Load_fn *)swe_MapLoad,
    .Save = (scrobject_services_Save_fn *)swe_MapSave,
    .BeginUpdateLinks = swe_MapBeginUpdateLinks,
    .EndUpdateLinks = swe_MapEndUpdateLinks,
    .UpdateLinks = (scrobject_services_UpdateLinks_fn *)swe_MapUpdateLinks,
    .Update = (scrobject_services_Update_fn *)swe_MapUpdate,
    .Animate = (scrobject_services_Animate_fn *)swe_MapAnimate,
    .Draw = (scrobject_services_Draw_fn *)swe_MapDraw,
    .Modify = (scrobject_services_Modify_fn *)swe_MapMoveToNode,
    .Properties = (scrobject_services_Properties_fn *)swe_MapProperties,
    .Import = (scrobject_services_Import_fn *)swe_MapUseMapView,
    .Export = swe_MapExport,
    .Drag = swe_MapDrag,
    .Activate = swe_MapActivate,
    .SetVal = swe_MapSetVal,
    .GetVal = swe_MapGetVal
};
uint swe_mapnode_text_color = 0xffffffffu;
uint swe_mapnode_node_color = 0xffffc800u;
uint swe_mapnode_link_color = 0xff0000c8u;
gui_file_filter swe_map_view_filter = {.count = 2, .patterns = {"*.slb", "*.*"}};
uint swe_mapnode_keys;
char swe_map_line[80];
int swe_map_count;
char swe_mapnode_line[200];
list_header swe_mapnode_list;
swe_mapnode_node *swe_mapnode_choose_node;
LecShare_ServiceTable *swe_mapnode_lecshare;
char *swe_mapnode_module_config;
swe_mapnode_node *swe_mapnode_properties_node;
list_header swe_map_list;
swe_mapnode_map *swe_map_properties_map;
int swe_mapnode_count;
char swe_map_view_dir[200];
char swe_map_view_file[64];
int swe_mapnode_justify;
int swe_mapnode_text_x_offset;
int swe_mapnode_text_y_offset;
int swe_map_reading_view;
