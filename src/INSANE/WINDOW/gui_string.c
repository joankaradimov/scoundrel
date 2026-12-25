#include "rs3d_decls.h"

/* gui_string: INSANE's one-line input field. It keeps its own copy of the text, and its flags say which
   characters it takes. The gui's dialogs use it, and so does Sweet's string object (o_field.c). A field that
   becomes active by a click has its whole text selected, so that the next character typed replaces it. */

/* the messages a widget gets, and sends its owner's callback */
#ifndef WINOBJ_MSG_DRAW
#define WINOBJ_MSG_DRAW 0
#endif
#ifndef GUI_MSG_BUTTON_DOWN
#define GUI_MSG_BUTTON_DOWN 1
#endif
#ifndef GUI_MSG_KEY
#define GUI_MSG_KEY 3
#endif
#ifndef GUI_MSG_CHANGED
#define GUI_MSG_CHANGED 7
#endif
#ifndef GUI_MSG_AFTER_DRAW
#define GUI_MSG_AFTER_DRAW 10
#endif
#ifndef GUI_MSG_SET
#define GUI_MSG_SET 11
#endif
#ifndef GUI_MSG_GET
#define GUI_MSG_GET 12
#endif
#ifndef GUI_MSG_FOCUS
#define GUI_MSG_FOCUS 14
#endif
/* the code of GUI_MSG_SET that sets the text */
#ifndef GUI_SET_STRING
#define GUI_SET_STRING 23
#endif

/* the widget's flags */
#ifndef GUI_ACTIVATE
#define GUI_ACTIVATE 0x1
#endif
#ifndef GUI_AFTER_DRAW
#define GUI_AFTER_DRAW 0x10
#endif
#ifndef GUI_SCALE_X
#define GUI_SCALE_X 0x40
#endif
#ifndef GUI_SCALE_Y
#define GUI_SCALE_Y 0x80
#endif
#ifndef GUI_SCALE_WIDTH
#define GUI_SCALE_WIDTH 0x100
#endif
#ifndef GUI_SCALE_HEIGHT
#define GUI_SCALE_HEIGHT 0x200
#endif
#ifndef GUI_ADD_WIDTH
#define GUI_ADD_WIDTH 0x400
#endif
#ifndef GUI_ADD_HEIGHT
#define GUI_ADD_HEIGHT 0x800
#endif
#ifndef GUI_FROM_RIGHT
#define GUI_FROM_RIGHT 0x1000
#endif
#ifndef GUI_FROM_BOTTOM
#define GUI_FROM_BOTTOM 0x2000
#endif
#ifndef GUI_INSIDE_MARGINS
#define GUI_INSIDE_MARGINS 0x4000
#endif
#ifndef GUI_STRING_ALNUM
#define GUI_STRING_ALNUM 0x10000
#endif
#ifndef GUI_STRING_INTEGER
#define GUI_STRING_INTEGER 0x20000
#endif
#ifndef GUI_STRING_UPPER
#define GUI_STRING_UPPER 0x40000
#endif
#ifndef GUI_STRING_LOWER
#define GUI_STRING_LOWER 0x80000
#endif
#ifndef GUI_STRING_NO_MINUS
#define GUI_STRING_NO_MINUS 0x100000
#endif
#ifndef GUI_STRING_DECIMAL
#define GUI_STRING_DECIMAL 0x200000
#endif

/* the window's flags: it draws into its parent's bitmap, and how winobj_resolve_rect reads the
   rectangle */
#ifndef WINOBJ_IN_PARENT_BITMAP
#define WINOBJ_IN_PARENT_BITMAP 0x2
#endif
#ifndef WINOBJ_SCALE_X
#define WINOBJ_SCALE_X 0x100
#endif
#ifndef WINOBJ_SCALE_Y
#define WINOBJ_SCALE_Y 0x200
#endif
#ifndef WINOBJ_SCALE_WIDTH
#define WINOBJ_SCALE_WIDTH 0x400
#endif
#ifndef WINOBJ_SCALE_HEIGHT
#define WINOBJ_SCALE_HEIGHT 0x800
#endif
#ifndef WINOBJ_ADD_WIDTH
#define WINOBJ_ADD_WIDTH 0x1000
#endif
#ifndef WINOBJ_ADD_HEIGHT
#define WINOBJ_ADD_HEIGHT 0x2000
#endif
#ifndef WINOBJ_FROM_RIGHT
#define WINOBJ_FROM_RIGHT 0x4000
#endif
#ifndef WINOBJ_FROM_BOTTOM
#define WINOBJ_FROM_BOTTOM 0x8000
#endif
#ifndef WINOBJ_INSIDE_MARGINS
#define WINOBJ_INSIDE_MARGINS 0x10000
#endif

