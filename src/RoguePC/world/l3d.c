#include "rs3d_decls.h"

/* l3d.c: the level's L3D data, its records of objects, points, splines, boxes and trigger spheres, and the
   search for one by its name. The game object of most records is created only when the view comes near:
   until then the record waits on a map grid of its own, in cells of 4 world units. The objects of
   NonGridObjects are created wherever the view is, once their flag or counter allows it. The message handler
   of the static objects is here too, and the front end loads its own 3D scenes with the same functions, but
   keeps their data itself. */

/* An empty link or grid cell of the map nodes, and the end of a list of ids. */
#ifndef NONE
#define NONE 0xffff
#endif
/* No message object: its id, and that of a record without one. */
#ifndef NODE_NIL
#define NODE_NIL 0xffff
#endif

/* world_map_node.kind of a level record that waits on the map grid. */
#ifndef MAP_NODE_L3D
#define MAP_NODE_L3D 0x3
#endif

/* The categories of the level records: the index in l3d_dat.lists[] and the first word of an unrelocated
   hash entry. The program's asserts name GEOMETRY, BOX and SPHERE; the other two are named after them. */
#ifndef L3D_CAT_TYPE_GEOMETRY
#define L3D_CAT_TYPE_GEOMETRY 0
#endif
#ifndef L3D_CAT_TYPE_POINT
#define L3D_CAT_TYPE_POINT 2
#endif
#ifndef L3D_CAT_TYPE_SPLINE
#define L3D_CAT_TYPE_SPLINE 3
#endif
#ifndef L3D_CAT_TYPE_BOX
#define L3D_CAT_TYPE_BOX 6
#endif
#ifndef L3D_CAT_TYPE_SPHERE
#define L3D_CAT_TYPE_SPHERE 7
#endif

/* Base type of an object record that gets no game object. */
#ifndef L3D_TYPE_NONE
#define L3D_TYPE_NONE 0xffff
#endif
/* Base types of a box record that only marks an area of the height map, whose tiles are drawn in the level
   of detail 1, the middle one, or 2, the coarsest. */
#ifndef L3D_TYPE_LOD1_AREA
#define L3D_TYPE_LOD1_AREA 4
#endif
#ifndef L3D_TYPE_LOD2_AREA
#define L3D_TYPE_LOD2_AREA 5
#endif
/* Base types of a gun record, as gunturret.c names them. */
#ifndef L3D_TYPE_GTURRET_MEGA
#define L3D_TYPE_GTURRET_MEGA 0x28
#endif
#ifndef L3D_TYPE_GTURRET_SINGLE_LASER
#define L3D_TYPE_GTURRET_SINGLE_LASER 0x41
#endif
#ifndef L3D_TYPE_GTURRET_LASER_OR_MISSILE
#define L3D_TYPE_GTURRET_LASER_OR_MISSILE 0x42
#endif

/* l3d_object.Flags: the object is the one an object generator names; it is not placed itself. */
#ifndef L3D_OBJECT_GENERATED
#define L3D_OBJECT_GENERATED 0x4
#endif

#ifndef L3D_HASH_SIZE
#define L3D_HASH_SIZE 256
#endif
/* The file's entry that ends a hash bucket. */
#ifndef L3D_HASH_END
#define L3D_HASH_END (-1)
#endif

/* The side of a map grid cell in world units. */
#ifndef L3D_CELL_SIZE
#define L3D_CELL_SIZE 4.0f
#endif
/* Just over 12 cells, squared. */
#ifndef L3D_RANGE_SQUARED
#define L3D_RANGE_SQUARED 144.00002f
#endif

/* What worldobjects_GetGridPlacement returns. */
#ifndef PLACE_ON_GRID
#define PLACE_ON_GRID 1
#endif
#ifndef PLACE_IN_LIST
#define PLACE_IN_LIST 2
#endif

/* game_loop_flags: a cut scene runs, seen from game_loop_cut_scene_pos. */
#ifndef GAME_LOOP_VIEW_CUT_SCENE
#define GAME_LOOP_VIEW_CUT_SCENE 0x8
#endif

#ifndef MSG_NEW
#define MSG_NEW 1
#endif
#ifndef MSG_DELETE
#define MSG_DELETE 2
#endif
#ifndef MSG_UPDATE
#define MSG_UPDATE 3
#endif
#ifndef MSG_DRAW
#define MSG_DRAW 4
#endif
#ifndef MSG_DAMAGE
#define MSG_DAMAGE 5
#endif

/* An index into group_ids: effects, static objects and wrecks, which GameLoop_Run sends MSG_UPDATE and
   MSG_DRAW. */
#ifndef GROUP_EFFECTS
#define GROUP_EFFECTS 10
#endif

