#include "rs3d_decls.h"

/* wob_edit.c: INSANE's text field for several lines, with a scroll bar, an "Edit" menu, a selection and a
   clipboard of its own (gui_clipboard), not the system's. The text is kept as an array of lines of 256
   bytes, and the selection is what lies between an anchor and the cursor. The gui's edit dialog
   (gui_get_edit) is made around it, in which Sweet's tools let a script or an object's text be edited. */

/* the widgets' unit of size: 8 pixels of a screen 320 wide, scaled to the root window's width, and at least 16 */
#ifndef GUI_UNIT
#define GUI_UNIT (gui_root->screen.width * 8 / 320 < 16 ? 16 : gui_root->screen.width * 8 / 320)
#endif

/* gui_create_edit's flags */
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

/* winobj_alloc's flags */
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

/* the state a window is drawn with */
#ifndef WINOBJ_STATE_ACTIVE
#define WINOBJ_STATE_ACTIVE 0x4
#endif

/* widget types */
#ifndef GUI_TYPE_MENU
#define GUI_TYPE_MENU 0x1e
#endif
#ifndef GUI_SCROLL_VERTICAL
#define GUI_SCROLL_VERTICAL 0x29
#endif

/* messages */
#ifndef WINOBJ_MSG_DRAW
#define WINOBJ_MSG_DRAW 0
#endif
#ifndef GUI_MSG_BUTTON_DOWN
#define GUI_MSG_BUTTON_DOWN 1
#endif
#ifndef GUI_MSG_MOUSE_MOVE
#define GUI_MSG_MOUSE_MOVE 2
#endif
#ifndef GUI_MSG_KEY
#define GUI_MSG_KEY 3
#endif
#ifndef WINOBJ_MSG_LAYOUT
#define WINOBJ_MSG_LAYOUT 4
#endif
#ifndef GUI_MSG_ACTION
#define GUI_MSG_ACTION 5
#endif
#ifndef GUI_MSG_EDIT_INPUT
#define GUI_MSG_EDIT_INPUT 8
#endif
#ifndef GUI_MSG_AFTER_DRAW
#define GUI_MSG_AFTER_DRAW 10
#endif
#ifndef GUI_MSG_SET
#define GUI_MSG_SET 11
#endif
#ifndef GUI_MSG_GET_ALLOCATED
#define GUI_MSG_GET_ALLOCATED 13
#endif

/* the codes of messages to and from the scroll bar */
#ifndef GUI_SET_VALUE_MAX
#define GUI_SET_VALUE_MAX 15
#endif
#ifndef GUI_SET_PAGE_TOTAL
#define GUI_SET_PAGE_TOTAL 16
#endif
#ifndef GUI_ACTION_DRAG
#define GUI_ACTION_DRAG 7
#endif

/* the colors of a widget's style */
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

/* the text service's flags */
#ifndef TEXT_FILL_BACKGROUND
#define TEXT_FILL_BACKGROUND 0x10
#endif
#ifndef TEXT_PLAIN_CARETS
#define TEXT_PLAIN_CARETS 0x80
#endif

/* keys */
#ifndef KEY_BACKSPACE
#define KEY_BACKSPACE 0x8
#endif
#ifndef KEY_TAB
#define KEY_TAB 0x9
#endif
#ifndef KEY_RETURN
#define KEY_RETURN 0xd
#endif
#ifndef KEY_F1
#define KEY_F1 0x13b
#endif
#ifndef KEY_F2
#define KEY_F2 0x13c
#endif
#ifndef KEY_F3
#define KEY_F3 0x13d
#endif
#ifndef KEY_F4
#define KEY_F4 0x13e
#endif
#ifndef KEY_F5
#define KEY_F5 0x13f
#endif
#ifndef KEY_F6
#define KEY_F6 0x140
#endif
#ifndef KEY_F7
#define KEY_F7 0x141
#endif
#ifndef KEY_F8
#define KEY_F8 0x142
#endif
#ifndef KEY_F9
#define KEY_F9 0x143
#endif
#ifndef KEY_F10
#define KEY_F10 0x144
#endif
#ifndef KEY_HOME
#define KEY_HOME 0x147
#endif
#ifndef KEY_up
#define KEY_up 0x148
#endif
#ifndef KEY_pgup
#define KEY_pgup 0x149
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
#ifndef KEY_down
#define KEY_down 0x150
#endif
#ifndef KEY_pgdn
#define KEY_pgdn 0x151
#endif
#ifndef KEY_INSERT
#define KEY_INSERT 0x152
#endif
#ifndef KEY_DELETE
#define KEY_DELETE 0x153
#endif
#ifndef KEY_LEFT_SHIFT
#define KEY_LEFT_SHIFT 0x164
#endif
#ifndef KEY_RIGHT_SHIFT
#define KEY_RIGHT_SHIFT 0x165
#endif
#ifndef KEY_MOD_ALT
#define KEY_MOD_ALT 0x4000
#endif

/* the items of gui_edit_menu */
#ifndef GUI_EDIT_MENU_CUT
#define GUI_EDIT_MENU_CUT 0
#endif
#ifndef GUI_EDIT_MENU_COPY
#define GUI_EDIT_MENU_COPY 1
#endif
#ifndef GUI_EDIT_MENU_PASTE
#define GUI_EDIT_MENU_PASTE 2
#endif
#ifndef GUI_EDIT_MENU_GOTO
#define GUI_EDIT_MENU_GOTO 4
#endif
#ifndef GUI_EDIT_MENU_COUNT
#define GUI_EDIT_MENU_COUNT 5
#endif

/* the bytes one line takes in the text and in the clipboard, its terminator with them */
#ifndef GUI_EDIT_LINE_SIZE
#define GUI_EDIT_LINE_SIZE 256
#endif
#ifndef GUI_EDIT_TAB_WIDTH
#define GUI_EDIT_TAB_WIDTH 3
#endif

