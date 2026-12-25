#include "rs3d_decls.h"

/* object.c: the screen objects of a Sweet view, the texts, images, fields and so on that a menu is made of.
   obj_ObjectList holds them from back to front. What all kinds have in common is done here: position,
   colors, borders, the link or code an object runs when it is activated, selection by mouse, and reading and
   writing them in view files; the rest goes through the services each kind (the o_*.c modules) has
   registered as a SCROBJECT. The frame loop has them handle the input and draw themselves, and scripts find
   them by name and set and read their properties. Many functions serve the view editor alone, whose menus
   this program never makes. */

/* What a type's Describe service is asked for. */
#ifndef DESCRIBE_NAME
#define DESCRIBE_NAME 0
#endif
#ifndef DESCRIBE_TAG
#define DESCRIBE_TAG 3
#endif
#ifndef DESCRIBE_OBJECT_NAME
#define DESCRIBE_OBJECT_NAME 4
#endif
#ifndef DESCRIBE_KEY
#define DESCRIBE_KEY 5
#endif

/* swe_object.flags */
#ifndef OBJECT_FLAG_NO_INPUT
#define OBJECT_FLAG_NO_INPUT 0x1
#endif
#ifndef OBJECT_FLAG_HITPOLY
#define OBJECT_FLAG_HITPOLY 0x2 /* hit-tested by its quadrilateral, not its rectangle */
#endif
#ifndef OBJECT_FLAG_SELECTED
#define OBJECT_FLAG_SELECTED 0x4
#endif
#ifndef OBJECT_FLAG_LINK
#define OBJECT_FLAG_LINK 0x8
#endif
#ifndef OBJECT_FLAG_RUN_CODE
#define OBJECT_FLAG_RUN_CODE 0x10
#endif
#ifndef OBJECT_FLAG_ACTIVATE_ON_PRESS
#define OBJECT_FLAG_ACTIVATE_ON_PRESS 0x20 /* activated by the button's press, not its release */
#endif
#ifndef OBJECT_FLAG_FIXED_SIZE
#define OBJECT_FLAG_FIXED_SIZE 0x40
#endif
#ifndef OBJECT_FLAG_NO_SAVE
#define OBJECT_FLAG_NO_SAVE 0x80
#endif
#ifndef OBJECT_FLAG_HIDDEN
#define OBJECT_FLAG_HIDDEN 0x100
#endif
#ifndef OBJECT_FLAG_PRESSED
#define OBJECT_FLAG_PRESSED 0x1000
#endif
#ifndef OBJECT_FLAG_HELD
#define OBJECT_FLAG_HELD 0x2000
#endif
#ifndef OBJECT_FLAG_ROLLOVER_TYPE
#define OBJECT_FLAG_ROLLOVER_TYPE 0x4000 /* "Rollover Type:" in the Object Sounds form */
#endif
#ifndef OBJECT_FLAG_AUTO_HIDE
#define OBJECT_FLAG_AUTO_HIDE 0x8000
#endif
#ifndef OBJECT_FLAG_APPENDED
#define OBJECT_FLAG_APPENDED 0x10000
#endif

/* The values obj_ObjectSetVal and obj_ObjectGetVal handle themselves, by the names the program gives its scripts; the others are the type's own. */
#ifndef OBJECT_SETVAL_bounds
#define OBJECT_SETVAL_bounds 0x101
#endif
#ifndef OBJECT_GETVAL_bounds
#define OBJECT_GETVAL_bounds 0x101
#endif
#ifndef OBJECT_SETVAL_enable
#define OBJECT_SETVAL_enable 0x102
#endif
#ifndef OBJECT_GETVAL_enable
#define OBJECT_GETVAL_enable 0x102
#endif
#ifndef OBJECT_SETVAL_bord_color
#define OBJECT_SETVAL_bord_color 0x103
#endif
#ifndef OBJECT_GETVAL_bord_color
#define OBJECT_GETVAL_bord_color 0x103
#endif
#ifndef OBJECT_SETVAL_fore_color
#define OBJECT_SETVAL_fore_color 0x104
#endif
#ifndef OBJECT_GETVAL_fore_color
#define OBJECT_GETVAL_fore_color 0x104
#endif
#ifndef OBJECT_SETVAL_back_color
#define OBJECT_SETVAL_back_color 0x105
#endif
#ifndef OBJECT_GETVAL_back_color
#define OBJECT_GETVAL_back_color 0x105
#endif
#ifndef OBJECT_SETVAL_bord_thickness
#define OBJECT_SETVAL_bord_thickness 0x106
#endif
#ifndef OBJECT_GETVAL_bord_thickness
#define OBJECT_GETVAL_bord_thickness 0x106
#endif
#ifndef OBJECT_SETVAL_bord_spacing
#define OBJECT_SETVAL_bord_spacing 0x107
#endif
#ifndef OBJECT_GETVAL_bord_spacing
#define OBJECT_GETVAL_bord_spacing 0x107
#endif
#ifndef OBJECT_SETVAL_held
#define OBJECT_SETVAL_held 0x108 /* not among the names the program gives its scripts */
#endif
#ifndef OBJECT_GETVAL_held
#define OBJECT_GETVAL_held 0x108 /* not among the names the program gives its scripts */
#endif
#ifndef OBJECT_SETVAL_polypoint
#define OBJECT_SETVAL_polypoint 0x109
#endif
#ifndef OBJECT_GETVAL_polypoint
#define OBJECT_GETVAL_polypoint 0x109
#endif
#ifndef OBJECT_SETVAL_select
#define OBJECT_SETVAL_select 0x10a
#endif
#ifndef OBJECT_GETVAL_select
#define OBJECT_GETVAL_select 0x10a
#endif
#ifndef OBJECT_GETVAL_name
#define OBJECT_GETVAL_name 0x10b
#endif

/* The handle of obj_ObjectDrag that moves the whole object. */
#ifndef OBJECT_HANDLE_MOVE
#define OBJECT_HANDLE_MOVE 9
#endif

/* The keys of ctl_KeyboardRead and of the keyboard's Query beyond the characters. */
#ifndef KEY_F1
#define KEY_F1 0x13b
#endif
#ifndef KEY_F2
#define KEY_F2 0x13c
#endif
#ifndef KEY_F3
#define KEY_F3 0x13d
#endif
#ifndef KEY_up
#define KEY_up 0x148
#endif
#ifndef KEY_left
#define KEY_left 0x14b
#endif
#ifndef KEY_right
#define KEY_right 0x14d
#endif
#ifndef KEY_down
#define KEY_down 0x150
#endif
#ifndef KEY_SHIFT_F1
#define KEY_SHIFT_F1 0x154
#endif
#ifndef KEY_SHIFT_F2
#define KEY_SHIFT_F2 0x155
#endif
#ifndef KEY_SHIFT_F3
#define KEY_SHIFT_F3 0x156
#endif
#ifndef KEY_SHIFT_F4
#define KEY_SHIFT_F4 0x157
#endif
#ifndef KEY_SHIFT_F5
#define KEY_SHIFT_F5 0x158
#endif
#ifndef KEY_SHIFT_F6
#define KEY_SHIFT_F6 0x159
#endif
#ifndef KEY_SHIFT_F10
#define KEY_SHIFT_F10 0x15d
#endif
#ifndef KEY_LEFT_SHIFT
#define KEY_LEFT_SHIFT 0x164
#endif
#ifndef KEY_RIGHT_SHIFT
#define KEY_RIGHT_SHIFT 0x165
#endif
#ifndef KEY_LEFT_ALT
#define KEY_LEFT_ALT 0x166
#endif
#ifndef KEY_RIGHT_ALT
#define KEY_RIGHT_ALT 0x167
#endif

/* The handles of obj_ObjectDrag that these functions use: two corners, and the whole object. */
#ifndef OBJECT_HANDLE_BOTTOM_RIGHT
#define OBJECT_HANDLE_BOTTOM_RIGHT 3
#endif
#ifndef OBJECT_HANDLE_BOTTOM_LEFT
#define OBJECT_HANDLE_BOTTOM_LEFT 4
#endif

/* The values of a text object, and how its lines are justified. */
#ifndef TEXT_SETVAL_alignment
#define TEXT_SETVAL_alignment 5
#endif
#ifndef TEXT_GETVAL_alignment
#define TEXT_GETVAL_alignment 5
#endif
#ifndef TEXT_SETVAL_font
#define TEXT_SETVAL_font 6
#endif
#ifndef JUSTIFY_LEFT
#define JUSTIFY_LEFT 0
#endif
#ifndef JUSTIFY_CENTER
#define JUSTIFY_CENTER 1
#endif
#ifndef JUSTIFY_RIGHT
#define JUSTIFY_RIGHT 2
#endif

/* What obj_ObjectSetAction gives an object to do; any other number takes its action away. */
#ifndef OBJECT_ACTION_LINK
#define OBJECT_ACTION_LINK 1
#endif
#ifndef OBJECT_ACTION_CODE
#define OBJECT_ACTION_CODE 2
#endif

/* Where obj_ObjectSetLayer moves an object. */
#ifndef LAYER_FRONT
#define LAYER_FRONT 0
#endif
#ifndef LAYER_BACK
#define LAYER_BACK 1
#endif
#ifndef LAYER_UP
#define LAYER_UP 2
#endif
#ifndef LAYER_DOWN
#define LAYER_DOWN 3
#endif

/* The voice id meant for the rollover sounds. sou_SoundPlay does not use it, so that stopping it
   does not stop the rollover sound before. */
#ifndef ROLLOVER_VOICE
#define ROLLOVER_VOICE 1000
#endif

/* Frames of the cursor file, as the Text Properties form names its Pointer choices: "0: Standard",
   "1: Select", "3: Custom 1". */
#ifndef CURSOR_NORMAL
#define CURSOR_NORMAL 0
#endif
#ifndef CURSOR_SELECT
#define CURSOR_SELECT 1
#endif
#ifndef CURSOR_CUSTOM1
#define CURSOR_CUSTOM1 3
#endif

/* The border style, three bits of swe_object.flags */
#ifndef OBJECT_BORDER_MASK
#define OBJECT_BORDER_MASK 0xe00
#endif
#ifndef OBJECT_BORDER_RAISED
#define OBJECT_BORDER_RAISED 0x200
#endif
#ifndef OBJECT_BORDER_SUNKEN
#define OBJECT_BORDER_SUNKEN 0x400
#endif
#ifndef OBJECT_BORDER_BUTTON
#define OBJECT_BORDER_BUTTON 0x600
#endif
#ifndef OBJECT_BORDER_HILITE
#define OBJECT_BORDER_HILITE 0x800
#endif

/* What of an object a drag moves: a corner of its rectangle, one of the four hitpoly points
   (OBJECT_HANDLE_HITPOLY and the three after it), all of it, or the whole hitpoly */
#ifndef OBJECT_HANDLE_TOP_LEFT
#define OBJECT_HANDLE_TOP_LEFT 1
#endif
#ifndef OBJECT_HANDLE_TOP_RIGHT
#define OBJECT_HANDLE_TOP_RIGHT 2
#endif
#ifndef OBJECT_HANDLE_HITPOLY
#define OBJECT_HANDLE_HITPOLY 5
#endif
#ifndef OBJECT_HANDLE_MOVE_HITPOLY
#define OBJECT_HANDLE_MOVE_HITPOLY 10
#endif

/* The flags of the text service's draw and printf */
#ifndef TEXT_ALIGN_RIGHT
#define TEXT_ALIGN_RIGHT 0x2
#endif
#ifndef TEXT_WORD_WRAP
#define TEXT_WORD_WRAP 0x4
#endif
#ifndef TEXT_FILL_BACKGROUND
#define TEXT_FILL_BACKGROUND 0x10
#endif

#ifndef OBJECT_LABEL_COLOR
#define OBJECT_LABEL_COLOR 0xff0000ff
#endif

/* Keeps the LecShare service table and the config string, and registers the module's interface. Returns 0. */
int __cdecl obj_ObjectRegister(LecShare_ServiceTable *lecshare, char *config)
{
    obj_LecShare = lecshare;
    obj_ModuleConfig = config;
    lecshare->Register("LECMODULE=swe_object", &obj_LecModuleInterface);
    return 0;
}

