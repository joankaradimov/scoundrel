#include "rs3d_decls.h"

/* gui_get_values: the window system's dialog for editing up to ten integers, each as a number with a slider
   or as a choice between texts; the caller's variables change only when it ends with Okay or Return. The
   front end's editor aligns and moves objects with it and sets some of their properties, and the menu of the
   edit widget uses it too. */

/* widget types */
#ifndef GUI_TYPE_WINDOW
#define GUI_TYPE_WINDOW 1
#endif
#ifndef GUI_TYPE_BUTTON
#define GUI_TYPE_BUTTON 0x14
#endif
#ifndef GUI_SCROLL_HORIZONTAL
#define GUI_SCROLL_HORIZONTAL 0x28
#endif
#ifndef GUI_TYPE_STRING
#define GUI_TYPE_STRING 0x32
#endif
#ifndef GUI_TYPE_CHOICE
#define GUI_TYPE_CHOICE 0x5a
#endif
#ifndef GUI_TYPE_LABEL
#define GUI_TYPE_LABEL 0x64
#endif

/* flags every widget's constructor takes */
#ifndef GUI_FROM_RIGHT
#define GUI_FROM_RIGHT 0x1000
#endif
#ifndef GUI_FROM_BOTTOM
#define GUI_FROM_BOTTOM 0x2000
#endif
#ifndef GUI_INSIDE_MARGINS
#define GUI_INSIDE_MARGINS 0x4000
#endif

/* flags of one kind of widget */
#ifndef GUI_WINDOW_ACTIVATE
#define GUI_WINDOW_ACTIVATE 0x1
#endif
#ifndef GUI_WINDOW_INNER_FRAME
#define GUI_WINDOW_INNER_FRAME 0x2
#endif
#ifndef GUI_WINDOW_MODAL
#define GUI_WINDOW_MODAL 0x8
#endif
#ifndef GUI_WINDOW_DRAG
#define GUI_WINDOW_DRAG 0x10000
#endif
#ifndef GUI_WINDOW_RESIZE
#define GUI_WINDOW_RESIZE 0x20000
#endif
#ifndef GUI_WINDOW_CLOSE_BUTTON
#define GUI_WINDOW_CLOSE_BUTTON 0x80000
#endif
#ifndef GUI_BUTTON_INNER_FRAME
#define GUI_BUTTON_INNER_FRAME 0x2
#endif
#ifndef GUI_BUTTON_DOUBLE_FRAME
#define GUI_BUTTON_DOUBLE_FRAME 0x4
#endif
#ifndef GUI_CHOICE_NO_FRAME
#define GUI_CHOICE_NO_FRAME 0x2
#endif
#ifndef GUI_ACTIVATE
#define GUI_ACTIVATE 0x1
#endif
#ifndef GUI_STRING_INTEGER
#define GUI_STRING_INTEGER 0x20000
#endif

/* messages, and the codes of GUI_MSG_SET and GUI_MSG_GET */
#ifndef WINOBJ_MSG_DRAW
#define WINOBJ_MSG_DRAW 0
#endif
#ifndef GUI_MSG_KEY
#define GUI_MSG_KEY 3
#endif
#ifndef GUI_MSG_ACTION
#define GUI_MSG_ACTION 5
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
#ifndef GUI_SET_VALUE_MAX
#define GUI_SET_VALUE_MAX 15
#endif
#ifndef GUI_SET_STRING
#define GUI_SET_STRING 23
#endif
#ifndef GUI_GET_STRING
#define GUI_GET_STRING 24
#endif

/* indexes into a style's colours */
#ifndef GUI_STYLE_INSET_FACE
#define GUI_STYLE_INSET_FACE 2
#endif
#ifndef GUI_STYLE_TEXT
#define GUI_STYLE_TEXT 4
#endif

#ifndef KEY_TAB
#define KEY_TAB 0x9
#endif
#ifndef KEY_RETURN
#define KEY_RETURN 0xd
#endif
#ifndef KEY_ESCAPE
#define KEY_ESCAPE 0x1b
#endif

/* the widgets' unit of size: 8 pixels of a screen 320 wide, scaled to the root window's width, and at least 16 */
#ifndef GUI_UNIT
#define GUI_UNIT (gui_root->screen.width * 8 / 320 < 16 ? 16 : gui_root->screen.width * 8 / 320)
#endif