/* how far the view scrolls sideways when the cursor leaves it on the left and on the right */
#ifndef GUI_EDIT_LEFT_STEP
#define GUI_EDIT_LEFT_STEP(edit) \
    ((edit)->scroll_col < (edit)->view_cols / 3 ? (edit)->scroll_col : (edit)->view_cols / 3)
#endif
#ifndef GUI_EDIT_RIGHT_STEP
#define GUI_EDIT_RIGHT_STEP(edit) \
    (GUI_EDIT_LINE_SIZE - (edit)->view_cols - (edit)->scroll_col < (edit)->view_cols / 4 \
         ? GUI_EDIT_LINE_SIZE - (edit)->view_cols - (edit)->scroll_col \
         : (edit)->view_cols / 4)
#endif

/* Creates a multi-line text field with a scroll bar on its right and an "Edit" menu above its text, and stores its
   window through win unless that is NULL. text (or NULL) is copied, split into lines at its newlines: carriage returns
   are dropped, and so is what exceeds 255 characters in a line or max_lines lines. style NULL is the default style;
   callback (or NULL) is offered every message first; flag GUI_ACTIVATE makes the field the active window. Returns
   winobj_alloc's status; the scroll bar's and the menu's are not looked at. */
int __cdecl gui_create_edit(void **win, int type, void *parent, int x, int y, int width, int height, gui_proc callback,
                            void *user, uint flags, void *style, char *text, int max_lines)
{
    int err = 0;
    uint win_flags;
    void *window;
    winobj *obj;
    gui_edit *edit;

    win_flags = (parent != NULL ? WINOBJ_IN_PARENT_BITMAP : 0) |
                ((flags & GUI_INSIDE_MARGINS) != 0 ? WINOBJ_INSIDE_MARGINS : 0) |
                ((flags & GUI_SCALE_X) != 0 ? WINOBJ_SCALE_X : 0) |
                ((flags & GUI_SCALE_Y) != 0 ? WINOBJ_SCALE_Y : 0) |
                ((flags & GUI_SCALE_WIDTH) != 0 ? WINOBJ_SCALE_WIDTH : 0) |
                ((flags & GUI_SCALE_HEIGHT) != 0 ? WINOBJ_SCALE_HEIGHT : 0) |
                ((flags & GUI_ADD_WIDTH) != 0 ? WINOBJ_ADD_WIDTH : 0) |
                ((flags & GUI_ADD_HEIGHT) != 0 ? WINOBJ_ADD_HEIGHT : 0) |
                ((flags & GUI_FROM_RIGHT) != 0 ? WINOBJ_FROM_RIGHT : 0) |
                ((flags & GUI_FROM_BOTTOM) != 0 ? WINOBJ_FROM_BOTTOM : 0);
    err = winobj_alloc(&window, parent, x, y, width, height, gui_edit_proc, NULL, win_flags, NULL,
                       max_lines * GUI_EDIT_LINE_SIZE + sizeof(gui_edit));
    if (err == 0) {
        obj = window;
        edit = obj->widget;
        if (win != NULL) {
            *win = window;
        }
        edit->callback = callback;
        edit->flags = flags;
        edit->user = user;
        edit->type = (uchar)type;
        edit->style = style != NULL ? style : gui_default_style;
        edit->max_lines = max_lines;
        edit->text_x = obj->draw.x + 4;
        edit->text_y = obj->draw.y + GUI_UNIT + 3;
        edit->text_width = obj->draw.width - GUI_UNIT - 10;
        edit->text_height = obj->draw.height - GUI_UNIT - 7;
        edit->scroll_col = 0;
        edit->scroll_line = 0;
        edit->anchor_col = 0;
        edit->anchor_line = 0;
        edit->cursor_col = 0;
        edit->cursor_line = 0;
        edit->view_cols = edit->text_width / gui_char_width;
        edit->view_lines = edit->text_height / gui_char_height;
        edit->cursor_on_text = 1;
        edit->active = 0;
        edit->num_lines = 0;
        if (text != NULL && *text != '\0') {
            int col = 0;
            char *at = text;

            memory_fill(edit->lines, 0, max_lines * GUI_EDIT_LINE_SIZE);
            for (edit->num_lines = 0; edit->num_lines < max_lines && *at != '\0'; edit->num_lines++) {
                char *out = &edit->lines[edit->num_lines * GUI_EDIT_LINE_SIZE];
                uchar c;

                while ((c = *at) != '\0') {
                    at++;
                    if (c == '\n') {
                        break;
                    }
                    if (c != '\r' && col < GUI_EDIT_LINE_SIZE - 1) {
                        *out = c;
                        out++;
                        col++;
                    }
                }
                col = 0;
            }
        }
        gui_create_scroll(&edit->scroll_bar, GUI_SCROLL_VERTICAL, window,
                          obj->draw.width - GUI_UNIT - 2 - obj->draw.width + GUI_UNIT,
                          GUI_UNIT + 1, GUI_UNIT,
                          obj->draw.height - GUI_UNIT - 4 - obj->draw.height, gui_edit_scroll_proc, window,
                          GUI_FROM_RIGHT | GUI_ADD_HEIGHT, style, 0, max_lines, edit->view_lines, max_lines,
                          edit->view_lines);
        gui_create_menu(&edit->menu, GUI_TYPE_MENU, window, 4, 1, GUI_UNIT * 4, GUI_UNIT,
                        gui_edit_menu_proc, window, 0, style, "Edit", KEY_MOD_ALT | 'e', gui_edit_menu,
                        GUI_EDIT_MENU_COUNT, gui_edit_menu_keys);
        if ((flags & GUI_ACTIVATE) != 0) {
            winobj_activate(window);
        }
        gui_edit_update_scroll(window, edit);
    }
    return err;
}