/* l3d_object.MaxHealth: ai_SetupHealth takes the value from the health table. */
#ifndef L3D_MAX_HEALTH_UNSET
#define L3D_MAX_HEALTH_UNSET (-0x7fffffff - 1)
#endif

#ifndef OBJECT_INST_KEEP_SPHERE
#define OBJECT_INST_KEEP_SPHERE 0x20
#endif
/* The instance's largest scale is not x's but y's, or z's. */
#ifndef OBJECT_INST_LARGEST_SCALE_Y
#define OBJECT_INST_LARGEST_SCALE_Y 0x400
#endif
#ifndef OBJECT_INST_LARGEST_SCALE_Z
#define OBJECT_INST_LARGEST_SCALE_Z 0x800
#endif

#ifndef GLOW_NONE
#define GLOW_NONE 0xff
#endif

/* The updates a static object survives out of range. */
#ifndef MAX_UPDATES_OUT_OF_RANGE
#define MAX_UPDATES_OUT_OF_RANGE 20
#endif

/* The address of what the file gives as an offset from base; the offset lies in the pointer's place. */
#define RELOCATE(base, offset) ((void *)((char *)(base) + (int)(offset)))

/* Record i of the data's list of objects, of boxes or of spheres. */
#define DAT_OBJECT(dat, i) ((l3d_object *)(dat)->lists[L3D_CAT_TYPE_GEOMETRY].items[i])
#define DAT_BOX(dat, i) ((l3d_soundbox *)(dat)->lists[L3D_CAT_TYPE_BOX].items[i])
#define DAT_SPHERE(dat, i) ((l3d_sphere *)(dat)->lists[L3D_CAT_TYPE_SPHERE].items[i])

/* The level record of a map node; a sphere's record has its base type and position where an object's
   has them. */
#define NODE_RECORD(node) ((l3d_object *)map_nodes_pool[node].obj)
#ifndef L3D_TYPE_STATIC
#define L3D_TYPE_STATIC 0x0
#endif
#ifndef L3D_TYPE_GTURRET_TWIN_LASER
#define L3D_TYPE_GTURRET_TWIN_LASER 0xd
#endif
#ifndef L3D_TYPE_GENERIC_DESTROYABLE
#define L3D_TYPE_GENERIC_DESTROYABLE 0x14
#endif
#ifndef L3D_TYPE_YACHT
#define L3D_TYPE_YACHT 0x21
#endif
#ifndef L3D_TYPE_RADAR_DISH
#define L3D_TYPE_RADAR_DISH 0x2a
#endif
#ifndef L3D_TYPE_CONVOY_TRANSPORT
#define L3D_TYPE_CONVOY_TRANSPORT 0x2b
#endif
#ifndef L3D_TYPE_CONVOY_COMBAT
#define L3D_TYPE_CONVOY_COMBAT 0x2e
#endif
#ifndef L3D_TYPE_TRAIN_PILLAR
#define L3D_TYPE_TRAIN_PILLAR 0x33 /* loads "train_pil" */
#endif
#ifndef L3D_TYPE_LANDING_PLATFORM
#define L3D_TYPE_LANDING_PLATFORM 0x44 /* loads "lplatform" */
#endif
#ifndef L3D_TYPE_POWER_GENERATOR
#define L3D_TYPE_POWER_GENERATOR 0x4a
#endif
#ifndef L3D_TYPE_SHIELD
#define L3D_TYPE_SHIELD 0x32
#endif
#ifndef LEVEL_TALORAAN
#define LEVEL_TALORAAN 10 /* game_level */
#endif

/* Puts a level record on the map grid, at the head of the list of the cell that holds pos; a position
   off the grid goes to the nearest border cell. With no map node left it only prints a message. */
void __cdecl l3d_AddMapNode(void *l3dParam, hal_vec3 *pos)
{
    int column;
    int row;
    int cell;
    ushort node_id;
    world_map_node *node;

    column = (int)((pos->x - l3d.min_x) / L3D_CELL_SIZE);
    if (column < 0) {
        column = 0;
    } else if (column >= l3d.grid_w) {
        column = l3d.grid_w - 1;
    }
    row = (int)((pos->z - l3d.min_z) / L3D_CELL_SIZE);
    if (row < 0) {
        row = 0;
    } else if (row >= l3d.grid_h) {
        row = l3d.grid_h - 1;
    }
    cell = column + row * l3d.grid_w;

    node_id = map_nodes_free;
    if (node_id == NONE) {
        hal_PrintDebugText("PANIC: running out of map nodes");
    } else {
        node = &map_nodes_pool[node_id];
        map_nodes_free = node->next;
        if (map_nodes_free != NONE) {
            map_nodes_pool[map_nodes_free].prev = NONE;
        }
        node->next = l3d.map[cell];
        if (node->next != NONE) {
            map_nodes_pool[node->next].prev = node_id;
        }
        node->prev = NONE;
        node->cell = (ushort)cell;
        node->kind = MAP_NODE_L3D;
        node->obj = l3dParam;
        l3d.map[cell] = node_id;
    }
}

