#include "rs3d_decls.h"

/* o_map.c: the two screen objects of a Sweet view that make a navigation map. A map node (tag MPND) is a
   named dot with links to other nodes by name; a map (tag NVMP) shows the part of the nodes' plan around the
   node it stands at. A map that names a view file reads the nodes from it when it is loaded, in place of all
   nodes there were. While a map exists the nodes do not draw themselves. The names of the nodes linked to
   the one the map stands at become links on the map: a click on one runs that node's code, or goes to the
   view its link names where it has no code. swe_mapnode_list and swe_map_list hold all nodes and all maps. */

/* The file name the program's messages and allocations carry. */
#ifndef O_MAP_FILE
#define O_MAP_FILE "D:\\Scoundrel\\Code\\Fett\\source\\O_map.c"
#endif

/* What a Describe service is asked for. */
#ifndef DESCRIBE_NAME
#define DESCRIBE_NAME 0
#endif
#ifndef DESCRIBE_SHORT_DESCRIPTION
#define DESCRIBE_SHORT_DESCRIPTION 1
#endif
#ifndef DESCRIBE_LONG_DESCRIPTION
#define DESCRIBE_LONG_DESCRIPTION 2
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
#ifndef OBJECT_FLAG_SELECTED
#define OBJECT_FLAG_SELECTED 0x4
#endif
#ifndef OBJECT_BORDER_SHIFT
#define OBJECT_BORDER_SHIFT 9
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
#ifndef OBJECT_BORDER_BUTTON
#define OBJECT_BORDER_BUTTON 0x600
#endif
#ifndef OBJECT_BORDER_MASK
#define OBJECT_BORDER_MASK 0xe00
#endif
#ifndef OBJECT_FLAG_PRESSED
#define OBJECT_FLAG_PRESSED 0x1000
#endif

/* swe_mapnode_node.flags: where the name stands to its x; to the right of it when neither is set. */
#ifndef MAPNODE_TEXT_RIGHT
#define MAPNODE_TEXT_RIGHT 0x1
#endif
#ifndef MAPNODE_TEXT_CENTER
#define MAPNODE_TEXT_CENTER 0x2
#endif

/* swe_mapnode_justify: the same as the properties form's choice; 0 is neither. */
#ifndef MAPNODE_JUSTIFY_CENTER
#define MAPNODE_JUSTIFY_CENTER 1
#endif
#ifndef MAPNODE_JUSTIFY_RIGHT
#define MAPNODE_JUSTIFY_RIGHT 2
#endif

#ifndef MAPNODE_NAME_SIZE
#define MAPNODE_NAME_SIZE 50
#endif
#ifndef MAPNODE_MAX_LINKS
#define MAPNODE_MAX_LINKS 8
#endif

/* The width and height of every node's rectangle. */
#ifndef MAPNODE_SIZE
#define MAPNODE_SIZE 20
#endif

/* The keys swe_MapNodeAnimate looks at, as swe_mapnode_keys holds them. */
#ifndef MAPNODE_KEY_ALT
#define MAPNODE_KEY_ALT 0x1
#endif
#ifndef MAPNODE_KEY_RIGHT
#define MAPNODE_KEY_RIGHT 0x2
#endif
#ifndef MAPNODE_KEY_LEFT
#define MAPNODE_KEY_LEFT 0x4
#endif
#ifndef MAPNODE_KEY_UP
#define MAPNODE_KEY_UP 0x8
#endif
#ifndef MAPNODE_KEY_DOWN
#define MAPNODE_KEY_DOWN 0x10
#endif
#ifndef MAPNODE_KEY_ARROWS
#define MAPNODE_KEY_ARROWS 0x1e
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
#ifndef KEY_LEFT_ALT
#define KEY_LEFT_ALT 0x166
#endif

#ifndef TEXT_DEFAULT_FONT
#define TEXT_DEFAULT_FONT ((void *)-1)
#endif
#ifndef TEXT_ALIGN_CENTER
#define TEXT_ALIGN_CENTER 0x1
#endif
#ifndef TEXT_ALIGN_RIGHT
#define TEXT_ALIGN_RIGHT 0x2
#endif

/* The items of the properties form's buttons, as its proc gets them. */
#ifndef MAPNODE_ITEM_RENAME
#define MAPNODE_ITEM_RENAME 0
#endif
#ifndef MAPNODE_ITEM_ALIAS
#define MAPNODE_ITEM_ALIAS 1
#endif
#ifndef MAPNODE_ITEM_ADD_LINK
#define MAPNODE_ITEM_ADD_LINK 2
#endif
#ifndef MAPNODE_ITEM_DELETE_LINK
#define MAPNODE_ITEM_DELETE_LINK 3
#endif

#ifndef MIN
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#endif
#ifndef ABS
#define ABS(a) ((a) < 0 ? -(a) : (a))
#endif

/* The node whose list_link, its place in swe_mapnode_list, is at link. */
#ifndef MAPNODE_FROM_LINK
#define MAPNODE_FROM_LINK(link) ((swe_mapnode_node *)((char *)(link) - offsetof(swe_mapnode_node, list_link)))
#endif

/* The middle of a node's rectangle, where its dot is drawn and its lines end. */
#ifndef MAPNODE_CENTER_X
#define MAPNODE_CENTER_X(node) ((node)->object.rect.x + (node)->object.rect.width / 2)
#endif
#ifndef MAPNODE_CENTER_Y
#define MAPNODE_CENTER_Y(node) ((node)->object.rect.y + (node)->object.rect.height / 2)
#endif

/* The drag handle that moves the whole object. */
#ifndef OBJECT_HANDLE_MOVE
#define OBJECT_HANDLE_MOVE 9
#endif

/* swe_mapnode_node.flags, as swe_MapUpdate sets them for swe_MapDraw */
#ifndef MAPNODE_CURRENT
#define MAPNODE_CURRENT 0x100 /* the node the map stands at */
#endif
#ifndef MAPNODE_IN_VIEW
#define MAPNODE_IN_VIEW 0x200 /* its center lies in the part of the plan the map shows */
#endif
#ifndef MAPNODE_LINKED
#define MAPNODE_LINKED 0x400 /* it has a link to the node the map stands at */
#endif

/* swe_mapnode_map.cur_state */
#ifndef MAP_STATE_SELECTED
#define MAP_STATE_SELECTED 0x1
#endif
#ifndef MAP_STATE_PRESSED
#define MAP_STATE_PRESSED 0x2
#endif

#ifndef TEXT_WORD_WRAP
#define TEXT_WORD_WRAP 0x4
#endif

/* The characters swe_MapDraw prints where the way to a node outside the map leaves it, one for each
   edge. */
#ifndef MAP_CHAR_TOP_EDGE
#define MAP_CHAR_TOP_EDGE 0x1b
#endif
#ifndef MAP_CHAR_BOTTOM_EDGE
#define MAP_CHAR_BOTTOM_EDGE 0x1c
#endif
#ifndef MAP_CHAR_LEFT_EDGE
#define MAP_CHAR_LEFT_EDGE 0x1d
#endif
#ifndef MAP_CHAR_RIGHT_EDGE
#define MAP_CHAR_RIGHT_EDGE 0x1e
#endif

#ifndef MAP_MAX_LABELS
#define MAP_MAX_LABELS 50
#endif
#ifndef MAP_LABEL_SPACING
#define MAP_LABEL_SPACING 10
#endif

/* The map's scale in 1/256: it shows the nodes' plan at twice its size. */
#ifndef MAP_ZOOM
#define MAP_ZOOM 512
#endif

/* The buttons of swe_map_properties_items */
#ifndef MAP_ITEM_SET_MAP
#define MAP_ITEM_SET_MAP 0
#endif
#ifndef MAP_ITEM_SET_NODE
#define MAP_ITEM_SET_NODE 1
#endif
#ifndef MAP_ITEM_ANIMATION
#define MAP_ITEM_ANIMATION 2
#endif

/* Registers the module with LecShare: its own interface and the services of its two screen object
   types, the map node and the map. Always returns 0. */
int __cdecl swe_MapNodeRegister(LecShare_ServiceTable *lecshare, char *config)
{
    swe_mapnode_lecshare = lecshare;
    swe_mapnode_module_config = config;
    lecshare->Register("LECMODULE=swe_mapnode", &swe_mapnode_lecmodule_interface);
    swe_mapnode_lecshare->Register("SCROBJECT=mapnode_node", &swe_mapnode_node_interface);
    swe_mapnode_lecshare->Register("SCROBJECT=mapnode_map", &swe_mapnode_map_interface);
    return 0;
}

/* Takes back the three registrations of swe_MapNodeRegister, the last one first. */
void __cdecl swe_MapNodeUnregister(void)
{
    swe_mapnode_lecshare->Unregister("SCROBJECT=mapnode_map");
    swe_mapnode_lecshare->Unregister("SCROBJECT=mapnode_node");
    swe_mapnode_lecshare->Unregister("LECMODULE=swe_mapnode");
}