/* The text field's message proc. Every message goes to the owner's callback first, and one it answers with 1 ends
   there. Of the rest it draws the field, passes clicks, drags and keys on (drags and keys only while the field is
   active), lays the text out in the new rectangle p6 points to, which also puts the cursor back in the view's first
   cell, and for GUI_MSG_GET_ALLOCATED stores through p5 a new string of all lines, a newline behind each, for the
   caller to free. That one returns 0, or -101 when there are no lines or no memory. A click returns 1, and so does
   a key or any move of the mouse while the field is active; drawing and layout return 2, and any other message what
   the callback returned, or 0. */
int __cdecl gui_edit_proc(void *win, int msg, int code, void *user, void *p5, int p6, int p7, int p8)
{
    winobj *obj = win;
    gui_edit *edit = obj->widget;
    int result = 0;
    int line;

    if (edit->callback != NULL) {
        int owner_result = edit->callback(win, msg, code, edit->user, p5, p6, p7, p8);

        if (owner_result == 1) {
            return owner_result;
        }
        if (owner_result != result) {
            result = owner_result;
        }
    }
    switch (msg) {
    case WINOBJ_MSG_DRAW:
        gui_edit_draw(win, edit, p5, p6);
        if ((edit->flags & GUI_AFTER_DRAW) != 0 && edit->callback != NULL) {
            edit->callback(win, GUI_MSG_AFTER_DRAW, code, edit->user, p5, p6, p7, p8);
        }
        return 2;

    case GUI_MSG_MOUSE_MOVE:
        if (edit->active != 0) {
            uint buttons;

            mouse_input->Read(NULL, NULL, &buttons, 0);
            if (buttons != 0) {
                gui_edit_click(win, edit, (int)p5, p6, 1, 1);
            }
            return 1;
        }
        break;

    case GUI_MSG_BUTTON_DOWN:
        gui_edit_click(win, edit, (int)p5, p6, p7, p8);
        return 1;

    case GUI_MSG_KEY:
        if (edit->active != 0) {
            gui_edit_key(win, edit, (int)p5);
            return 1;
        }
        break;

    case GUI_MSG_GET_ALLOCATED: {
        char **text = p5;
        int text_len = 0;

        for (line = 0; line < edit->num_lines; line++) {
            text_len += strlen(gui_edit_char_at(edit->lines, 0, line)) + strlen("\n");
        }
        if (text_len != 0) {
            *text = gui_memory->alloc(text_len + 1, "F:\\btm\\INSANE\\source\\WINDOW\\Wob_edit.c", 331);
            if (*text != NULL) {
                **text = '\0';
                for (line = 0; line < edit->num_lines; line++) {
                    strcat(*text, gui_edit_char_at(edit->lines, 0, line));
                    strcat(*text, "\n");
                }
                return 0;
            }
        }
        return -101;
    }

    case WINOBJ_MSG_LAYOUT: {
        bitmap_clip_rect *rect = (bitmap_clip_rect *)p6;

        edit->text_x = rect->x + 4;
        edit->text_y = rect->y + GUI_UNIT + 3;
        edit->text_width = rect->width - GUI_UNIT - 10;
        edit->text_height = rect->height - GUI_UNIT - 7;
        /* note: the anchor goes to the text's start and the cursor to the view's, so in a scrolled view the text
           between them is selected */
        edit->anchor_col = 0;
        edit->anchor_line = 0;
        edit->cursor_col = 0;
        edit->cursor_line = 0;
        edit->view_cols = edit->text_width / gui_char_width;
        edit->view_lines = edit->text_height / gui_char_height;
        edit->cursor_on_text = 1;
        return 2;
    }
    }
    return result;
}

/* Draws the field, clipped to clip (NULL for no clipping): its frame, a filled title bar while it is active, the
   cursor's line and column, the visible lines, and over them, inverted, the selection and the cursor, a block on the
   text and right behind a line's last character, a frame farther out and below the last line. It also takes from state
   whether the field is active. */