/* Loads "<level>/dat", turns its offsets into addresses and marks the areas of the height map that some
   of its boxes stand for. While the main front end runs, that is all, and the data is returned to the
   caller. Otherwise it becomes the current level's (l3d.dat): the grid is laid over the height map and
   the objects and points outside it, objects are put on the grid or in NonGridObjects and spheres on the
   grid (some of both nowhere, by their flags or base type), the game objects of some sound boxes are
   created, the level's object packages "opkg" and "opkg2" are loaded, and the result is NULL. While a cut
   scene plays, only some kinds of objects keep a base type, most of them as static ones, none goes in
   NonGridObjects, and spheres and sound boxes get neither a place nor a game object. */
l3d_dat *__cdecl l3d_LoadDatFile(char *level)
{
    l3d_dat *dat;
    char fileName[40];
    float minX;
    float minY;
    float minZ;
    float maxX;
    float maxY;
    float maxZ;
    int i;
    int j;
    void **items;
    l3d_object *object;
    l3d_object *point;
    l3d_spline *spline;
    l3d_soundbox *box;
    l3d_sphere *sphere;
    l3d_hash_entry *entry;
    ushort baseType;
    int placement;
    object_inst *inst;

    sprintf(fileName, "%s/dat", level);
    dat = data_LoadResource(fileName);
    minX = world_hmap.min_x;
    minZ = world_hmap.min_z;
    maxX = world_hmap.max_x;
    maxZ = world_hmap.max_z;
    /* note: the bounds in y are kept up to date below, but nothing uses them */
    minY = maxY = 0.0f;

    if (dat->lists[L3D_CAT_TYPE_GEOMETRY].count > 0) {
        items = RELOCATE(dat, dat->lists[L3D_CAT_TYPE_GEOMETRY].items);
        dat->lists[L3D_CAT_TYPE_GEOMETRY].items = items;
        for (i = 0; (uint)i < dat->lists[L3D_CAT_TYPE_GEOMETRY].count; i++) {
            object = RELOCATE(items, items[i]);
            items[i] = object;
            if (object->Name != NULL) {
                object->Name = RELOCATE(object, object->Name);
                object->Spheres[0] = NONE;
                object->ID = NODE_NIL;
                object->MaxHealth = L3D_MAX_HEALTH_UNSET;
            }
            if ((object->Flags & 0x2) == 0 && object->ModelName != NULL) {
                object->ModelName = RELOCATE(object, object->ModelName);
            }
            /* note: outside a cut scene the program has a disabled test here, which would make base
               type 0xc a 0x13 in level 3 */
            if (cutscene_playing) {
                switch (object->BaseType) {
                case L3D_TYPE_STATIC:
                case L3D_TYPE_GTURRET_TWIN_LASER:
                case L3D_TYPE_GENERIC_DESTROYABLE:
                case L3D_TYPE_YACHT:
                case L3D_TYPE_GTURRET_MEGA:
                case L3D_TYPE_RADAR_DISH:
                case L3D_TYPE_CONVOY_TRANSPORT:
                case L3D_TYPE_CONVOY_COMBAT:
                case L3D_TYPE_TRAIN_PILLAR:
                case L3D_TYPE_GTURRET_SINGLE_LASER:
                case L3D_TYPE_GTURRET_LASER_OR_MISSILE:
                case L3D_TYPE_LANDING_PLATFORM:
                case L3D_TYPE_POWER_GENERATOR:
                case 0x4b:
                    break;
                case L3D_TYPE_SHIELD:
                    if (cutscene_after_level) {
                        object->BaseType = L3D_TYPE_NONE;
                    }
                    break;
                default:
                    object->BaseType = L3D_TYPE_NONE;
                    break;
                }
            }
            if (object->position.x < minX) {
                minX = object->position.x;
            } else if (object->position.x > maxX) {
                maxX = object->position.x;
            }
            if (object->position.y < minY) {
                minY = object->position.y;
            } else if (object->position.y > maxY) {
                maxY = object->position.y;
            }
            if (object->position.z < minZ) {
                minZ = object->position.z;
            } else if (object->position.z > maxZ) {
                maxZ = object->position.z;
            }
        }
    } else {
        dat->lists[L3D_CAT_TYPE_GEOMETRY].items = NULL;
    }

    if (dat->lists[L3D_CAT_TYPE_POINT].count > 0) {
        items = RELOCATE(dat, dat->lists[L3D_CAT_TYPE_POINT].items);
        dat->lists[L3D_CAT_TYPE_POINT].items = items;
        for (i = 0; (uint)i < dat->lists[L3D_CAT_TYPE_POINT].count; i++) {
            /* read as an object's record: only the name and the position are used */
            point = RELOCATE(items, items[i]);
            items[i] = point;
            if (point->Name != NULL) {
                point->Name = RELOCATE(point, point->Name);
            }
            if (point->position.x < minX) {
                minX = point->position.x;
            } else if (point->position.x > maxX) {
                maxX = point->position.x;
            }
            if (point->position.y < minY) {
                minY = point->position.y;
            } else if (point->position.y > maxY) {
                maxY = point->position.y;
            }
            if (point->position.z < minZ) {
                minZ = point->position.z;
            } else if (point->position.z > maxZ) {
                maxZ = point->position.z;
            }
        }
    } else {
        dat->lists[L3D_CAT_TYPE_POINT].items = NULL;
    }

    if (dat->lists[L3D_CAT_TYPE_SPLINE].count > 0) {
        items = RELOCATE(dat, dat->lists[L3D_CAT_TYPE_SPLINE].items);
        dat->lists[L3D_CAT_TYPE_SPLINE].items = items;
        for (i = 0; (uint)i < dat->lists[L3D_CAT_TYPE_SPLINE].count; i++) {
            spline = RELOCATE(items, items[i]);
            items[i] = spline;
            if (spline->Name != NULL) {
                spline->Name = RELOCATE(spline, spline->Name);
            }
            if (spline->Points != NULL) {
                spline->Points = RELOCATE(spline, spline->Points);
            }
            if (spline->NumEvents != 0) {
                spline->Events = RELOCATE(spline, spline->Events);
            }
        }
    } else {
        dat->lists[L3D_CAT_TYPE_SPLINE].items = NULL;
    }

    if (dat->lists[L3D_CAT_TYPE_BOX].count > 0) {
        items = RELOCATE(dat, dat->lists[L3D_CAT_TYPE_BOX].items);
        dat->lists[L3D_CAT_TYPE_BOX].items = items;
        for (i = 0; (uint)i < dat->lists[L3D_CAT_TYPE_BOX].count; i++) {
            box = RELOCATE(items, items[i]);
            items[i] = box;
            if (box->Name != NULL) {
                box->Name = RELOCATE(box, box->Name);
                box->ID = NODE_NIL;
            }
            switch (box->BaseType) {
            case L3D_TYPE_LOD1_AREA:
                world_FixLod1Area(box->position.x, box->position.x + box->scaling.x,
                                   box->position.z, box->position.z + box->scaling.z);
                break;
            case L3D_TYPE_LOD2_AREA:
                world_FixLod2Area(box->position.x, box->position.x + box->scaling.x,
                                   box->position.z, box->position.z + box->scaling.z);
                break;
            }
        }
    } else {
        dat->lists[L3D_CAT_TYPE_BOX].items = NULL;
    }

    if (dat->lists[L3D_CAT_TYPE_SPHERE].count > 0) {
        items = RELOCATE(dat, dat->lists[L3D_CAT_TYPE_SPHERE].items);
        dat->lists[L3D_CAT_TYPE_SPHERE].items = items;
        for (i = 0; (uint)i < dat->lists[L3D_CAT_TYPE_SPHERE].count; i++) {
            sphere = RELOCATE(items, items[i]);
            items[i] = sphere;
            if (sphere->Name != NULL) {
                sphere->Name = RELOCATE(sphere, sphere->Name);
                sphere->ID = NODE_NIL;
            }
        }
    } else {
        dat->lists[L3D_CAT_TYPE_SPHERE].items = NULL;
    }

    /* a hash entry is a category and an index in the file, a record and its name in memory */
    if (dat->hash != NULL) {
        dat->hash = RELOCATE(dat, dat->hash);
        for (i = 0; i < L3D_HASH_SIZE; i++) {
            if (dat->hash[i] != NULL) {
                entry = RELOCATE(dat->hash, dat->hash[i]);
                dat->hash[i] = entry;
                for (j = 0; (int)entry->record != L3D_HASH_END; j++) {
                    switch ((int)entry->record) {
                    case L3D_CAT_TYPE_GEOMETRY:
                        entry->record = dat->lists[L3D_CAT_TYPE_GEOMETRY].items[(int)entry->name];
                        entry->name = ((l3d_object *)entry->record)->Name;
                        break;
                    case L3D_CAT_TYPE_POINT:
                        entry->record = dat->lists[L3D_CAT_TYPE_POINT].items[(int)entry->name];
                        entry->name = ((l3d_object *)entry->record)->Name;
                        break;
                    case L3D_CAT_TYPE_SPLINE:
                        entry->record = dat->lists[L3D_CAT_TYPE_SPLINE].items[(int)entry->name];
                        entry->name = ((l3d_spline *)entry->record)->Name;
                        break;
                    case L3D_CAT_TYPE_BOX:
                        entry->record = dat->lists[L3D_CAT_TYPE_BOX].items[(int)entry->name];
                        entry->name = ((l3d_soundbox *)entry->record)->Name;
                        break;
                    case L3D_CAT_TYPE_SPHERE:
                        entry->record = dat->lists[L3D_CAT_TYPE_SPHERE].items[(int)entry->name];
                        entry->name = ((l3d_sphere *)entry->record)->Name;
                        break;
                    default:
                        /* note: l3d_FindInDat would read the NULL name if it came to this entry */
                        entry->record = NULL;
                        entry->name = NULL;
                        break;
                    }
                    entry++;
                }
            }
        }
    }

    if (main_frontend_running == true) {
        return dat;
    }
    l3d.dat = dat;

    /* move the bounds out to multiples of a cell */
    minX = (float)(minX < 0.0f ? minX - L3D_CELL_SIZE - fmod(minX, L3D_CELL_SIZE)
                               : minX - fmod(minX, L3D_CELL_SIZE));
    minZ = (float)(minZ < 0.0f ? minZ - L3D_CELL_SIZE - fmod(minZ, L3D_CELL_SIZE)
                               : minZ - fmod(minZ, L3D_CELL_SIZE));
    maxX = (float)(maxX < 0.0f ? maxX - fmod(maxX, L3D_CELL_SIZE)
                               : maxX + L3D_CELL_SIZE - fmod(maxX, L3D_CELL_SIZE));
    maxZ = (float)(maxZ < 0.0f ? maxZ - fmod(maxZ, L3D_CELL_SIZE)
                               : maxZ + L3D_CELL_SIZE - fmod(maxZ, L3D_CELL_SIZE));
    l3d.grid_w = (int)((maxX - minX) / L3D_CELL_SIZE);
    if (l3d.grid_w <= 0) {
        l3d.grid_w = 1;
    }
    l3d.grid_h = (int)((maxZ - minZ) / L3D_CELL_SIZE);
    if (l3d.grid_h <= 0) {
        l3d.grid_h = 1;
    }
    l3d.min_x = minX;
    l3d.min_z = minZ;
    l3d.max_x = maxX;
    l3d.max_z = maxZ;

    if (!cutscene_playing) {
        trigger_BuildSphereLists(dat->lists[L3D_CAT_TYPE_SPHERE].items,
                                dat->lists[L3D_CAT_TYPE_SPHERE].count);
    }
    worldobjects_LoadDatFileAssets();
    if (cutscene_playing) {
        for (i = 0; (uint)i < l3d.dat->lists[L3D_CAT_TYPE_GEOMETRY].count; i++) {
            object = l3d.dat->lists[L3D_CAT_TYPE_GEOMETRY].items[i];
            baseType = object->BaseType;
            if (baseType != L3D_TYPE_NONE && baseType != 0x14 && baseType != 0x32 && baseType != 0x4a) {
                if (object->ModelName == NULL) {
                    object->ModelName = cutscene_GetObjectModelName((uchar)baseType);
                }
                object->BaseType = L3D_TYPE_STATIC;
            }
        }
    }

    l3d.map = gsys_malloc(l3d.grid_w * l3d.grid_h * sizeof(ushort), 0);
    if (l3d.map == NULL) {
        _assert("l3d.map != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\world\\l3d.c", 437);
    }
    for (i = 0; i < l3d.grid_w * l3d.grid_h; i++) {
        l3d.map[i] = NONE;
    }

    NonGridObjects_num = 0;
    for (i = 0; (uint)i < dat->lists[L3D_CAT_TYPE_GEOMETRY].count; i++) {
        if ((DAT_OBJECT(dat, i)->Flags & L3D_OBJECT_GENERATED) == 0) {
            if (!cutscene_playing) {
                placement = worldobjects_GetGridPlacement(DAT_OBJECT(dat, i), game_difficulty);
            } else {
                placement = PLACE_ON_GRID;
            }
            if (placement == PLACE_ON_GRID) {
                l3d_AddMapNode(DAT_OBJECT(dat, i), &DAT_OBJECT(dat, i)->position);
            } else if (placement == PLACE_IN_LIST) {
                NonGridObjects_num++;
            }
        }
    }
    if (NonGridObjects_num != 0) {
        NonGridObjects = gsys_malloc(NonGridObjects_num * sizeof(void *), 0);
        if (NonGridObjects == NULL) {
            _assert("NonGridObjects != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\world\\l3d.c", 467);
        }
        j = 0;
        for (i = 0; (uint)i < dat->lists[L3D_CAT_TYPE_GEOMETRY].count; i++) {
            if ((DAT_OBJECT(dat, i)->Flags & L3D_OBJECT_GENERATED) == 0
                && worldobjects_GetGridPlacement(DAT_OBJECT(dat, i), game_difficulty) == PLACE_IN_LIST) {
                NonGridObjects[j] = dat->lists[L3D_CAT_TYPE_GEOMETRY].items[i];
                j++;
            }
        }
    } else {
        NonGridObjects = NULL;
    }

    if (!cutscene_playing) {
        for (i = 0; (uint)i < dat->lists[L3D_CAT_TYPE_SPHERE].count; i++) {
            if ((DAT_SPHERE(dat, i)->Flags & 0x4) == 0) {
                l3d_AddMapNode(DAT_SPHERE(dat, i), &DAT_SPHERE(dat, i)->Pos);
            }
        }
        /* the sound boxes whose songs sm_LoadLevelSongs loads get their game objects at once */
        for (i = 0; (uint)i < dat->lists[L3D_CAT_TYPE_BOX].count; i++) {
            if ((DAT_BOX(dat, i)->Flags & 0x80) != 0) {
                worldobjects_CreateObject(DAT_BOX(dat, i));
            }
        }
    }

    sprintf(fileName, "%s/opkg", level);
    object_LoadHMTAndHOB(fileName, world_object_light, 1, 0);
    sprintf(fileName, "%s/opkg2", level);
    object_LoadHMTAndHOB(fileName, world_object_light, 1, 0);

    /* in level 10 this model gets half as much radius again */
    if (game_level == LEVEL_TALORAAN) {
        inst = object_CreateInstance("b_tsp_hi");
        if (inst != NULL) {
            inst->obj->radius *= 1.5f;
            object_FreeInstance(inst);
        }
    }
    return NULL;
}