/* Empties the lists of nodes and of maps and sets both counts to 0. Always returns 0. */
int __cdecl swe_MapNodeStartup(void)
{
    list_init(&swe_mapnode_list);
    list_init(&swe_map_list);
    swe_mapnode_count = 0;
    swe_map_count = 0;
    return 0;
}

/* The module's Shutdown service: does nothing. */
void __cdecl swe_MapNodeShutdown(void)
{
}

/* Returns the text of the map node type that what (DESCRIBE_...) asks for, or an empty string for
   any other value. */
char * __cdecl swe_MapNodeDescribe(int what)
{
    switch (what) {
    case DESCRIBE_KEY:
        return "n";
    case DESCRIBE_NAME:
        return "Map Node";
    case DESCRIBE_SHORT_DESCRIPTION:
        return "Map Node Screen Object (Short description)";
    case DESCRIBE_LONG_DESCRIPTION:
        return "Map Node Screen Object (Long description)";
    case DESCRIBE_TAG:
        return "MPND";
    case DESCRIBE_OBJECT_NAME:
        return "Map Node";
    default:
        return "";
    }
}

/* Allocates a map node into *object, zeroed but for its name "Node", a radius of 3 and the module's
   current colors, text offsets and alignment, which swe_MapNodeProperties sets, and adds it to
   swe_mapnode_list. Returns 0, or -1 with *object NULL when there is no memory. */
int __cdecl swe_MapNodeAlloc(swe_mapnode_node **object)
{
    swe_mapnode_node *node;
    int result;

    *object = app_memory->alloc(sizeof(swe_mapnode_node), O_MAP_FILE, 250);
    result = (*object != NULL) ? 0 : -1;
    if (result != 0) {
        return result;
    }
    node = *object;
    memory_fill(*object, 0, sizeof(swe_mapnode_node));
    node->text_color = swe_mapnode_text_color;
    node->link_color = swe_mapnode_link_color;
    node->node_color = swe_mapnode_node_color;
    node->radius = 3;
    strcpy(node->name, "Node");
    list_insert(&node->list_link, &swe_mapnode_list, 0);
    node->text_x_offset = swe_mapnode_text_x_offset;
    node->text_y_offset = swe_mapnode_text_y_offset;
    if (swe_mapnode_justify == MAPNODE_JUSTIFY_CENTER) {
        node->flags |= MAPNODE_TEXT_CENTER;
    } else if (swe_mapnode_justify == MAPNODE_JUSTIFY_RIGHT) {
        node->flags |= MAPNODE_TEXT_RIGHT;
    }
    swe_mapnode_count++;
    return 0;
}

/* Takes the map node *handle out of swe_mapnode_list, frees it and sets *handle to NULL. With *handle
   NULL it only prints a message. The links other nodes have to it stay. */
void __cdecl swe_MapNodeFree(swe_mapnode_node **handle)
{
    swe_mapnode_node *node = *handle; /* note: read before handle itself is checked, so a null handle faults here */

    if (handle == NULL) {
        native_printf("%s line %d: Free Null handle.", O_MAP_FILE, 291);
    } else if (node == NULL) {
        native_printf("%s line %d: Free Null object.", O_MAP_FILE, 292);
    } else {
        list_remove(&node->list_link);
        swe_mapnode_count--;
        if (*handle != NULL) {
            app_memory->free(*handle, O_MAP_FILE, 298);
        }
        *handle = NULL;
    }
}

/* Reads the node's own lines of a view file, as swe_MapNodeSave writes them: name, alias, flags and
   colors, radius and text offsets, three lines that are skipped, the number of links, and the name of
   each linked node. Always returns 0. */
int __cdecl swe_MapNodeLoad(void *file, swe_mapnode_node *object)
{
    swe_mapnode_node *node = object;
    int i;

    app_file->gets(file, swe_mapnode_line, 199);
    str_CopyLine(node->name, swe_mapnode_line);
    app_file->gets(file, swe_mapnode_line, 79);
    str_CopyLine(node->alias, swe_mapnode_line);
    app_file->gets(file, swe_mapnode_line, 199);
    sscanf(swe_mapnode_line, "%ld %lx %lx %lx", &node->flags, &node->text_color, &node->node_color,
           &node->link_color);
    app_file->gets(file, swe_mapnode_line, 79);
    sscanf(swe_mapnode_line, "%d %d %d", &node->radius, &node->text_x_offset, &node->text_y_offset);
    app_file->gets(file, swe_mapnode_line, 79);
    app_file->gets(file, swe_mapnode_line, 79);
    app_file->gets(file, swe_mapnode_line, 79);
    app_file->gets(file, swe_mapnode_line, 79);
    sscanf(swe_mapnode_line, "%d", &node->num_links);
    /* note: neither the number of links nor the length of a name is checked against the node's arrays */
    for (i = 0; i < node->num_links; i++) {
        app_file->gets(file, swe_mapnode_line, 79);
        str_CopyLine(node->links[i], swe_mapnode_line);
    }
    return 0;
}

/* Writes the node's own lines to a view file, each behind indent spaces and three more; the links'
   positions are not written. Always returns 0. */
int __cdecl swe_MapNodeSave(void *file, swe_mapnode_node *object, int indent)
{
    swe_mapnode_node *node = object;
    int i;
    char indent_text[80];

    indent_text[0] = '\0';
    for (i = 0; i < indent; i++) { /* note: indent is not checked against the buffer's size */
        strcat(indent_text, " ");
    }
    app_file->printf(file, "%s   %s\n", indent_text, node->name);
    app_file->printf(file, "%s   %s\n", indent_text, node->alias);
    app_file->printf(file, "%s   %ld %lx %lx %lx\n", indent_text, node->flags, node->text_color,
                     node->node_color, node->link_color);
    app_file->printf(file, "%s   %d %d %d\n", indent_text, node->radius, node->text_x_offset,
                     node->text_y_offset);
    app_file->printf(file, "%s   0\n", indent_text);
    app_file->printf(file, "%s    \n", indent_text);
    app_file->printf(file, "%s    \n", indent_text);
    app_file->printf(file, "%s   %d\n", indent_text, node->num_links);
    for (i = 0; i < node->num_links; i++) {
        app_file->printf(file, "%s   %s\n", indent_text, node->links[i]);
    }
    return 0;
}

/* The map node type's BeginUpdateLinks service: does nothing. */
void __cdecl swe_MapNodeBeginUpdateLinks(void)
{
}

/* The map node type's EndUpdateLinks service: does nothing. */
void __cdecl swe_MapNodeEndUpdateLinks(void)
{
}

/* The map node type's UpdateLinks service: does nothing. */
void __cdecl swe_MapNodeUpdateLinks(void *object)
{
}

/* Brings a node up to date after a change. Its rectangle becomes 20 by 20 around the same middle; it
   is hidden, takes no input and is not saved while a map exists, and the reverse while none does. For
   each of its links the position of the linked node is looked up, and that node gets this one's
   position, with a link back where it has none and room for one. A link that names no other node is
   meant to be dropped; the note below says what happens. flag is not read. */
void __cdecl swe_MapNodeUpdate(swe_mapnode_node *object, int flag)
{
    swe_mapnode_node *node = object;
    swe_mapnode_node *other;
    list_node *link;
    int link_index;
    int i;

    node->drawn = 0;
    if (node->object.rect.width != MAPNODE_SIZE || node->object.rect.height != MAPNODE_SIZE) {
        node->object.rect.x += node->object.rect.width / 2 - MAPNODE_SIZE / 2;
        node->object.rect.y += node->object.rect.height / 2 - MAPNODE_SIZE / 2;
        node->object.rect.width = MAPNODE_SIZE;
        node->object.rect.height = MAPNODE_SIZE;
    }
    node->object.flags |= OBJECT_FLAG_FIXED_SIZE;
    if (swe_map_count != 0) {
        node->object.flags |= OBJECT_FLAG_NO_INPUT;
        node->object.flags |= OBJECT_FLAG_HIDDEN;
        node->object.flags |= OBJECT_FLAG_NO_SAVE;
    } else {
        node->object.flags &= ~OBJECT_FLAG_NO_INPUT;
        node->object.flags &= ~OBJECT_FLAG_HIDDEN;
        node->object.flags &= ~OBJECT_FLAG_NO_SAVE;
    }

    for (link_index = 0; link_index < node->num_links; link_index++) {
        node->link_x[link_index] = -1;
        node->link_y[link_index] = -1;
        for (link = swe_mapnode_list.tail.prev; link != &swe_mapnode_list.head; link = link->prev) {
            other = MAPNODE_FROM_LINK(link);
            if (other != node && _strcmpi(other->name, node->links[link_index]) == 0) {
                other->drawn = 0;
                node->link_x[link_index] = MAPNODE_CENTER_X(other);
                node->link_y[link_index] = MAPNODE_CENTER_Y(other);
                for (i = 0; i < other->num_links; i++) {
                    if (_strcmpi(node->name, other->links[i]) == 0) {
                        other->link_x[i] = MAPNODE_CENTER_X(node);
                        other->link_y[i] = MAPNODE_CENTER_Y(node);
                        break;
                    }
                }
                if (i >= other->num_links && other->num_links < MAPNODE_MAX_LINKS) {
                    strcpy(other->links[other->num_links], node->name);
                    other->link_x[other->num_links] = MAPNODE_CENTER_X(node);
                    other->link_y[other->num_links] = MAPNODE_CENTER_Y(node);
                    other->num_links++;
                }
                break;
            }
        }
        if (link == &swe_mapnode_list.head) {
            node->num_links--;
            /* note: this moves up the links of other, the last node the search looked at, and not those
               of node. Unless the two are the same, the missing link stays where it is and is looked
               up again until num_links has come down to it, so all links after it are lost too. other would
               be unset only with swe_mapnode_list empty, and node itself is in it */
            for (i = link_index; i < node->num_links; i++) {
                strcpy(other->links[i], other->links[i + 1]);
                other->link_x[i] = other->link_x[i + 1];
                other->link_y[i] = other->link_y[i + 1];
            }
            link_index--;
        }
    }
}

