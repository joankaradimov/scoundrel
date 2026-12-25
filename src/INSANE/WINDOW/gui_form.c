#include "rs3d_decls.h"

/* gui_form: the window system's dialog made from a description: a gui_form_desc lists the items (numbers
   with a slider, choices, menus, strings, buttons, labels and boxes), and an item that edits something
   points to its value. The front end's editor sets the properties, the appearance and the animation of its
   objects in such forms. Numbers, choices and menus change the caller's values at once, before Okay, while
   text typed into a string item never reaches its value; a form can have a procedure of its own that answers
   each change. */

#ifndef GUI_TYPE_WINDOW
#define GUI_TYPE_WINDOW 1
#endif
#ifndef GUI_TYPE_BUTTON
#define GUI_TYPE_BUTTON 0x14
#endif
#ifndef GUI_TYPE_MENU_SELECT
#define GUI_TYPE_MENU_SELECT 0x1f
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
#ifndef GUI_TYPE_OUTLINE_BOX
#define GUI_TYPE_OUTLINE_BOX 0x6e
#endif

/* creation flags that the kinds of widgets share; a label and a box take no GUI_AFTER_DRAW */
#ifndef GUI_AFTER_DRAW
#define GUI_AFTER_DRAW 0x10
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

/* creation flags of a button */
#ifndef GUI_BUTTON_INNER_FRAME
#define GUI_BUTTON_INNER_FRAME 0x2
#endif
#ifndef GUI_BUTTON_DOUBLE_FRAME
#define GUI_BUTTON_DOUBLE_FRAME 0x4
#endif

/* creation flags of a window */
#ifndef GUI_WINDOW_ACTIVATE
#define GUI_WINDOW_ACTIVATE 0x1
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

/* messages, and the codes of GUI_MSG_SET and GUI_MSG_GET */
#ifndef GUI_MSG_ACTION
#define GUI_MSG_ACTION 5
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
#ifndef GUI_SET_VALUE_MAX
#define GUI_SET_VALUE_MAX 15
#endif
#ifndef GUI_SET_PAGE_TOTAL
#define GUI_SET_PAGE_TOTAL 16
#endif
#ifndef GUI_SET_MENU_ITEM
#define GUI_SET_MENU_ITEM 0x14
#endif
#ifndef GUI_SET_CHOICE
#define GUI_SET_CHOICE 0x15
#endif
#ifndef GUI_SET_STRING
#define GUI_SET_STRING 23
#endif
#ifndef GUI_GET_STRING
#define GUI_GET_STRING 24
#endif

/* indexes into a style's colors */
#ifndef GUI_STYLE_HILITE
#define GUI_STYLE_HILITE 0
#endif
#ifndef GUI_STYLE_FACE
#define GUI_STYLE_FACE 1
#endif
#ifndef GUI_STYLE_SHADOW
#define GUI_STYLE_SHADOW 3
#endif
#ifndef GUI_STYLE_TEXT
#define GUI_STYLE_TEXT 4
#endif

#ifndef TEXT_FILL_BACKGROUND
#define TEXT_FILL_BACKGROUND 0x10
#endif

#ifndef KEY_ESCAPE
#define KEY_ESCAPE 0x1b
#endif

/* gui_form_item.kind */
#ifndef GUI_FORM_BUTTON
#define GUI_FORM_BUTTON 0
#endif
#ifndef GUI_FORM_NUMBER
#define GUI_FORM_NUMBER 1
#endif
#ifndef GUI_FORM_CHOICE
#define GUI_FORM_CHOICE 2
#endif
#ifndef GUI_FORM_MENU
#define GUI_FORM_MENU 4
#endif
#ifndef GUI_FORM_LABEL
#define GUI_FORM_LABEL 6
#endif
#ifndef GUI_FORM_BOX
#define GUI_FORM_BOX 7
#endif
#ifndef GUI_FORM_STRING
#define GUI_FORM_STRING 8
#endif

/* gui_form_desc.result: what the form's own procedure asks gui_form to do */
#ifndef GUI_FORM_ACCEPT
#define GUI_FORM_ACCEPT 1
#endif
#ifndef GUI_FORM_CANCEL
#define GUI_FORM_CANCEL 2
#endif
#ifndef GUI_FORM_RELOAD
#define GUI_FORM_RELOAD 3
#endif
#ifndef GUI_FORM_REDRAW
#define GUI_FORM_REDRAW 4
#endif