void __cdecl gui_edit_draw(winobj *win, gui_edit *edit, bitmap_clip_rect *clip, uint state)
{
    bitmap *target = win->draw_bitmap;
    int win_x = win->draw.x;
    int win_y = win->draw.y;
    int win_width = win->draw.width;
    int win_height = win->draw.height;
    bitmap_clip_rect text_rect;
    int rows;
    int row;
    int start_col;
    int start_line;
    int end_col;
    int end_line;

    bitmap_draw_bevel_rect(target, clip, win_x, win_y, win_width, win_height, edit->style[GUI_STYLE_HILITE],
                           edit->style[GUI_STYLE_FACE], edit->style[GUI_STYLE_SHADOW]);
    bitmap_draw_bevel_rect(target, clip, edit->text_x - 2, edit->text_y - 2, edit->text_width + 4,
                           edit->text_height + 4, edit->style[GUI_STYLE_SHADOW], edit->style[GUI_STYLE_HILITE],
                           edit->style[GUI_STYLE_HILITE]);
    edit->active = state & WINOBJ_STATE_ACTIVE;
    if (edit->active != 0) {
        bitmap_fill_rect(target, clip, win_x + 2, win_y + 3, win_width - 4, GUI_UNIT - 4,
                         edit->style[GUI_STYLE_INSET_FACE]);
    }
    gui_text->printf(gui_font, target, clip, win_x + GUI_UNIT * 4 + GUI_UNIT + 4, win_y + 5,
                     edit->style[GUI_STYLE_TEXT], edit->style[GUI_STYLE_INSET_FACE], TEXT_FILL_BACKGROUND, NULL,
                     "Line: %3d, Col: %3d   ", edit->scroll_line + edit->cursor_line + 1,
                     edit->scroll_col + edit->cursor_col + 1);

    text_rect.x = edit->text_x;
    text_rect.y = edit->text_y;
    text_rect.width = edit->text_width;
    text_rect.height = edit->text_height;
    if (clip != NULL && rect_intersect(&text_rect, &text_rect, clip) != 0) {
        return;
    }
    clip = &text_rect;

    rows = edit->num_lines - edit->scroll_line < edit->view_lines ? edit->num_lines - edit->scroll_line
                                                                  : edit->view_lines;
    for (row = 0; row < rows; row++) {
        char *line_text = &edit->lines[(edit->scroll_line + row) * GUI_EDIT_LINE_SIZE];

        if ((uint)edit->scroll_col < strlen(line_text)) {
            gui_text->draw(gui_font, target, clip, edit->text_x, edit->text_y + row * gui_char_height,
                           edit->style[GUI_STYLE_TEXT], edit->style[GUI_STYLE_HILITE],
                           TEXT_FILL_BACKGROUND | TEXT_PLAIN_CARETS, NULL, line_text + edit->scroll_col);
        }
    }

    if (edit->anchor_line < edit->cursor_line + edit->scroll_line) {
        start_col = edit->anchor_col;
        start_line = edit->anchor_line;
        end_col = edit->cursor_col + edit->scroll_col;
        end_line = edit->cursor_line + edit->scroll_line;
    } else if (edit->anchor_line > edit->cursor_line + edit->scroll_line) {
        end_col = edit->anchor_col;
        end_line = edit->anchor_line;
        start_col = edit->cursor_col + edit->scroll_col;
        start_line = edit->cursor_line + edit->scroll_line;
    } else {
        start_line = end_line = edit->anchor_line;
        start_col = edit->anchor_col < edit->cursor_col + edit->scroll_col ? edit->anchor_col
                                                                           : edit->cursor_col + edit->scroll_col;
        end_col = edit->anchor_col > edit->cursor_col + edit->scroll_col ? edit->anchor_col
                                                                         : edit->cursor_col + edit->scroll_col;
    }
    if (start_line < end_line) {
        int line;

        bitmap_xor_rect(target, clip, edit->text_x + (start_col - edit->scroll_col) * gui_char_width,
                        edit->text_y + (start_line - edit->scroll_line) * gui_char_height, edit->text_width,
                        gui_char_height, edit->style[GUI_STYLE_HILITE] ^ edit->style[GUI_STYLE_INSET_FACE]);
        bitmap_xor_rect(target, clip, edit->text_x, edit->text_y + (end_line - edit->scroll_line) * gui_char_height,
                        (end_col - edit->scroll_col) * gui_char_width, gui_char_height,
                        edit->style[GUI_STYLE_HILITE] ^ edit->style[GUI_STYLE_INSET_FACE]);
        for (line = start_line + 1; line < end_line; line++) {
            bitmap_xor_rect(target, clip, edit->text_x, edit->text_y + (line - edit->scroll_line) * gui_char_height,
                            edit->text_width, gui_char_height,
                            edit->style[GUI_STYLE_HILITE] ^ edit->style[GUI_STYLE_INSET_FACE]);
        }
    } else {
        bitmap_xor_rect(target, clip, edit->text_x + (start_col - edit->scroll_col) * gui_char_width,
                        edit->text_y + (end_line - edit->scroll_line) * gui_char_height,
                        (end_col - start_col) * gui_char_width, gui_char_height,
                        edit->style[GUI_STYLE_HILITE] ^ edit->style[GUI_STYLE_INSET_FACE]);
    }

    if (edit->cursor_on_text != 0) {
        bitmap_xor_rect(target, clip, edit->text_x + edit->cursor_col * gui_char_width,
                        edit->text_y + edit->cursor_line * gui_char_height, gui_char_width, gui_char_height,
                        edit->style[GUI_STYLE_HILITE] ^ edit->style[GUI_STYLE_ACTIVE]);
    } else {
        bitmap_xor_rect_frame(target, clip, edit->text_x + edit->cursor_col * gui_char_width,
                              edit->text_y + edit->cursor_line * gui_char_height, gui_char_width, gui_char_height,
                              edit->style[GUI_STYLE_HILITE] ^ edit->style[GUI_STYLE_ACTIVE]);
    }
}

/* Makes the field the active window and, where the screen point x, y lies in its text area, moves the cursor to the
   cell there. The selection's anchor goes with the cursor when a mouse button is down now (buttons) and none was before
   (prev_buttons); otherwise it stays, and the text from it to the cursor is selected. The field is redrawn in every
   case. */
void __cdecl gui_edit_click(winobj *win, gui_edit *edit, int x, int y, int buttons, int prev_buttons)
{
    winobj_activate(win);
    x -= win->screen.x - win->draw.x;
    y -= win->screen.y - win->draw.y;
    if (x >= edit->text_x && x < edit->text_x + edit->text_width && y >= edit->text_y &&
        y < edit->text_y + edit->text_height) {
        edit->cursor_col = (x - edit->text_x) / gui_char_width;
        edit->cursor_line = (y - edit->text_y) / gui_char_height;
        if (buttons != 0 && prev_buttons == 0) {
            edit->anchor_col = edit->cursor_col + edit->scroll_col;
            edit->anchor_line = edit->cursor_line + edit->scroll_line;
        }
        edit->cursor_on_text =
            edit->scroll_line + edit->cursor_line < edit->num_lines &&
            edit->scroll_col + edit->cursor_col <
                gui_edit_line_length(gui_edit_char_at(edit->lines, 0, edit->cursor_line + edit->scroll_line)) + 1;
    }
    winobj_draw(win, NULL, 0);
    winobj_refresh(win, NULL, 0);
}