/* The map node type's Animate service, which does nothing while a map exists. An arrow key held with the
   left alt key moves a selected node's text by one pixel, once per press. When that happens, when force
   is set or when the node's drawn is 0, the areas of its dot, its lines and its name go to the dirty
   rectangles and drawn becomes 1. progress and time are not read. */
void __cdecl swe_MapNodeAnimate(swe_mapnode_node *object, int progress, int force, int time)
{
    swe_mapnode_node *node = object;
    uint keys;
    bitmap_clip_rect rect;
    int i;

    if (swe_map_count != 0) {
        return;
    }
    if ((node->object.flags & OBJECT_FLAG_SELECTED) != 0) {
        keys = 0;
        if (app_keyboard->Query(KEY_LEFT_ALT) != 0) {
            keys |= MAPNODE_KEY_ALT;
        }
        if (app_keyboard->Query(KEY_right) != 0) {
            keys |= MAPNODE_KEY_RIGHT;
        }
        if (app_keyboard->Query(KEY_left) != 0) {
            keys |= MAPNODE_KEY_LEFT;
        }
        if (app_keyboard->Query(KEY_up) != 0) {
            keys |= MAPNODE_KEY_UP;
        }
        if (app_keyboard->Query(KEY_down) != 0) {
            keys |= MAPNODE_KEY_DOWN;
        }
        /* note: all nodes share swe_mapnode_keys, so of several selected ones the first moves alone */
        if ((keys & MAPNODE_KEY_ALT) != 0 && (keys & MAPNODE_KEY_ARROWS) != 0
            && ((swe_mapnode_keys & MAPNODE_KEY_ALT) == 0 || (swe_mapnode_keys & MAPNODE_KEY_ARROWS) == 0)) {
            if ((keys & MAPNODE_KEY_RIGHT) != 0) {
                node->text_x_offset++;
            }
            if ((keys & MAPNODE_KEY_LEFT) != 0) {
                node->text_x_offset--;
            }
            if ((keys & MAPNODE_KEY_UP) != 0) {
                node->text_y_offset--;
            }
            if ((keys & MAPNODE_KEY_DOWN) != 0) {
                node->text_y_offset++;
            }
            force = 1;
        }
        swe_mapnode_keys = keys;
    }

    if (node->drawn == 0 || force != 0) {
        rect.x = MAPNODE_CENTER_X(node) - node->radius - 1;
        rect.y = MAPNODE_CENTER_Y(node) - node->radius - 1;
        rect.width = node->radius + node->radius + 2;
        rect.height = node->radius + node->radius + 2;
        swe_DirtyRectMerge(&rect);

        for (i = 0; i < node->num_links; i++) {
            if (node->link_x[i] >= 0 && node->link_y[i] >= 0) {
                rect.x = MIN(MAPNODE_CENTER_X(node), node->link_x[i]);
                rect.y = MIN(MAPNODE_CENTER_Y(node), node->link_y[i]);
                rect.width = ABS(MAPNODE_CENTER_X(node) - node->link_x[i]) + 1;
                rect.height = ABS(MAPNODE_CENTER_Y(node) - node->link_y[i]) + 1;
                swe_DirtyRectMerge(&rect);
            }
        }

        rect.x = MAPNODE_CENTER_X(node) + node->text_x_offset;
        rect.y = MAPNODE_CENTER_Y(node) + node->text_y_offset;
        rect.width = app_text->get_width(TEXT_DEFAULT_FONT, node->name) + 2;
        rect.height = app_text->get_height(TEXT_DEFAULT_FONT, node->name) + 2;
        if ((node->flags & MAPNODE_TEXT_RIGHT) != 0) {
            rect.x -= rect.width;
        } else if ((node->flags & MAPNODE_TEXT_CENTER) != 0) {
            rect.x -= rect.width / 2;
        }
        swe_DirtyRectMerge(&rect);
        node->drawn = 1;
    }
}

/* Draws the node, clipped to rect: a line to each linked node whose position is known, the dot over
   them, then the name. Draws nothing while a map exists. color and edit are not read. */
void __cdecl swe_MapNodeDraw(swe_mapnode_node *object, bitmap *bitmap, bitmap_clip_rect *rect, int color,
                             int edit)
{
    swe_mapnode_node *node = object;
    int i;

    if (swe_map_count != 0) {
        return;
    }
    for (i = 0; i < node->num_links; i++) {
        if (node->link_x[i] >= 0 && node->link_y[i] >= 0) {
            bitmap_draw_line(bitmap, rect, MAPNODE_CENTER_X(node), MAPNODE_CENTER_Y(node), node->link_x[i],
                             node->link_y[i], node->link_color);
        }
    }
    bitmap_fill_ellipse(bitmap, rect, MAPNODE_CENTER_X(node) - node->radius,
                        MAPNODE_CENTER_Y(node) - node->radius, MAPNODE_CENTER_X(node) + node->radius,
                        MAPNODE_CENTER_Y(node) + node->radius, node->node_color);
    app_text->draw(TEXT_DEFAULT_FONT, bitmap, rect, MAPNODE_CENTER_X(node) + node->text_x_offset,
                   MAPNODE_CENTER_Y(node) + node->text_y_offset, node->text_color, 0,
                   (node->flags & MAPNODE_TEXT_CENTER) != 0  ? TEXT_ALIGN_CENTER
                   : (node->flags & MAPNODE_TEXT_RIGHT) != 0 ? TEXT_ALIGN_RIGHT
                                                             : 0,
                   NULL, node->name);
}

/* Asks for a new name for the node and renames it, along with every link to it. A name that a node
   already has, whatever its case, only gets an error message; that includes the node's own. Nothing
   happens when the dialog returns anything but 0. */
void __cdecl swe_MapNodeRename(swe_mapnode_node *object)
{
    swe_mapnode_node *node = object;
    swe_mapnode_node *other;
    list_node *link;
    char new_name[MAPNODE_NAME_SIZE];
    int i;

    if (app_gui->dialog.get_string(NULL, "^f02Rename Node...", MAPNODE_NAME_SIZE - 1, new_name, node->name) == 0) {
        for (link = swe_mapnode_list.tail.prev; link != &swe_mapnode_list.head; link = link->prev) {
            other = MAPNODE_FROM_LINK(link);
            if (_strcmpi(new_name, other->name) == 0) {
                /* note: the name the text's %s stands for is not passed */
                app_gui->dialog.request(NULL, "^f02Error", "^f01Okay", NULL, NULL, 'o', 0, 0,
                                        "^f01'%s' alread exists");
                break;
            }
        }
        if (link == &swe_mapnode_list.head) {
            for (link = swe_mapnode_list.tail.prev; link != &swe_mapnode_list.head; link = link->prev) {
                other = MAPNODE_FROM_LINK(link);
                for (i = 0; i < other->num_links; i++) {
                    if (_strcmpi(node->name, other->links[i]) == 0) {
                        strcpy(other->links[i], new_name);
                    }
                }
            }
            strcpy(node->name, new_name);
        }
    }
}

/* Runs the node's properties form and then updates the node. When the form returns 0, the colors, the
   text offsets and the alignment set in it go to the node and become those of the nodes allocated
   next; the form's buttons (swe_MapNodePropertiesProc) change the node at once. The offsets and the
   alignment become the next nodes' even when the form returns something else. */