/* Frees the current level's L3D data: the non-grid object list, the DAT itself and the map grid. Only
   the pointer to the list is cleared. */
void __cdecl l3d_FreeDatFile(void)
{
    gsys_free(NonGridObjects);
    NonGridObjects = NULL;
    gsys_free(l3d.dat);
    gsys_free(l3d.map);
}

/* Returns the record of the given name in the current level's L3D data, or NULL. The name does not say
   which kind of record it is. */
void *__cdecl l3d_Find(char *name)
{
    return l3d_FindInDat(l3d.dat, name);
}

/* Returns the record of the given name in an L3D data set, or NULL. The search goes through the bucket
   of the name's hash; case matters. */
void *__cdecl l3d_FindInDat(l3d_dat *dat, char *name)
{
    ushort hash;
    char *namePtr;
    char *entryName;
    l3d_hash_entry *entry;

    hash = 0xffff;
    for (namePtr = name; *namePtr != '\0'; namePtr++) {
        hash = (ushort)(hash * 33 + *namePtr);
    }
    entry = dat->hash[hash & (L3D_HASH_SIZE - 1)];
    if (entry == NULL) {
        return NULL;
    }
    while ((int)entry->record != L3D_HASH_END) {
        namePtr = name;
        entryName = entry->name;
        while (*namePtr == *entryName && *namePtr != '\0') {
            namePtr++;
            entryName++;
        }
        if (*namePtr == '\0' && *entryName == '\0') {
            return entry->record;
        }
        entry++;
    }
    return NULL;
}