/* Applies one key to the text. Return splits the line, Backspace removes the character before the cursor, Delete
   cuts the selection to the clipboard or, without one, removes the character at the cursor, Tab inserts spaces up to
   the next multiple of three columns, Insert pastes the clipboard, the function keys F1 to F10 do nothing, and any
   other key without a case of its own is inserted as its low byte; Tab and these insert nothing where the line is
   full. Home goes to the line's start, pressed again to the view's first line, and again to the text's; End goes to
   the line's end, pressed again to the text's last line, and again to the view's last. A cursor key, Home, End, Page Up
   or Page Down pressed with shift leaves the selection's anchor where it is; any other key, and these without shift,
   move it to the cursor. The field is redrawn, but while more keys wait only for every fourth, and the owner's
   callback gets GUI_MSG_EDIT_INPUT, whether or not the text changed. */
void __cdecl gui_edit_key(void *win, gui_edit *edit, int key)
{
    int shift = 0;
    int old_scroll_line = edit->scroll_line;
    int old_num_lines = edit->num_lines;
    char *line;
    int step;

    shift = keyboard_input->Query(KEY_LEFT_SHIFT) != 0 || keyboard_input->Query(KEY_RIGHT_SHIFT) != 0;
    line = gui_edit_char_at(edit->lines, 0, edit->cursor_line + edit->scroll_line);
    switch (key) {
    case KEY_F1:
    case KEY_F2:
    case KEY_F3:
    case KEY_F4:
    case KEY_F5:
    case KEY_F6:
    case KEY_F7:
    case KEY_F8:
    case KEY_F9:
    case KEY_F10:
        break;

    case KEY_pgup:
        edit->scroll_line =
            edit->scroll_line - edit->view_lines < 0 ? 0 : edit->scroll_line - edit->view_lines;
        break;

    case KEY_pgdn:
        /* note: nothing stops the view at the text's end or at max_lines */
        edit->scroll_line += edit->view_lines;
        break;

    case KEY_HOME:
        if (gui_edit_last_key != KEY_HOME) {
            edit->scroll_col = 0;
            edit->cursor_col = 0;
        } else if (gui_edit_prev_key != KEY_HOME) {
            edit->cursor_line = 0;
        } else {
            edit->scroll_line = 0;
        }
        break;

    case KEY_END:
        if (gui_edit_last_key == KEY_END) {
            if (gui_edit_prev_key != KEY_END) {
                edit->scroll_line =
                    edit->num_lines - edit->view_lines < 0 ? 0 : edit->num_lines - edit->view_lines;
                edit->cursor_line = edit->num_lines - edit->scroll_line - 1;
            } else {
                edit->cursor_line = edit->view_lines - 1;
            }
        }
        edit->scroll_col = 0;
        edit->cursor_col =
            gui_edit_line_length(gui_edit_char_at(edit->lines, 0, edit->cursor_line + edit->scroll_line));
        if (edit->cursor_col > edit->view_cols - 1) {
            edit->scroll_col = edit->cursor_col - edit->view_cols + 1;
            edit->cursor_col = edit->view_cols - 1;
        }
        break;

    case KEY_up:
        if (edit->cursor_line > 0) {
            edit->cursor_line--;
        } else if (edit->scroll_line > 0) {
            edit->scroll_line--;
        }
        break;

    case KEY_down:
        if (edit->cursor_line < edit->view_lines - 1) {
            edit->cursor_line++;
        } else if (edit->scroll_line < edit->max_lines - 1) {
            edit->scroll_line++;
        }
        break;

    case KEY_left:
        if (edit->cursor_col > 0) {
            edit->cursor_col--;
        } else if (edit->scroll_col != 0) {
            step = GUI_EDIT_LEFT_STEP(edit);
            edit->scroll_col -= step;
            edit->cursor_col += step - 1;
        } else if (edit->scroll_line + edit->cursor_line != 0) {
            if (edit->cursor_line > 0) {
                edit->cursor_line--;
            } else if (edit->scroll_line > 0) {
                edit->scroll_line--;
            }
            edit->scroll_col = 0;
            edit->cursor_col =
                gui_edit_line_length(gui_edit_char_at(edit->lines, 0, edit->cursor_line + edit->scroll_line));
            if (edit->cursor_col > edit->view_cols - 1) {
                edit->scroll_col = edit->cursor_col - edit->view_cols + 1;
                edit->cursor_col = edit->view_cols - 1;
            }
        }
        break;

    case KEY_right:
        if (edit->cursor_col < edit->view_cols - 1) {
            edit->cursor_col++;
        } else {
            step = GUI_EDIT_RIGHT_STEP(edit);
            edit->scroll_col += step;
            edit->cursor_col -= step - 1;
        }
        break;

    case KEY_BACKSPACE:
        /* one character to the left, as the left key goes, and then what Delete does without a selection */
        if (edit->scroll_col + edit->cursor_col + edit->cursor_line + edit->scroll_line == 0) {
            break;
        }
        if (edit->cursor_col > 0) {
            edit->cursor_col--;
        } else if (edit->scroll_col != 0) {
            step = GUI_EDIT_LEFT_STEP(edit);
            edit->scroll_col -= step;
            edit->cursor_col += step - 1;
        } else if (edit->scroll_line + edit->cursor_line != 0) {
            if (edit->cursor_line > 0) {
                edit->cursor_line--;
            } else if (edit->scroll_line > 0) {
                edit->scroll_line--;
            }
            edit->scroll_col = 0;
            edit->cursor_col =
                gui_edit_line_length(gui_edit_char_at(edit->lines, 0, edit->cursor_line + edit->scroll_line));
            if (edit->cursor_col > edit->view_cols - 1) {
                edit->scroll_col = edit->cursor_col - edit->view_cols + 1;
                edit->cursor_col = edit->view_cols - 1;
            }
        }
        line = gui_edit_char_at(edit->lines, 0, edit->cursor_line + edit->scroll_line);
        edit->anchor_col = edit->cursor_col + edit->scroll_col;
        edit->anchor_line = edit->cursor_line + edit->scroll_line;
        /* fall through */

    case KEY_DELETE:
        if (edit->anchor_col == edit->cursor_col + edit->scroll_col &&
            edit->anchor_line == edit->cursor_line + edit->scroll_line) {
            if (edit->cursor_col < edit->view_cols - 1) {
                edit->cursor_col++;
            } else {
                step = GUI_EDIT_RIGHT_STEP(edit);
                edit->scroll_col += step;
                edit->cursor_col -= step - 1;
            }
            gui_edit_clip(edit, 0, 1, 0);
        } else {
            gui_edit_clip(edit, 1, 1, 0);
        }
        break;

    case KEY_INSERT:
        gui_edit_paste(edit);
        break;

    case KEY_RETURN:
        if (gui_edit_insert_lines(edit, edit->scroll_line + edit->cursor_line, 1) == 0) {
            /* note: the line is not padded first, so with the cursor past its end the new line gets what the buffer
               holds there */
            char *split_at = gui_edit_char_at(line, edit->scroll_col + edit->cursor_col, 0);

            strcpy(line + GUI_EDIT_LINE_SIZE, split_at);
            *split_at = '\0';
            if (edit->cursor_line < edit->view_lines - 1) {
                edit->cursor_line++;
            } else if (edit->scroll_line < edit->max_lines - 1) {
                edit->scroll_line++;
            }
            edit->scroll_col = 0;
            edit->cursor_col = 0;
        }
        break;

    default:
        key &= 0xfff;
        if (edit->num_lines <= edit->scroll_line + edit->cursor_line &&
            edit->scroll_line + edit->cursor_line < edit->max_lines) {
            while (edit->num_lines <= edit->scroll_line + edit->cursor_line && edit->num_lines < edit->max_lines) {
                edit->lines[edit->num_lines * GUI_EDIT_LINE_SIZE] = '\0';
                edit->num_lines++;
            }
        }
        gui_edit_pad_line(edit, edit->scroll_col + edit->cursor_col, edit->scroll_line + edit->cursor_line);
        if (key == KEY_TAB) {
            int spaces = GUI_EDIT_TAB_WIDTH - (edit->scroll_col + edit->cursor_col) % GUI_EDIT_TAB_WIDTH;

            if (strlen(line) + spaces < GUI_EDIT_LINE_SIZE) {
                char *tab_end = gui_edit_char_at(line, edit->scroll_col + edit->cursor_col + spaces, 0);
                char *tab_at = gui_edit_char_at(line, edit->scroll_col + edit->cursor_col, 0);

                memmove(tab_end, tab_at, gui_edit_line_length(tab_at) + 1);
                memory_fill(tab_at, ' ', spaces);
                while (spaces != 0) {
                    if (edit->cursor_col < edit->view_cols - 1) {
                        edit->cursor_col++;
                    } else {
                        step = GUI_EDIT_RIGHT_STEP(edit);
                        edit->scroll_col += step;
                        edit->cursor_col -= step - 1;
                    }
                    spaces--;
                }
            }
        } else if (strlen(line) + 2 < GUI_EDIT_LINE_SIZE) {
            char *insert_at = gui_edit_char_at(line, edit->scroll_col + edit->cursor_col, 0);

            memmove(insert_at + 1, insert_at, gui_edit_line_length(insert_at) + 1);
            *insert_at = (char)key;
            if (edit->cursor_col < edit->view_cols - 1) {
                edit->cursor_col++;
            } else {
                step = GUI_EDIT_RIGHT_STEP(edit);
                edit->scroll_col += step;
                edit->cursor_col -= step - 1;
            }
        }
        break;
    }

    if (!shift || (key != KEY_up && key != KEY_down && key != KEY_left && key != KEY_right && key != KEY_HOME &&
                   key != KEY_END && key != KEY_pgup && key != KEY_pgdn)) {
        edit->anchor_col = edit->cursor_col + edit->scroll_col;
        edit->anchor_line = edit->cursor_line + edit->scroll_line;
    }
    edit->cursor_on_text =
        edit->scroll_line + edit->cursor_line < edit->num_lines &&
        edit->scroll_col + edit->cursor_col <
            gui_edit_line_length(gui_edit_char_at(edit->lines, 0, edit->cursor_line + edit->scroll_line)) + 1;
    gui_edit_prev_key = gui_edit_last_key;
    gui_edit_last_key = key;
    if (old_scroll_line != edit->scroll_line || old_num_lines != edit->num_lines) {
        gui_edit_update_scroll(win, edit);
    }
    if (keyboard_input->Read(0) == 0 || (gui_edit_key_count++ & 3) == 0) {
        winobj_draw(win, NULL, 0);
        winobj_refresh(win, NULL, 0);
    }
    if (edit->callback != NULL) {
        edit->callback(win, GUI_MSG_EDIT_INPUT, 13, edit->user, NULL, 0, 0, 0);
    }
}