void __cdecl swe_MapNodeProperties(swe_mapnode_node *object)
{
    swe_mapnode_node *node = object;
    uint text_r, text_g, text_b;
    uint node_r, node_g, node_b;
    uint link_r, link_g, link_b;

    swe_mapnode_properties_form.proc = swe_MapNodePropertiesProc;
    swe_mapnode_properties_node = node;
    link_r = node->link_color & 0xff;
    link_g = (node->link_color >> 8) & 0xff;
    link_b = (node->link_color >> 16) & 0xff;
    text_r = node->text_color & 0xff;
    text_g = (node->text_color >> 8) & 0xff;
    text_b = (node->text_color >> 16) & 0xff;
    node_r = node->node_color & 0xff;
    node_g = (node->node_color >> 8) & 0xff;
    node_b = (node->node_color >> 16) & 0xff;
    swe_mapnode_text_x_offset = node->text_x_offset;
    swe_mapnode_text_y_offset = node->text_y_offset;
    swe_mapnode_justify = (node->flags & MAPNODE_TEXT_RIGHT) != 0    ? MAPNODE_JUSTIFY_RIGHT
                          : (node->flags & MAPNODE_TEXT_CENTER) != 0 ? MAPNODE_JUSTIFY_CENTER
                                                                     : 0;
    swe_mapnode_properties_items[19].value = &link_r;
    swe_mapnode_properties_items[20].value = &link_g;
    swe_mapnode_properties_items[21].value = &link_b;
    swe_mapnode_properties_items[9].value = &text_r;
    swe_mapnode_properties_items[10].value = &text_g;
    swe_mapnode_properties_items[11].value = &text_b;
    swe_mapnode_properties_items[14].value = &node_r;
    swe_mapnode_properties_items[15].value = &node_g;
    swe_mapnode_properties_items[16].value = &node_b;
    swe_mapnode_properties_items[4].value = &swe_mapnode_justify;
    swe_mapnode_properties_items[5].value = &swe_mapnode_text_x_offset;
    swe_mapnode_properties_items[6].value = &swe_mapnode_text_y_offset;
    if (app_gui->dialog.form(NULL, &swe_mapnode_properties_form) == 0) {
        node->text_x_offset = swe_mapnode_text_x_offset;
        node->text_y_offset = swe_mapnode_text_y_offset;
        node->link_color = (link_r & 0xff) | ((link_g & 0xff) << 8) | ((link_b & 0xff) << 16) | 0xff000000;
        swe_mapnode_link_color = node->link_color;
        node->text_color = (text_r & 0xff) | ((text_g & 0xff) << 8) | ((text_b & 0xff) << 16) | 0xff000000;
        swe_mapnode_text_color = node->text_color;
        node->node_color = (node_r & 0xff) | ((node_g & 0xff) << 8) | ((node_b & 0xff) << 16) | 0xff000000;
        swe_mapnode_node_color = node->node_color;
        node->flags &= ~(MAPNODE_TEXT_RIGHT | MAPNODE_TEXT_CENTER);
        if (swe_mapnode_justify == MAPNODE_JUSTIFY_CENTER) {
            node->flags |= MAPNODE_TEXT_CENTER;
        } else if (swe_mapnode_justify == MAPNODE_JUSTIFY_RIGHT) {
            node->flags |= MAPNODE_TEXT_RIGHT;
        }
    }
    swe_MapNodeUpdate(object, 1);
}

/* The proc of the properties form: item is the form's item that was used, of which the first four, the
   buttons, act on swe_mapnode_properties_node: rename it, edit its alias, add a link to a node chosen
   from a list, or delete a chosen link together with the linked node's link back. bitmap and rect are
   not read. Always returns 0. */
int __cdecl swe_MapNodePropertiesProc(bitmap *bitmap, bitmap_clip_rect *rect, int item)
{
    char *chosen;
    swe_mapnode_node *other;
    list_node *link;
    int link_index;
    int back_index;
    int i;

    switch (item) {
    case MAPNODE_ITEM_RENAME:
        swe_MapNodeRename(swe_mapnode_properties_node);
        break;
    case MAPNODE_ITEM_ALIAS:
        app_gui->dialog.get_string(NULL, "^f02Alias Node...", MAPNODE_NAME_SIZE - 1,
                                   swe_mapnode_properties_node->alias, swe_mapnode_properties_node->alias);
        break;
    case MAPNODE_ITEM_ADD_LINK:
        /* The linked node gets its link back from swe_MapNodeUpdate. */
        if (swe_mapnode_properties_node->num_links < MAPNODE_MAX_LINKS) {
            chosen = swe_MapNodeChoose("^f02Add Link To...");
            if (chosen != NULL) {
                if (_strcmpi(swe_mapnode_properties_node->name, chosen) == 0) {
                    app_gui->dialog.request(NULL, "^f02Error", "^f01Okay", NULL, NULL, 'o', 0, 0,
                                            "^f01Cannot link to self");
                } else {
                    for (i = 0; i < swe_mapnode_properties_node->num_links; i++) {
                        if (_strcmpi(swe_mapnode_properties_node->links[i], chosen) == 0) {
                            app_gui->dialog.request(NULL, "^f02Error", "^f01Okay", NULL, NULL, 'o', 0, 0,
                                                    "^f01Link already exists");
                            break;
                        }
                    }
                    if (i >= swe_mapnode_properties_node->num_links) {
                        strcpy(swe_mapnode_properties_node->links[swe_mapnode_properties_node->num_links],
                               chosen);
                        swe_mapnode_properties_node->num_links++;
                    }
                }
            }
        }
        break;
    case MAPNODE_ITEM_DELETE_LINK:
        if (swe_mapnode_properties_node->num_links == 0) {
            app_gui->dialog.request(NULL, "^f02Error", "^f01Okay", NULL, NULL, 'o', 0, 0,
                                    "^f01No links to delete");
        } else {
            link_index = swe_MapNodeChooseLink("^f02Delete Link...", swe_mapnode_properties_node);
            if (link_index >= 0) {
                for (link = swe_mapnode_list.tail.prev; link != &swe_mapnode_list.head; link = link->prev) {
                    other = MAPNODE_FROM_LINK(link);
                    if (_strcmpi(swe_mapnode_properties_node->links[link_index], other->name) == 0) {
                        for (back_index = 0; back_index < other->num_links; back_index++) {
                            if (_strcmpi(other->links[back_index], swe_mapnode_properties_node->name) == 0) {
                                /* note: the names move up, the positions in link_x and link_y do not */
                                other->num_links--;
                                for (; back_index < other->num_links; back_index++) {
                                    strcpy(other->links[back_index], other->links[back_index + 1]);
                                }
                            }
                        }
                    }
                }
                swe_mapnode_properties_node->num_links--;
                for (i = link_index; i < swe_mapnode_properties_node->num_links; i++) {
                    strcpy(swe_mapnode_properties_node->links[i], swe_mapnode_properties_node->links[i + 1]);
                }
            }
        }
        break;
    }
    return 0;
}

/* Shows a list dialog of all map nodes under the given title and returns the chosen node's name, the
   node's own text and not a copy, or NULL when the dialog returns anything but 0. */
char * __cdecl swe_MapNodeChoose(char *title)
{
    int choice = 0;

    if (app_gui->dialog.get_list(NULL, title, swe_mapnode_count, 1, &choice, swe_MapNodeChooseProc) == 0) {
        return swe_MapNodeChooseProc(choice);
    }
    return NULL;
}

/* The list dialog's text callback for swe_MapNodeChoose: returns the name of the node at index in
   swe_mapnode_list, counted from the one added last. index is not checked. */
char * __cdecl swe_MapNodeChooseProc(int index)
{
    list_node *link;
    int i;

    for (i = 0, link = swe_mapnode_list.tail.prev; i < index; link = link->prev, i++) {
    }
    return MAPNODE_FROM_LINK(link)->name;
}

/* Shows a list dialog of the node's links under the given title and returns the chosen link's index,
   or -1 when the dialog returns anything but 0. */
int __cdecl swe_MapNodeChooseLink(char *title, swe_mapnode_node *node)
{
    int choice = 0;

    swe_mapnode_choose_node = node;
    if (app_gui->dialog.get_list(NULL, title, node->num_links, 1, &choice, swe_MapNodeChooseLinkProc) == 0) {
        return choice;
    }
    return -1;
}

/* The list dialog's text callback for swe_MapNodeChooseLink: returns the name in the link at index of
   swe_mapnode_choose_node. */
char * __cdecl swe_MapNodeChooseLinkProc(int index)
{
    return swe_mapnode_choose_node->links[index];
}

/* The map node type's Import service: does nothing. */
void __cdecl swe_MapNodeImport(void *object)
{
}

/* The map node type's Export service: does nothing. */
void __cdecl swe_MapNodeExport(void *object)
{
}

/* Where the map shows a point of the nodes' plan: the point node_x, node_y is in its middle. */
#define MAP_SCREEN_X(map, plan_x) \
    ((((plan_x) - (map)->node_x) * MAP_ZOOM >> 8) + (map)->object.rect.x + (map)->object.rect.width / 2 + \
     (map)->cur_slide_x)
#define MAP_SCREEN_Y(map, plan_y) \
    ((((plan_y) - (map)->node_y) * MAP_ZOOM >> 8) + (map)->object.rect.y + (map)->object.rect.height / 2 + \
     (map)->cur_slide_y)