/* sends a window a message: its procedure's result, or 0 where it has none */
#ifndef WINOBJ_SEND
#define WINOBJ_SEND(win, msg, code, user, p5, p6, p7, p8) \
    ((win)->proc != NULL ? (win)->proc((win), (msg), (code), (user), (p5), (p6), (p7), (p8)) : 0)
#endif

#ifndef GET_VALUES_MAX_ROWS
#define GET_VALUES_MAX_ROWS 10
#endif
/* the texts a choice row's label is split into: its title and up to 10 choices */
#ifndef GET_VALUES_MAX_TEXTS
#define GET_VALUES_MAX_TEXTS 11
#endif
#ifndef GET_VALUES_TEXT_SIZE
#define GET_VALUES_TEXT_SIZE 100
#endif

/* Runs a dialog that edits up to 10 integers; rows past the tenth are left out. The variable
   arguments give four for each of the count rows: char *label, int *value, int low, int high. The
   value is read through its pointer on entry.
   With high above 0 the row is a number, edited in a text field and with a slider, from low to high.
   Otherwise it is a choice between low - high + 1 texts, and label holds its title and those
   texts, separated by tabs. A style of NULL means gui_default_style.
   Returns 0 when Okay, or a Return that no widget took, ended the dialog: every row's value is then
   stored through its pointer. Returns 1 when Cancel, Escape or the close box ended it, and the error
   of gui_create_window when that fails; nothing is stored then. */
