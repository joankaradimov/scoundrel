#include "rs3d_decls.h"

/* align: the commands of the view editor's Tools menu that place screen objects by number: each asks for a
   coordinate and lines up all selected objects on it by one of their edges, or, for swe_SetLocation, edits
   the position and size of one selected object. */

#ifndef OBJECT_FLAG_SELECTED
#define OBJECT_FLAG_SELECTED 0x4
#endif

/* The dialog (gui_get_values) takes one row per value: its label, a pointer to the value, its minimum and its
   maximum; it returns 0 when Okay or Return closes it, having stored every row's value through its pointer. */

/* Asks for an X coordinate ("Align Left") and gives it as X to every selected object, which it marks undrawn and updates. */
void __cdecl swe_AlignLeft(void)
{
    list_node *node;
    int x;
    swe_object *object;

    x = 0;
    if (app_gui->dialog.get_values(NULL, "Align Left", 1, "X coordinate", &x, 0, 640) == 0) {
        /* from the last (front-most) object back to the head node */
        for (node = obj_ObjectList.tail.prev; node != &obj_ObjectList.head; node = node->prev) {
            object = (swe_object *)node; /* the node is the object's first member: the list links objects */
            if ((object->flags & OBJECT_FLAG_SELECTED) != 0) { /* selected */
                object->rect.x = x;
                object->drawn = 0;
                object->services->Update(object, 1);
            }
        }
    }
}

/* Asks for a Y coordinate ("Align Top") and gives it as Y to every selected object, which it marks undrawn and updates. */
void __cdecl swe_AlignTop(void)
{
    list_node *node;
    int y;
    swe_object *object;

    y = 0;
    if (app_gui->dialog.get_values(NULL, "Align Top", 1, "Y coordinate", &y, 0, 480) == 0) {
        for (node = obj_ObjectList.tail.prev; node != &obj_ObjectList.head; node = node->prev) {
            object = (swe_object *)node;
            if ((object->flags & OBJECT_FLAG_SELECTED) != 0) {
                object->rect.y = y;
                object->drawn = 0;
                object->services->Update(object, 1);
            }
        }
    }
}

/* Asks for an X coordinate ("Align Right") and puts every selected object's right edge there (X = x - Width), then marks it undrawn and updates it. */
void __cdecl swe_AlignRight(void)
{
    list_node *node;
    int x;
    swe_object *object;

    x = 0;
    if (app_gui->dialog.get_values(NULL, "Align Right", 1, "X coordinate", &x, 0, 640) == 0) {
        for (node = obj_ObjectList.tail.prev; node != &obj_ObjectList.head; node = node->prev) {
            object = (swe_object *)node;
            if ((object->flags & OBJECT_FLAG_SELECTED) != 0) {
                object->rect.x = x - object->rect.width;
                object->drawn = 0;
                object->services->Update(object, 1);
            }
        }
    }
}

/* Asks for a Y coordinate ("Align Bottom") and puts every selected object's bottom edge there (Y = y - Height), then marks it undrawn and updates it. */
void __cdecl swe_AlignBottom(void)
{
    list_node *node;
    int y;
    swe_object *object;

    y = 0;
    if (app_gui->dialog.get_values(NULL, "Align Bottom", 1, "Y coordinate", &y, 0, 480) == 0) {
        for (node = obj_ObjectList.tail.prev; node != &obj_ObjectList.head; node = node->prev) {
            object = (swe_object *)node;
            if ((object->flags & OBJECT_FLAG_SELECTED) != 0) {
                object->rect.y = y - object->rect.height;
                object->drawn = 0;
                object->services->Update(object, 1);
            }
        }
    }
}

/* Edits X, Y, Width and Height of the front-most selected object in a "Set Location" dialog; on Okay marks it undrawn and updates it. */
void __cdecl swe_SetLocation(void)
{
    list_node *node;
    swe_object *object;

    for (node = obj_ObjectList.tail.prev; node != &obj_ObjectList.head; node = node->prev) {
        object = (swe_object *)node;
        if ((object->flags & OBJECT_FLAG_SELECTED) != 0)
            break;
    }
    /* note: with no object selected, object is the last one the walk visited (the first in the list), and with
       an empty list it is never set: the dialog then reads and writes through an uninitialized pointer */
    if (app_gui->dialog.get_values(NULL, "Set Location", 4,
                                   "X coordinate", &object->rect.x, 0, 640,
                                   "Y coordinate", &object->rect.y, 0, 480,
                                   "Width", &object->rect.width, 0, 640,
                                   "Height", &object->rect.height, 0, 480) == 0) {
        object->drawn = 0;
        object->services->Update(object, 1);
    }
}