#ifndef COLOR_R
#define COLOR_R(color) ((color) & 0xff)
#define COLOR_G(color) (((color) >> 8) & 0xff)
#define COLOR_B(color) (((color) >> 16) & 0xff)
#define COLOR_A(color) (((color) >> 24) & 0xff)
#define COLOR_RGBA(r, g, b, a) \
    (((r) & 0xff) | (((g) & 0xff) << 8) | (((b) & 0xff) << 16) | (((a) & 0xffu) << 24))
#endif

/* Drag service of a map node: returns 0 for the handle that moves the whole node, which leaves the
   drag to obj_ObjectDrag, and 1 for every other handle, with which obj_ObjectDrag does nothing. It
   changes nothing itself. */
int __cdecl swe_MapNodeDrag(void *object, int handle, int *x, int *y, int width, int height, int begin)
{
    return handle != OBJECT_HANDLE_MOVE;
}

/* Activate service of a map node: does nothing and returns 0. */
int __cdecl swe_MapNodeActivate(void *object, int x, int y, int buttons)
{
    return 0;
}

/* SetVal service of a map node: it has no values of its own; returns 0. */
int __cdecl swe_MapNodeSetVal(void *object, int what, int p3, int p4, int p5, int p6)
{
    return 0;
}

/* GetVal service of a map node: it has no values of its own; writes nothing and returns 0. */
int __cdecl swe_MapNodeGetVal(void *object, int what, void *p3, void *p4, void *p5, void *p6)
{
    return 0;
}

/* Describe service of the map: returns the text a DESCRIBE_ value asks for, and an empty one for any
   other value. */
char *__cdecl swe_MapDescribe(int what)
{
    char *text;

    switch (what) {
    case DESCRIBE_NAME:
        text = "Nav Map";
        break;
    case DESCRIBE_SHORT_DESCRIPTION:
        text = "Nav Map Screen Object (Short description)";
        break;
    case DESCRIBE_LONG_DESCRIPTION:
        text = "Nav Map Screen Object (Long description)";
        break;
    case DESCRIBE_TAG:
        text = "NVMP";
        break;
    case DESCRIBE_OBJECT_NAME:
        text = "Nav Map";
        break;
    case DESCRIBE_KEY:
        text = "m";
        break;
    default:
        text = "";
        break;
    }
    return text;
}

/* Alloc service of the map: allocates a cleared map, stores it through object, links it into
   swe_map_list and gives it its default colors and a link owner of its own. Where map nodes exist
   already, the map starts at the last one of their list, and every node stops taking input and is to
   be drawn again. Returns 0, or -1 when there is no memory, with NULL stored. */
int __cdecl swe_MapAlloc(swe_mapnode_map **object)
{
    int result;
    swe_mapnode_map *map;
    swe_mapnode_node *node;
    list_node *link;

    *object = app_memory->alloc(sizeof(swe_mapnode_map), "D:\\Scoundrel\\Code\\Fett\\source\\O_map.c",
                                1024);
    result = *object != NULL ? 0 : -1;
    if (result == 0) {
        map = *object;
        memory_fill(*object, 0, sizeof(swe_mapnode_map));
        list_insert(&map->list_link, &swe_map_list, 0);
        swe_map_count++;
        map->text_color = 0xffa0a0a0;
        map->hilite_text_color = 0xffffffff;
        map->link_color = 0xff0000b4;
        map->node_color = 0xff803c3c;
        map->hilite_node_color = 0xffff7878;
        map->link_owner = swe_LinkNewOwner();
        if (swe_mapnode_count != 0) {
            node = NULL;
            node = MAPNODE_FROM_LINK(swe_mapnode_list.tail.prev);
            map->node_x = MAPNODE_CENTER_X(node);
            map->node_y = MAPNODE_CENTER_Y(node);
            strcpy(map->node, node->name);
            for (link = swe_mapnode_list.tail.prev; link != &swe_mapnode_list.head; link = link->prev) {
                node = MAPNODE_FROM_LINK(link);
                node->object.flags |= OBJECT_FLAG_NO_INPUT;
                node->drawn = 0;
            }
        }
        return 0;
    }
    return result;
}

/* Free service of the map: frees the links it owns, takes it off swe_map_list, frees it and stores
   NULL through handle. With the last map go all map nodes. A handle that holds NULL only has a message
   printed. handle itself has to point at something: it is read before the test for a NULL one. */
void __cdecl swe_MapFree(swe_mapnode_map **handle)
{
    swe_mapnode_map *map;
    swe_mapnode_node *node;
    list_node *link;

    map = *handle; /* note: read before handle is tested */
    if (handle == NULL) {
        native_printf("%s line %d: Free Null handle.", "D:\\Scoundrel\\Code\\Fett\\source\\O_map.c", 1079);
    } else if (map == NULL) {
        native_printf("%s line %d: Free Null object.", "D:\\Scoundrel\\Code\\Fett\\source\\O_map.c", 1080);
    } else {
        if (map->link_owner != 0) {
            swe_LinkFreeLocalLinks(map->link_owner);
        }
        list_remove(&map->list_link);
        swe_map_count--;
        if (swe_map_count == 0) {
            node = NULL;
            /* each node's Free service takes it off the list */
            for (link = swe_mapnode_list.tail.prev; link != &swe_mapnode_list.head;
                 link = swe_mapnode_list.tail.prev) {
                node = MAPNODE_FROM_LINK(link);
                obj_ObjectFree(&node->object);
            }
        }
        if (*handle != NULL) {
            app_memory->free(*handle, "D:\\Scoundrel\\Code\\Fett\\source\\O_map.c", 1102);
        }
        *handle = NULL;
    }
}

/* Load service of the map: reads its six lines from a view file, as swe_MapSave writes them, and then
   the nodes of the view they name (swe_MapReadView). Two opacities of 0 are taken as fully opaque.
   Returns 0. */
int __cdecl swe_MapLoad(void *file, swe_mapnode_map *object)
{
    swe_mapnode_map *map;

    map = object;
    app_file->gets(file, swe_map_line, sizeof(swe_map_line) - 1);
    sscanf(swe_map_line, "%d %d %d", &map->node_x, &map->node_y, &map->field_0x358);
    app_file->gets(file, swe_map_line, sizeof(swe_map_line) - 1);
    sscanf(swe_map_line, "%ld %lx %lx %lx %lx %lx", &map->field_0x34c, &map->text_color,
           &map->hilite_text_color, &map->node_color, &map->hilite_node_color, &map->link_color);
    app_file->gets(file, swe_map_line, sizeof(swe_map_line) - 1);
    sscanf(swe_map_line, "%d %d %d %d", &map->slide_x, &map->slide_y, &map->start_opacity,
           &map->final_opacity);
    if (map->start_opacity == 0 && map->final_opacity == 0) {
        map->final_opacity = 255;
        map->start_opacity = 255;
    }
    app_file->gets(file, swe_map_line, sizeof(swe_map_line) - 1);
    str_CopyLine(map->view_dir, str_SkipTokens(swe_map_line, 0));
    app_file->gets(file, swe_map_line, sizeof(swe_map_line) - 1);
    str_CopyLine(map->view_file, str_SkipTokens(swe_map_line, 0));
    app_file->gets(file, swe_map_line, sizeof(swe_map_line) - 1);
    str_CopyLine(map->node, str_SkipTokens(swe_map_line, 0));
    swe_MapReadView(map);
    return 0;
}

/* Save service of the map: writes its six lines to a view file, each behind indent and three more
   spaces. indent has to be below 80. Returns 0. */
int __cdecl swe_MapSave(void *file, swe_mapnode_map *object, int indent)
{
    swe_mapnode_map *map;
    char indent_text[80];
    int i;

    map = object;
    indent_text[0] = '\0';
    for (i = 0; i < indent; i++) {
        strcat(indent_text, " ");
    }
    app_file->printf(file, "%s   %d %d %d\n", indent_text, map->node_x, map->node_y, map->field_0x358);
    app_file->printf(file, "%s   %ld %lx %lx %lx %lx %lx\n", indent_text, map->field_0x34c,
                     map->text_color, map->hilite_text_color, map->node_color, map->hilite_node_color,
                     map->link_color);
    app_file->printf(file, "%s   %d %d %d %d\n", indent_text, map->slide_x, map->slide_y,
                     map->start_opacity, map->final_opacity);
    app_file->printf(file, "%s   %s\n", indent_text, map->view_dir);
    app_file->printf(file, "%s   %s\n", indent_text, map->view_file);
    app_file->printf(file, "%s   %s\n", indent_text, map->node);
    return 0;
}

/* BeginUpdateLinks service of the map: does nothing. */
void __cdecl swe_MapBeginUpdateLinks(void)
{
}

/* EndUpdateLinks service of the map: does nothing. */
void __cdecl swe_MapEndUpdateLinks(void)
{
}

