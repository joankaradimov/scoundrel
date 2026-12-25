#include "rs3d_decls.h"

/* rogue_mouse: the front end's mouse and its pointer, a LecShare module. Once a frame it adds gsys's mouse
   movements to a position it keeps within the screen, and moves the pointer, which is a sprite of the video
   module with one of three built-in shapes or a bitmap of the caller's. Showing and hiding the pointer goes
   on a stack, so that rogue_mouse_Restore brings back what was before; while it is hidden, a read gives -100
   for the position. */

/* the built-in pointer shapes */
#ifndef MOUSE_SHAPE_COUNT
#define MOUSE_SHAPE_COUNT 3
#endif

/* the width and the height of the pointer sprite for the built-in shapes, which are all smaller */
#ifndef MOUSE_SPRITE_SIZE
#define MOUSE_SPRITE_SIZE 16
#endif

/* the last entry of the visibility stack */
#ifndef MOUSE_VISIBLE_LAST
#define MOUSE_VISIBLE_LAST 15
#endif

/* the coordinate reported while the pointer is hidden */
#ifndef MOUSE_HIDDEN_POSITION
#define MOUSE_HIDDEN_POSITION (-100)
#endif

/* the bit of a read's mask that asks for -1 where nothing changed since the last read */
#ifndef MOUSE_READ_CHANGES
#define MOUSE_READ_CHANGES 0x80
#endif
#ifndef BITMAP_TYPE_INDEXED
#define BITMAP_TYPE_INDEXED 0 /* 8 bits, no palette */
#endif

/* The module's Register slot: keeps the service table and the config string, and
   publishes the module interface and the mouse services. */
int __cdecl rogue_mouse_Register(LecShare_ServiceTable *lecshare, char *config)
{
    rogue_mouse_lecshare = lecshare;
    rogue_mouse_module_config = config;
    rogue_mouse_lecshare->Register("LECMODULE=rogue_mouse", &rogue_mouse_lecmodule_interface);
    rogue_mouse_lecshare->Register("MOUSE=rogue", &rogue_mouse_interface);
    INT_0060af00 = -1;
    INT_0060af04 = -1;
    return 0;
}

/* Sets the module's options from a list of options and their values, ended by option 0.
   Only option 2, with two values, is known; any other answers -1. */
int __cdecl rogue_mouse_config(int option, ...)
{
    va_list args;

    va_start(args, option);
    while (option != 0) {
        switch (option) {
        case 2:
            INT_0060af00 = va_arg(args, int);
            INT_0060af04 = va_arg(args, int);
            break;
        default:
            return -1;
        }
        option = va_arg(args, int);
    }
    va_end(args);
    return 0;
}

/* The module's Unregister slot: withdraws the two names Register published. */
void __cdecl rogue_mouse_Unregister(void)
{
    rogue_mouse_lecshare->Unregister("LECMODULE=rogue_mouse");
    rogue_mouse_lecshare->Unregister("MOUSE=rogue");
}

/* The module's Startup slot: subscribes to the sprite, video and bitmap services and
   opens the mouse for the screen's size. Returns -1 when a service is missing. */
int __cdecl rogue_mouse_Startup(void)
{
    rogue_mouse_sprite = rogue_mouse_lecshare->Subscribe("SPRITE.pointer", rogue_mouse_module_config);
    rogue_mouse_video = rogue_mouse_lecshare->Subscribe("VIDEO.getbounds", rogue_mouse_module_config);
    rogue_mouse_bitmap = rogue_mouse_lecshare->Subscribe("BITMAP.setimage", rogue_mouse_module_config);

    if (rogue_mouse_sprite == NULL) {
        rogue_mouse_lecshare->Printf("Mouse Module: Cannot allocate sprite services.");
        return -1;
    }
    if (rogue_mouse_video == NULL) {
        rogue_mouse_lecshare->Printf("Mouse Module: Cannot allocate video services.");
        return -1;
    }
    if (rogue_mouse_bitmap == NULL) {
        rogue_mouse_lecshare->Printf("Mouse Module: Cannot allocate bitmap services.");
        return -1;
    }

    rogue_mouse_video->GetSize(&rogue_mouse_screen_width, &rogue_mouse_screen_height);
    return rogue_mouse_Open(rogue_mouse_screen_width, rogue_mouse_screen_height);
}