/* Inserts the clipboard's lines, always as whole lines, before the cursor's line and moves the cursor down to the
   line behind them. Nothing is pasted when the clipboard is empty or the lines do not fit in max_lines. */
void __cdecl gui_edit_paste(gui_edit *edit)
{
    if (gui_clipboard_lines != 0 && gui_clipboard != NULL &&
        gui_edit_insert_lines(edit, edit->scroll_line + edit->cursor_line, gui_clipboard_lines) == 0) {
        memory_copy(gui_edit_char_at(edit->lines, 0, edit->cursor_line + edit->scroll_line), gui_clipboard,
                    gui_clipboard_lines * GUI_EDIT_LINE_SIZE);
        gui_edit_set_cursor(edit, edit->scroll_col + edit->cursor_col,
                            edit->scroll_line + edit->cursor_line + gui_clipboard_lines);
    }
}

/* Moves the cursor to a column and line of the text, both counted from 0, and the selection's anchor with it, which
   ends a selection. The view scrolls where it has to, so that the cursor shows, and with it the line above and the
   column on its left. */
void __cdecl gui_edit_set_cursor(gui_edit *edit, int col, int line)
{
    if (line - 1 < edit->scroll_line) {
        edit->scroll_line = line - 1;
    } else if (line + 1 - edit->view_lines > edit->scroll_line) {
        edit->scroll_line = line + 1 - edit->view_lines;
    }
    if (col - 1 < edit->scroll_col) {
        edit->scroll_col = col - 1;
    } else if (col + 1 - edit->view_cols > edit->scroll_col) {
        edit->scroll_col = col + 1 - edit->view_cols;
    }
    if (edit->scroll_col < 0) {
        edit->scroll_col = 0;
    }
    if (edit->scroll_line < 0) {
        edit->scroll_line = 0;
    }
    edit->cursor_col = col - edit->scroll_col;
    edit->cursor_line = line - edit->scroll_line;
    edit->anchor_col = edit->cursor_col + edit->scroll_col;
    edit->anchor_line = edit->cursor_line + edit->scroll_line;
}