/* Takes the module's interface out of the LecShare registry again. */
void __cdecl obj_ObjectUnregister(void)
{
    obj_LecShare->Unregister("LECMODULE=swe_object");
}

/* The module's Startup slot: subscribes to the object types and returns that function's result. */
int __cdecl obj_ObjectStartup(void)
{
    return obj_ObjectSubscribeTypes();
}

/* The module's Shutdown slot: frees the objects and unsubscribes from their types. */
void __cdecl obj_ObjectShutdown(void)
{
    obj_ObjectUnsubscribeTypes();
}

/* Empties the object list and fills the type tables from the registry's SCROBJECT entries: each type's services,
   its name, its file tag and its key in the "choose an object type" dialog.
   Returns 0, -1 when an entry cannot be read, or -2 when a subscription fails. */
int __cdecl obj_ObjectSubscribeTypes(void)
{
    int i;
    char *entry;
    int num_entries;

    obj_NumObjects = 0;
    list_init(&obj_ObjectList);
    obj_NumObjectTypes = 0;
    num_entries = fett_lecshare->GetNumEntries("SCROBJECT");
    /* note: nothing checks num_entries against the 20 entries of the tables */
    for (i = 0; i < num_entries; i++) {
        entry = fett_lecshare->GetEntry("SCROBJECT", i);
        if (entry == NULL) {
            native_printf("%s line %d: GetEntry Error.", "D:\\Scoundrel\\Code\\Fett\\source\\Object.c", 199);
            return -1;
        }
        obj_ObjectTypes[obj_NumObjectTypes].services = fett_lecshare->Subscribe("SCROBJECT", entry);
        if (obj_ObjectTypes[obj_NumObjectTypes].services == NULL) {
            native_printf("%s line %d: GetEntry Error.", "D:\\Scoundrel\\Code\\Fett\\source\\Object.c", 207);
            return -2;
        }
        obj_ObjectTypes[obj_NumObjectTypes].name = obj_ObjectTypes[obj_NumObjectTypes].services->Describe(DESCRIBE_NAME);
        obj_ObjectTypes[obj_NumObjectTypes].tag = obj_ObjectTypes[obj_NumObjectTypes].services->Describe(DESCRIBE_TAG);
        obj_ObjectTypeKeys[obj_NumObjectTypes] = *obj_ObjectTypes[obj_NumObjectTypes].services->Describe(DESCRIBE_KEY);
        obj_ObjectTypeNames[obj_NumObjectTypes] = obj_ObjectTypes[obj_NumObjectTypes].name;
        obj_NumObjectTypes++;
    }
    return 0;
}

/* Frees every screen object, then unsubscribes from every type obj_ObjectSubscribeTypes subscribed to. */
void __cdecl obj_ObjectUnsubscribeTypes(void)
{
    int i;

    obj_ObjectFreeAll();
    for (i = 0; i < obj_NumObjectTypes; i++) {
        fett_lecshare->Unsubscribe(obj_ObjectTypes[i].services);
    }
}

/* Frees every screen object, from the last in the list to the first. */
void __cdecl obj_ObjectFreeAll(void)
{
    while (obj_ObjectList.tail.prev != &obj_ObjectList.head) {
        obj_ObjectFree(obj_ObjectList.tail.prev);
    }
    obj_NumObjects = 0;
}

/* Asks for an object type and makes an object of it, which becomes the only selected one and the highlighted one.
   Returns the object, or NULL when no type was chosen or the object could not be made. */
swe_object * __cdecl obj_ObjectCreate(void)
{
    swe_object *object;
    int type;

    type = app_gui->dialog.get_choice(NULL, "^f02Choose an object type", obj_NumObjectTypes, obj_ObjectTypeNames,
                                      obj_ObjectTypeKeys);
    if (type >= 0) {
        object = obj_ObjectAlloc(obj_ObjectTypes[type].services->Describe(DESCRIBE_OBJECT_NAME), type);
        if (object != NULL) {
            obj_ObjectDeselectOthers(object, NULL, 0, 1);
            object->flags |= OBJECT_FLAG_SELECTED;
            obj_ObjectSetHilite(object);
            return object;
        }
    }
    return NULL;
}

/* Makes an object the highlighted one, or none for NULL, and gives its name (NULL for none) to the game's
   explanation line, except while obj_ObjectLoadList is loading. */
void __cdecl obj_ObjectSetHilite(swe_object *object)
{
    obj_HiliteObject = object;
    if (obj_Loading == 0) {
        app_game->UpdateExplanationLine(object != NULL ? object->name : NULL);
    }
}

/* Makes an object of a type (an index into obj_ObjectTypes) at the end of the list, with a copy of the name, a
   100 by 100 rectangle and hitpoly at the origin, and default colors. The name is not checked against the
   40 bytes the object has for it. Returns NULL for an invalid type or when the type's Alloc fails. */
swe_object * __cdecl obj_ObjectAlloc(char *name, int type)
{
    swe_object *object;

    if (type < 0 || type >= obj_NumObjectTypes) {
        native_printf("%s line %d: Invalid Object Type.", "D:\\Scoundrel\\Code\\Fett\\source\\Object.c", 287);
        return NULL;
    }
    if (obj_ObjectTypes[type].services->Alloc((void **)&object) == 0) {
        object->services = obj_ObjectTypes[type].services;
        list_insert(object, &obj_ObjectList, 0);
        strcpy(object->name, name);
        object->type = type;
        object->rect.x = 0;
        object->rect.y = 0;
        object->rect.width = 100;
        object->rect.height = 100;
        object->hitpoly[0] = 0;
        object->hitpoly[1] = 0;
        object->hitpoly[2] = 100;
        object->hitpoly[3] = 0;
        object->hitpoly[4] = 100;
        object->hitpoly[5] = 100;
        object->hitpoly[6] = 0;
        object->hitpoly[7] = 100;
        object->border_color = 0xffffffff;
        object->foreground_color = 0xffffffff;
        object->background_color = 0;
        obj_NumObjects++;
        return object;
    }
    return NULL;
}

/* Frees a screen object and its code, takes it out of the list, and forgets it as the current and the highlighted
   object. NULL is only reported. */
void __cdecl obj_ObjectFree(swe_object *object)
{
    if (object == NULL) {
        native_printf("%s line %d: Free Null pointer.", "D:\\Scoundrel\\Code\\Fett\\source\\Object.c", 346);
        return;
    }
    if (object == obj_CurrentObject) {
        obj_CurrentObject = NULL;
    }
    if (object == obj_HiliteObject) {
        obj_HiliteObject = NULL;
    }
    if (object->code != 0) {
        app_script->code_free(object->code);
    }
    list_remove(object);
    object->services->Free((void **)&object);
    obj_NumObjects--;
}

/* Runs an object's Activate service and, when that returns 0, the object's own action: its link, which sets the
   view (returns -1), or else its code, for which it becomes the current object (returns -2).
   Returns 0 when neither was done, also when the service itself handled the activation. */
int __cdecl obj_ObjectActivate(swe_object *object, int x, int y, int buttons, int old_buttons, int p6)
{
    if (object->services->Activate(object, x, y, buttons + old_buttons) == 0) {
        if ((object->flags & OBJECT_FLAG_LINK) != 0) {
            ViewSet(object->link_dir, object->link_file, 0);
            return -1;
        }
        if ((object->flags & OBJECT_FLAG_RUN_CODE) != 0 && object->code != 0) {
            obj_CurrentObject = object;
            app_script->code_run(object->code, 0);
            return -2;
        }
    }
    return 0;
}

/* Sets one property of a screen object from up to four values, then hands the same call to the object's SetVal
   service, whatever the property, and returns its result. A NULL object is reported, with what the last
   obj_ObjectFind left in obj_LastFindName, and gives 0. With prop and all four values -1 it only stores object in
   obj_ReportUnfound: while that is not NULL, obj_ObjectFind reports each name it does not find. */
int __cdecl obj_ObjectSetVal(swe_object *object, int prop, int p3, int p4, int p5, int p6)
{
    int old_flags;

    if (prop == -1 && p3 == -1 && p4 == -1 && p5 == -1 && p6 == -1) {
        obj_ReportUnfound = object;
        return 0;
    }
    if (object == NULL) {
        native_printf("%s line %d: Passed Null pointer: obj_ObjectSetVal(%s,%d,%d,%d,%d,%d).",
                      "D:\\Scoundrel\\Code\\Fett\\source\\Object.c", 414, obj_LastFindName, prop, p3, p4, p5, p6);
        return 0;
    }
    switch (prop) {
    case OBJECT_SETVAL_select: /* p3: 0 deselects, 1 selects, more selects it alone; p4: pressed */
        old_flags = object->flags;
        if (p3 > 1) {
            obj_ObjectDeselectOthers(object, NULL, 0, 0);
        }
        if (p3 != 0) {
            object->flags |= OBJECT_FLAG_SELECTED;
        } else {
            object->flags &= ~OBJECT_FLAG_SELECTED;
        }
        if (p4 != 0) {
            object->flags |= OBJECT_FLAG_PRESSED;
        } else {
            object->flags &= ~OBJECT_FLAG_PRESSED;
        }
        if (old_flags != object->flags) {
            object->drawn = 0;
            if (p3 != 0) {
                obj_ObjectSetHilite(object);
            }
        }
        break;
    case OBJECT_SETVAL_enable: /* p3: visible; p4: takes no input */
        old_flags = object->flags;
        if (p3 != 0) {
            object->flags &= ~OBJECT_FLAG_HIDDEN;
        } else {
            object->flags |= OBJECT_FLAG_HIDDEN;
        }
        if (p4 != 0) {
            object->flags |= OBJECT_FLAG_NO_INPUT;
        } else {
            object->flags &= ~OBJECT_FLAG_NO_INPUT;
        }
        if (old_flags != object->flags) {
            object->drawn = 0;
        }
        obj_MouseValid = 0;
        break;
    case OBJECT_SETVAL_held:
        if (p3 != 0) {
            object->flags |= OBJECT_FLAG_HELD;
        } else {
            object->flags &= ~OBJECT_FLAG_HELD;
        }
        object->drawn = 0;
        break;
    case OBJECT_SETVAL_bord_thickness:
        object->border_thickness = p3;
        object->drawn = 0;
        break;
    case OBJECT_SETVAL_bord_spacing:
        object->border_spacing = p3;
        object->drawn = 0;
        break;
    case OBJECT_SETVAL_bord_color:
        object->border_color = p3;
        object->drawn = 0;
        break;
    case OBJECT_SETVAL_back_color:
        object->background_color = p3;
        object->drawn = 0;
        break;
    case OBJECT_SETVAL_fore_color:
        object->foreground_color = p3;
        object->drawn = 0;
        break;
    case OBJECT_SETVAL_polypoint: /* p3: the point; p4, p5: its x and y */
        if (p3 >= 0 && p3 < 4) {
            object->hitpoly[p3 * 2] = p4;
            object->hitpoly[p3 * 2 + 1] = p5;
        }
        break;
    case OBJECT_SETVAL_bounds:
        object->drawn = 0;
        object->rect.x = p3;
        object->rect.y = p4;
        object->rect.width = p5;
        object->rect.height = p6;
        break;
    }
    return object->services->SetVal(object, prop, p3, p4, p5, p6);
}

/* Reads one property of a screen object through up to four pointers, each of which may be NULL, and returns 0; a
   property not handled here goes to the object's GetVal service, whose result is returned. For
   OBJECT_GETVAL_polypoint dst is not a pointer but the point's number, and p4 and p5 take its x and y.
   A NULL object is reported, with what the last obj_ObjectFind left in obj_LastFindName, and gives 0. */
