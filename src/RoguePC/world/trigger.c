#include "rs3d_decls.h"

/* trigger: the spheres of the level that set something off when an object enters or leaves them, those of
   its triggers and object generators. As the level's data is loaded, each of them that goes on the map grid
   is put into the lists of the objects it names, and into that of the player's craft for the name "ply"; the
   handlers of the moving objects then have their list tested as they update. An entry of a list is the
   sphere's index with a flag that says whether the object was inside at the last test. */

/* the kinds of level records (their BaseType) that the functions here know */
#ifndef L3D_TYPE_TRIGGER
#define L3D_TYPE_TRIGGER 0x18
#endif
#ifndef L3D_TYPE_OBJECT_GENERATOR
#define L3D_TYPE_OBJECT_GENERATOR 0x19
#endif
#ifndef L3D_TYPE_RADAR_MARKER
#define L3D_TYPE_RADAR_MARKER 0x3a
#endif

#ifndef L3D_CAT_TYPE_SPHERE
#define L3D_CAT_TYPE_SPHERE 7
#endif

/* an entry of a sphere list: the sphere's index in the level's list of spheres, and two flags */
#ifndef SPHERE_ENTRY_INDEX_MASK
#define SPHERE_ENTRY_INDEX_MASK 0xfff
#endif
#ifndef SPHERE_ENTRY_IGNORE_HEIGHT
#define SPHERE_ENTRY_IGNORE_HEIGHT 0x4000 /* the distance is measured in x and z alone */
#endif
#ifndef SPHERE_ENTRY_INSIDE
#define SPHERE_ENTRY_INSIDE 0x8000 /* the last test found the object inside */
#endif
#ifndef SPHERE_LIST_END
#define SPHERE_LIST_END 0xffff
#endif

/* Tests where an object will be after dt at its present velocity against the spheres of its list, which
   ends with SPHERE_LIST_END. Each entry keeps whether the object was inside; when that changes, the enter
   or the leave event of the sphere is applied, if it is a trigger's or an object generator's (a trigger
   whose flag or counter does not allow it yet loses that event). To leave, the object has to be a little
   farther out than to enter. Always returns 0. */
int __cdecl trigger_UpdateSpheres(obj_common *common, float dt, ushort *spheres)
{
    void **records;
    l3d_trigger *trigger;
    ushort entry;
    float next_x;
    float next_y;
    float next_z;
    float dx;
    float dy;
    float dz;
    float dist_sq;
    float radius_sq;

    if (*spheres == SPHERE_LIST_END) {
        return 0;
    }
    records = l3d.dat->lists[L3D_CAT_TYPE_SPHERE].items;
    next_x = common->vel.x * dt + common->pos.x;
    next_y = common->vel.y * dt + common->pos.y;
    next_z = common->vel.z * dt + common->pos.z;

    while ((entry = *spheres) != SPHERE_LIST_END) {
        trigger = records[entry & SPHERE_ENTRY_INDEX_MASK];
        if ((entry & SPHERE_ENTRY_IGNORE_HEIGHT) != 0) {
            dx = next_x - trigger->position.x;
            dz = next_z - trigger->position.z;
            dist_sq = dx * dx + dz * dz;
        } else {
            dx = next_x - trigger->position.x;
            dy = next_y - trigger->position.y;
            dz = next_z - trigger->position.z;
            dist_sq = dx * dx + dy * dy + dz * dz;
        }
        radius_sq = trigger->Radius * trigger->Radius;
        if ((entry & SPHERE_ENTRY_INSIDE) != 0) {
            radius_sq = (float)(radius_sq + 0.1 * 0.1);
            if (dist_sq > radius_sq) {
                *spheres = (ushort)(entry & ~SPHERE_ENTRY_INSIDE);
                switch (trigger->BaseType) {
                case L3D_TYPE_TRIGGER:
                case L3D_TYPE_OBJECT_GENERATOR:
                    worldobjects_ApplyTriggerEvent(trigger, false);
                    break;
                }
            }
        } else if (dist_sq < radius_sq) {
            *spheres = entry | SPHERE_ENTRY_INSIDE;
            switch (trigger->BaseType) {
            case L3D_TYPE_TRIGGER:
            case L3D_TYPE_OBJECT_GENERATOR:
                worldobjects_ApplyTriggerEvent(trigger, true);
                break;
            }
        }
        spheres++;
    }
    return 0;
}