/* The module's Shutdown slot: gives the three services back and closes the mouse. */
void __cdecl rogue_mouse_Shutdown(void)
{
    rogue_mouse_lecshare->Unsubscribe(rogue_mouse_sprite);
    rogue_mouse_lecshare->Unsubscribe(rogue_mouse_video);
    rogue_mouse_lecshare->Unsubscribe(rogue_mouse_bitmap);
    /* note: Close still frees the pointer sprite through the sprite services given back above */
    rogue_mouse_Close();
}

/* The per-frame entry point. */
int __cdecl rogue_mouse_Update(void)
{
    return rogue_mouse_UpdateState();
}

/* Adds gsys's fresh mouse deltas to the position and the wheel, clamps the position to
   the bounds, takes the buttons and moves the pointer sprite when the position changed. Returns 1
   when fresh deltas had the mouse or its wheel moved or a button down, else 0. */
int __cdecl rogue_mouse_UpdateState(void)
{
    int used = 0;

    if (rogue_mouse_ready != 0) {
        rogue_mouse_new_x = rogue_mouse_x;
        rogue_mouse_new_y = rogue_mouse_y;
        rogue_mouse_new_z = rogue_mouse_z;

        if (rogue_mouse_state->valid == 1) {
            rogue_mouse_state->valid = 0;

            if (rogue_mouse_state->dx != 0 || rogue_mouse_state->dy != 0 || rogue_mouse_state->dz != 0) {
                rogue_mouse_new_x += rogue_mouse_state->dx;
                rogue_mouse_new_y += rogue_mouse_state->dy;
                rogue_mouse_new_z += rogue_mouse_state->dz;
                rogue_mouse_used = 1;
                used = 1;
            } else {
                rogue_mouse_used = 0;
            }

            if (rogue_mouse_new_x < 0) {
                rogue_mouse_new_x = 0;
            } else if (rogue_mouse_new_x >= rogue_mouse_width) {
                rogue_mouse_new_x = rogue_mouse_width - 1;
            }
            if (rogue_mouse_new_y < 0) {
                rogue_mouse_new_y = 0;
            } else if (rogue_mouse_new_y >= rogue_mouse_height) {
                rogue_mouse_new_y = rogue_mouse_height - 1;
            }

            if (rogue_mouse_state->buttons != 0) {
                rogue_mouse_buttons_held = rogue_mouse_state->buttons;
                rogue_mouse_buttons = rogue_mouse_buttons_held;
                used = 1;
            } else {
                rogue_mouse_buttons = 0;
            }
        }

        rogue_mouse_x = rogue_mouse_new_x;
        rogue_mouse_y = rogue_mouse_new_y;
        rogue_mouse_z = rogue_mouse_new_z;
        if (rogue_mouse_new_x != rogue_mouse_last_x || rogue_mouse_new_y != rogue_mouse_last_y) {
            rogue_mouse_moved = 1;
        }
        rogue_mouse_last_x = rogue_mouse_new_x;
        rogue_mouse_last_y = rogue_mouse_new_y;
        rogue_mouse_last_z = rogue_mouse_new_z;
    }

    if (rogue_mouse_in_sprite_call == 0 && rogue_mouse_moved != 0) {
        rogue_mouse_sprite->Move(rogue_mouse_pointer_sprite, rogue_mouse_x - rogue_mouse_hot_x,
                                 rogue_mouse_y - rogue_mouse_hot_y, 0);
        rogue_mouse_moved = 0;
    }
    return used;
}

/* Counts one more user of the mouse and, for the first, allocates the pointer sprite,
   sets the bounds of the position and starts at 0,0 with shape 0, hidden. Returns 0 or the sprite
   allocator's error. */