/* Returns the record of the spline of the given name in an L3D data set, or NULL. When it is found and
   spline is not NULL, *spline gets its number of points, its points, and its times, which follow the
   points in the data. The name has to be a spline's: the record's kind is not checked. */
l3d_spline *__cdecl l3d_FindSplineInDat(l3d_dat *dat, hal_spline *spline, char *name)
{
    l3d_spline *record;

    record = l3d_FindInDat(dat, name);
    if (record != NULL && spline != NULL) {
        spline->NumPoints = record->NumPoints;
        spline->Points = record->Points;
        spline->Times = (float *)(record->Points + record->NumPoints);
    }
    return record;
}

/* Creates the game objects that wait around the view: around game_loop_cut_scene_pos in a cut scene of
   the game loop seen from one of the level's cameras, else, as in the tow cable's cut scene, around the
   first player's craft. */
void __cdecl l3d_CreateObjectsAtView(void)
{
    hal_vec3 *viewPos;

    viewPos = (game_loop_flags & GAME_LOOP_VIEW_CUT_SCENE) != 0 ? &game_loop_cut_scene_pos
                                                                : &add_craft_GetPlayerPos(0)->pos;
    l3d_CreateObjectsAt(viewPos);
}

/* Creates the game objects of the level records that wait on the map grid near pos (in the cells up to
   10 away in x and z, and in range of l3d_IsInRange) and, wherever they are, of those in
   NonGridObjects. A record whose flag or counter condition is not met yet keeps waiting, except that a
   cut scene does not ask this of those on the grid. A record whose turn has come leaves the grid or the
   list, even if its object could not be created; one on the grid without a base type leaves it and gets
   none. */