#ifndef PLACE_ON_GRID
#define PLACE_ON_GRID 1
#endif
#ifndef L3D_OBJECT_GENERATED
#define L3D_OBJECT_GENERATED 0x4 /* l3d_object.Flags: the object is the one an object generator names; it is not placed itself. */
#endif
#ifndef MAX_PLAYER_SPHERES
#define MAX_PLAYER_SPHERES 63 /* without the end mark, as below */
#endif
#ifndef MAX_OBJECT_SPHERES
#define MAX_OBJECT_SPHERES 11
#endif

/* The text at an offset from the start of the record that holds the offset. */
#ifndef RECORD_TEXT
#define RECORD_TEXT(record, offset) ((char *)(record) + (offset))
#endif

/* Hands the level's spheres out, once its data is loaded: records are its count spheres. A trigger or an
   object generator that goes on the map grid is appended to the sphere list of each object it names, and
   to that of player 0's craft for the name "ply"; a full list takes no more. The player's list is
   emptied first, the objects' have to end with SPHERE_LIST_END already. Also marks the object each
   generator names as its product, on the grid or not, and gives the radar its objective markers anew.
   Cuts the lists of names apart in place: a second call on the same data would see only the first name of
   each. */
void __cdecl trigger_BuildSphereLists(void **records, int count)
{
    ushort *player_spheres;
    l3d_trigger *trigger;
    l3d_objgen *generator;
    l3d_object *object;
    char *name;
    char *end;
    int ignore_height;
    ushort entry;
    int i;

    radar_ClearMarkers();
    player_spheres = add_craft_GetPlayerSpheres(0);
    *player_spheres = SPHERE_LIST_END;

    for (; count > 0; count--) {
        ignore_height = 0;
        trigger = *records;
        switch (trigger->BaseType) {
        case L3D_TYPE_TRIGGER:
            name = RECORD_TEXT(trigger, trigger->ObjectNamesOffset);
            ignore_height = trigger->IgnoreHeight;
            break;
        case L3D_TYPE_OBJECT_GENERATOR:
            generator = *records;
            ignore_height = generator->IgnoreHeight;
            name = RECORD_TEXT(generator, generator->ObjectNamesOffset);
            object = l3d_Find(RECORD_TEXT(generator, generator->CloneNameOffset));
            if (object != NULL) {
                object->Flags |= L3D_OBJECT_GENERATED;
            }
            break;
        case L3D_TYPE_RADAR_MARKER:
            radar_AddMarker(trigger);
            name = NULL;
            break;
        default:
            name = NULL;
            break;
        }

        if (name != NULL && worldobjects_GetGridPlacement(trigger, game_difficulty) == PLACE_ON_GRID) {
            entry = trigger->Index;
            if (ignore_height != 0) {
                entry |= SPHERE_ENTRY_IGNORE_HEIGHT;
            }
            /* '|' separates the names; the text's first character is skipped, whatever it is */
            if (*name != '\0') {
                name++;
            }
            while (*name != '\0') {
                for (end = name; *end != '\0' && *end != '|'; end++) {
                }
                if (*end == '\0') {
                    end--; /* the last name: the next one starts at the terminator */
                } else {
                    *end = '\0';
                }
                if (name[0] == 'p' && name[1] == 'l' && name[2] == 'y' && name[3] == '\0') {
                    for (i = 0; i < MAX_PLAYER_SPHERES; i++) {
                        if (player_spheres[i] == SPHERE_LIST_END) {
                            player_spheres[i] = entry;
                            i++;
                            player_spheres[i] = SPHERE_LIST_END;
                            break;
                        }
                    }
                } else {
                    /* note: a name can also be that of a point, a spline, a box or a sphere, whose record
                       has no sphere list; nothing tests for that */
                    object = l3d_Find(name);
                    if (object != NULL) {
                        for (i = 0; i < MAX_OBJECT_SPHERES; i++) {
                            if (object->Spheres[i] == SPHERE_LIST_END) {
                                object->Spheres[i] = entry;
                                i++;
                                object->Spheres[i] = SPHERE_LIST_END;
                                break;
                            }
                        }
                    }
                }
                name = end + 1;
            }
        }
        records++;
    }
}