int __cdecl rogue_mouse_Open(int width, int height)
{
    int status;

    if (rogue_mouse_use_count++ != 0) {
        return 0;
    }

    rogue_mouse_state = &mouse_state;
    status = rogue_mouse_sprite->Alloc(&rogue_mouse_pointer_sprite,
                                       rogue_mouse_pointer_width = MOUSE_SPRITE_SIZE,
                                       rogue_mouse_pointer_height = MOUSE_SPRITE_SIZE, 0);
    if (status != 0) {
        rogue_mouse_use_count--;
        return status;
    }

    INT_006587f4 = 0;
    INT_006587f8 = 0;
    INT_00658774 = 1;
    rogue_mouse_width = width;
    rogue_mouse_height = height;
    rogue_mouse_clamped_width = width > 640 ? width : 640;
    rogue_mouse_clamped_height = height > 400 ? height : 400;
    rogue_mouse_x = rogue_mouse_y = 0;
    rogue_mouse_buttons = 0;
    rogue_mouse_buttons_held = 0;
    rogue_mouse_ready = 1;
    rogue_mouse_visible[0] = 0;
    rogue_mouse_visible_top = 0;
    rogue_mouse_SetPointer(0);
    rogue_mouse_SetXY(0, 0, -1);
    rogue_mouse_used = 0;
    return 0;
}

/* Counts one user of the mouse off and, for the last, frees the pointer sprite. */
void __cdecl rogue_mouse_Close(void)
{
    if (--rogue_mouse_use_count == 0) {
        if (rogue_mouse_pointer_sprite != 0) {
            rogue_mouse_sprite->Free(&rogue_mouse_pointer_sprite);
        }
        rogue_mouse_ready = 0;
    }
}

/* Sets the pointer's position, clamped to the bounds, and the buttons unless -1. */
void __cdecl rogue_mouse_SetXY(int x, int y, int buttons)
{
    if (x < 0) {
        x = 0;
    }
    if (y < 0) {
        y = 0;
    }
    if (x >= rogue_mouse_width) {
        x = rogue_mouse_width - 1;
    }
    if (y >= rogue_mouse_height) {
        y = rogue_mouse_height - 1;
    }
    rogue_mouse_x = x;
    rogue_mouse_y = y;
    if (buttons != -1) {
        rogue_mouse_buttons = buttons;
    }
    rogue_mouse_moved = 1;
}

/* Sets one of the built-in pointer shapes as the pointer's image, with its hotspot, in a
   sprite of MOUSE_SPRITE_SIZE. Any other shape is ignored. */
void __cdecl rogue_mouse_SetPointer(int shape)
{
    if (shape >= 0 && shape < MOUSE_SHAPE_COUNT) {
        if (rogue_mouse_bitmap->alloc(&rogue_mouse_shape_bitmap, rogue_mouse_shape_width[shape],
                                      rogue_mouse_shape_height[shape], BITMAP_TYPE_INDEXED) == 0) {
            if (rogue_mouse_pointer_width != MOUSE_SPRITE_SIZE || rogue_mouse_pointer_height != MOUSE_SPRITE_SIZE) {
                if (rogue_mouse_sprite->Alloc(&rogue_mouse_shape_sprite, MOUSE_SPRITE_SIZE, MOUSE_SPRITE_SIZE,
                                              0) == 0) {
                    rogue_mouse_pointer_width = MOUSE_SPRITE_SIZE;
                    rogue_mouse_pointer_height = MOUSE_SPRITE_SIZE;
                    if (rogue_mouse_pointer_sprite != 0) {
                        rogue_mouse_sprite->Free(&rogue_mouse_pointer_sprite);
                    }
                    rogue_mouse_pointer_sprite = rogue_mouse_shape_sprite;
                    rogue_mouse_in_sprite_call = 1;
                    if (rogue_mouse_visible[rogue_mouse_visible_top] != 0) {
                        rogue_mouse_sprite->Show(rogue_mouse_pointer_sprite);
                    } else {
                        rogue_mouse_sprite->Hide(rogue_mouse_pointer_sprite);
                    }
                    rogue_mouse_in_sprite_call = 0;
                }
            }

            rogue_mouse_hot_x = rogue_mouse_shape_hot_x[shape];
            rogue_mouse_hot_y = rogue_mouse_shape_hot_y[shape];
            memory_copy(rogue_mouse_shape_bitmap->data, rogue_mouse_shape_pixels[shape],
                        rogue_mouse_shape_width[shape] * rogue_mouse_shape_height[shape]);
            rogue_mouse_shape_bitmap->desc.palette.colors = rogue_mouse_palette;
            rogue_mouse_sprite->SetImage(rogue_mouse_pointer_sprite, rogue_mouse_shape_bitmap, NULL);
            rogue_mouse_sprite->Move(rogue_mouse_pointer_sprite, rogue_mouse_x - rogue_mouse_hot_x,
                                     rogue_mouse_y - rogue_mouse_hot_y, 0);
            rogue_mouse_bitmap->free(&rogue_mouse_shape_bitmap);
            rogue_mouse_moved = 1;
        }
    }
}