void __cdecl l3d_CreateObjectsAt(hal_vec3 *pos)
{
    float range;
    float gridX;
    float gridZ;
    int x0;
    int x1;
    int z;
    int z1;
    int x;
    int i;
    int baseType;
    ushort cell;
    ushort node;
    ushort next;
    ushort prev;
    bool create;

    range = 10.0f;
    gridX = (pos->x - l3d.min_x) / L3D_CELL_SIZE;
    gridZ = (pos->z - l3d.min_z) / L3D_CELL_SIZE;
    x0 = (int)(gridX - range);
    if (x0 < 0) {
        x0 = 0;
    } else if (x0 >= l3d.grid_w) {
        x0 = l3d.grid_w - 1;
    }
    z = (int)(gridZ - range);
    if (z < 0) {
        z = 0;
    } else if (z >= l3d.grid_h) {
        z = l3d.grid_h - 1;
    }
    x1 = (int)(gridX + range);
    if (x1 < 0) {
        x1 = 0;
    } else if (x1 >= l3d.grid_w) {
        x1 = l3d.grid_w - 1;
    }
    z1 = (int)(gridZ + range);
    if (z1 < 0) {
        z1 = 0;
    } else if (z1 >= l3d.grid_h) {
        z1 = l3d.grid_h - 1;
    }

    /* note: x1 and z1 are left out, so the grid's last column and row, where l3d_AddMapNode also puts
       what lies beyond them, are never searched */
    for (; z < z1; z++) {
        cell = (ushort)(x0 + z * l3d.grid_w);
        for (x = x0; x < x1; x++, cell++) {
            node = l3d.map[cell];
            while (node != NONE) {
                baseType = NODE_RECORD(node)->BaseType;
                if (!cutscene_playing) {
                    create = map_nodes_pool[node].kind == MAP_NODE_L3D
                             && l3d_IsInRange(pos, &NODE_RECORD(node)->position)
                             && worldobjects_Validate(NODE_RECORD(node));
                } else {
                    create = map_nodes_pool[node].kind == MAP_NODE_L3D
                             && l3d_IsInRange(pos, &NODE_RECORD(node)->position);
                }
                if (create) {
                    next = map_nodes_pool[node].next;
                    prev = map_nodes_pool[node].prev;
                    if (next != NONE) {
                        map_nodes_pool[next].prev = prev;
                    }
                    if (prev != NONE) {
                        map_nodes_pool[prev].next = next;
                    } else {
                        l3d.map[cell] = next;
                    }
                    if (baseType != L3D_TYPE_NONE) {
                        worldobjects_CreateObject(map_nodes_pool[node].obj);
                    }
                    map_nodes_pool[node].next = map_nodes_free;
                    if (map_nodes_free != NONE) {
                        map_nodes_pool[map_nodes_free].prev = node;
                    }
                    map_nodes_pool[node].prev = NONE;
                    map_nodes_free = node;
                    node = next;
                } else {
                    node = map_nodes_pool[node].next;
                }
            }
        }
    }

    for (i = 0; i < NonGridObjects_num; i++) {
        if (NonGridObjects[i] != NULL && worldobjects_Validate(NonGridObjects[i])) {
            worldobjects_CreateObject(NonGridObjects[i]);
            NonGridObjects[i] = NULL;
        }
    }
}