/* the widgets' unit of size: 8 pixels of a screen 320 wide, scaled to the root window's width, and at least 16 */
#ifndef GUI_UNIT
#define GUI_UNIT (gui_root->screen.width * 8 / 320 < 16 ? 16 : gui_root->screen.width * 8 / 320)
#endif

/* How many values a number item's slider takes for its page total: all of them, at most 10. */
#ifndef GUI_FORM_PAGE_TOTAL
#define GUI_FORM_PAGE_TOTAL(item) \
    ((item)->max - (item)->min + 1 > 10 ? 10 : (item)->max - (item)->min + 1)
#endif

/* Runs a modal dialog built from a form description: a window with the items' widgets and the
   buttons Okay and Cancel. A number item has a button beside its slider, and a menu or string item
   that has a label gets a label widget too. style NULL takes the default style. value of a number,
   choice or menu item has to point to an int, that of a string item to its text. The callbacks of
   the first three write into those values at once, so a caller that wants to undo on Cancel gives
   copies.
   note: what is typed into a string item does not get into its value, not even with Okay (see
   gui_form_string_proc).
   When an item reports an action, the form's own procedure, where it has one, answers with
   GUI_FORM_ACCEPT, _CANCEL, _RELOAD (show the values again, after it changed some) or _REDRAW, or 0
   to go on.
   Returns 0 for Okay or GUI_FORM_ACCEPT, 1 for Cancel, the close box, Escape or GUI_FORM_CANCEL,
   or gui_create_window's error, with no dialog run. */