/* the state flag of a draw message to the active window */
#ifndef WINOBJ_STATE_ACTIVE
#define WINOBJ_STATE_ACTIVE 0x4
#endif

/* Backspace is its character, the other keys 0x100 and their scan code */
#ifndef KEY_BACKSPACE
#define KEY_BACKSPACE 0x8
#endif
#ifndef KEY_HOME
#define KEY_HOME 0x147
#endif
#ifndef KEY_left
#define KEY_left 0x14b
#endif
#ifndef KEY_right
#define KEY_right 0x14d
#endif
#ifndef KEY_END
#define KEY_END 0x14f
#endif
#ifndef KEY_DELETE
#define KEY_DELETE 0x153
#endif

/* the cursor's value while the whole text is selected */
#ifndef GUI_STRING_ALL
#define GUI_STRING_ALL (-1)
#endif

/* indexes of a style's colors */
#ifndef GUI_STYLE_HILITE
#define GUI_STYLE_HILITE 0
#endif
#ifndef GUI_STYLE_FACE
#define GUI_STYLE_FACE 1
#endif
#ifndef GUI_STYLE_INSET_FACE
#define GUI_STYLE_INSET_FACE 2
#endif
#ifndef GUI_STYLE_SHADOW
#define GUI_STYLE_SHADOW 3
#endif
#ifndef GUI_STYLE_TEXT
#define GUI_STYLE_TEXT 4
#endif
#ifndef GUI_STYLE_ACTIVE
#define GUI_STYLE_ACTIVE 6
#endif

/* a flag of the text service's draw */
#ifndef TEXT_PLAIN_CARETS
#define TEXT_PLAIN_CARETS 0x80
#endif

/* Creates the one-line string-input widget in window parent and stores the window through win unless
   that is NULL. The widget keeps its own copy of text (which may be NULL) in room for max_len
   characters; a longer one is not cut. style may be NULL for the default colors. With flag 1 the new
   field becomes the active window. Returns winobj_alloc's status, 0 for success. */
int __cdecl gui_create_string(void **win, int type, void *parent, int x, int y, int width, int height,
                              gui_proc callback, void *user, uint flags, void *style, char *text, int max_len)
{
    void *new_win;
    winobj *window;
    gui_string *string;
    uint win_flags;
    int err;

    err = 0;
    win_flags = (parent != NULL ? WINOBJ_IN_PARENT_BITMAP : 0)
        | (flags & GUI_INSIDE_MARGINS ? WINOBJ_INSIDE_MARGINS : 0)
        | (flags & GUI_SCALE_X ? WINOBJ_SCALE_X : 0)
        | (flags & GUI_SCALE_Y ? WINOBJ_SCALE_Y : 0)
        | (flags & GUI_SCALE_WIDTH ? WINOBJ_SCALE_WIDTH : 0)
        | (flags & GUI_SCALE_HEIGHT ? WINOBJ_SCALE_HEIGHT : 0)
        | (flags & GUI_ADD_WIDTH ? WINOBJ_ADD_WIDTH : 0)
        | (flags & GUI_ADD_HEIGHT ? WINOBJ_ADD_HEIGHT : 0)
        | (flags & GUI_FROM_RIGHT ? WINOBJ_FROM_RIGHT : 0)
        | (flags & GUI_FROM_BOTTOM ? WINOBJ_FROM_BOTTOM : 0);
    err = winobj_alloc(&new_win, parent, x, y, width, height, gui_string_proc, NULL, win_flags, NULL,
                       max_len + sizeof(gui_string));
    if (err == 0) {
        window = new_win;
        string = window->widget;
        if (win != NULL) {
            *win = window;
        }
        string->callback = callback;
        string->flags = flags;
        string->user = user;
        string->type = (byte)type;
        string->style = style != NULL ? style : gui_default_style;
        string->text_x = window->draw.x + 5;
        string->max_len = max_len;
        string->cursor = GUI_STRING_ALL;
        if (text != NULL) {
            strcpy(string->text, text);
        }
        if (flags & GUI_ACTIVATE) {
            if (string->text[0] != '\0') {
                string->cursor = GUI_STRING_ALL;
            } else {
                string->cursor = 0;
            }
            winobj_activate(window);
        }
    }
    return err;
}

/* Message procedure of the string widget. The owner's callback gets every message first, and its answer
   1 ends the matter; any other answer but 0 is what the messages without a result of their own return.
   Setting the text (GUI_MSG_SET, code GUI_SET_STRING) copies it from p5 with no check of its length;
   GUI_MSG_GET copies it to p5, whatever the code. Keys are taken only while the field is active. */