/* Whether an object is in range (l3d_IsInRange) of the view: of the camera while a cut scene plays, of
   game_loop_cut_scene_pos in a cut scene of the game loop seen from one of the level's cameras, else of
   the first player's craft. */
int __cdecl l3d_IsObjectInRange(obj_common *obj)
{
    hal_vec3 *viewPos;

    if (!cutscene_playing) {
        viewPos = (game_loop_flags & GAME_LOOP_VIEW_CUT_SCENE) != 0 ? &game_loop_cut_scene_pos
                                                                    : &add_craft_GetPlayerPos(0)->pos;
        return l3d_IsInRange(viewPos, &obj->pos);
    }
    viewPos = cutscene_GetCameraPos();
    return l3d_IsInRange(viewPos, &obj->pos);
}

/* Returns 1 when pos is at most 12 cells of the map grid away from view, height left aside, else 0. */
int __cdecl l3d_IsInRange(hal_vec3 *view, hal_vec3 *pos)
{
    float dx;
    float dz;
    float distanceSquared;

    dx = (view->x - pos->x) / L3D_CELL_SIZE;
    dz = (view->z - pos->z) / L3D_CELL_SIZE;
    distanceSquared = dx * dx + dz * dz;
    return distanceSquared > L3D_RANGE_SQUARED ? 0 : 1;
}