/* Works on the text between the selection's anchor and the cursor: copy puts it on the clipboard in place of what was
   there, and remove then takes it out of the text and leaves the cursor where it began. With whole_line an empty
   selection stands for the cursor's line. Neither happens when there is nothing to take, or when what the first line
   holds from the selection's start on and what the last holds from its end on come to 256 characters or more. Without
   memory for the copy the clipboard is left empty, and remove takes the text out all the same. */
void __cdecl gui_edit_clip(gui_edit *edit, int copy, int remove, int whole_line)
{
    int start_col;
    int start_line;
    int end_col;
    int end_line;
    int row;
    char *start;
    char *end;

    if (edit->anchor_line < edit->cursor_line + edit->scroll_line) {
        start_col = edit->anchor_col;
        start_line = edit->anchor_line;
        end_col = edit->cursor_col + edit->scroll_col;
        end_line = edit->cursor_line + edit->scroll_line;
    } else if (edit->anchor_line > edit->cursor_line + edit->scroll_line) {
        end_col = edit->anchor_col;
        end_line = edit->anchor_line;
        start_col = edit->cursor_col + edit->scroll_col;
        start_line = edit->cursor_line + edit->scroll_line;
    } else {
        start_col = edit->cursor_col + edit->scroll_col < edit->anchor_col ? edit->cursor_col + edit->scroll_col
                                                                           : edit->anchor_col;
        end_col = edit->cursor_col + edit->scroll_col > edit->anchor_col ? edit->cursor_col + edit->scroll_col
                                                                         : edit->anchor_col;
        end_line = start_line = edit->anchor_line;
    }
    if (whole_line != 0 && start_col == end_col && start_line == end_line) {
        start_col = 0;
        end_col = 0;
        end_line++;
    }
    /* an end past its line's text takes the line break with it */
    if (end_col > gui_edit_line_length(gui_edit_char_at(edit->lines, 0, end_line))) {
        end_col = 0;
        end_line++;
    }
    if (end_line >= edit->num_lines) {
        end_line = edit->num_lines - 1;
        end_col = gui_edit_line_length(gui_edit_char_at(edit->lines, 0, end_line));
    }
    gui_edit_pad_line(edit, start_col, start_line);
    start = gui_edit_char_at(edit->lines, start_col, start_line);
    end = gui_edit_char_at(edit->lines, end_col, end_line);
    if (end > start && strlen(start) + strlen(end) < GUI_EDIT_LINE_SIZE) {
        if (copy != 0) {
            if (gui_clipboard != NULL) {
                gui_memory->free(gui_clipboard, "F:\\btm\\INSANE\\source\\WINDOW\\Wob_edit.c", 994);
                gui_clipboard = NULL;
            }
            gui_clipboard = gui_memory->alloc((end_line - start_line + 1) * GUI_EDIT_LINE_SIZE,
                                              "F:\\btm\\INSANE\\source\\WINDOW\\Wob_edit.c", 996);
            if (gui_clipboard != NULL) {
                memory_fill(gui_clipboard, 0, (end_line - start_line + 1) * GUI_EDIT_LINE_SIZE);
                gui_clipboard_lines = end_line - start_line + (end_col != 0);
                if (start_line == end_line) {
                    strncpy(gui_clipboard, start, end - start);
                    gui_clipboard[end - start] = '\0';
                } else {
                    strcpy(gui_clipboard, gui_edit_char_at(edit->lines, start_col, start_line));
                    for (row = 1; row <= end_line - start_line; row++) {
                        strcpy(gui_clipboard + row * GUI_EDIT_LINE_SIZE,
                               gui_edit_char_at(edit->lines, 0, start_line + row));
                    }
                    gui_clipboard[end + (end_line - start_line) * GUI_EDIT_LINE_SIZE -
                                  gui_edit_char_at(edit->lines, 0, end_line)] = '\0';
                }
            }
        }
        if (remove != 0) {
            /* note: the two can overlap, which strcpy does not promise to handle, and the test above leaves start_col
               out, so the joined line can come out longer than 255 characters and run on into the next */
            strcpy(start, end);
            if (end_line > start_line) {
                memmove(gui_edit_char_at(edit->lines, 0, start_line + 1),
                        gui_edit_char_at(edit->lines, 0, end_line + 1),
                        (edit->num_lines - end_line - 1) * GUI_EDIT_LINE_SIZE);
                edit->num_lines -= end_line - start_line;
            }
            gui_edit_set_cursor(edit, start_col, start_line);
        }
    }
}