/* Sets a caller's bitmap as the pointer's image, with its hotspot, in a sprite of the
   bitmap's size. rect names the part of the bitmap to show, all of it when null. Returns 0. */
int __cdecl rogue_mouse_SetPointerImage(bitmap *bitmap, bitmap_clip_rect *rect, int hot_x, int hot_y)
{
    rogue_mouse_hot_x = hot_x;
    rogue_mouse_hot_y = hot_y;

    if (rogue_mouse_pointer_width != bitmap->width || rogue_mouse_pointer_height != bitmap->height) {
        if (rogue_mouse_sprite->Alloc(&rogue_mouse_image_sprite, bitmap->width, bitmap->height, 0) == 0) {
            rogue_mouse_pointer_width = bitmap->width;
            rogue_mouse_pointer_height = bitmap->height;
            if (rogue_mouse_pointer_sprite != 0) {
                rogue_mouse_sprite->Free(&rogue_mouse_pointer_sprite);
            }
            rogue_mouse_pointer_sprite = rogue_mouse_image_sprite;
            rogue_mouse_in_sprite_call = 1;
            if (rogue_mouse_visible[rogue_mouse_visible_top] != 0) {
                rogue_mouse_sprite->Show(rogue_mouse_pointer_sprite);
            } else {
                rogue_mouse_sprite->Hide(rogue_mouse_pointer_sprite);
            }
            rogue_mouse_in_sprite_call = 0;
        }
    }

    rogue_mouse_sprite->SetImage(rogue_mouse_pointer_sprite, bitmap, rect);
    rogue_mouse_sprite->Move(rogue_mouse_pointer_sprite, rogue_mouse_x - rogue_mouse_hot_x,
                             rogue_mouse_y - rogue_mouse_hot_y, 0);
    rogue_mouse_moved = 1;
    return 0;
}

/* Shows the pointer and pushes that on the visibility stack, which wraps when full. */
void __cdecl rogue_mouse_Show(void)
{
    rogue_mouse_in_sprite_call = 1;
    rogue_mouse_sprite->Show(rogue_mouse_pointer_sprite);
    rogue_mouse_in_sprite_call = 0;
    if (rogue_mouse_visible_top < MOUSE_VISIBLE_LAST) {
        rogue_mouse_visible_top++;
    } else {
        rogue_mouse_visible_top = 0;
    }
    rogue_mouse_visible[rogue_mouse_visible_top] = 1;
}

/* Hides the pointer and pushes that on the visibility stack, which wraps when full. */
void __cdecl rogue_mouse_Hide(void)
{
    rogue_mouse_in_sprite_call = 1;
    rogue_mouse_sprite->Hide(rogue_mouse_pointer_sprite);
    rogue_mouse_in_sprite_call = 0;
    if (rogue_mouse_visible_top < MOUSE_VISIBLE_LAST) {
        rogue_mouse_visible_top++;
    } else {
        rogue_mouse_visible_top = 0;
    }
    rogue_mouse_visible[rogue_mouse_visible_top] = 0;
}