/* UpdateLinks service of the map: does nothing. */
void __cdecl swe_MapUpdateLinks(void *object)
{
    swe_mapnode_map *map;

    map = object;
    (void)map;
}

/* Update service of the map: works out again what swe_MapDraw shows. It marks the node the map stands
   at and takes the map's position from it, marks the nodes that have a link to that one, whose names
   and aliases become links of the map's own with the target "~CODE", and marks the nodes whose center
   lies in the part of the plan the map shows. The map is to be drawn again. flag is not read. */
void __cdecl swe_MapUpdate(swe_mapnode_map *object, int flag)
{
    swe_mapnode_map *map;
    swe_mapnode_node *node;
    list_node *link;
    bitmap_clip_rect view;
    char *target;
    int i;

    map = object;
    if (map->link_owner != 0) {
        swe_LinkFreeLocalLinks(map->link_owner);
    }
    for (link = swe_mapnode_list.tail.prev; link != &swe_mapnode_list.head; link = link->prev) {
        node = MAPNODE_FROM_LINK(link);
        node->flags &= ~(MAPNODE_CURRENT | MAPNODE_IN_VIEW | MAPNODE_LINKED);
    }
    for (link = swe_mapnode_list.tail.prev; link != &swe_mapnode_list.head; link = link->prev) {
        node = MAPNODE_FROM_LINK(link);
        if (map->node[0] != '\0') {
            if (_strcmpi(map->node, node->name) == 0) {
                node->flags |= MAPNODE_CURRENT;
                map->node_x = MAPNODE_CENTER_X(node);
                map->node_y = MAPNODE_CENTER_Y(node);
            }
            for (i = 0; i < node->num_links; i++) {
                if (_strcmpi(map->node, node->links[i]) == 0) {
                    target = "~CODE";
                    node->flags |= MAPNODE_LINKED;
                    if (node->alias[0] != '\0') {
                        swe_LinkAllocUserLink(node->alias, strlen(node->alias), target, strlen(target),
                                              map->text_color, map->hilite_text_color, map->link_owner,
                                              &node->object);
                    }
                    swe_LinkAllocUserLink(node->name, strlen(node->name), target, strlen(target),
                                          map->text_color, map->hilite_text_color, map->link_owner,
                                          &node->object);
                }
            }
        }
    }
    view.width = map->object.rect.width * 256 / MAP_ZOOM;
    view.height = map->object.rect.height * 256 / MAP_ZOOM;
    view.x = map->node_x - view.width / 2;
    view.y = map->node_y - view.height / 2;
    for (link = swe_mapnode_list.tail.prev; link != &swe_mapnode_list.head; link = link->prev) {
        node = MAPNODE_FROM_LINK(link);
        if (rect_contains_point(&view, MAPNODE_CENTER_X(node), MAPNODE_CENTER_Y(node))) {
            node->flags |= MAPNODE_IN_VIEW;
        }
    }
    map->drawn = 0;
}

/* Animate service of the map: takes progress, 0 to 0x10000, to the map's opacity, from start_opacity to
   final_opacity, and to its offset, from the slide distances to 0. Where one of them, the hilite of the
   map's links or, for a button border, the selected or pressed state has changed, the map is not drawn
   yet or force is set, it marks the map's old and new place dirty. time is not read. */
void __cdecl swe_MapAnimate(swe_mapnode_map *object, int progress, int force, int time)
{
    swe_mapnode_map *map;
    uint state;
    uchar opacity;
    int link_hilite;
    int slide_x;
    int slide_y;

    map = object;
    state = ((map->object.flags & OBJECT_FLAG_SELECTED) ? MAP_STATE_SELECTED : 0) |
            ((map->object.flags & OBJECT_FLAG_PRESSED) ? MAP_STATE_PRESSED : 0);
    opacity = (uchar)(map->start_opacity +
                      (progress * (map->final_opacity - map->start_opacity) >> 16));
    link_hilite = map->link_owner == swe_LinkGetHiliteOwner(NULL);
    slide_x = map->slide_x - (progress * map->slide_x >> 16);
    slide_y = map->slide_y - (progress * map->slide_y >> 16);
    if (map->drawn == 0 || slide_x != map->cur_slide_x || slide_y != map->cur_slide_y ||
        opacity != map->cur_opacity ||
        ((state & (MAP_STATE_SELECTED | MAP_STATE_PRESSED)) !=
             (map->cur_state & (MAP_STATE_SELECTED | MAP_STATE_PRESSED)) &&
         (map->object.flags & OBJECT_BORDER_MASK) == OBJECT_BORDER_BUTTON) ||
        link_hilite != map->cur_link_hilite || force != 0) {
        swe_DirtyRectAdd(map->object.rect.x - map->object.border_thickness - map->object.border_spacing +
                             map->cur_slide_x,
                         map->object.rect.y - map->object.border_thickness - map->object.border_spacing +
                             map->cur_slide_y,
                         map->object.rect.width + map->object.border_thickness +
                             map->object.border_spacing + map->object.border_thickness +
                             map->object.border_spacing,
                         map->object.rect.height + map->object.border_thickness +
                             map->object.border_spacing + map->object.border_thickness +
                             map->object.border_spacing);
        swe_DirtyRectAdd(map->object.rect.x - map->object.border_thickness - map->object.border_spacing +
                             slide_x,
                         map->object.rect.y - map->object.border_thickness - map->object.border_spacing +
                             slide_y,
                         map->object.rect.width + map->object.border_thickness +
                             map->object.border_spacing + map->object.border_thickness +
                             map->object.border_spacing,
                         map->object.rect.height + map->object.border_thickness +
                             map->object.border_spacing + map->object.border_thickness +
                             map->object.border_spacing);
        map->cur_link_hilite = link_hilite;
        map->drawn = 1;
    }
    map->cur_opacity = opacity;
    map->cur_state = state;
    map->cur_slide_x = slide_x;
    map->cur_slide_y = slide_y;
}

/* Draw service of the map: draws, clipped to rect, its background and border, the links and dots of the
   nodes in view, at the map's edge a character for each linked node out of view, and the names of up to
   50 of all these nodes, in rows at least 10 pixels apart where the map is high enough for them. A node
   out of view goes by its alias where it has one; the name of the node the map stands at has the hilite
   color when that node is in view. With edit set and the map selected, the arrow keys move the part it
   shows. color is not read. */