uint __cdecl gui_get_values(void *style, char *title, int count, ...)
{
    char value_text[52];
    int last_number;
    void *window;
    int okay_key;
    char *okay_text;
    int err;
    va_list args;
    int row_y;
    gui_get_values_row rows[GET_VALUES_MAX_ROWS];
    winobj *first_field;
    int y;
    int i;
    int x;
    int win_height;
    int cancel;
    int win_width;
    int cancel_key;
    int key;
    int okay;
    int button_height;
    int button_width;
    char *cancel_text;
    uint buttons;
    int line_height;

    window = NULL;
    okay = 0;
    cancel = 0;
    button_height = GUI_UNIT;
    button_width = GUI_UNIT * 2;
    okay_text = "Okay";
    cancel_text = "Cancel";
    okay_key = 'o';
    cancel_key = 'c';
    if (style == NULL) {
        style = gui_default_style;
    }
    button_height = gui_fit_label_height(button_height, okay_text);
    button_height = gui_fit_label_height(button_height, cancel_text) + 8;
    button_width = gui_fit_label_width(button_width, okay_text);
    button_width = gui_fit_label_width(button_width, cancel_text) + 8;
    mouse_input->Show();

    if (count > GET_VALUES_MAX_ROWS) {
        count = GET_VALUES_MAX_ROWS;
    }
    va_start(args, count);
    win_height = button_height + 12;
    for (i = 0; i < count; i++) {
        rows[i].label = va_arg(args, char *);
        rows[i].value_ptr = va_arg(args, int *);
        rows[i].low = va_arg(args, int);
        rows[i].high = va_arg(args, int);
        rows[i].value = *rows[i].value_ptr;
        /* note: a row whose high is 0 is measured as a number here and made a choice below */
        if (rows[i].high >= 0) {
            line_height = GUI_UNIT;
            rows[i].label_height = gui_text->get_height(gui_font, rows[i].label);
            rows[i].height = rows[i].label_height + line_height + 2;
            win_height += rows[i].height;
        } else {
            line_height = GUI_UNIT;
            rows[i].label_height = gui_text->get_height(gui_font, rows[i].label);
            rows[i].height = rows[i].label_height + (rows[i].low - rows[i].high + 2) * line_height - 8;
            win_height += rows[i].height;
        }
    }
    va_end(args);

    if (win_height < button_height * 4) {
        win_height = button_height * 4;
    }
    win_width = gui_root->draw.width / 3 + button_width + 70;
    x = gui_root->draw.width / 2 - win_width / 2;
    y = gui_root->draw.height / 2 - win_height / 2;
    err = gui_create_window(&window, GUI_TYPE_WINDOW, NULL, x, y, win_width, win_height,
                            gui_close_flag_proc, &cancel,
                            GUI_WINDOW_CLOSE_BUTTON | GUI_WINDOW_RESIZE | GUI_WINDOW_DRAG
                                | GUI_WINDOW_MODAL | GUI_WINDOW_INNER_FRAME | GUI_WINDOW_ACTIVATE,
                            style, NULL, title);
    /* note: the mouse pointer shown above is not restored on this way out */
    if (err != 0) {
        return err;
    }

    row_y = 2;
    first_field = window;
    last_number = -1;
    for (i = 0; i < count; i++) {
        /* a number's field hands the focus to the next number's, the last one's to the window */
        rows[i].next_field = window;
        if (rows[i].high > 0) {
            gui_create_label(NULL, GUI_TYPE_LABEL, window, 10, row_y, 1, 1, NULL, &rows[i],
                             GUI_INSIDE_MARGINS, style, rows[i].label, GUI_STYLE_TEXT,
                             GUI_STYLE_INSET_FACE, 0);
            sprintf(value_text, "%ld", rows[i].value);
            gui_create_string(&rows[i].string_field, GUI_TYPE_STRING, window, 10,
                              row_y + rows[i].label_height, (win_width - button_width - 20) / 4,
                              GUI_UNIT, gui_get_values_string_proc, &rows[i],
                              GUI_STRING_INTEGER | GUI_INSIDE_MARGINS
                                  | (last_number < 0 ? GUI_ACTIVATE : 0),
                              style, value_text, 10);
            gui_create_scroll(&rows[i].scroll_bar, GUI_SCROLL_HORIZONTAL, window,
                              (win_width - button_width - 20) / 4 + 15,
                              row_y + rows[i].label_height,
                              (win_width - button_width - 20) * 2 / 3, GUI_UNIT,
                              gui_get_values_scroll_proc, &rows[i], GUI_INSIDE_MARGINS, style,
                              rows[i].value - rows[i].low, rows[i].high - rows[i].low, 1, 20, 1);
            if (last_number >= 0) {
                rows[last_number].next_field = rows[i].string_field;
            } else {
                first_field = rows[i].string_field;
            }
            last_number = i;
        } else {
            /* note: the row selected at first is value + low, brought into the rows there are, while the
               callback stores low + row: where low is not 0, another row than the value's can show */
            gui_create_choice(NULL, GUI_TYPE_CHOICE, window, 10, row_y - 3,
                              win_width - button_width - 40, rows[i].height + 5,
                              gui_get_values_choice_proc, &rows[i],
                              GUI_INSIDE_MARGINS | GUI_CHOICE_NO_FRAME, style,
                              gui_get_values_choices[0], 0, gui_get_values_choice_ptrs,
                              rows[i].low - rows[i].high + 1, NULL, rows[i].value + rows[i].low);
        }
        row_y += rows[i].height;
    }
    gui_create_button(NULL, GUI_TYPE_BUTTON, window, -2, -2, button_width, button_height,
                      gui_flag_proc, &okay,
                      GUI_INSIDE_MARGINS | GUI_FROM_BOTTOM | GUI_FROM_RIGHT
                          | GUI_BUTTON_DOUBLE_FRAME,
                      style, okay_text, okay_key);
    gui_create_button(NULL, GUI_TYPE_BUTTON, window, -2, -2 - button_height, button_width,
                      button_height, gui_flag_proc, &cancel,
                      GUI_INSIDE_MARGINS | GUI_FROM_BOTTOM | GUI_FROM_RIGHT
                          | GUI_BUTTON_INNER_FRAME,
                      style, cancel_text, cancel_key);
    winobj_draw(window, NULL, 0);
    winobj_refresh(window, NULL, 0);

    do {
        key = keyboard_input->Read(1);
        mouse_input->Read(&x, &y, &buttons, 0);
        key = gui_process_input(x, y, buttons, key);
        if (key == KEY_RETURN) {
            okay = 1;
        } else if (key == KEY_TAB) {
            WINOBJ_SEND(first_field, GUI_MSG_FOCUS, 0, NULL, NULL, 0, 0, 0);
        }
    } while (key != KEY_ESCAPE && okay == 0 && cancel == 0);

    if (okay != 0) {
        for (i = 0; i < count; i++) {
            if (rows[i].high > 0) {
                gui_get_values_apply_text(&rows[i]);
            }
            *rows[i].value_ptr = rows[i].value;
        }
    }
    winobj_free(&window);
    mouse_input->Restore();
    return okay == 0;
}