/* Pops the visibility stack and shows or hides the pointer as it was before. */
void __cdecl rogue_mouse_Restore(void)
{
    if (rogue_mouse_visible_top != 0) {
        rogue_mouse_visible_top--;
    } else {
        rogue_mouse_visible_top = MOUSE_VISIBLE_LAST;
    }
    rogue_mouse_in_sprite_call = 1;
    if (rogue_mouse_visible[rogue_mouse_visible_top] != 0) {
        rogue_mouse_sprite->Show(rogue_mouse_pointer_sprite);
    } else {
        rogue_mouse_sprite->Hide(rogue_mouse_pointer_sprite);
    }
    rogue_mouse_in_sprite_call = 0;
}

/* Waits until a button is down, or with 0 until none is. */
void __cdecl rogue_mouse_WaitButton(int pressed)
{
    /* note: nothing in the loop updates the mouse's state */
    do {
        rogue_mouse_Read(&rogue_mouse_wait_x, &rogue_mouse_wait_y, &rogue_mouse_wait_buttons, 0);
    } while ((rogue_mouse_wait_buttons != 0 && pressed == 0) || (rogue_mouse_wait_buttons == 0 && pressed != 0));
}

/* Reports the pointer's position (-100 while it is hidden, -1 when the mask asks for
   changes and there is none) and the buttons: those down now or, for the bits in the mask, those of
   the latest update since the last read that found any button down (an earlier one's are lost, and
   there are none when no update did). Each pointer can be null. */
void __cdecl rogue_mouse_Read(int *x, int *y, uint *buttons, uint mask)
{
    int current_x = rogue_mouse_x;
    int current_y = rogue_mouse_y;
    uint current_buttons;
    uint held;

    if (rogue_mouse_visible[rogue_mouse_visible_top] == 0) {
        if (x != NULL) {
            *x = MOUSE_HIDDEN_POSITION;
        }
        if (y != NULL) {
            *y = MOUSE_HIDDEN_POSITION;
        }
    } else {
        if ((mask & MOUSE_READ_CHANGES) != 0) {
            if (rogue_mouse_prev_x != current_x || rogue_mouse_prev_y != current_y) {
                if (x != NULL) {
                    *x = current_x;
                }
                if (y != NULL) {
                    *y = current_y;
                }
            } else {
                if (x != NULL) {
                    *x = -1;
                }
                if (y != NULL) {
                    *y = -1;
                }
            }
        } else {
            if (x != NULL) {
                *x = current_x;
            }
            if (y != NULL) {
                *y = current_y;
            }
        }
        rogue_mouse_prev_x = current_x;
        rogue_mouse_prev_y = current_y;
    }

    current_buttons = rogue_mouse_buttons;
    held = rogue_mouse_buttons_held;
    rogue_mouse_buttons_held = 0;
    if (buttons != NULL) {
        *buttons = (current_buttons & ~mask) | (held & mask);
    }
}

/* Reports the wheel the way Read reports the position. */
void __cdecl rogue_mouse_ReadZ(int *z, uint mask)
{
    int current_z = rogue_mouse_z;

    if (rogue_mouse_visible[rogue_mouse_visible_top] == 0) {
        if (z != NULL) {
            *z = MOUSE_HIDDEN_POSITION;
        }
    } else {
        if ((mask & MOUSE_READ_CHANGES) != 0) {
            if (rogue_mouse_prev_z != current_z) {
                if (z != NULL) {
                    *z = current_z;
                }
            } else {
                if (z != NULL) {
                    *z = -1;
                }
            }
        } else {
            if (z != NULL) {
                *z = current_z;
            }
        }
        rogue_mouse_prev_z = current_z;
    }
}

/* Answers whether the pointer is shown: the top of the visibility stack, as a byte. */
bool __cdecl rogue_mouse_IsVisible(void)
{
    return (bool)rogue_mouse_visible[rogue_mouse_visible_top];
}

/* Answers whether the last fresh mouse state had the mouse or its wheel moved. */
int __cdecl rogue_mouse_WasUsed(void)
{
    return rogue_mouse_used;
}