int __cdecl gui_form(void *style, gui_form_desc *form)
{
    int okay = 0;
    int cancel = 0;
    void *win = NULL;
    int button_height = GUI_UNIT;
    int button_width = GUI_UNIT * 2;
    char *okay_text = "Okay";
    char *cancel_text = "Cancel";
    int okay_key = 'o';
    int cancel_key = 'c';
    int err;
    int i;
    int key;
    int pointer_x;
    int pointer_y;
    uint buttons;

    if (style == NULL) {
        style = gui_default_style;
    }
    button_height = gui_fit_label_height(button_height, okay_text);
    button_height = gui_fit_label_height(button_height, cancel_text) + 8;
    button_width = gui_fit_label_width(button_width, okay_text);
    button_width = gui_fit_label_width(button_width, cancel_text) + 8;
    mouse_input->Show();
    err = gui_create_window(&win, GUI_TYPE_WINDOW, NULL, form->x, form->y, form->width, form->height,
                            gui_close_flag_proc, &cancel,
                            GUI_WINDOW_CLOSE_BUTTON | GUI_WINDOW_RESIZE | GUI_WINDOW_DRAG |
                                GUI_WINDOW_MODAL | GUI_WINDOW_ACTIVATE,
                            style, NULL, form->title);
    if (err != 0) {
        /* note: the pointer stays shown: the Restore that answers the Show above is skipped */
        return err;
    }
    form->win = win;

    for (i = 0; i < form->num_items; i++) {
        gui_form_item *item = &form->items[i];
        winobj *widget;
        int *value;

        item->widget = NULL;
        item->label_widget = NULL;
        item->form = form;
        item->style = style;
        item->flags |= GUI_INSIDE_MARGINS;
        switch (item->kind) {
        case GUI_FORM_NUMBER:
            gui_create_button(&item->label_widget, GUI_TYPE_BUTTON, win, item->x, item->y, GUI_UNIT,
                              item->height, gui_form_set_number, item, item->flags, style, "#", 0);
            value = item->value;
            gui_create_scroll(&item->widget, GUI_SCROLL_HORIZONTAL, win, item->x + GUI_UNIT, item->y,
                              item->width - GUI_UNIT, item->height, gui_form_scroll_proc, item,
                              item->flags | GUI_AFTER_DRAW, style, *value - item->min,
                              item->max - item->min, 1, GUI_FORM_PAGE_TOTAL(item), 1);
            break;
        case GUI_FORM_MENU:
            gui_create_menu(&item->widget, GUI_TYPE_MENU_SELECT, win, item->x, item->y, item->width,
                            item->height, gui_form_menu_proc, item, item->flags, style, "\x1c", 0,
                            item->choices, item->num_choices, item->keys);
            widget = item->widget;
            if (widget->proc != NULL) {
                value = item->value;
                widget->proc(widget, GUI_MSG_SET, GUI_SET_MENU_ITEM, NULL, (void *)*value, 0, 0, 0);
            }
            if (item->label != NULL && *item->label != '\0') {
                gui_create_label(&item->label_widget, GUI_TYPE_LABEL, win, item->label_x,
                                 item->label_y, 1, 1, NULL, item, GUI_INSIDE_MARGINS, style,
                                 item->label, GUI_STYLE_TEXT, GUI_STYLE_FACE, 0);
            }
            break;
        case GUI_FORM_BUTTON:
            gui_create_button(&item->widget, GUI_TYPE_BUTTON, win, item->x, item->y, item->width,
                              item->height, gui_form_button_proc, item, item->flags, style,
                              item->label, item->key);
            break;
        case GUI_FORM_STRING:
            gui_create_string(&item->widget, GUI_TYPE_STRING, win, item->x, item->y, item->width,
                              item->height, gui_form_string_proc, item, item->flags, style,
                              item->value, item->max);
            if (item->label != NULL && *item->label != '\0') {
                gui_create_label(&item->label_widget, GUI_TYPE_LABEL, win, item->label_x,
                                 item->label_y, 1, 1, NULL, item, GUI_INSIDE_MARGINS, style,
                                 item->label, GUI_STYLE_TEXT, GUI_STYLE_FACE, 0);
            }
            break;
        case GUI_FORM_CHOICE:
            value = item->value;
            gui_create_choice(&item->widget, GUI_TYPE_CHOICE, win, item->x, item->y, item->width,
                              item->height, gui_form_choice_proc, item, item->flags, style,
                              item->label, item->key, item->choices, item->num_choices, item->keys,
                              *value);
            break;
        case GUI_FORM_LABEL:
            /* here the item's flags hold the label's alignment, beside the flag set above */
            gui_create_label(NULL, GUI_TYPE_LABEL, win, item->x, item->y, item->width, item->height,
                             NULL, item, GUI_INSIDE_MARGINS, style, item->label, GUI_STYLE_TEXT,
                             GUI_STYLE_FACE, item->flags);
            break;
        case GUI_FORM_BOX:
            /* highlight and shadow change places: the outline looks sunken */
            gui_create_box(NULL, GUI_TYPE_OUTLINE_BOX, win, item->x, item->y, item->width,
                           item->height, NULL, item, GUI_INSIDE_MARGINS, style, GUI_STYLE_SHADOW,
                           GUI_STYLE_FACE, GUI_STYLE_HILITE);
            break;
        }
    }

    gui_create_button(NULL, GUI_TYPE_BUTTON, win, -2, -2, button_width, button_height, gui_flag_proc,
                      &okay,
                      GUI_INSIDE_MARGINS | GUI_FROM_BOTTOM | GUI_FROM_RIGHT | GUI_BUTTON_DOUBLE_FRAME,
                      style, okay_text, okay_key);
    gui_create_button(NULL, GUI_TYPE_BUTTON, win, -4 - button_width, -2, button_width, button_height,
                      gui_flag_proc, &cancel,
                      GUI_INSIDE_MARGINS | GUI_FROM_BOTTOM | GUI_FROM_RIGHT | GUI_BUTTON_INNER_FRAME, style,
                      cancel_text, cancel_key);
    winobj_draw(win, NULL, 0);
    winobj_refresh(win, NULL, 0);

    do {
        key = keyboard_input->Read(1);
        mouse_input->Read(&pointer_x, &pointer_y, &buttons, 0);
        form->result = 0;
        gui_process_input(pointer_x, pointer_y, buttons, key);
        switch (form->result) {
        case GUI_FORM_RELOAD:
            for (i = 0; i < form->num_items; i++) {
                gui_form_item *item = &form->items[i];
                winobj *widget;
                int *value;

                switch (item->kind) {
                case GUI_FORM_NUMBER:
                    widget = item->widget;
                    if (widget->proc != NULL) {
                        value = item->value;
                        widget->proc(widget, GUI_MSG_SET, GUI_SET_VALUE_MAX, NULL,
                                     (void *)(*value - item->min), item->max - item->min, 0, 0);
                    }
                    widget = item->widget;
                    if (widget->proc != NULL) {
                        widget->proc(widget, GUI_MSG_SET, GUI_SET_PAGE_TOTAL, NULL, (void *)1,
                                     GUI_FORM_PAGE_TOTAL(item), 0, 0);
                    }
                    break;
                case GUI_FORM_MENU:
                    widget = item->widget;
                    if (widget->proc != NULL) {
                        value = item->value;
                        widget->proc(widget, GUI_MSG_SET, GUI_SET_MENU_ITEM, NULL, (void *)*value, 0,
                                     0, 0);
                    }
                    break;
                case GUI_FORM_BUTTON:
                    break;
                case GUI_FORM_STRING:
                    widget = item->widget;
                    if (widget->proc != NULL) {
                        widget->proc(widget, GUI_MSG_SET, GUI_SET_STRING, NULL, item->value, 0, 0, 0);
                    }
                    break;
                case GUI_FORM_CHOICE:
                    widget = item->widget;
                    if (widget->proc != NULL) {
                        value = item->value;
                        widget->proc(widget, GUI_MSG_SET, GUI_SET_CHOICE, NULL, (void *)*value,
                                     item->num_choices, 0, 0);
                    }
                    break;
                }
            }
            /* fall through */
        case GUI_FORM_REDRAW:
            winobj_draw(win, NULL, 0);
            winobj_refresh(win, NULL, 0);
            break;
        }
    } while (form->result != GUI_FORM_ACCEPT && form->result != GUI_FORM_CANCEL &&
             key != KEY_ESCAPE && okay == 0 && cancel == 0);

    winobj_free(&win);
    mouse_input->Restore();
    return form->result == GUI_FORM_ACCEPT || okay != 0 ? 0 : 1;
}