/* Takes the number typed in the text field of a number's row as the row's value, clamped to low and
   high, and shows the result in the field and on the slider. Where the text is no number, the value
   the row had is clamped and shown instead. */
void __cdecl gui_get_values_apply_text(gui_get_values_row *row)
{
    char text[52];
    winobj *field;
    winobj *bar;

    field = row->string_field;
    WINOBJ_SEND(field, GUI_MSG_GET, GUI_GET_STRING, NULL, text, 0, 0, 0);
    sscanf(text, "%ld", &row->value);
    row->value = row->value > row->high ? row->high
                 : row->value < row->low ? row->low
                                         : row->value;
    sprintf(text, "%ld", row->value);
    field = row->string_field;
    WINOBJ_SEND(field, GUI_MSG_SET, GUI_SET_STRING, NULL, text, 0, 0, 0);
    bar = row->scroll_bar;
    WINOBJ_SEND(bar, GUI_MSG_SET, GUI_SET_VALUE_MAX, NULL, (void *)(row->value - row->low),
                row->high - row->low, 0, 0);
}

/* Callback of a number's slider; user is its gui_get_values_row. When the slider reports an action,
   whatever its code, the row's value becomes low plus the slider's value, which value holds, and the
   text field shows it. Returns 2 then, and 0 for any other message. */
int __cdecl gui_get_values_scroll_proc(void *win, int msg, int code, void *user, void *value, int p6,
                                       int p7, int p8)
{
    gui_get_values_row *row;
    char text[52];
    winobj *field;

    if (msg == GUI_MSG_ACTION) {
        row = user;
        row->value = row->low + (int)value;
        sprintf(text, "%ld", row->value);
        field = row->string_field;
        WINOBJ_SEND(field, GUI_MSG_SET, GUI_SET_STRING, NULL, text, 0, 0, 0);
        return 2;
    }
    return 0;
}

/* Callback of a choice row's widget; user is its gui_get_values_row. When the widget reports an
   action the row's value becomes low plus the chosen index, which value holds, and the result is 0.
   Before the widget draws itself this splits the row's label at its tabs into
   gui_get_values_choices, which all choice rows share: the title first, then the choices, 11 texts
   at most, each cut to 99 characters. Returns 2 then, and 0 for any other message. */
int __cdecl gui_get_values_choice_proc(void *win, int msg, int code, void *user, void *value, int p6,
                                       int p7, int p8)
{
    gui_get_values_row *row;
    int len;
    int index;
    char *start;
    char *at;

    if (msg == GUI_MSG_ACTION) {
        row = user;
        row->value = row->low + (int)value;
    } else if (msg == WINOBJ_MSG_DRAW) {
        row = user;
        index = 0;
        start = row->label;
        for (at = start;; at++) {
            if (*at == '\t' || *at == '\0') {
                len = at - start < GET_VALUES_TEXT_SIZE - 1 ? at - start : GET_VALUES_TEXT_SIZE - 1;
                strncpy(gui_get_values_choices[index], start, len);
                gui_get_values_choices[index][len] = '\0';
                index++;
                if (index >= GET_VALUES_MAX_TEXTS) {
                    break;
                }
                start = at + 1;
                if (*at == '\0') {
                    break;
                }
            }
        }
        return 2;
    }
    return 0;
}

/* Callback of a number's text field; user is its gui_get_values_row. On Return or Tab, while the
   field is the active window, it applies the typed number and gives the focus to the row's
   next_field: the next number's field, or the dialog's window after the last. Returns 2 then, and 0
   for anything else. */
int __cdecl gui_get_values_string_proc(void *win, int msg, int code, void *user, void *key, int p6,
                                       int p7, int p8)
{
    gui_get_values_row *row;
    winobj *next;

    if (winobj_get_active() == win && msg == GUI_MSG_KEY
        && ((int)key == KEY_RETURN || (int)key == KEY_TAB)) {
        row = user;
        gui_get_values_apply_text(row);
        next = row->next_field;
        WINOBJ_SEND(next, GUI_MSG_FOCUS, 0, NULL, NULL, 0, 0, 0);
        return 2;
    }
    return 0;
}