void __cdecl swe_MapDraw(swe_mapnode_map *object, bitmap *bitmap, bitmap_clip_rect *rect, int color,
                         int edit)
{
    swe_mapnode_map *map;
    swe_mapnode_node *node;
    list_node *link;
    bitmap_clip_rect clip;
    bitmap_clip_rect bounds;
    bitmap_clip_rect text_rect;
    char *label_text[MAP_MAX_LABELS];
    int label_x[MAP_MAX_LABELS];
    int label_y[MAP_MAX_LABELS];     /* where each name wants to be */
    int label_row_y[MAP_MAX_LABELS]; /* the row it gets; a row below text_rect is drawn at its bottom */
    char *hilite_label;
    int label_count;
    int node_screen_x;
    int node_screen_y;
    int link_x;
    int link_y;
    int center_x;
    int center_y;
    int edge_char;
    int swapped;
    char *swap_text;
    int swap_x;
    int swap_y;
    int i;

    map = object;
    hilite_label = NULL;
    /* note: without a rect the clip rectangle stays unset, and everything below uses it */
    if (rect != NULL) {
        clip.x = map->object.rect.x - map->object.border_spacing - map->object.border_thickness +
                 map->cur_slide_x;
        clip.y = map->object.rect.y - map->object.border_spacing - map->object.border_thickness +
                 map->cur_slide_y;
        clip.width =
            map->object.rect.width + (map->object.border_spacing + map->object.border_thickness) * 2;
        clip.height =
            map->object.rect.height + (map->object.border_spacing + map->object.border_thickness) * 2;
        if (rect_intersect(&clip, &clip, rect) != 0) {
            return;
        }
    }
    obj_ObjectDrawBackground(&map->object, bitmap, &clip, map->object.rect.x + map->cur_slide_x,
                             map->object.rect.y + map->cur_slide_y, map->object.rect.width,
                             map->object.rect.height,
                             map->cur_opacity * COLOR_A(map->object.background_color) >> 8);
    obj_ObjectDrawBorder(&map->object, bitmap, &clip, map->object.rect.x + map->cur_slide_x,
                         map->object.rect.y + map->cur_slide_y, map->object.rect.width,
                         map->object.rect.height,
                         map->cur_opacity * COLOR_A(map->object.border_color) >> 8);
    rect = &clip;

    if (edit != 0 && (map->object.flags & OBJECT_FLAG_SELECTED) != 0) {
        if (app_keyboard->Query(KEY_right) != 0) {
            map->node_x++;
        }
        if (app_keyboard->Query(KEY_left) != 0) {
            map->node_x--;
        }
        if (app_keyboard->Query(KEY_up) != 0) {
            map->node_y--;
        }
        if (app_keyboard->Query(KEY_down) != 0) {
            map->node_y++;
        }
        map->drawn = 0;
    }

    bounds = map->object.rect;
    text_rect = bounds;
    bounds.width += 8;
    bounds.height += 12;
    if (text_rect.width > 16 && text_rect.height > 16) {
        text_rect.x += 8;
        text_rect.y += 8;
        text_rect.width -= 16;
        text_rect.height -= 9;
    }
    text_rect.x += map->cur_slide_x;
    text_rect.y += map->cur_slide_y;
    bounds.x += map->cur_slide_x;
    bounds.y += map->cur_slide_y;

    for (link = swe_mapnode_list.tail.prev; link != &swe_mapnode_list.head; link = link->prev) {
        node = MAPNODE_FROM_LINK(link);
        if ((node->flags & MAPNODE_IN_VIEW) != 0) {
            node_screen_x = MAP_SCREEN_X(map, MAPNODE_CENTER_X(node));
            node_screen_y = MAP_SCREEN_Y(map, MAPNODE_CENTER_Y(node));
            for (i = 0; i < node->num_links; i++) {
                if (node->link_x[i] >= 0 && node->link_y[i] >= 0) {
                    link_x = MAP_SCREEN_X(map, node->link_x[i]);
                    link_y = MAP_SCREEN_Y(map, node->link_y[i]);
                    bitmap_draw_line(bitmap, rect, node_screen_x, node_screen_y, link_x, link_y,
                                     map->link_color);
                }
            }
        }
    }
    for (link = swe_mapnode_list.tail.prev; link != &swe_mapnode_list.head; link = link->prev) {
        node = MAPNODE_FROM_LINK(link);
        if ((node->flags & MAPNODE_IN_VIEW) != 0) {
            node_screen_x = MAP_SCREEN_X(map, MAPNODE_CENTER_X(node));
            node_screen_y = MAP_SCREEN_Y(map, MAPNODE_CENTER_Y(node));
            bitmap_fill_ellipse(bitmap, rect, node_screen_x - node->radius, node_screen_y - node->radius,
                                node_screen_x + node->radius, node_screen_y + node->radius,
                                (node->flags & MAPNODE_CURRENT) != 0 ? map->hilite_node_color
                                                                     : map->node_color);
        }
    }

    label_count = 0;
    for (link = swe_mapnode_list.tail.prev; link != &swe_mapnode_list.head; link = link->prev) {
        node = MAPNODE_FROM_LINK(link);
        if ((node->flags & MAPNODE_IN_VIEW) != 0 && label_count < MAP_MAX_LABELS) {
            label_x[label_count] = MAP_SCREEN_X(map, MAPNODE_CENTER_X(node));
            label_y[label_count] = MAP_SCREEN_Y(map, MAPNODE_CENTER_Y(node)) - 15;
            label_text[label_count] = node->name;
            if ((node->flags & MAPNODE_CURRENT) != 0) {
                hilite_label = label_text[label_count];
            }
            label_count++;
        } else if ((node->flags & MAPNODE_LINKED) != 0) {
            /* note: a linked node in view comes here too once there are 50 names, and prints a space */
            /* where the line from the map's middle to the node crosses the map's edge */
            edge_char = ' ';
            node_screen_x = MAP_SCREEN_X(map, MAPNODE_CENTER_X(node));
            node_screen_y = MAP_SCREEN_Y(map, MAPNODE_CENTER_Y(node));
            center_x = map->object.rect.x + map->object.rect.width / 2 + map->cur_slide_x;
            center_y = map->object.rect.y + map->object.rect.height / 2 + map->cur_slide_y;
            if (node_screen_x < map->object.rect.x + map->cur_slide_x) {
                node_screen_y = center_y + (node_screen_y - center_y) *
                                               (map->object.rect.x - center_x + map->cur_slide_x) /
                                               (node_screen_x - center_x);
                node_screen_x = map->object.rect.x + map->cur_slide_x;
                edge_char = MAP_CHAR_LEFT_EDGE;
            } else if (node_screen_x > map->object.rect.x + map->object.rect.width + map->cur_slide_x) {
                node_screen_y = center_y + (node_screen_y - center_y) *
                                               (map->object.rect.x + map->object.rect.width - center_x +
                                                map->cur_slide_x) /
                                               (node_screen_x - center_x);
                node_screen_x = map->object.rect.x + map->object.rect.width + map->cur_slide_x;
                edge_char = MAP_CHAR_RIGHT_EDGE;
            }
            if (node_screen_y < map->object.rect.y + map->cur_slide_y) {
                node_screen_x = center_x + (node_screen_x - center_x) *
                                               (map->object.rect.y - center_y + map->cur_slide_y) /
                                               (node_screen_y - center_y);
                node_screen_y = map->object.rect.y + map->cur_slide_y;
                edge_char = MAP_CHAR_TOP_EDGE;
            } else if (node_screen_y > map->object.rect.y + map->object.rect.height + map->cur_slide_y) {
                node_screen_x = center_x + (node_screen_x - center_x) *
                                               (map->object.rect.y + map->object.rect.height - center_y +
                                                map->cur_slide_y) /
                                               (node_screen_y - center_y);
                node_screen_y = map->object.rect.y + map->object.rect.height + map->cur_slide_y;
                edge_char = MAP_CHAR_BOTTOM_EDGE;
            }
            app_text->printf(app_gui->get_font(), bitmap, rect, node_screen_x, node_screen_y,
                             map->text_color, 0, TEXT_WORD_WRAP, &bounds, "%c", edge_char);
            if (label_count < MAP_MAX_LABELS) {
                label_x[label_count] = node_screen_x;
                label_y[label_count] = node_screen_y + 3;
                label_text[label_count] = node->alias[0] != '\0' ? node->alias : node->name;
                label_count++;
            }
        }
    }

    /* sort the names from top to bottom */
    swapped = 1;
    while (swapped) {
        swapped = 0;
        for (i = 0; i < label_count - 1; i++) {
            if (label_y[i] > label_y[i + 1]) {
                swap_text = label_text[i];
                label_text[i] = label_text[i + 1];
                label_text[i + 1] = swap_text;
                swap_x = label_x[i];
                label_x[i] = label_x[i + 1];
                label_x[i + 1] = swap_x;
                swap_y = label_y[i];
                label_y[i] = label_y[i + 1];
                label_y[i + 1] = swap_y;
                swapped = 1;
            }
        }
    }
    for (i = 0; i < label_count; i++) {
        label_y[i] = label_y[i] > text_rect.y + text_rect.height - 14
                         ? text_rect.y + text_rect.height - 14
                         : (label_y[i] < text_rect.y ? text_rect.y : label_y[i]);
    }
    /* stack them from the top, then, from the last one up, move each down to where it wants to be, as
       far as the next one leaves room */
    for (i = 0; i < label_count; i++) {
        label_row_y[i] = text_rect.y + i * MAP_LABEL_SPACING;
    }
    if (label_count != 0 && label_y[label_count - 1] > label_row_y[label_count - 1]) {
        label_row_y[label_count - 1] = label_y[label_count - 1];
    }
    for (i = label_count - 2; i >= 0; i--) {
        if (label_y[i] > label_row_y[i]) {
            label_row_y[i] = label_y[i] < label_row_y[i + 1] - MAP_LABEL_SPACING
                                 ? label_y[i]
                                 : label_row_y[i + 1] - MAP_LABEL_SPACING;
        }
    }
    for (i = 0; i < label_count; i++) {
        app_text->draw(TEXT_DEFAULT_FONT, bitmap, rect, label_x[i], label_row_y[i],
                       label_text[i] == hilite_label ? map->hilite_text_color : map->text_color, 0,
                       TEXT_ALIGN_CENTER | TEXT_WORD_WRAP, &text_rect, label_text[i]);
    }
}

/* Modify service of the map: has the user choose the node the map stands at from a list, and moves the
   map there; nothing happens when the list is cancelled. */
void __cdecl swe_MapMoveToNode(swe_mapnode_map *object)
{
    swe_mapnode_map *map;
    char *node;

    map = object;
    node = swe_MapNodeChoose("^f02Move to node:");
    if (node != NULL) {
        strcpy(map->node, node);
        swe_MapUpdate(map, 1);
    }
}

/* Properties service of the map: runs its properties dialog over copies of its colors and border, and
   stores them back and updates the map when the dialog returns 0. The text, link and node colors
   become opaque, the border's and the background's keep an alpha of their own. What the dialog's three
   buttons change (swe_MapPropertiesProc) is not taken back when it is cancelled. */