int __cdecl obj_ObjectGetVal(swe_object *object, int prop, void *dst, void *p4, void *p5, void *p6)
{
    if (object == NULL) {
        native_printf("%s line %d: Passed Null pointer: obj_ObjectGetVal(%s,%d,%d,%d,%d,%d).",
                      "D:\\Scoundrel\\Code\\Fett\\source\\Object.c", 520, obj_LastFindName, prop, dst, p4, p5, p6);
        return 0;
    }
    switch (prop) {
    case OBJECT_GETVAL_name:
        if (dst != NULL) {
            strcpy(dst, object->name);
        }
        break;
    case OBJECT_GETVAL_select: /* the flags' own bits, not 0 and 1 */
        if (dst != NULL) {
            *(uint *)dst = object->flags & OBJECT_FLAG_SELECTED;
        }
        if (p4 != NULL) {
            *(uint *)p4 = object->flags & OBJECT_FLAG_PRESSED;
        }
        break;
    case OBJECT_GETVAL_enable:
        if (dst != NULL) {
            *(int *)dst = (object->flags & OBJECT_FLAG_HIDDEN) == 0;
        }
        if (p4 != NULL) {
            *(int *)p4 = (object->flags & OBJECT_FLAG_NO_INPUT) != 0;
        }
        break;
    case OBJECT_GETVAL_held:
        /* note: gives 1 for an object that is not held, the reverse of what obj_ObjectSetVal takes */
        if (dst != NULL) {
            *(int *)dst = (object->flags & OBJECT_FLAG_HELD) == 0;
        }
        break;
    case OBJECT_GETVAL_bounds:
        if (dst != NULL) {
            *(int *)dst = object->rect.x;
        }
        if (p4 != NULL) {
            *(int *)p4 = object->rect.y;
        }
        if (p5 != NULL) {
            *(int *)p5 = object->rect.width;
        }
        if (p6 != NULL) {
            *(int *)p6 = object->rect.height;
        }
        break;
    case OBJECT_GETVAL_bord_thickness:
        if (dst != NULL) {
            *(int *)dst = object->border_thickness;
        }
        break;
    case OBJECT_GETVAL_bord_spacing:
        if (dst != NULL) {
            *(int *)dst = object->border_spacing;
        }
        break;
    case OBJECT_GETVAL_bord_color:
        if (dst != NULL) {
            *(uint *)dst = object->border_color;
        }
        break;
    case OBJECT_GETVAL_back_color:
        if (dst != NULL) {
            *(uint *)dst = object->background_color;
        }
        break;
    case OBJECT_GETVAL_fore_color:
        if (dst != NULL) {
            *(uint *)dst = object->foreground_color;
        }
        break;
    case OBJECT_GETVAL_polypoint:
        if ((int)dst >= 0 && (int)dst < 4) {
            if (p4 != NULL) {
                *(int *)p4 = object->hitpoly[(int)dst * 2];
            }
            if (p5 != NULL) {
                *(int *)p5 = object->hitpoly[(int)dst * 2 + 1];
            }
        }
        break;
    default:
        return object->services->GetVal(object, prop, dst, p4, p5, p6);
    }
    return 0;
}

/* Reads the objects of an OBJLIST block, whose first line is the next one of the file, in the form
   obj_ObjectSaveList writes, and adds them to the list; symtab is the symbol table under which their code gets its
   own. With append set each is marked as appended, which keeps it from being saved. Returns the last object, NULL
   where that one could not be allocated, or NULL at once when the first object's type is not known. */
swe_object * __cdecl obj_ObjectLoadList(void *file, int symtab, int append)
{
    scrobject_services *services;
    int num_objects;
    char tag[80];
    swe_object *object;
    int type;
    int i;
    int j;
    char name[80];
    swe_object *new_object;
    char line[80];

    services = NULL;
    obj_Loading = 1;
    app_file->gets(file, line, 79);
    sscanf(str_SkipTokens(line, 1), "%d", &num_objects);
    for (i = 0; i < num_objects; i++) {
        app_file->gets(file, line, 79);
        str_CopyLine(name, str_SkipTokens(line, 1));

        /* The type's number in the file holds only while the types are registered in the same order: the tag decides.
           note: the number is used as an index before anything checks it */
        app_file->gets(file, line, 79);
        sscanf(line, "%s %d", tag, &type);
        if (strcmp(tag, obj_ObjectTypes[type].tag) == 0) {
            services = obj_ObjectTypes[type].services;
        } else {
            for (j = 0; j < obj_NumObjectTypes; j++) {
                if (strcmp(tag, obj_ObjectTypes[j].tag) == 0) {
                    type = j;
                    services = obj_ObjectTypes[type].services;
                    break;
                }
            }
        }
        /* note: services still holds the previous object's, so only an unknown type of the first object is found
           here; and this way out leaves obj_Loading set */
        if (services == NULL) {
            native_printf("%s line %d: Unknown screen object.", "D:\\Scoundrel\\Code\\Fett\\source\\Object.c", 638);
            return NULL;
        }

        object = obj_ObjectAlloc(name, type);
        if (object != NULL) {
            new_object = object;
            app_file->gets(file, line, 79);
            sscanf(line, "%d %d %d %d", &new_object->rect.x, &new_object->rect.y, &new_object->rect.width,
                   &new_object->rect.height);
            app_file->gets(file, line, 79);
            sscanf(line, "%d %d %d %d %d %d %d %d", &new_object->hitpoly[0], &new_object->hitpoly[1],
                   &new_object->hitpoly[2], &new_object->hitpoly[3], &new_object->hitpoly[4], &new_object->hitpoly[5],
                   &new_object->hitpoly[6], &new_object->hitpoly[7]);
            app_file->gets(file, line, 79);
            sscanf(line, "%d %ld %d %d %d", &new_object->pointer, &new_object->flags, &new_object->activate_sound,
                   &new_object->rollover_sound, &new_object->unrollover_sound);
            app_file->gets(file, line, 79);
            sscanf(line, "%d %d %lx", &new_object->border_thickness, &new_object->border_spacing,
                   &new_object->border_color);
            app_file->gets(file, line, 79);
            sscanf(line, "%lx %lx", &new_object->foreground_color, &new_object->background_color);
            app_file->gets(file, line, 79);
            sscanf(line, "%ld %ld %ld %ld", &new_object->anim_start, &new_object->anim_duration, &new_object->ease_out,
                   &new_object->ease_in);
            app_file->gets(file, line, 79);
            str_CopyLine(new_object->slave, line);
            app_file->gets(file, line, 79);
            str_CopyLine(new_object->link_dir, str_SkipTokens(line, 0));
            app_file->gets(file, line, 79);
            str_CopyLine(new_object->link_file, str_SkipTokens(line, 0));
            new_object->symtab = symtab;
            new_object->code = app_script->code_load(file, symtab);
            new_object->services->Load(file, new_object);
            if (append != 0) {
                new_object->flags |= OBJECT_FLAG_APPENDED;
            }
        } else {
            native_printf("%s line %d: Error allocating object block", "D:\\Scoundrel\\Code\\Fett\\source\\Object.c",
                          699);
        }
    }
    obj_Loading = 0;
    return object; /* note: not set when the block has no objects */
}

/* Writes an OBJLIST block: the number of objects, then each object's common members, on lines indented by indent
   tabs or more, its code and what its type's Save service writes, which indent their lines their own way. With all 0
   only the selected objects are written; those flagged as not to be saved or as appended never are. */
void __cdecl obj_ObjectSaveList(void *file, int indent, int all)
{
    swe_object *object;
    int i;
    char indent_text[80];
    int count;
    list_node *node;

    indent_text[0] = '\0';
    for (i = 0; i < indent; i++) {
        strcat(indent_text, "\t");
    }

    count = 0;
    for (node = obj_ObjectList.head.next; node != &obj_ObjectList.tail; node = node->next) {
        object = (swe_object *)node; /* an object starts with its list node */
        if ((all != 0 || (object->flags & OBJECT_FLAG_SELECTED) != 0)
            && (object->flags & (OBJECT_FLAG_APPENDED | OBJECT_FLAG_NO_SAVE)) == 0) {
            count++;
        }
    }
    app_file->printf(file, "%sOBJLIST %d\n", indent_text, count);

    for (node = obj_ObjectList.head.next; node != &obj_ObjectList.tail; node = node->next) {
        object = (swe_object *)node;
        if (all == 0 && (object->flags & OBJECT_FLAG_SELECTED) == 0) {
            continue;
        }
        if ((object->flags & (OBJECT_FLAG_APPENDED | OBJECT_FLAG_NO_SAVE)) != 0) {
            continue;
        }
        app_file->printf(file, "%s\tOBJECT %s\n", indent_text, object->name);
        app_file->printf(file, "%s\t\t%s  %d\n", indent_text, obj_ObjectTypes[object->type].tag, object->type);
        app_file->printf(file, "%s\t\t%d %d %d %d\n", indent_text, object->rect.x, object->rect.y, object->rect.width,
                         object->rect.height);
        app_file->printf(file, "%s\t\t%d %d %d %d %d %d %d %d\n", indent_text, object->hitpoly[0], object->hitpoly[1],
                         object->hitpoly[2], object->hitpoly[3], object->hitpoly[4], object->hitpoly[5],
                         object->hitpoly[6], object->hitpoly[7]);
        app_file->printf(file, "%s\t\t%d %ld %d %d %d\n", indent_text, object->pointer, object->flags,
                         object->activate_sound, object->rollover_sound, object->unrollover_sound);
        app_file->printf(file, "%s\t\t%d %d %lx\n", indent_text, object->border_thickness, object->border_spacing,
                         object->border_color);
        app_file->printf(file, "%s\t\t%lx %lx\n", indent_text, object->foreground_color, object->background_color);
        app_file->printf(file, "%s\t\t%ld %ld %ld %ld\n", indent_text, object->anim_start, object->anim_duration,
                         object->ease_out, object->ease_in);
        app_file->printf(file, "%s\t\t%s\n", indent_text, object->slave);
        app_file->printf(file, "%s\t\t%s\n", indent_text, object->link_dir);
        app_file->printf(file, "%s\t\t%s\n", indent_text, object->link_file);
        app_script->code_save(file, object->code, indent + 2);
        object->services->Save(file, object, indent + 2);
    }
}

/* Counts the screen objects by walking the list. */
int __cdecl obj_ObjectCount(void)
{
    list_node *node;
    int count;

    count = 0;
    for (node = obj_ObjectList.tail.prev; node != &obj_ObjectList.head; node = node->prev) {
        count++;
    }
    return count;
}

/* Hides every selected object, which then takes no input either, and animates it once. */
void __cdecl obj_ObjectHideSelected(void)
{
    swe_object *object;
    list_node *node;

    for (node = obj_ObjectList.tail.prev; node != &obj_ObjectList.head; node = node->prev) {
        object = (swe_object *)node;
        if ((object->flags & OBJECT_FLAG_SELECTED) != 0) {
            object->flags |= OBJECT_FLAG_HIDDEN;
            object->flags |= OBJECT_FLAG_NO_INPUT;
            obj_ObjectAnimate(object, 0, 1, 1);
        }
    }
}

/* Asks for a horizontal and a vertical shift and moves every selected object by them, as a drag of the whole object
   on a 640 by 480 screen, whose edges do not stop it. Nothing happens when the dialog is cancelled. */
void __cdecl obj_ObjectMoveSelected(void)
{
    swe_object *object;
    int vertical_shift;
    int horizontal_shift;
    list_node *node;

    horizontal_shift = 0;
    vertical_shift = 0;
    if (app_gui->dialog.get_values(NULL, "Move selected objects", 2, "Horizontal Shift", &horizontal_shift, -640, 640,
                                   "Vertical Shift", &vertical_shift, -480, 480) == 0) {
        for (node = obj_ObjectList.tail.prev; node != &obj_ObjectList.head; node = node->prev) {
            object = (swe_object *)node;
            if ((object->flags & OBJECT_FLAG_SELECTED) != 0) {
                obj_ObjectDrag(object, OBJECT_HANDLE_MOVE, 0, 0, 640, 480, 1);
                swe_DirtyRectClear();
                obj_ObjectAnimate(object, 0, 1, 1);
                obj_ObjectDrag(object, OBJECT_HANDLE_MOVE, horizontal_shift, vertical_shift, 640, 480, 0);
                obj_ObjectAnimate(object, 0, 1, 1);
                object->services->Update(object, 1);
                object->drawn = 0;
            }
        }
    }
}