int __cdecl gui_string_proc(void *win, int msg, int code, void *user, void *p5, int p6, int p7, int p8)
{
    winobj *window = win;
    gui_string *string = window->widget;
    int result;
    int answer;

    result = 0;
    if (string->callback != NULL) {
        answer = string->callback(win, msg, code, string->user, p5, p6, p7, p8);
        if (answer == 1) {
            return answer;
        }
        if (answer != result) {
            result = answer;
        }
    }
    switch (msg) {
    case WINOBJ_MSG_DRAW:
        gui_string_draw(win, string, p5, p6);
        if ((string->flags & GUI_AFTER_DRAW) && string->callback != NULL) {
            string->callback(win, GUI_MSG_AFTER_DRAW, code, string->user, p5, p6, p7, p8);
        }
        return 2;
    case GUI_MSG_FOCUS:
        gui_string_click(win, string, 0, 0, 0, 0);
        return 1;
    case GUI_MSG_BUTTON_DOWN:
        gui_string_click(win, string, (int)p5, p6, p7, p8);
        return 1;
    case GUI_MSG_KEY:
        if (string->active && gui_string_key(win, string, (int)p5) == 0) {
            return 1;
        }
        break;
    case GUI_MSG_SET:
        if (code == GUI_SET_STRING) {
            strcpy(string->text, p5);
            /* note: the first test is unsigned, so a cursor of -1 goes to the end and never to 0 */
            string->cursor = (uint)string->cursor > strlen(string->text) ? strlen(string->text)
                : string->cursor < 0 ? 0 : string->cursor;
            winobj_draw(win, NULL, 0);
            winobj_refresh(win, NULL, 0);
            string->text_x = window->draw.x + 5;
            string->cursor = GUI_STRING_ALL;
        }
        break;
    case GUI_MSG_GET:
        strcpy(p5, string->text);
        break;
    }
    return result;
}

/* Draws the field, 2 pixels inside the window's edges: a sunken box, the text centered in it or, when
   it is too wide, moved so that the cursor stays inside, and, when state says that the window is
   active, the cursor's cell inverted or, with the whole text selected, all of it. The clip rectangle
   is not used. */
void __cdecl gui_string_draw(winobj *win, gui_string *string, bitmap_clip_rect *clip, uint state)
{
    bitmap *dst;
    bitmap_clip_rect rect;
    int x;
    int y;
    int width;
    int height;
    int len;

    dst = win->draw_bitmap;
    x = win->draw.x;
    y = win->draw.y;
    width = win->draw.width;
    height = win->draw.height;
    len = strlen(string->text);
    rect.x = x + 2;
    rect.y = y + 2;
    rect.width = width - 4;
    rect.height = height - 4;
    /* note: rect cuts off this one's frame, and the next one covers the rest of it */
    bitmap_draw_bevel_rect(dst, &rect, x, y, width, height,
                           string->style[GUI_STYLE_HILITE], string->style[GUI_STYLE_FACE],
                           string->style[GUI_STYLE_SHADOW]);
    bitmap_draw_bevel_rect(dst, &rect, x + 2, y + 2, width - 4, height - 4,
                           string->style[GUI_STYLE_SHADOW], string->style[GUI_STYLE_HILITE],
                           string->style[GUI_STYLE_HILITE]);

    if (width - 6 < len * gui_char_width) {
        if (string->cursor >= 0) {
            if (string->text_x + string->cursor * gui_char_width < x + 5) {
                string->text_x = -string->cursor * gui_char_width + x + 5;
            }
            if (string->text_x + (string->cursor + 1) * gui_char_width > x + width - 5) {
                string->text_x = -(string->cursor + 1) * gui_char_width + x + width - 5;
            }
        }
    } else {
        string->text_x = x + (width - len * gui_char_width) / 2;
    }
    gui_text->draw(gui_font, dst, &rect, string->text_x, y + (height - gui_char_height) / 2,
                   string->style[GUI_STYLE_TEXT], string->style[GUI_STYLE_HILITE], TEXT_PLAIN_CARETS, &rect,
                   string->text);

    string->active = state & WINOBJ_STATE_ACTIVE;
    if (string->active) {
        if (string->cursor >= 0) {
            bitmap_xor_rect(dst, &rect, string->text_x + string->cursor * gui_char_width,
                            y + (height - gui_char_height) / 2, gui_char_width, gui_char_height,
                            string->style[GUI_STYLE_HILITE] ^ string->style[GUI_STYLE_ACTIVE]);
        } else {
            bitmap_xor_rect(dst, &rect, string->text_x, y + (height - gui_char_height) / 2,
                            gui_char_width * len, gui_char_height,
                            string->style[GUI_STYLE_HILITE] ^ string->style[GUI_STYLE_INSET_FACE]);
        }
    }
}