/* The message handler of a static object, which worldobjects_CreateObject gives every record whose base
   type has no handler of its own. data is the level record for MSG_NEW, the time step (a float) for
   MSG_UPDATE, the DRAW_MSG for MSG_DRAW and the DAMAGE_MSG for MSG_DAMAGE. The object shows the
   record's model, or in a cut scene the destroyed one cutscene_GetDestroyedModel gives for it, and deletes
   itself when it stays out of range; whenever it is deleted, its record goes back on the map grid. Without
   the model it deletes itself at once, its record goes nowhere, and MSG_NEW returns 0; all else returns 1. */
int __cdecl l3d_StaticHandler(message_obj *obj, ushort msg, void *data)
{
    l3d_static_vars *sv;
    l3d_object *record;
    char *modelName;
    char destroyedName[16];
    float maxScale;
    DAMAGE_MSG *damage;
    DRAW_MSG *draw;

    sv = obj->data;
    switch (msg) {
    case MSG_NEW:
        record = data;
        modelName = record->ModelName;
        if (cutscene_playing == true
            && cutscene_GetDestroyedModel(record->ModelName, destroyedName, &record->position, 0)) {
            modelName = destroyedName;
        }
        sv->inst = object_CreateInstance(modelName);
        if (sv->inst == NULL) {
            message_DeleteObject(obj->id);
            return 0;
        }
        if (sv->inst == NULL) {
            _assert("sv->inst != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\world\\l3d.c", 801);
        }
        sv->inst->flags |= OBJECT_INST_KEEP_SPHERE;
        sv->common.pos.x = record->position.x;
        sv->common.pos.y = record->position.y;
        sv->common.pos.z = record->position.z;
        hal_mtx_SetRotateX(&sv->inst->parts[0].matrix, record->rotation.x);
        hal_mtx_RotateY(&sv->inst->parts[0].matrix, record->rotation.y);
        hal_mtx_RotateZ(&sv->inst->parts[0].matrix, record->rotation.z);
        hal_mtx_Scale(&sv->inst->parts[0].matrix, record->scaling.x, record->scaling.y, record->scaling.z);
        hal_mtx_Translate(&sv->inst->parts[0].matrix, sv->common.pos.x, sv->common.pos.y,
                          sv->common.pos.z);
        obj->common = &sv->common;
        obj->inst = sv->inst;
        message_JoinGroup(group_ids[GROUP_EFFECTS], obj);
        sv->OutOfRangeCount = 0;
        sv->l3dParam = record;
        if (sv->l3dParam->scaling.x < sv->l3dParam->scaling.y) {
            if (sv->l3dParam->scaling.z < sv->l3dParam->scaling.y) {
                sv->inst->flags |= OBJECT_INST_LARGEST_SCALE_Y;
                maxScale = sv->l3dParam->scaling.y;
            } else {
                sv->inst->flags |= OBJECT_INST_LARGEST_SCALE_Z;
                maxScale = sv->l3dParam->scaling.z;
            }
        } else if (sv->l3dParam->scaling.x < sv->l3dParam->scaling.z) {
            sv->inst->flags |= OBJECT_INST_LARGEST_SCALE_Z;
            maxScale = sv->l3dParam->scaling.z;
        } else {
            maxScale = sv->l3dParam->scaling.x;
        }
        sv->radius = sv->inst->obj->radius * maxScale;
        sfx_holger_InitGlows(&sv->glow, sv->inst);
        break;

    case MSG_DELETE:
        if (sv->inst != NULL) {
            l3d_AddMapNode(sv->l3dParam, &sv->l3dParam->position);
            sfx_holger_FreeGlows(&sv->glow, sv->inst);
            object_FreeInstance(sv->inst);
        }
        obj->id = NODE_NIL;
        break;

    case MSG_UPDATE:
        if (l3d_IsObjectInRange(&sv->common)) {
            sv->OutOfRangeCount = 0;
        } else {
            sv->OutOfRangeCount += (char)frame_time_Count(*(float *)data); /* the original counts each update */
            if (sv->OutOfRangeCount > MAX_UPDATES_OUT_OF_RANGE) {
                message_DeleteObject(obj->id);
                return 1;
            }
        }
        if (sv->glow.kind != GLOW_NONE) {
            sfx_holger_UpdateGlows(&sv->glow, sv->inst, *(float *)data);
        }
        break;

    case MSG_DAMAGE:
        /* the shot's id is taken out of the message, which tells the sender that it has hit: the handlers
           of lasers and missiles then make the shot explode and delete it themselves */
        damage = data;
        if (damage->ShotID != NODE_NIL) {
            damage->ShotID = NODE_NIL;
        }
        break;

    case MSG_DRAW:
        draw = data;
        if (object_DrawInstance(draw->view, sv->inst, &sv->common.pos, sv->radius)
            && sv->glow.kind != GLOW_NONE) {
            sfx_holger_DrawGlows(&sv->glow, sv->inst, draw);
        }
        break;
    }
    return 1;
}