/* Holds every selected object that is not held and releases every one that is. mode is not read. */
void __cdecl obj_ObjectHold(int mode)
{
    swe_object *object;
    list_node *node;

    for (node = obj_ObjectList.tail.prev; node != &obj_ObjectList.head; node = node->prev) {
        object = (swe_object *)node;
        if ((object->flags & OBJECT_FLAG_SELECTED) != 0) {
            object->flags ^= OBJECT_FLAG_HELD;
            object->drawn = 0;
        }
    }
}

/* Makes every object visible; whether it takes input stays as it was. */
void __cdecl obj_ObjectShowAll(void)
{
    swe_object *object;
    list_node *node;

    for (node = obj_ObjectList.tail.prev; node != &obj_ObjectList.head; node = node->prev) {
        object = (swe_object *)node;
        object->flags &= ~OBJECT_FLAG_HIDDEN;
        object->drawn = 0;
    }
}

/* Makes every selected object visible; whether it takes input stays as it was. */
void __cdecl obj_ObjectShowSelected(void)
{
    swe_object *object;
    list_node *node;

    for (node = obj_ObjectList.tail.prev; node != &obj_ObjectList.head; node = node->prev) {
        object = (swe_object *)node;
        if ((object->flags & OBJECT_FLAG_SELECTED) != 0) {
            object->flags &= ~OBJECT_FLAG_HIDDEN;
            object->drawn = 0;
        }
    }
}

/* Gives the objects one frame of mouse and keyboard input. A text link under the pointer comes
   first: a click on it outside editing mode goes to its object's view, runs its object's code, or
   compiles and runs the link's own text. Otherwise the front-most visible object under the pointer
   (outside editing mode one that takes input) is searched for, but only when the mouse changed, the
   last search is more than a second old or later than time, or obj_MouseValid is clear. Outside
   editing mode the object found is selected, alone but for its slave, and activated by the button's
   press or release. In editing mode a click selects it the same way, with shift adds it to the
   selection and with alt takes it out; unless that changed whether it is selected, the visible
   selected objects are dragged with the mouse or edited from the keyboard.
   *deselect says whether, outside editing mode, the objects the search passes over lose their
   selection on the way, and stands for its result when there is none. It is set when the search
   found an object, unless activating that object did something. */
void __cdecl obj_ObjectHandleInput(bitmap *bitmap, bitmap_clip_rect *rect, int x, int y, uint buttons,
                                   uint old_buttons, int time, int edit, int *deselect)
{
    swe_object *obj;
    swe_object *target;
    swe_object *slave;
    char *link_text;
    int link_code;
    int inside;
    int changed;
    int hit;
    int handle;
    int start_x, start_y;
    int pointer_x, pointer_y;

    slave = NULL;
    hit = *deselect;
    changed = 0;

    link_text = swe_LinkFindAtXY(x, y, &target);
    if (link_text != NULL) {
        wor_CursorSet(CURSOR_SELECT);
        if (buttons != 0 && old_buttons == 0 && edit == 0) {
            if (target != NULL && strcmp(link_text, "~CODE") == 0) {
                obj_CurrentObject = target;
                if (target->code != 0) {
                    app_script->code_run(target->code, 0);
                } else {
                    ViewSet(target->link_dir, target->link_file, 0);
                }
            } else if (target != NULL && strcmp(link_text, "~LINK") == 0) {
                ViewSet(target->link_dir, target->link_file, 0);
            } else {
                link_code = app_script->code_create(link_text, 0, "Link Code",
                                                    strlen(link_text) + 1, 1);
                if (link_code != 0) {
                    obj_CurrentObject = target;
                    app_script->code_run(link_code, 0);
                }
            }
        }
        return;
    }

    if (x != obj_LastMouseX || y != obj_LastMouseY || buttons != old_buttons ||
        time < obj_LastMouseTime || time > obj_LastMouseTime + 1000 || obj_MouseValid == 0) {
        obj_MouseValid = 1;
        hit = 0;
        for (obj = obj_ObjectList.tail.prev; obj != (swe_object *)&obj_ObjectList.head;
             obj = obj->prev) {
            target = obj;
            inside = obj_ObjectHitTest(target, x, y, edit, target->flags & OBJECT_FLAG_HITPOLY,
                                      edit);
            if ((target->flags & OBJECT_FLAG_HIDDEN) == 0 &&
                (edit != 0 || (target->flags & OBJECT_FLAG_NO_INPUT) == 0) && inside != 0) {
                hit = 1;
                if (target->pointer != CURSOR_NORMAL && buttons != 0) {
                    wor_CursorSet(CURSOR_CUSTOM1);
                } else {
                    wor_CursorSet(target->pointer);
                }

                if (edit == 0 || (buttons != 0 && old_buttons == 0)) {
                    if (edit == 0 || (app_keyboard->Query(KEY_LEFT_SHIFT) == 0 &&
                                      app_keyboard->Query(KEY_RIGHT_SHIFT) == 0 &&
                                      app_keyboard->Query(KEY_LEFT_ALT) == 0 &&
                                      app_keyboard->Query(KEY_RIGHT_ALT) == 0)) {
                        /* it becomes the only one selected, with its slave */
                        if ((target->flags & OBJECT_FLAG_SELECTED) == 0) {
                            changed = 1;
                        }
                        if (target->slave[0] != '\0') {
                            slave = obj_ObjectFind(target->slave);
                        } else {
                            slave = NULL;
                        }
                        obj_ObjectDeselectOthers(target, slave, time, edit);
                        if (changed != 0 && target->rollover_sound != 0) {
                            sou_SoundStop(ROLLOVER_VOICE);
                            sou_SoundPlay(target->rollover_sound, 110, 0, 0, ROLLOVER_VOICE);
                        }
                        if (edit != 0) {
                            swe_DirtyRectMerge(&target->rect);
                            obj_ObjectDrawAll(bitmap, rect, time, edit);
                        }
                        target->flags |= OBJECT_FLAG_SELECTED;
                        obj_ObjectSetHilite(target);
                        if (slave != NULL) {
                            if (changed != 0 && (slave->flags & OBJECT_FLAG_SELECTED) == 0 &&
                                slave->rollover_sound != 0) {
                                sou_SoundStop(ROLLOVER_VOICE);
                                sou_SoundPlay(slave->rollover_sound, 110, 0, 0, ROLLOVER_VOICE);
                            }
                            slave->flags |= OBJECT_FLAG_SELECTED;
                        }
                    } else if (app_keyboard->Query(KEY_LEFT_SHIFT) != 0 ||
                               app_keyboard->Query(KEY_RIGHT_SHIFT) != 0) {
                        /* shift adds it to the selection */
                        if ((target->flags & OBJECT_FLAG_SELECTED) == 0) {
                            changed = 1;
                        }
                        target->flags |= OBJECT_FLAG_SELECTED;
                    } else {
                        /* alt takes it out of the selection */
                        if ((target->flags & OBJECT_FLAG_SELECTED) != 0) {
                            changed = 1;
                        }
                        target->flags &= ~OBJECT_FLAG_SELECTED;
                        if (obj_HiliteObject == target) {
                            obj_ObjectSetHilite(NULL);
                        }
                    }
                    if (edit != 0) {
                        target->drawn = 0;
                    }
                }

                if (edit == 0) {
                    if (buttons != 0) {
                        target->flags |= OBJECT_FLAG_PRESSED;
                    } else {
                        target->flags &= ~OBJECT_FLAG_PRESSED;
                    }
                    if (((target->flags & OBJECT_FLAG_ACTIVATE_ON_PRESS) != 0 && buttons != 0 &&
                         old_buttons == 0) ||
                        ((target->flags & OBJECT_FLAG_ACTIVATE_ON_PRESS) == 0 && buttons == 0 &&
                         old_buttons != 0)) {
                        if (obj_ObjectActivate(target, x, y, buttons, old_buttons, 0) != 0) {
                            return;
                        }
                    }
                }
                break;
            }

            if (edit == 0 && target != slave && *deselect != 0) {
                target->flags &= ~OBJECT_FLAG_SELECTED;
                if (obj_HiliteObject == target) {
                    obj_ObjectSetHilite(NULL);
                }
            }
        }
        obj_LastMouseTime = time;
        obj_LastMouseX = x;
        obj_LastMouseY = y;
    }

    if (edit != 0 && changed == 0) {
        for (obj = obj_ObjectList.tail.prev; obj != (swe_object *)&obj_ObjectList.head;
             obj = obj->prev) {
            target = obj;
            if ((target->flags & OBJECT_FLAG_SELECTED) == 0 ||
                (target->flags & OBJECT_FLAG_HIDDEN) != 0) {
                continue;
            }

            if (buttons != 0 && old_buttons == 0 && (obj->flags & OBJECT_FLAG_HELD) == 0) {
                /* drag it until the buttons are let go */
                handle = obj_ObjectFindHandle(target, x, y);
                if (handle != 0) {
                    app_mouse->Read(&start_x, &start_y, &buttons, 0);
                    obj_ObjectDrag(target, handle, start_x, start_y, bitmap->width, bitmap->height,
                                   1);
                    do {
                        app_mouse->Read(&pointer_x, &pointer_y, &buttons, 0);
                        swe_DirtyRectClear();
                        obj_ObjectAnimate(target, time, 1, 1);
                        obj_ObjectDrag(target, handle, pointer_x, pointer_y, bitmap->width,
                                       bitmap->height, 0);
                        obj_ObjectAnimate(target, time, 1, 1);
                        obj_ObjectDrawAll(bitmap, rect, time, edit);
                        app_video->Blit(bitmap, 0, 0, rect);
                    } while (buttons != 0);
                    target->services->Update(target, 1);
                }
            } else {
                int shift;
                int alt;
                int dx, dy;
                int key;
                int key_handle;
                int mirror_handle;
                int justify;

                shift = app_keyboard->Query(KEY_LEFT_SHIFT) != 0 ||
                        app_keyboard->Query(KEY_RIGHT_SHIFT) != 0;
                alt = app_keyboard->Query(KEY_LEFT_ALT) != 0 ||
                      app_keyboard->Query(KEY_RIGHT_ALT) != 0;
                dx = 0;
                dy = 0;
                /* the arrows move the object, or with shift its bottom right corner */
                key_handle = shift != 0 ? OBJECT_HANDLE_BOTTOM_RIGHT : OBJECT_HANDLE_MOVE;
                mirror_handle = -1;

                key = ctl_KeyboardRead();
                switch (key) {
                case 'H':
                    target->flags ^= OBJECT_FLAG_NO_INPUT;
                    target->drawn = 0;
                    break;

                case '0':
                    target->activate_sound = 0;
                    break;
                case '1':
                    target->activate_sound = 1;
                    break;
                case '2':
                    target->activate_sound = 2;
                    break;
                case '3':
                    target->activate_sound = 3;
                    break;
                case '4':
                    target->activate_sound = 4;
                    break;
                case '5':
                    target->activate_sound = 5;
                    break;
                case '6':
                    target->activate_sound = 6;
                    break;
                case '7':
                    target->activate_sound = 7;
                    break;
                case '8':
                    target->activate_sound = 8;
                    break;
                case '9':
                    target->activate_sound = 9;
                    break;

                case KEY_F1:
                    target->pointer = CURSOR_NORMAL;
                    break;
                case KEY_F2:
                    target->pointer = CURSOR_SELECT;
                    break;
                case KEY_F3:
                    target->pointer = CURSOR_CUSTOM1;
                    break;

                case 'L':
                    if (strcmp("TEXT", target->services->Describe(DESCRIBE_TAG)) == 0) {
                        obj_ObjectSetVal(target, TEXT_SETVAL_alignment, JUSTIFY_LEFT, 0, 0, 0);
                    }
                    break;
                case 'R':
                    if (strcmp("TEXT", target->services->Describe(DESCRIBE_TAG)) == 0) {
                        obj_ObjectSetVal(target, TEXT_SETVAL_alignment, JUSTIFY_RIGHT, 0, 0, 0);
                    }
                    break;
                case 'C':
                    if (strcmp("TEXT", target->services->Describe(DESCRIBE_TAG)) == 0) {
                        obj_ObjectSetVal(target, TEXT_SETVAL_alignment, JUSTIFY_CENTER, 0, 0, 0);
                    }
                    break;

                case '+':
                case '-':
                case '=':
                    /* a text's width changes by 10, on the side its lines are not aligned to */
                    if (strcmp("TEXT", target->services->Describe(DESCRIBE_TAG)) == 0) {
                        obj_ObjectGetVal(target, TEXT_GETVAL_alignment, &justify, NULL, NULL, NULL);
                        if (justify == JUSTIFY_LEFT) {
                            key_handle = OBJECT_HANDLE_BOTTOM_RIGHT;
                            dx = key == '-' ? -10 : 10;
                        } else if (justify == JUSTIFY_CENTER) {
                            /* note: the second store looks meant for mirror_handle, which nothing
                               sets: a centered text moves its left side alone, and '+' makes it
                               narrower */
                            key_handle = OBJECT_HANDLE_BOTTOM_RIGHT;
                            key_handle = OBJECT_HANDLE_BOTTOM_LEFT;
                            dx = key == '-' ? -10 : 10;
                        } else if (justify == JUSTIFY_RIGHT) {
                            key_handle = OBJECT_HANDLE_BOTTOM_LEFT;
                            dx = key == '-' ? 10 : -10;
                        }
                    }
                    break;

                case KEY_SHIFT_F1:
                case KEY_SHIFT_F2:
                case KEY_SHIFT_F3:
                case KEY_SHIFT_F4:
                case KEY_SHIFT_F5:
                case KEY_SHIFT_F6:
                case KEY_SHIFT_F10:
                    /* fonts 1 to 6, and 0 for F10 */
                    if (strcmp("TEXT", target->services->Describe(DESCRIBE_TAG)) == 0) {
                        obj_ObjectSetVal(target, TEXT_SETVAL_font, (key - KEY_SHIFT_F1 + 1) % 10, 0, 0,
                                         0);
                    }
                    break;

                case KEY_down:
                    dx = 0;
                    dy = alt != 0 ? 10 : 1;
                    break;
                case KEY_up:
                    dx = 0;
                    dy = alt != 0 ? -10 : -1;
                    break;
                case KEY_left:
                    dx = alt != 0 ? -10 : -1;
                    dy = 0;
                    break;
                case KEY_right:
                    dx = alt != 0 ? 10 : 1;
                    dy = 0;
                    break;
                }

                if ((dx != 0 || dy != 0) && (target->flags & OBJECT_FLAG_HELD) == 0) {
                    obj_ObjectDrag(target, key_handle, 0, 0, bitmap->width, bitmap->height, 1);
                    swe_DirtyRectClear();
                    obj_ObjectAnimate(target, time, 1, 1);
                    obj_ObjectDrag(target, key_handle, dx, dy, bitmap->width, bitmap->height, 0);
                    if (mirror_handle >= 0) { /* note: never so, and it drags key_handle again */
                        obj_ObjectDrag(target, key_handle, -dx, dy, bitmap->width, bitmap->height,
                                       0);
                    }
                    obj_ObjectAnimate(target, time, 1, 1);
                    obj_ObjectDrawAll(bitmap, rect, time, edit);
                    app_video->Blit(bitmap, 0, 0, rect);
                    target->services->Update(target, 1);
                }
            }
        }
    }

    if (hit == 0) {
        wor_CursorSet(CURSOR_NORMAL);
        if (edit == 0) {
            obj_ObjectSetHilite(NULL);
            obj_ObjectDeselectOthers(NULL, NULL, time, edit);
        }
    } else {
        *deselect = 1;
    }
}