void __cdecl swe_MapProperties(swe_mapnode_map *object)
{
    swe_mapnode_map *map;
    uint text_r, text_g, text_b;
    uint hilite_text_r, hilite_text_g, hilite_text_b;
    uint link_r, link_g, link_b;
    uint node_r, node_g, node_b;
    uint hilite_node_r, hilite_node_g, hilite_node_b;
    uint border_style;
    int border_thickness;
    int border_spacing;
    uint border_r, border_g, border_b, border_a;
    uint background_r, background_g, background_b, background_a;

    map = object;
    swe_map_properties_form.proc = swe_MapPropertiesProc;
    swe_map_properties_map = map;

    text_r = COLOR_R(map->text_color);
    text_g = COLOR_G(map->text_color);
    text_b = COLOR_B(map->text_color);
    hilite_text_r = COLOR_R(map->hilite_text_color);
    hilite_text_g = COLOR_G(map->hilite_text_color);
    hilite_text_b = COLOR_B(map->hilite_text_color);
    link_r = COLOR_R(map->link_color);
    link_g = COLOR_G(map->link_color);
    link_b = COLOR_B(map->link_color);
    node_r = COLOR_R(map->node_color);
    node_g = COLOR_G(map->node_color);
    node_b = COLOR_B(map->node_color);
    hilite_node_r = COLOR_R(map->hilite_node_color);
    hilite_node_g = COLOR_G(map->hilite_node_color);
    hilite_node_b = COLOR_B(map->hilite_node_color);
    border_style = (map->object.flags & OBJECT_BORDER_MASK) >> OBJECT_BORDER_SHIFT;
    border_thickness = map->object.border_thickness;
    border_spacing = map->object.border_spacing;
    border_r = COLOR_R(map->object.border_color);
    border_g = COLOR_G(map->object.border_color);
    border_b = COLOR_B(map->object.border_color);
    border_a = COLOR_A(map->object.border_color);
    background_r = COLOR_R(map->object.background_color);
    background_g = COLOR_G(map->object.background_color);
    background_b = COLOR_B(map->object.background_color);
    background_a = COLOR_A(map->object.background_color);

    swe_map_properties_items[5].value = &text_r;
    swe_map_properties_items[6].value = &text_g;
    swe_map_properties_items[7].value = &text_b;
    swe_map_properties_items[10].value = &hilite_text_r;
    swe_map_properties_items[11].value = &hilite_text_g;
    swe_map_properties_items[12].value = &hilite_text_b;
    swe_map_properties_items[25].value = &link_r;
    swe_map_properties_items[26].value = &link_g;
    swe_map_properties_items[27].value = &link_b;
    swe_map_properties_items[15].value = &node_r;
    swe_map_properties_items[16].value = &node_g;
    swe_map_properties_items[17].value = &node_b;
    swe_map_properties_items[20].value = &hilite_node_r;
    swe_map_properties_items[21].value = &hilite_node_g;
    swe_map_properties_items[22].value = &hilite_node_b;
    swe_map_properties_items[30].value = &border_style;
    swe_map_properties_items[31].value = &border_thickness;
    swe_map_properties_items[32].value = &border_spacing;
    swe_map_properties_items[33].value = &border_r;
    swe_map_properties_items[34].value = &border_g;
    swe_map_properties_items[35].value = &border_b;
    swe_map_properties_items[36].value = &border_a;
    swe_map_properties_items[39].value = &background_r;
    swe_map_properties_items[40].value = &background_g;
    swe_map_properties_items[41].value = &background_b;
    swe_map_properties_items[42].value = &background_a;

    if (app_gui->dialog.form(NULL, &swe_map_properties_form) == 0) {
        map->text_color = COLOR_RGBA(text_r, text_g, text_b, 0xff);
        map->hilite_text_color = COLOR_RGBA(hilite_text_r, hilite_text_g, hilite_text_b, 0xff);
        map->link_color = COLOR_RGBA(link_r, link_g, link_b, 0xff);
        map->node_color = COLOR_RGBA(node_r, node_g, node_b, 0xff);
        map->hilite_node_color = COLOR_RGBA(hilite_node_r, hilite_node_g, hilite_node_b, 0xff);
        map->object.flags &= ~OBJECT_BORDER_MASK;
        map->object.flags |= (border_style << OBJECT_BORDER_SHIFT) & OBJECT_BORDER_MASK;
        map->object.border_thickness = border_thickness;
        map->object.border_spacing = border_spacing;
        map->object.border_color = COLOR_RGBA(border_r, border_g, border_b, border_a);
        map->object.background_color =
            COLOR_RGBA(background_r, background_g, background_b, background_a);
        swe_MapUpdate(object, 1);
    }
}

/* Callback of the map's properties form: the form's first three items are the buttons Set Map..., Set
   Node... and Animation..., which act on the map the form was opened for at once. Returns 0. */
int __cdecl swe_MapPropertiesProc(bitmap *bitmap, bitmap_clip_rect *rect, int item)
{
    switch (item) {
    case MAP_ITEM_SET_MAP:
        swe_MapUseMapView(swe_map_properties_map);
        break;
    case MAP_ITEM_SET_NODE:
        swe_MapMoveToNode(swe_map_properties_map);
        break;
    case MAP_ITEM_ANIMATION:
        swe_MapAnimation(swe_map_properties_map);
        break;
    }
    return 0;
}

/* Runs the map's animation dialog over copies of its start, duration, easing, opacities and slide
   distances, and stores them back when the dialog returns 0. */
void __cdecl swe_MapAnimation(swe_mapnode_map *object)
{
    swe_mapnode_map *map;
    int anim_start;
    int anim_duration;
    int ease_in;
    int ease_out;
    int slide_x;
    int slide_y;
    int start_opacity;
    int final_opacity;

    map = object;
    anim_start = map->object.anim_start;
    anim_duration = map->object.anim_duration;
    ease_in = map->object.ease_in;
    ease_out = map->object.ease_out;
    slide_x = map->slide_x;
    slide_y = map->slide_y;
    start_opacity = map->start_opacity;
    final_opacity = map->final_opacity;

    swe_map_animation_items[0].value = &anim_start;
    swe_map_animation_items[1].value = &anim_duration;
    swe_map_animation_items[7].value = &ease_out;
    swe_map_animation_items[6].value = &ease_in;
    swe_map_animation_items[9].value = &slide_x;
    swe_map_animation_items[10].value = &slide_y;
    swe_map_animation_items[3].value = &start_opacity;
    swe_map_animation_items[4].value = &final_opacity;

    if (app_gui->dialog.form(NULL, &swe_map_animation_form) == 0) {
        map->object.anim_start = anim_start;
        map->object.anim_duration = anim_duration;
        map->object.ease_out = ease_out;
        map->object.ease_in = ease_in;
        map->slide_x = slide_x;
        map->slide_y = slide_y;
        map->start_opacity = start_opacity;
        map->final_opacity = final_opacity;
    }
}

/* Import service of the map: has the user choose a view file, makes it the map's view and reads the
   nodes from it (swe_MapReadView); nothing changes in the map when the dialog does not return 0. The
   directory and file stay in the module's globals and are what the next call's dialog starts with. */
void __cdecl swe_MapUseMapView(swe_mapnode_map *object)
{
    swe_mapnode_map *map;

    map = object;
    if (app_gui->dialog.get_file(NULL, "^f02Use Map View...", swe_map_view_dir, swe_map_view_file,
                                 &swe_map_view_filter, swe_map_view_dir, swe_map_view_file) == 0) {
        strcpy(map->view_dir, swe_map_view_dir);
        strcpy(map->view_file, swe_map_view_file);
        swe_MapReadView(map);
    }
}

/* Export service of the map: does nothing. */
void __cdecl swe_MapExport(void *object)
{
}

/* Drag service of the map: does nothing and returns 0, which leaves every handle to obj_ObjectDrag. */
int __cdecl swe_MapDrag(void *object, int handle, int *x, int *y, int width, int height, int begin)
{
    return 0;
}

/* Activate service of the map: does nothing and returns 0. */
int __cdecl swe_MapActivate(void *object, int x, int y, int buttons)
{
    return 0;
}

/* SetVal service of the map: it has no values of its own; returns 0. */
int __cdecl swe_MapSetVal(void *object, int what, int p3, int p4, int p5, int p6)
{
    return 0;
}

/* GetVal service of the map: it has no values of its own; writes nothing and returns 0. */
int __cdecl swe_MapGetVal(void *object, int what, void *p3, void *p4, void *p5, void *p6)
{
    return 0;
}

/* Replaces all map nodes with those of the map's view file: frees every node, appends the view's
   objects to the current view and has the map drawn again. The nodes are gone also when the view cannot
   be read. Nothing happens when the map names no view file, or while such a read is running already: a
   map in the view that is read does not read its own in turn. */
void __cdecl swe_MapReadView(swe_mapnode_map *object)
{
    swe_mapnode_node *node;

    if (object->view_file[0] != '\0' && swe_map_reading_view == 0) {
        swe_map_reading_view = 1;
        while (swe_mapnode_count > 0) {
            node = MAPNODE_FROM_LINK(swe_mapnode_list.tail.prev);
            obj_ObjectFree(&node->object);
        }
        wor_ViewAppend(object->view_dir, object->view_file);
        object->drawn = 0;
        swe_map_reading_view = 0;
    }
}