/* Appends spaces to a line until it is col characters long; a line that long already is left alone. */
void __cdecl gui_edit_pad_line(gui_edit *edit, int col, int line)
{
    char *text = gui_edit_char_at(edit->lines, 0, line);
    int len = gui_edit_line_length(text);

    if (len < col) {
        /* note: nothing writes a terminator behind the spaces: it is there only where the buffer still holds zeros */
        memory_fill(text + strlen(text), ' ', col - len);
    }
}

/* Moves the lines from line on down by count, to make room for new ones; the gap keeps its old text until the caller
   writes over it. A line past the text's end is first reached by appending empty lines. Returns 0, or -1 when the text
   would get more than max_lines lines; the lines appended before that stay. */
int __cdecl gui_edit_insert_lines(gui_edit *edit, int line, int count)
{
    char *src;
    char *dst;

    if (line >= edit->num_lines && line < edit->max_lines) {
        while (edit->num_lines <= line && edit->num_lines < edit->max_lines) {
            edit->lines[edit->num_lines * GUI_EDIT_LINE_SIZE] = '\0';
            edit->num_lines++;
        }
    }
    if (edit->num_lines + count > edit->max_lines) {
        return -1;
    }
    /* note: with line at max_lines or above and room for count lines left, the size below is negative */
    src = gui_edit_char_at(edit->lines, 0, line);
    dst = gui_edit_char_at(edit->lines, 0, line + count);
    memmove(dst, src, (edit->num_lines - line) * GUI_EDIT_LINE_SIZE);
    edit->num_lines += count;
    return 0;
}

/* Returns the length of the text at line, up to its terminator. */
int __cdecl gui_edit_line_length(char *line)
{
    return strlen(line);
}

/* Returns the address of a column of a line, both counted from 0, in a text of 256 bytes a line. Nothing is checked. */
char *__cdecl gui_edit_char_at(char *lines, int col, int line)
{
    return lines + line * GUI_EDIT_LINE_SIZE + col;
}

/* Tells the scroll bar the view's first line, how far it can go, the lines a view holds and the lines there are, which
   take in the empty ones a view past the text's end shows. */
void __cdecl gui_edit_update_scroll(void *win, gui_edit *edit)
{
    winobj *bar;
    int total_lines = edit->num_lines > edit->scroll_line + edit->view_lines ? edit->num_lines
                                                                             : edit->scroll_line + edit->view_lines;

    bar = edit->scroll_bar;
    if (bar->proc != NULL) {
        bar->proc(bar, GUI_MSG_SET, GUI_SET_VALUE_MAX, NULL, (void *)edit->scroll_line,
                  total_lines - edit->view_lines < 0 ? 0 : total_lines - edit->view_lines, 0, 0);
    }
    bar = edit->scroll_bar;
    if (bar->proc != NULL) {
        bar->proc(bar, GUI_MSG_SET, GUI_SET_PAGE_TOTAL, NULL, (void *)edit->view_lines,
                  total_lines > edit->view_lines ? total_lines : edit->view_lines, 0, 0);
    }
}

/* The scroll bar's callback, with the text field's window as its user value: on GUI_MSG_ACTION the bar's value in p5
   becomes the view's first line, and the field is redrawn. The cursor keeps its place in the view, so its line in the
   text changes; the selection's anchor follows when nothing was selected. During a drag the bar is not sent its value
   back. Returns 1, or 2 for any other message. */
int __cdecl gui_edit_scroll_proc(void *bar, int msg, int code, void *win, void *p5, int p6, int p7, int p8)
{
    winobj *obj = win;

    if (msg == GUI_MSG_ACTION) {
        gui_edit *edit = obj->widget;
        int selected = edit->anchor_col != edit->cursor_col + edit->scroll_col ||
                       edit->anchor_line != edit->cursor_line + edit->scroll_line;

        edit->scroll_line = (int)p5;
        if (!selected) {
            edit->anchor_line = edit->cursor_line + edit->scroll_line;
        }
        if (code != GUI_ACTION_DRAG) {
            gui_edit_update_scroll(win, obj->widget);
        }
        winobj_draw(win, NULL, 0);
        winobj_refresh(win, NULL, 0);
        return 1;
    }
    return 2;
}

/* The "Edit" menu's callback, with the text field's window as its user value: on GUI_MSG_ACTION it runs the item whose
   number is in p5 (cut and copy take the cursor's line when nothing is selected), redraws the field and sends the
   owner's callback GUI_MSG_EDIT_INPUT. Returns 1, or 2 for any other message. */
int __cdecl gui_edit_menu_proc(void *menu, int msg, int code, void *win, void *p5, int p6, int p7, int p8)
{
    winobj *obj = win;
    gui_edit *edit = obj->widget;
    int line;

    if (msg == GUI_MSG_ACTION) {
        switch ((int)p5) {
        case GUI_EDIT_MENU_COPY:
            gui_edit_clip(edit, 1, 0, 1);
            break;
        case GUI_EDIT_MENU_CUT:
            gui_edit_clip(edit, 1, 1, 1);
            break;
        case GUI_EDIT_MENU_PASTE:
            gui_edit_paste(edit);
            break;
        case GUI_EDIT_MENU_GOTO:
            line = edit->cursor_line + edit->scroll_line + 1;
            if (gui_get_values(edit->style, "Goto Line...", 1, "Line", &line, 1, edit->num_lines) == 0) {
                gui_edit_set_cursor(edit, 0, line - 1);
            }
            break;
        }
        winobj_draw(win, NULL, 0);
        winobj_refresh(win, NULL, 0);
        if (edit->callback != NULL) {
            edit->callback(win, GUI_MSG_EDIT_INPUT, 13, edit->user, NULL, 0, 0, 0);
        }
        return 1;
    }
    return 2;
}