/* Frees every link and has the objects make theirs again: UpdateLinks on each object, between
   BeginUpdateLinks and EndUpdateLinks on each object type, then Update on each object. */
void __cdecl obj_ObjectUpdateLinks(void)
{
    swe_object *obj;
    int type;

    swe_LinkFreeAllLinks();
    for (type = 0; type < obj_NumObjectTypes; type++) {
        obj_ObjectTypes[type].services->BeginUpdateLinks();
    }
    for (obj = obj_ObjectList.tail.prev; obj != (swe_object *)&obj_ObjectList.head;
         obj = obj->prev) {
        obj->services->UpdateLinks(obj);
    }
    for (type = 0; type < obj_NumObjectTypes; type++) {
        obj_ObjectTypes[type].services->EndUpdateLinks();
    }
    for (obj = obj_ObjectList.tail.prev; obj != (swe_object *)&obj_ObjectList.head;
         obj = obj->prev) {
        obj->services->Update(obj, 1);
    }
}

/* Handles the input first when obj_MouseValid is clear. Animates the visible objects, and once each
   hidden one that is marked for redraw, clips the dirty rectangles to the bitmap (and in editing
   mode fills them with color 0), then draws the visible objects back to front. The color is the one
   of the editor's decoration: by whether the object is selected and held, or else came with a
   template view (OBJECT_FLAG_APPENDED) or takes no input. */
void __cdecl obj_ObjectDrawAll(bitmap *bitmap, bitmap_clip_rect *rect, int time, int edit)
{
    swe_object *obj;
    int count;
    int i;
    bitmap_clip_rect clipped;
    bitmap_clip_rect bounds;
    bitmap_clip_rect *dirty;
    uint color;

    if (obj_MouseValid == 0) {
        HandleInput();
    }

    for (obj = obj_ObjectList.head.next; obj != (swe_object *)&obj_ObjectList.tail;
         obj = obj->next) {
        if ((obj->flags & OBJECT_FLAG_HIDDEN) == 0 || obj->drawn == 0) {
            obj_ObjectAnimate(obj, time, obj->drawn == 0, edit);
            obj->drawn = 1;
        }
    }

    count = swe_DirtyRectCount();
    bounds.x = 0;
    bounds.y = 0;
    bounds.width = bitmap->width;
    bounds.height = bitmap->height;
    for (i = 0; i < count; i++) {
        dirty = swe_DirtyRectGet(i);
        if (rect_intersect(&clipped, dirty, &bounds) == 0) {
            *dirty = clipped;
            if (edit != 0) {
                bitmap_fill_rect(bitmap, dirty, dirty->x, dirty->y, dirty->width, dirty->height, 0);
            }
        } else {
            dirty->height = 0;
            dirty->width = 0;
        }
    }

    for (obj = obj_ObjectList.head.next; obj != (swe_object *)&obj_ObjectList.tail;
         obj = obj->next) {
        if ((obj->flags & OBJECT_FLAG_HIDDEN) == 0) {
            if ((obj->flags & OBJECT_FLAG_SELECTED) != 0) {
                color = (obj->flags & OBJECT_FLAG_HELD) != 0 ? 0xff0080 : 0x0000ff;
            } else if ((obj->flags & OBJECT_FLAG_APPENDED) != 0) {
                color = 0x640000;
            } else {
                color = (obj->flags & OBJECT_FLAG_NO_INPUT) != 0 ? 0x646400 : 0x00c832;
            }
            obj_ObjectDraw(bitmap, rect, obj, color, edit);
        }
    }
}

/* Asks for a new name for each selected object. */
void __cdecl obj_ObjectRename(void)
{
    swe_object *obj;

    for (obj = obj_ObjectList.tail.prev; obj != (swe_object *)&obj_ObjectList.head;
         obj = obj->prev) {
        if ((obj->flags & OBJECT_FLAG_SELECTED) != 0) {
            app_gui->dialog.get_string(NULL, "^f02Rename Object...", 39, obj->name, obj->name);
        }
    }
}

/* Asks for the name of each selected object's slave, the object that is selected with it. */
void __cdecl obj_ObjectSetSlave(void)
{
    swe_object *obj;

    for (obj = obj_ObjectList.tail.prev; obj != (swe_object *)&obj_ObjectList.head;
         obj = obj->prev) {
        if ((obj->flags & OBJECT_FLAG_SELECTED) != 0) {
            app_gui->dialog.get_string(NULL, "^f02Set Object Slave...", 39, obj->slave, obj->slave);
        }
    }
}

/* Returns the front-most object of that name, or NULL, which it reports when obj_ReportUnfound is
   set. obj_LastFindName, which obj_ObjectSetVal prints when it is passed NULL, is left holding the
   name when the object was not found. */
swe_object *__cdecl obj_ObjectFind(char *name)
{
    swe_object *obj;

    for (obj = obj_ObjectList.tail.prev; obj != (swe_object *)&obj_ObjectList.head;
         obj = obj->prev) {
        if (strcmp(name, obj->name) == 0) {
            strcpy(obj_LastFindName, "FOUND OBJECT!!!");
            return obj;
        }
    }
    if (obj_ReportUnfound != NULL) {
        native_printf("(object.c::obj_ObjectFind) -- Unfound object: %s", name);
    }
    strcpy(obj_LastFindName, name);
    return NULL;
}

/* Returns obj_CurrentObject, the object whose code or whose text link's own code last ran; NULL when
   there is none, after a keyword's link, which has no object, or when the object was freed. */
swe_object *__cdecl obj_ObjectGetCurrent(void)
{
    return obj_CurrentObject;
}

/* Returns the highlighted object, or NULL. */
swe_object *__cdecl obj_ObjectGetHilite(void)
{
    return obj_HiliteObject;
}

/* Runs the Modify service of each selected object. */
void __cdecl obj_ObjectModify(void)
{
    swe_object *obj;

    for (obj = obj_ObjectList.tail.prev; obj != (swe_object *)&obj_ObjectList.head;
         obj = obj->prev) {
        if ((obj->flags & OBJECT_FLAG_SELECTED) != 0) {
            obj->services->Modify(obj);
        }
    }
}

/* Runs the Properties service of each selected object. */
void __cdecl obj_ObjectProperties(void)
{
    swe_object *obj;

    for (obj = obj_ObjectList.tail.prev; obj != (swe_object *)&obj_ObjectList.head;
         obj = obj->prev) {
        if ((obj->flags & OBJECT_FLAG_SELECTED) != 0) {
            obj->services->Properties(obj);
        }
    }
}

/* Edits each selected object's three sounds and its rollover type in the Object Sounds form; a
   form that returns other than 0 changes nothing. */
void __cdecl obj_ObjectSetSounds(void)
{
    swe_object *obj;
    int rollover_sound;
    int unrollover_sound;
    int activate_sound;
    uint rollover_type;

    for (obj = obj_ObjectList.tail.prev; obj != (swe_object *)&obj_ObjectList.head;
         obj = obj->prev) {
        if ((obj->flags & OBJECT_FLAG_SELECTED) != 0) {
            rollover_sound = obj->rollover_sound;
            activate_sound = obj->activate_sound;
            unrollover_sound = obj->unrollover_sound;
            rollover_type = obj->flags & OBJECT_FLAG_ROLLOVER_TYPE;
            obj_ObjectSoundsItems[1].value = &rollover_sound;
            obj_ObjectSoundsItems[3].value = &rollover_type;
            obj_ObjectSoundsItems[0].value = &activate_sound;
            obj_ObjectSoundsItems[2].value = &unrollover_sound;
            if (app_gui->dialog.form(NULL, &obj_ObjectSoundsForm) == 0) {
                obj->rollover_sound = rollover_sound;
                obj->activate_sound = activate_sound;
                obj->unrollover_sound = unrollover_sound;
                if (rollover_type != 0) {
                    obj->flags |= OBJECT_FLAG_ROLLOVER_TYPE;
                } else {
                    obj->flags &= ~OBJECT_FLAG_ROLLOVER_TYPE;
                }
            }
        }
    }
}

/* Sets what object, or for NULL every selected object, does when it is activated: go to a view it
   asks for, run code it lets the user edit, or nothing. An object that is not selected is left as
   it is, the one given too. */
void __cdecl obj_ObjectSetAction(int action, swe_object *object)
{
    swe_object *obj;

    for (obj = object != NULL ? object : obj_ObjectList.tail.prev;
         obj != (swe_object *)&obj_ObjectList.head; obj = obj->prev) {
        if ((obj->flags & OBJECT_FLAG_SELECTED) != 0) {
            obj->flags &= ~OBJECT_FLAG_RUN_CODE;
            obj->flags &= ~OBJECT_FLAG_LINK;
            switch (action) {
            case OBJECT_ACTION_LINK:
                obj->flags |= OBJECT_FLAG_LINK;
                app_gui->dialog.get_file(NULL, "^f02Link to View...", obj->link_dir, obj->link_file,
                                         &obj_LinkViewFilter, obj->link_dir, obj->link_file);
                break;
            case OBJECT_ACTION_CODE:
                obj->flags |= OBJECT_FLAG_RUN_CODE;
                swe_CodeEdit(&obj->code, obj->symtab, "Object Code", "^f02Edit Object Code");
                break;
            }
        }
        if (object != NULL) {
            break;
        }
    }
}