/* Applies one key to the field, redraws it and tells the owner's callback: the cursor keys move the
   cursor, Backspace and Delete remove a character, or the whole text while it is selected, and a
   character that the widget's flags let through goes in at the cursor, in place of a selected text, or
   is dropped when the text is full. Returns 0 when it took the key, -1 for a key it does not know and
   -2 for a character the flags reject; after either nothing is changed, redrawn or told. */
int __cdecl gui_string_key(winobj *win, gui_string *string, int key)
{
    int len;
    int i;

    len = strlen(string->text);
    switch (key) {
    case KEY_HOME:
        string->cursor = 0;
        break;
    case KEY_END:
        string->cursor = len;
        break;
    case KEY_left:
        if (string->cursor < 0) {
            string->cursor = 0;
        } else if (string->cursor > 0) {
            string->cursor--;
        }
        break;
    case KEY_right:
        if (string->cursor < 0) {
            string->cursor = len;
        } else if (string->cursor < len) {
            string->cursor++;
        }
        break;
    case KEY_BACKSPACE:
        if (string->cursor == 0) {
            break;
        }
        string->cursor--;
        /* fall through */
    case KEY_DELETE:
        if (string->cursor < 0) {
            string->text[0] = '\0';
            string->cursor = 0;
        } else if (string->cursor < len) {
            memmove(&string->text[string->cursor], &string->text[string->cursor + 1], len - string->cursor);
        }
        break;
    default:
        if (key < ' ' || (key & 0xff) != key) {
            return -1;
        }
        if (string->flags & GUI_STRING_UPPER) {
            key = key >= 'a' && key <= 'z' ? key - 0x20 : key;
        }
        if (string->flags & GUI_STRING_LOWER) {
            key = key >= 'A' && key <= 'Z' ? key + 0x20 : key;
        }
        if (string->flags & GUI_STRING_ALNUM) {
            if ((string->cursor > 0 || key != '-')
                && (key < '0' || (key > '9' && key < 'A') || (key > 'Z' && key < 'a') || key > 'z')) {
                return -2;
            }
            if (string->cursor == 0 && string->text[0] == '-') {
                return -2;
            }
        }
        if (string->flags & GUI_STRING_DECIMAL) {
            if ((string->cursor > 0 || key != '-') && (key < '0' || key > '9') && key != '.') {
                return -2;
            }
            if (string->cursor == 0 && string->text[0] == '-') {
                return -2;
            }
            if (key == '.') {
                for (i = 0; i < len; i++) {
                    if (string->text[i] == '.') {
                        return -2;
                    }
                }
                /* note: never so, the loop ends at len */
                if (i < len) {
                    return -2;
                }
            }
        }
        if (string->flags & GUI_STRING_INTEGER) {
            if ((string->cursor > 0 || key != '-') && (key < '0' || key > '9')) {
                return -2;
            }
            if (string->cursor == 0 && string->text[0] == '-') {
                return -2;
            }
        }
        if ((string->flags & GUI_STRING_NO_MINUS) && key == '-') {
            return -2;
        }
        if (string->cursor < 0) {
            string->text[0] = '\0';
            string->cursor = 0;
            len = 0;
        }
        if (len < string->max_len) {
            memmove(&string->text[string->cursor + 1], &string->text[string->cursor], len - string->cursor + 1);
            string->text[string->cursor] = (char)key;
            string->cursor++;
        }
        break;
    }
    winobj_draw(win, NULL, 0);
    winobj_refresh(win, NULL, 0);
    if (string->callback != NULL) {
        string->callback(win, GUI_MSG_CHANGED, 12, string->user, string->text, 0, 0, 0);
    }
    return 0;
}

/* Puts the cursor on the character at x, a screen coordinate, when the field is active already and
   from_mouse is not 0; otherwise makes the field the active window with its whole text selected. Then
   redraws it. y and the last parameter are not used. */
void __cdecl gui_string_click(winobj *win, gui_string *string, int x, int y, int from_mouse, int p6)
{
    x -= win->screen.x - win->draw.x;
    if (string->active && from_mouse) {
        string->cursor = (x - string->text_x) / gui_char_width;
        /* note: the first test is unsigned, so a click a character's width or more left of the text goes
           to the end, not to 0 */
        string->cursor = (uint)string->cursor > strlen(string->text) ? strlen(string->text)
            : string->cursor < 0 ? 0 : string->cursor;
    } else {
        if (string->text[0] != '\0') {
            string->cursor = GUI_STRING_ALL;
        } else {
            string->cursor = 0;
        }
        winobj_activate(win);
    }
    winobj_draw(win, NULL, 0);
    winobj_refresh(win, NULL, 0);
}