/* The callback of a menu item's widget; user is the item. On an action notification it stores p5,
   the index of the chosen entry, in the item's value and has the form's own procedure, where there
   is one, say what to do next. Returns 0 always: the widget handles its messages itself. */
int __cdecl gui_form_menu_proc(void *win, int msg, int code, void *user, void *p5, int p6, int p7,
                               int p8)
{
    winobj *menu = win;

    if (msg == GUI_MSG_ACTION) {
        gui_form_item *item = user;
        gui_form_desc *form = item->form;
        int *value = item->value;

        *value = (int)p5;
        if (form->proc != NULL) {
            form->result = form->proc(menu->draw_bitmap, &menu->draw, item - form->items);
        }
    }
    return 0;
}

/* The callback of a button item's widget; user is the item. On an action notification it has the
   form's own procedure, where there is one, act on the button and say what to do next. Returns 0
   always. */
int __cdecl gui_form_button_proc(void *win, int msg, int code, void *user, void *p5, int p6, int p7,
                                 int p8)
{
    winobj *button = win;

    if (msg == GUI_MSG_ACTION) {
        gui_form_item *item = user;
        gui_form_desc *form = item->form;

        if (form->proc != NULL) {
            form->result = form->proc(button->draw_bitmap, &button->draw, item - form->items);
        }
    }
    return 0;
}

/* The callback of a string item's widget; user is the item. On an action notification it calls the
   form's own procedure, where there is one, and then has the widget copy its text out to the item's
   value. Returns 0 always.
   note: the form's procedure still sees the old text. And the string widget reports a typed
   character with message 7 (gui_string_key), not with an action notification, so typing alone does
   not bring the text into the item's value. */
int __cdecl gui_form_string_proc(void *win, int msg, int code, void *user, void *p5, int p6, int p7,
                                 int p8)
{
    winobj *field = win;

    if (msg == GUI_MSG_ACTION) {
        gui_form_item *item = user;
        gui_form_desc *form = item->form;

        if (form->proc != NULL) {
            form->result = form->proc(field->draw_bitmap, &field->draw, item - form->items);
        }
        if (field->proc != NULL) {
            field->proc(field, GUI_MSG_GET, GUI_GET_STRING, NULL, item->value, 0, 0, 0);
        }
    }
    return 0;
}