/* Moves the front-most selected object, and no other, within the drawing order: to the front, to
   the back, or one place up or down; any other layer moves nothing. */
void __cdecl obj_ObjectSetLayer(int layer)
{
    swe_object *obj;
    swe_object *other;

    for (obj = obj_ObjectList.tail.prev; obj != (swe_object *)&obj_ObjectList.head;
         obj = obj->prev) {
        if ((obj->flags & OBJECT_FLAG_SELECTED) != 0) {
            switch (layer) {
            case LAYER_FRONT:
                list_remove(obj);
                list_insert(obj, &obj_ObjectList.tail, 0);
                break;
            case LAYER_BACK:
                list_remove(obj);
                list_insert(obj, &obj_ObjectList.head, 1);
                break;
            case LAYER_UP:
                other = obj->next;
                if (other != (swe_object *)&obj_ObjectList.tail) {
                    list_remove(obj);
                    list_insert(obj, other, 1);
                }
                break;
            case LAYER_DOWN:
                other = obj->prev;
                if (other != (swe_object *)&obj_ObjectList.head) {
                    list_remove(obj);
                    list_insert(obj, other, 0);
                }
                break;
            }
            break;
        }
    }
}

/* Frees each selected object and marks the others for redraw. */
void __cdecl obj_ObjectDelete(void)
{
    swe_object *obj;

    for (obj = obj_ObjectList.tail.prev; obj != (swe_object *)&obj_ObjectList.head;
         obj = obj->prev) {
        if ((obj->flags & OBJECT_FLAG_SELECTED) != 0) {
            obj_ObjectFree(obj);
            obj = (swe_object *)&obj_ObjectList.tail; /* start again from the front */
        }
    }
    for (obj = obj_ObjectList.head.next; obj != (swe_object *)&obj_ObjectList.tail;
         obj = obj->next) {
        obj->drawn = 0;
    }
}

/* Runs the Import service of each selected object. */
void __cdecl obj_ObjectImport(void)
{
    swe_object *obj;

    for (obj = obj_ObjectList.tail.prev; obj != (swe_object *)&obj_ObjectList.head;
         obj = obj->prev) {
        if ((obj->flags & OBJECT_FLAG_SELECTED) != 0) {
            obj->services->Import(obj);
        }
    }
}

/* Runs the Export service of each selected object. */
void __cdecl obj_ObjectExport(void)
{
    swe_object *obj;

    for (obj = obj_ObjectList.tail.prev; obj != (swe_object *)&obj_ObjectList.head;
         obj = obj->prev) {
        if ((obj->flags & OBJECT_FLAG_SELECTED) != 0) {
            obj->services->Export(obj);
        }
    }
}

/* Selects (select set) or deselects object, or every object for NULL, and animates each one whose
   selection that changes, in editing mode adding its rectangle to the dirty ones. */
void __cdecl obj_ObjectSelectAll(swe_object *object, int time, int edit, int select)
{
    swe_object *obj;

    for (obj = object != NULL ? object : obj_ObjectList.tail.prev;
         obj != (swe_object *)&obj_ObjectList.head; obj = obj->prev) {
        if (select != 0 && (obj->flags & OBJECT_FLAG_SELECTED) == 0) {
            obj->flags |= OBJECT_FLAG_SELECTED;
            obj_ObjectSetHilite(obj);
            obj_ObjectAnimate(obj, time, edit, edit);
        } else if (select == 0 && (obj->flags & OBJECT_FLAG_SELECTED) != 0) {
            obj->flags &= ~OBJECT_FLAG_SELECTED;
            if (obj_HiliteObject == obj) {
                obj_ObjectSetHilite(NULL);
            }
            obj_ObjectAnimate(obj, time, edit, edit);
        }
        if (object != NULL) {
            break;
        }
    }
}

/* Returns object number index, counted from 0 at the front, among those that are selected (selected
   set) or among those that are not, or NULL when there are not so many. */
swe_object *__cdecl obj_ObjectFindByIndex(int index, int selected)
{
    swe_object *obj;
    int count;

    count = 0;
    for (obj = obj_ObjectList.tail.prev; obj != (swe_object *)&obj_ObjectList.head;
         obj = obj->prev) {
        if ((selected == 0) == ((obj->flags & OBJECT_FLAG_SELECTED) == 0)) {
            count++;
            if (count > index) {
                break;
            }
        }
    }
    if (obj == (swe_object *)&obj_ObjectList.head) {
        return NULL;
    }
    return obj;
}

/* Lets the user pick one object from a list, of the unselected ones to select it (select set) or of
   the selected ones to deselect it. Nothing happens when the list would be empty or none is
   picked. */
void __cdecl obj_ObjectSelect(int time, int edit, int select)
{
    swe_object *obj;
    swe_object *chosen;
    int count;
    int choice;

    count = 0;
    obj_SelectListSelected = select == 0;
    for (obj = obj_ObjectList.tail.prev; obj != (swe_object *)&obj_ObjectList.head;
         obj = obj->prev) {
        if ((obj_SelectListSelected == 0) == ((obj->flags & OBJECT_FLAG_SELECTED) == 0)) {
            count++;
        }
    }
    if (count == 0) {
        return;
    }

    if (app_gui->dialog.get_list(NULL, "^f02Select Object", count, 1, &choice,
                                 obj_ObjectSelectProc) == 0 &&
        choice >= 0) {
        chosen = obj_ObjectFindByIndex(choice, obj_SelectListSelected);
        if (chosen != NULL) {
            if (select != 0) {
                chosen->flags |= OBJECT_FLAG_SELECTED;
                obj_HiliteObject = chosen;
                obj_ObjectAnimate(chosen, time, edit, edit);
            } else {
                chosen->flags &= ~OBJECT_FLAG_SELECTED;
                if (obj_HiliteObject == chosen) {
                    obj_HiliteObject = NULL;
                }
                obj_ObjectAnimate(chosen, time, edit, edit);
            }
        }
    }
}

/* The text of line index in obj_ObjectSelect's list: the object's name and rectangle, and in
   brackets h when it is hidden and a when it is marked auto-hide; "None" when there is no such
   object. The text is overwritten by the next call. */
char *__cdecl obj_ObjectSelectProc(int index)
{
    swe_object *object;

    object = obj_ObjectFindByIndex(index, obj_SelectListSelected);
    if (object != NULL) {
        char flag_text[10] = "";
        char suffix[32] = "";

        if ((object->flags & OBJECT_FLAG_HIDDEN) != 0) {
            strcat(flag_text, "h");
        }
        if ((object->flags & OBJECT_FLAG_AUTO_HIDE) != 0) {
            strcat(flag_text, "a");
        }
        if (strlen(flag_text) > 0) {
            sprintf(suffix, " [%s]", flag_text);
        }
        sprintf(obj_SelectItemText, "%-40s( %3d, %3d, %3d, %3d )%s", object->name, object->rect.x,
                object->rect.y, object->rect.width, object->rect.height, suffix);
        return obj_SelectItemText;
    }
    return "None";
}

/* Deselects every object but the two given (either can be NULL): one that is selected or pressed
   loses both flags, and the highlight if it has it, and is animated, in editing mode with its
   rectangle added to the dirty ones. */
void __cdecl obj_ObjectDeselectOthers(swe_object *keep, swe_object *keep2, int time, int edit)
{
    swe_object *obj;

    for (obj = obj_ObjectList.tail.prev; obj != (swe_object *)&obj_ObjectList.head;
         obj = obj->prev) {
        if (obj != keep && obj != keep2 &&
            (obj->flags & (OBJECT_FLAG_SELECTED | OBJECT_FLAG_PRESSED)) != 0) {
            obj->flags &= ~OBJECT_FLAG_SELECTED;
            obj->flags &= ~OBJECT_FLAG_PRESSED;
            if (obj_HiliteObject == obj) {
                obj_ObjectSetHilite(NULL);
            }
            obj_ObjectAnimate(obj, time, edit, edit);
        }
    }
}

/* A colour has red in its low byte and alpha in its high one */
#define COLOR_R(color) ((color) & 0xff)
#define COLOR_G(color) (((color) >> 8) & 0xff)
#define COLOR_B(color) (((color) >> 16) & 0xff)
#define COLOR_A(color) (((color) >> 24) & 0xff)
#define COLOR_RGBA(r, g, b, a) \
    (((r) & 0xffu) | (((g) & 0xffu) << 8) | (((b) & 0xffu) << 16) | (((a) & 0xffu) << 24))

#define ABS(value) ((value) < 0 ? -(value) : (value))

/* Drags one screen object by a handle, unless its own Drag service, asked first, returns nonzero.
   With begin set it only saves the object's rectangle, its hitpoly and the position x, y; later
   calls, with begin clear, set the object from what was saved and the distance of x, y from the
   saved position. A corner handle resizes the object, kept at least 1 by 1 and, on the sides that
   move, within width by height; a hitpoly handle moves that point, no farther up or down than the
   two points of the opposite edge and no farther sideways than the one beside it;
   OBJECT_HANDLE_MOVE moves the object with its hitpoly and OBJECT_HANDLE_MOVE_HITPOLY the hitpoly
   alone, both without a limit. */
void __cdecl obj_ObjectDrag(swe_object *object, int handle, int x, int y, int width, int height, int begin)
{
    int i;

    if (object->services->Drag(object, handle, &x, &y, width, height, begin) != 0) {
        return;
    }

    if (begin != 0) {
        obj_DragStartX = object->rect.x;
        obj_DragStartY = object->rect.y;
        obj_DragStartWidth = object->rect.width;
        obj_DragStartHeight = object->rect.height;
        obj_DragStartHitpoly[0] = object->hitpoly[0];
        obj_DragStartHitpoly[1] = object->hitpoly[1];
        obj_DragStartHitpoly[2] = object->hitpoly[2];
        obj_DragStartHitpoly[3] = object->hitpoly[3];
        obj_DragStartHitpoly[4] = object->hitpoly[4];
        obj_DragStartHitpoly[5] = object->hitpoly[5];
        obj_DragStartHitpoly[6] = object->hitpoly[6];
        obj_DragStartHitpoly[7] = object->hitpoly[7];
        obj_DragMouseX = x;
        obj_DragMouseY = y;
        return;
    }

    x -= obj_DragMouseX;
    y -= obj_DragMouseY;

    switch (handle) {
    case OBJECT_HANDLE_TOP_LEFT:
        if (obj_DragStartX + x < 0) {
            x = -obj_DragStartX;
        }
        if (obj_DragStartWidth - x < 1) {
            x = obj_DragStartWidth - 1;
        }
        if (obj_DragStartY + y < 0) {
            y = -obj_DragStartY;
        }
        if (obj_DragStartHeight - y < 1) {
            y = obj_DragStartHeight - 1;
        }
        object->rect.x = obj_DragStartX + x;
        object->rect.y = obj_DragStartY + y;
        object->rect.width = obj_DragStartWidth - x;
        object->rect.height = obj_DragStartHeight - y;
        break;

    case OBJECT_HANDLE_TOP_RIGHT:
        if (obj_DragStartX + obj_DragStartWidth + x > width) {
            x = width - obj_DragStartX - obj_DragStartWidth;
        }
        if (obj_DragStartWidth + x < 1) {
            x = 1 - obj_DragStartWidth;
        }
        if (obj_DragStartY + y < 0) {
            y = -obj_DragStartY;
        }
        if (obj_DragStartHeight - y < 1) {
            y = obj_DragStartHeight - 1;
        }
        object->rect.width = obj_DragStartWidth + x;
        object->rect.y = obj_DragStartY + y;
        object->rect.height = obj_DragStartHeight - y;
        break;

    case OBJECT_HANDLE_BOTTOM_RIGHT:
        if (obj_DragStartX + obj_DragStartWidth + x > width) {
            x = width - obj_DragStartX - obj_DragStartWidth;
        }
        if (obj_DragStartWidth + x < 1) {
            x = 1 - obj_DragStartWidth;
        }
        if (obj_DragStartY + obj_DragStartHeight + y > height) {
            y = height - obj_DragStartY - obj_DragStartHeight;
        }
        if (obj_DragStartHeight + y < 1) {
            y = 1 - obj_DragStartHeight;
        }
        object->rect.width = obj_DragStartWidth + x;
        object->rect.height = obj_DragStartHeight + y;
        break;

    case OBJECT_HANDLE_BOTTOM_LEFT:
        if (obj_DragStartX + x < 0) {
            x = -obj_DragStartX;
        }
        if (obj_DragStartWidth - x < 1) {
            x = obj_DragStartWidth - 1;
        }
        if (obj_DragStartY + obj_DragStartHeight + y > height) {
            y = height - obj_DragStartY - obj_DragStartHeight;
        }
        if (obj_DragStartHeight + y < 1) {
            y = 1 - obj_DragStartHeight;
        }
        object->rect.x = obj_DragStartX + x;
        object->rect.width = obj_DragStartWidth - x;
        object->rect.height = obj_DragStartHeight + y;
        break;

    case OBJECT_HANDLE_HITPOLY:
        if (obj_DragStartHitpoly[1] + y > obj_DragStartHitpoly[5]) {
            y = obj_DragStartHitpoly[5] - obj_DragStartHitpoly[1];
        }
        if (obj_DragStartHitpoly[1] + y > obj_DragStartHitpoly[7]) {
            y = obj_DragStartHitpoly[7] - obj_DragStartHitpoly[1];
        }
        if (obj_DragStartHitpoly[0] + x > obj_DragStartHitpoly[2]) {
            x = obj_DragStartHitpoly[2] - obj_DragStartHitpoly[0];
        }
        object->hitpoly[(handle - OBJECT_HANDLE_HITPOLY) * 2] =
            obj_DragStartHitpoly[(handle - OBJECT_HANDLE_HITPOLY) * 2] + x;
        object->hitpoly[(handle - OBJECT_HANDLE_HITPOLY) * 2 + 1] =
            obj_DragStartHitpoly[(handle - OBJECT_HANDLE_HITPOLY) * 2 + 1] + y;
        break;

    case OBJECT_HANDLE_HITPOLY + 1:
        if (obj_DragStartHitpoly[3] + y > obj_DragStartHitpoly[5]) {
            y = obj_DragStartHitpoly[5] - obj_DragStartHitpoly[3];
        }
        if (obj_DragStartHitpoly[3] + y > obj_DragStartHitpoly[7]) {
            y = obj_DragStartHitpoly[7] - obj_DragStartHitpoly[3];
        }
        if (obj_DragStartHitpoly[2] + x < obj_DragStartHitpoly[0]) {
            x = obj_DragStartHitpoly[0] - obj_DragStartHitpoly[2];
        }
        object->hitpoly[(handle - OBJECT_HANDLE_HITPOLY) * 2] =
            obj_DragStartHitpoly[(handle - OBJECT_HANDLE_HITPOLY) * 2] + x;
        object->hitpoly[(handle - OBJECT_HANDLE_HITPOLY) * 2 + 1] =
            obj_DragStartHitpoly[(handle - OBJECT_HANDLE_HITPOLY) * 2 + 1] + y;
        break;

    case OBJECT_HANDLE_HITPOLY + 2:
        if (obj_DragStartHitpoly[5] + y < obj_DragStartHitpoly[1]) {
            y = obj_DragStartHitpoly[1] - obj_DragStartHitpoly[5];
        }
        if (obj_DragStartHitpoly[5] + y < obj_DragStartHitpoly[3]) {
            y = obj_DragStartHitpoly[3] - obj_DragStartHitpoly[5];
        }
        if (obj_DragStartHitpoly[4] + x < obj_DragStartHitpoly[6]) {
            x = obj_DragStartHitpoly[6] - obj_DragStartHitpoly[4];
        }
        object->hitpoly[(handle - OBJECT_HANDLE_HITPOLY) * 2] =
            obj_DragStartHitpoly[(handle - OBJECT_HANDLE_HITPOLY) * 2] + x;
        object->hitpoly[(handle - OBJECT_HANDLE_HITPOLY) * 2 + 1] =
            obj_DragStartHitpoly[(handle - OBJECT_HANDLE_HITPOLY) * 2 + 1] + y;
        break;

    case OBJECT_HANDLE_HITPOLY + 3:
        if (obj_DragStartHitpoly[7] + y < obj_DragStartHitpoly[1]) {
            y = obj_DragStartHitpoly[1] - obj_DragStartHitpoly[7];
        }
        if (obj_DragStartHitpoly[7] + y < obj_DragStartHitpoly[3]) {
            y = obj_DragStartHitpoly[3] - obj_DragStartHitpoly[7];
        }
        if (obj_DragStartHitpoly[6] + x > obj_DragStartHitpoly[4]) {
            x = obj_DragStartHitpoly[4] - obj_DragStartHitpoly[6];
        }
        object->hitpoly[(handle - OBJECT_HANDLE_HITPOLY) * 2] =
            obj_DragStartHitpoly[(handle - OBJECT_HANDLE_HITPOLY) * 2] + x;
        object->hitpoly[(handle - OBJECT_HANDLE_HITPOLY) * 2 + 1] =
            obj_DragStartHitpoly[(handle - OBJECT_HANDLE_HITPOLY) * 2 + 1] + y;
        break;

    case OBJECT_HANDLE_MOVE:
        object->rect.x = obj_DragStartX + x;
        object->rect.y = obj_DragStartY + y;
        /* fall through */
    case OBJECT_HANDLE_MOVE_HITPOLY:
        for (i = 0; i < 4; i++) {
            object->hitpoly[i * 2] = obj_DragStartHitpoly[i * 2] + x;
            object->hitpoly[i * 2 + 1] = obj_DragStartHitpoly[i * 2 + 1] + y;
        }
        break;
    }
}

/* Returns the handle of the object that a point would drag: the corner or, for an object with a
   hitpoly, the hitpoly point that lies less than 7 pixels from it both ways; with none so near,
   OBJECT_HANDLE_MOVE_HITPOLY for a point inside the hitpoly and OBJECT_HANDLE_MOVE for any other,
   even one outside the object. */
int __cdecl obj_ObjectFindHandle(swe_object *object, int x, int y)
{
    int points[8];
    int pass;
    int i;

    /* the rectangle's corners, then the hitpoly's points */
    for (pass = 0; pass < ((object->flags & OBJECT_FLAG_HITPOLY) != 0) + 1; pass++) {
        if (pass != 0) {
            points[0] = object->hitpoly[0];
            points[1] = object->hitpoly[1];
            points[2] = object->hitpoly[2];
            points[3] = object->hitpoly[3];
            points[4] = object->hitpoly[4];
            points[5] = object->hitpoly[5];
            points[6] = object->hitpoly[6];
            points[7] = object->hitpoly[7];
        } else {
            points[0] = object->rect.x;
            points[1] = object->rect.y;
            points[2] = object->rect.x + object->rect.width;
            points[3] = object->rect.y;
            points[4] = object->rect.x + object->rect.width;
            points[5] = object->rect.y + object->rect.height;
            points[6] = object->rect.x;
            points[7] = object->rect.y + object->rect.height;
        }

        for (i = 0; i < 4; i++) {
            if (ABS(x - points[i * 2]) < 7 && ABS(y - points[i * 2 + 1]) < 7) {
                return pass * 4 + i + 1;
            }
        }
    }

    if ((object->flags & OBJECT_FLAG_HITPOLY) && obj_ObjectHitTest(object, x, y, 1, 1, 0) != 0) {
        return OBJECT_HANDLE_MOVE_HITPOLY;
    }
    return OBJECT_HANDLE_MOVE;
}

/* Returns 1 when a point is inside an object and 0 when it is not: inside its hitpoly when hitpoly
   is set, otherwise inside its rectangle, either one a pixel larger on each side when slack is set.
   Outside editing mode (edit clear) an object with OBJECT_FLAG_NO_INPUT is never hit. */
int __cdecl obj_ObjectHitTest(swe_object *object, int x, int y, int edit, int hitpoly, int slack)
{
    if ((object->flags & OBJECT_FLAG_NO_INPUT) && edit == 0) {
        return 0;
    }

    slack = slack != 0;

    if (hitpoly != 0) {
        /* below the edge from point 0 to 1, above 3 to 2, right of 0 to 3 and left of 1 to 2 */
        /* note: an edge whose two points have the same x (the first two) or y (the last two) divides by zero */
        if (y >= (object->hitpoly[3] - object->hitpoly[1]) * (x - object->hitpoly[0])
                    / (object->hitpoly[2] - object->hitpoly[0]) + object->hitpoly[1] - slack
            && y <= (object->hitpoly[5] - object->hitpoly[7]) * (x - object->hitpoly[6])
                    / (object->hitpoly[4] - object->hitpoly[6]) + object->hitpoly[7] + slack
            && x >= (object->hitpoly[6] - object->hitpoly[0]) * (y - object->hitpoly[1])
                    / (object->hitpoly[7] - object->hitpoly[1]) + object->hitpoly[0] - slack
            && x <= (object->hitpoly[4] - object->hitpoly[2]) * (y - object->hitpoly[3])
                    / (object->hitpoly[5] - object->hitpoly[3]) + object->hitpoly[2] + slack) {
            return 1;
        }
        return 0;
    }

    return x >= object->rect.x - slack && x <= object->rect.x + object->rect.width + slack
        && y >= object->rect.y - slack && y <= object->rect.y + object->rect.height + slack;
}

/* Animates one object to the given time: hands its Animate service the progress through the
   object's animation, 0 up to its start and 0x10000 from its end on or when it has no duration, bent
   by the object's ease_in and ease_out where either is set. With force and dirty both set the
   object's rectangle is then added to the dirty rectangles. */
void __cdecl obj_ObjectAnimate(swe_object *object, int time, int force, int dirty)
{
    int progress;
    int second_half;
    float control;
    float end_control;
    float middle;
    float elapsed;
    float curve;
    float root;

    if (object->anim_duration != 0 && time <= object->anim_start) {
        progress = 0;
    } else if (time >= object->anim_duration + object->anim_start || object->anim_duration == 0) {
        progress = 0x10000;
    } else {
        progress = (time - object->anim_start) * 0x10000 / object->anim_duration;

        if (object->ease_in != 0 || object->ease_out != 0) {
            /* The time is a quadratic of the square root of the progress in each half: with u from 0
               to 1, curve * u * u + 2 * control * u is the time and 0x8000 * u * u the progress. The
               halves meet at the time middle; the second is worked out from the end backwards. A
               larger ease_out makes the start slower, a larger ease_in the end. */
            second_half = 0;
            control = (float)((object->ease_out + 10) * (object->ease_out + 10) * 0x10000
                              / ((object->ease_in + object->ease_out + 20) * 120));
            end_control = (float)(0x10000 - (object->ease_in + 10) * (object->ease_in + 10) * 0x10000
                                                / ((object->ease_in + object->ease_out + 20) * 120));
            middle = (float)((control + end_control) * 0.5);

            if (progress > middle) {
                control = 65536.0f - end_control;
                elapsed = 65536.0f - progress;
                middle = 65536.0f - middle;
                second_half = 1;
            } else {
                elapsed = (float)progress;
            }

            curve = (float)(middle - control * 2.0);
            if (ABS(curve) < 0.001) {
                curve = 0.001f;
            }

            /* the u above at the time elapsed */
            root = (float)((sqrt(elapsed * curve + control * control) - control) / curve);
            progress = (int)(32768.0f * root * root);
            if (second_half) {
                progress = 0x10000 - progress;
            }
        }
    }

    object->services->Animate(object, progress, force, time);

    if (dirty != 0 && force != 0) {
        swe_DirtyRectMerge(&object->rect);
    }
}