/* The callback of a choice item's widget; user is the item. On an action notification it stores p5,
   the index of the selected row, in the item's value and has the form's own procedure, where there
   is one, say what to do next. Returns 0 always. */
int __cdecl gui_form_choice_proc(void *win, int msg, int code, void *user, void *p5, int p6, int p7,
                                 int p8)
{
    winobj *choice = win;

    if (msg == GUI_MSG_ACTION) {
        gui_form_item *item = user;
        gui_form_desc *form = item->form;
        int *value = item->value;

        *value = (int)p5;
        if (form->proc != NULL) {
            form->result = form->proc(choice->draw_bitmap, &choice->draw, item - form->items);
        }
    }
    return 0;
}

/* The callback of a number item's slider; user is the item. On an action notification it stores the
   slider's value, p5, plus the item's minimum in the item's value and has the form's own procedure,
   where there is one, say what to do next. After the slider is drawn it prints the item's label,
   a format that may take the number, at the label's place in the form's window. Returns 1 for the
   message after a draw and 0 for every other. */
int __cdecl gui_form_scroll_proc(void *win, int msg, int code, void *user, void *p5, int p6, int p7,
                                 int p8)
{
    winobj *bar = win;

    switch (msg) {
    case GUI_MSG_ACTION: {
        gui_form_item *item = user;
        gui_form_desc *form = item->form;
        int *value = item->value;

        *value = (int)p5 + item->min;
        if (form->proc != NULL) {
            form->result = form->proc(bar->draw_bitmap, &bar->draw, item - form->items);
        }
        break;
    }
    case GUI_MSG_AFTER_DRAW: {
        gui_form_item *item = user;
        bitmap *dest = bar->draw_bitmap;
        bitmap_clip_rect rect;

        if (item->label != NULL) {
            byte *style;
            int *value;

            rect.x = item->label_x + item->form->win->inner_draw.x + item->form->win->screen.x;
            rect.y = item->label_y + item->form->win->inner_draw.y + item->form->win->screen.y;
            /* note: the size is that of the format, not of the text with the number in it */
            rect.width = gui_text->get_width(gui_font, item->label);
            rect.height = gui_text->get_height(gui_font, item->label);
            style = item->style;
            value = item->value;
            gui_text->printf(gui_font, dest, NULL, item->label_x + item->form->win->inner_draw.x,
                             item->label_y + item->form->win->inner_draw.y, style[GUI_STYLE_TEXT],
                             style[GUI_STYLE_FACE], TEXT_FILL_BACKGROUND, NULL, item->label, *value);
            winobj_refresh(NULL, &rect, 0);
        }
        return 1;
    }
    }
    return 0;
}

/* The callback of the "#" button beside a number item's slider; user is the item. On an action
   notification it asks for the number in a dialog; when that is confirmed it stores the number,
   held between the item's minimum and maximum, has the form's own procedure, where there is one,
   say what to do next, and moves the slider. Returns 0 always. */
int __cdecl gui_form_set_number(void *win, int msg, int code, void *user, void *p5, int p6, int p7,
                                int p8)
{
    winobj *button = win;

    switch (msg) {
    case GUI_MSG_ACTION: {
        gui_form_item *item = user;
        gui_form_desc *form = item->form;
        int *value = item->value;
        char text[20];

        sprintf(text, "%ld", *value);
        if (gui_get_number(NULL, "Set Number", 10, text, text) == 0) {
            winobj *slider;

            value = item->value;
            sscanf(text, "%ld", value);
            value = item->value;
            *value = *value > item->max ? item->max : *value < item->min ? item->min : *value;
            if (form->proc != NULL) {
                form->result = form->proc(button->draw_bitmap, &button->draw, item - form->items);
            }
            slider = item->widget;
            if (slider->proc != NULL) {
                value = item->value;
                slider->proc(slider, GUI_MSG_SET, GUI_SET_VALUE_MAX, NULL,
                             (void *)(*value - item->min), item->max - item->min, 0, 0);
            }
            slider = item->widget;
            if (slider->proc != NULL) {
                slider->proc(slider, GUI_MSG_SET, GUI_SET_PAGE_TOTAL, NULL, (void *)1,
                             GUI_FORM_PAGE_TOTAL(item), 0, 0);
            }
            winobj_draw(item->widget, NULL, 0);
        }
        break;
    }
    }
    return 0;
}