/* Draws one object through its Draw service, once for each dirty rectangle that is not empty. In
   editing mode (edit set) it adds, within the part of the object in that rectangle, the name of a
   selected object (and a second label at the hitpoly, if it has one) in red, and in color the four
   corner boxes, left out for an object that is held or of fixed size; then in color, not clipped
   to the dirty rectangle, the outline, left out for a hidden object. An object with a hitpoly gets
   boxes and outline for the hitpoly too. screen_rect is not used. */
void __cdecl obj_ObjectDraw(bitmap *bitmap, bitmap_clip_rect *screen_rect, swe_object *object, uint color, int edit)
{
    int num_rects;
    int i;
    bitmap_clip_rect *rect;
    swe_object *obj;
    int points[8];
    bitmap_clip_rect clip;
    int pass;

    num_rects = swe_DirtyRectCount();
    obj = object;

    for (i = 0; i < num_rects; i++) {
        rect = swe_DirtyRectGet(i);
        if (rect->width <= 0 || rect->height <= 0) {
            continue;
        }

        obj->services->Draw(obj, bitmap, rect, color, edit);

        if (edit == 0) {
            continue;
        }
        if (rect_intersect(&clip, &obj->rect, rect) != 0) {
            continue;
        }

        if (obj->flags & OBJECT_FLAG_SELECTED) {
            app_text->draw(app_gui->get_font(), bitmap, &clip, obj->rect.x + obj->rect.width - 5,
                           obj->rect.y + obj->rect.height - 18, OBJECT_LABEL_COLOR, 0,
                           TEXT_FILL_BACKGROUND | TEXT_WORD_WRAP | TEXT_ALIGN_RIGHT, &clip, obj->name);
            if (obj->flags & OBJECT_FLAG_HITPOLY) {
                app_text->printf(app_gui->get_font(), bitmap, &clip, obj->hitpoly[4] - 5,
                                 obj->hitpoly[5] - 18, OBJECT_LABEL_COLOR, 0,
                                 TEXT_FILL_BACKGROUND | TEXT_WORD_WRAP | TEXT_ALIGN_RIGHT, &clip,
                                 "HITPOLY (%s)", obj->name);
            }
        }

        /* the rectangle, then the hitpoly */
        for (pass = 0; pass < ((obj->flags & OBJECT_FLAG_HITPOLY) != 0) + 1; pass++) {
            if (pass != 0) {
                points[0] = obj->hitpoly[0];
                points[1] = obj->hitpoly[1];
                points[2] = obj->hitpoly[2];
                points[3] = obj->hitpoly[3];
                points[4] = obj->hitpoly[4];
                points[5] = obj->hitpoly[5];
                points[6] = obj->hitpoly[6];
                points[7] = obj->hitpoly[7];
            } else {
                points[0] = obj->rect.x;
                points[1] = obj->rect.y;
                points[2] = obj->rect.x + obj->rect.width - 1;
                points[3] = obj->rect.y;
                points[4] = obj->rect.x + obj->rect.width - 1;
                points[5] = obj->rect.y + obj->rect.height - 1;
                points[6] = obj->rect.x;
                points[7] = obj->rect.y + obj->rect.height - 1;
            }

            if (!(obj->flags & OBJECT_FLAG_FIXED_SIZE) && !(obj->flags & OBJECT_FLAG_HELD)) {
                bitmap_draw_rect(bitmap, &clip, points[0], points[1], 5, 5, color);
                bitmap_draw_rect(bitmap, &clip, points[2] - 5, points[3], 5, 5, color);
                bitmap_draw_rect(bitmap, &clip, points[4] - 5, points[5] - 5, 5, 5, color);
                bitmap_draw_rect(bitmap, &clip, points[6], points[7] - 5, 5, 5, color);
            }

            if (obj->flags & OBJECT_FLAG_HIDDEN) {
                continue;
            }
            bitmap_draw_line(bitmap, NULL, points[0], points[1], points[2], points[3], color);
            bitmap_draw_line(bitmap, NULL, points[2], points[3], points[4], points[5], color);
            bitmap_draw_line(bitmap, NULL, points[4], points[5], points[6], points[7], color);
            bitmap_draw_line(bitmap, NULL, points[6], points[7], points[0], points[1], color);
        }
    }
}

/* Fills a rectangle, clipped to clip, with the object's background colour at the given alpha: not
   at all for 3 or less, opaque from 0xfe. A button's colour is a quarter darker while it is pressed
   and otherwise a quarter of the way to white while it is selected. A selected object of the
   hilite style ignores alpha: it is filled with the colour's own alpha raised by 0x30. */
void __cdecl obj_ObjectDrawBackground(swe_object *object, bitmap *bitmap, bitmap_clip_rect *clip, int x, int y,
                                      int width, int height, int alpha)
{
    uint color;
    int filled;
    int r;
    int g;
    int b;

    color = object->background_color;
    filled = 0;

    if ((object->flags & OBJECT_BORDER_MASK) == OBJECT_BORDER_HILITE) {
        if (object->flags & OBJECT_FLAG_SELECTED) {
            /* note: an alpha above 0xcf wraps around to a small one */
            color = COLOR_RGBA(COLOR_R(color), COLOR_G(color), COLOR_B(color), COLOR_A(color) + 0x30);
            bitmap_fill_rect_alpha(bitmap, clip, x, y, width, height, color, COLOR_A(color));
            filled = 1;
        }
    } else if ((object->flags & OBJECT_BORDER_MASK) == OBJECT_BORDER_BUTTON) {
        r = COLOR_R(color);
        g = COLOR_G(color);
        b = COLOR_B(color);
        if (object->flags & OBJECT_FLAG_PRESSED) {
            r = (r + r + r) >> 2;
            g = (g + g + g) >> 2;
            b = (b + b + b) >> 2;
            color = COLOR_RGBA(r, g, b, COLOR_A(color));
        } else if (object->flags & OBJECT_FLAG_SELECTED) {
            color = COLOR_RGBA(0xff - (0xff - r) * 3 / 4, 0xff - (0xff - g) * 3 / 4, 0xff - (0xff - b) * 3 / 4,
                               COLOR_A(color));
        }
    }

    if (!filled && alpha > 3) {
        if (alpha < 0xfe) {
            bitmap_fill_rect_alpha(bitmap, clip, x, y, width, height, color, alpha);
        } else {
            bitmap_fill_rect(bitmap, clip, x, y, width, height, color);
        }
    }
}

/* Draws the border of an object around a rectangle, clipped to clip: border_thickness one-pixel
   rings, the innermost border_spacing pixels out. The raised style has a light top and left side
   and a dark bottom and right side, the sunken one the reverse; a button is raised, and while
   pressed dark at the top and left and border_color itself at the bottom and right; any other style
   is border_color all round. An alpha below 0xfe blends the rings, a higher one draws them opaque. */
void __cdecl obj_ObjectDrawBorder(swe_object *object, bitmap *bitmap, bitmap_clip_rect *clip, int x, int y,
                                  int width, int height, int alpha)
{
    int r;
    int g;
    int b;
    uint top_left_color;
    uint bottom_right_color;
    int ring;

    r = COLOR_R(object->border_color);
    g = COLOR_G(object->border_color);
    b = COLOR_B(object->border_color);

    switch (object->flags & OBJECT_BORDER_MASK) {
    case OBJECT_BORDER_RAISED:
        top_left_color = COLOR_RGBA(0xff - (0xff - r) / 2, 0xff - (0xff - g) / 2, 0xff - (0xff - b) / 2, alpha);
        bottom_right_color = COLOR_RGBA(r / 2, g / 2, b / 2, alpha);
        break;

    case OBJECT_BORDER_SUNKEN:
        top_left_color = COLOR_RGBA(r / 2, g / 2, b / 2, alpha);
        bottom_right_color = COLOR_RGBA(0xff - (0xff - r) / 2, 0xff - (0xff - g) / 2, 0xff - (0xff - b) / 2, alpha);
        break;

    case OBJECT_BORDER_BUTTON:
        if (object->flags & OBJECT_FLAG_PRESSED) {
            bottom_right_color = COLOR_RGBA(r, g, b, alpha);
            top_left_color = COLOR_RGBA(r / 2, g / 2, b / 2, alpha);
        } else {
            top_left_color = COLOR_RGBA(0xff - (0xff - r) / 2, 0xff - (0xff - g) / 2, 0xff - (0xff - b) / 2, alpha);
            bottom_right_color = COLOR_RGBA(r / 2, g / 2, b / 2, alpha);
        }
        break;

    default:
        top_left_color = bottom_right_color = object->border_color;
        break;
    }

    if (alpha < 0xfe) {
        for (ring = object->border_spacing; ring < object->border_thickness + object->border_spacing; ring++) {
            bitmap_fill_rect_alpha(bitmap, clip, x - 1 - ring, y - 1 - ring, width + ring + 2 + ring, 1,
                                   top_left_color, alpha);
            bitmap_fill_rect_alpha(bitmap, clip, x + width + ring, y - 1 - ring, 1, height + ring + 2 + ring,
                                   bottom_right_color, alpha);
            bitmap_fill_rect_alpha(bitmap, clip, x - 1 - ring, y + height + ring, width + ring + 2 + ring, 1,
                                   bottom_right_color, alpha);
            bitmap_fill_rect_alpha(bitmap, clip, x - 1 - ring, y - 1 - ring, 1, height + ring + 2 + ring,
                                   top_left_color, alpha);
        }
    } else {
        for (ring = object->border_spacing; ring < object->border_thickness + object->border_spacing; ring++) {
            bitmap_fill_row(bitmap, clip, x - 1 - ring, y - 1 - ring, width + ring + 2 + ring, top_left_color);
            bitmap_fill_column(bitmap, clip, x + width + ring, y - 1 - ring, height + ring + 2 + ring,
                               bottom_right_color);
            bitmap_fill_row(bitmap, clip, x - 1 - ring, y + height + ring, width + ring + 2 + ring,
                            bottom_right_color);
            bitmap_fill_column(bitmap, clip, x - 1 - ring, y - 1 - ring, height + ring + 2 + ring, top_left_color);
        }
    }
}

/* Marks every selected object as auto-hide, or takes the mark off when on is 0.
   ShowAutoHideObjects hides and shows the marked ones. */
void __cdecl obj_ObjectMarkAutoHide(int on)
{
    list_node *node;
    swe_object *obj;

    for (node = obj_ObjectList.tail.prev; node != &obj_ObjectList.head; node = node->prev) {
        obj = (swe_object *)node;
        if (obj->flags & OBJECT_FLAG_SELECTED) {
            if (on == 0) {
                obj->flags &= ~OBJECT_FLAG_AUTO_HIDE;
            } else {
                obj->flags |= OBJECT_FLAG_AUTO_HIDE;
            }
        }
    }
}

/* Shows the auto-hide objects, or hides them when show is 0. Hiding sets
   OBJECT_FLAG_NO_INPUT too, and also marks and hides every visible object whose top left corner
   lies in the area from (13, 66) to (515, 438). Showing makes the marked objects visible and has
   them drawn again, and leaves OBJECT_FLAG_NO_INPUT set. */
void __cdecl ShowAutoHideObjects(int show)
{
    list_node *node;
    swe_object *obj;

    for (node = obj_ObjectList.tail.prev; node != &obj_ObjectList.head; node = node->prev) {
        obj = (swe_object *)node;
        if (show == 0) {
            if (obj->flags & OBJECT_FLAG_AUTO_HIDE) {
                obj->flags |= OBJECT_FLAG_HIDDEN;
                obj->flags |= OBJECT_FLAG_NO_INPUT;
                obj_ObjectAnimate(obj, 0, 1, 1);
            } else if (!(obj->flags & OBJECT_FLAG_HIDDEN) && obj->rect.x > 12 && obj->rect.x < 516 && obj->rect.y > 65
                       && obj->rect.y < 439) {
                obj->flags |= OBJECT_FLAG_AUTO_HIDE;
                obj->flags |= OBJECT_FLAG_HIDDEN;
                obj->flags |= OBJECT_FLAG_NO_INPUT;
                obj_ObjectAnimate(obj, 0, 1, 1);
            }
        } else if (obj->flags & OBJECT_FLAG_AUTO_HIDE) {
            obj->flags &= ~OBJECT_FLAG_HIDDEN;
            obj->drawn = 0;
        }
    }
}
