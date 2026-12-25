#include "rs3d_platform.h"
#include "rs3d_decls.h"

/* rogue_keyboard: the front end's keyboard, a LecShare module that takes the keystrokes gsys has read into a
   ring of 256 and into a table of the keys that are down. An entry of the ring has the scan code and the
   module's own key code: the character ToAscii gives, or for other keys a KEY_ number or the virtual key
   itself, with KEY_MOD_ALT or KEY_MOD_CTRL added while the left alt or the left control key is down.
   FettMain_FruteLoop updates it once a frame, and wor_InsertDisk does so itself while it waits for a key
   after asking for the disk. rogue_keyboard_keys has the names of the keys, which ctl_KeyboardScanToString
   gives to scripts. */

/* DirectInput scan codes, by the names that the module's key-name table (rogue_keyboard_keys) has for them. */
#ifndef DIK_LCONTROL
#define DIK_LCONTROL 0x1d 
#endif
#ifndef DIK_LSHIFT
#define DIK_LSHIFT 0x2a 
#endif
#ifndef DIK_RSHIFT
#define DIK_RSHIFT 0x36 
#endif
#ifndef DIK_MULTIPLY
#define DIK_MULTIPLY 0x37 /* the asterisk of the numeric pad */
#endif
#ifndef DIK_LMENU
#define DIK_LMENU 0x38 /* the left alt key */
#endif
#ifndef DIK_NUMLOCK
#define DIK_NUMLOCK 0x45 
#endif
#ifndef DIK_SUBTRACT
#define DIK_SUBTRACT 0x4a /* the minus of the numeric pad */
#endif

/* The module's key codes, beside the characters ToAscii gives. The names in part in small letters are the
   program's own (rogue_script_constant_table). */
#ifndef KEY_BACKSPACE
#define KEY_BACKSPACE 0x8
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
#ifndef KEY_SPACE
#define KEY_SPACE 0x20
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
#ifndef KEY_NUMLOCK
#define KEY_NUMLOCK 0x145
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
#ifndef KEY_SHIFT_F7
#define KEY_SHIFT_F7 0x15a
#endif
#ifndef KEY_SHIFT_F8
#define KEY_SHIFT_F8 0x15b
#endif
#ifndef KEY_SHIFT_F9
#define KEY_SHIFT_F9 0x15c
#endif
#ifndef KEY_SHIFT_F10
#define KEY_SHIFT_F10 0x15d
#endif
#ifndef KEY_SHIFT_F11
#define KEY_SHIFT_F11 0x15e
#endif
#ifndef KEY_SHIFT_F12
#define KEY_SHIFT_F12 0x15f
#endif
#ifndef KEY_F11
#define KEY_F11 0x160
#endif
#ifndef KEY_F12
#define KEY_F12 0x161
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
#ifndef KEY_ctrl
#define KEY_ctrl 0x168
#endif
#ifndef KEY_PAD_MULTIPLY
#define KEY_PAD_MULTIPLY 0x102a
#endif
#ifndef KEY_PAD_ADD
#define KEY_PAD_ADD 0x102b
#endif
#ifndef KEY_PAD_SUBTRACT
#define KEY_PAD_SUBTRACT 0x102d
#endif
#ifndef KEY_PAD_DECIMAL
#define KEY_PAD_DECIMAL 0x102e
#endif
#ifndef KEY_PAD_DIVIDE
#define KEY_PAD_DIVIDE 0x102f
#endif
#ifndef KEY_PAD_0
#define KEY_PAD_0 0x1030
#endif
#ifndef KEY_PAD_1
#define KEY_PAD_1 0x1031
#endif
#ifndef KEY_PAD_2
#define KEY_PAD_2 0x1032
#endif
#ifndef KEY_PAD_3
#define KEY_PAD_3 0x1033
#endif
#ifndef KEY_PAD_4
#define KEY_PAD_4 0x1034
#endif
#ifndef KEY_PAD_5
#define KEY_PAD_5 0x1035
#endif
#ifndef KEY_PAD_6
#define KEY_PAD_6 0x1036
#endif
#ifndef KEY_PAD_7
#define KEY_PAD_7 0x1037
#endif
#ifndef KEY_PAD_8
#define KEY_PAD_8 0x1038
#endif
#ifndef KEY_PAD_9
#define KEY_PAD_9 0x1039
#endif

/* added to the code of a key that went down while alt or control was down */
#ifndef KEY_MOD_CTRL
#define KEY_MOD_CTRL 0x2000
#endif
#ifndef KEY_MOD_ALT
#define KEY_MOD_ALT 0x4000
#endif

/* the bits above the scan code in a gsys_keystroke's code */
#ifndef KEYSTROKE_EXTENDED
#define KEYSTROKE_EXTENDED 0x100
#endif
#ifndef KEYSTROKE_DOWN
#define KEYSTROKE_DOWN 0x200
#endif

/* Windows' virtual keys */
#ifndef VK_BACK
#define VK_BACK 0x08
#endif
#ifndef VK_TAB
#define VK_TAB 0x09
#endif
#ifndef VK_RETURN
#define VK_RETURN 0x0d
#endif
#ifndef VK_SHIFT
#define VK_SHIFT 0x10
#endif
#ifndef VK_CONTROL
#define VK_CONTROL 0x11
#endif
#ifndef VK_CAPITAL
#define VK_CAPITAL 0x14
#endif
#ifndef VK_ESCAPE
#define VK_ESCAPE 0x1b
#endif
#ifndef VK_SPACE
#define VK_SPACE 0x20
#endif
#ifndef VK_PRIOR
#define VK_PRIOR 0x21
#endif
#ifndef VK_NEXT
#define VK_NEXT 0x22
#endif
#ifndef VK_END
#define VK_END 0x23
#endif
#ifndef VK_HOME
#define VK_HOME 0x24
#endif
#ifndef VK_LEFT
#define VK_LEFT 0x25
#endif
#ifndef VK_UP
#define VK_UP 0x26
#endif
#ifndef VK_RIGHT
#define VK_RIGHT 0x27
#endif
#ifndef VK_DOWN
#define VK_DOWN 0x28
#endif
#ifndef VK_INSERT
#define VK_INSERT 0x2d
#endif
#ifndef VK_DELETE
#define VK_DELETE 0x2e
#endif
#ifndef VK_NUMPAD0
#define VK_NUMPAD0 0x60
#endif
#ifndef VK_NUMPAD1
#define VK_NUMPAD1 0x61
#endif
#ifndef VK_NUMPAD2
#define VK_NUMPAD2 0x62
#endif
#ifndef VK_NUMPAD3
#define VK_NUMPAD3 0x63
#endif
#ifndef VK_NUMPAD4
#define VK_NUMPAD4 0x64
#endif
#ifndef VK_NUMPAD5
#define VK_NUMPAD5 0x65
#endif
#ifndef VK_NUMPAD6
#define VK_NUMPAD6 0x66
#endif
#ifndef VK_NUMPAD7
#define VK_NUMPAD7 0x67
#endif
#ifndef VK_NUMPAD8
#define VK_NUMPAD8 0x68
#endif
#ifndef VK_NUMPAD9
#define VK_NUMPAD9 0x69
#endif
#ifndef VK_MULTIPLY
#define VK_MULTIPLY 0x6a
#endif
#ifndef VK_ADD
#define VK_ADD 0x6b
#endif
#ifndef VK_SUBTRACT
#define VK_SUBTRACT 0x6d
#endif
#ifndef VK_DECIMAL
#define VK_DECIMAL 0x6e
#endif
#ifndef VK_DIVIDE
#define VK_DIVIDE 0x6f
#endif
#ifndef VK_F1
#define VK_F1 0x70
#endif
#ifndef VK_F2
#define VK_F2 0x71
#endif
#ifndef VK_F3
#define VK_F3 0x72
#endif
#ifndef VK_F4
#define VK_F4 0x73
#endif
#ifndef VK_F5
#define VK_F5 0x74
#endif
#ifndef VK_F6
#define VK_F6 0x75
#endif
#ifndef VK_F7
#define VK_F7 0x76
#endif
#ifndef VK_F8
#define VK_F8 0x77
#endif
#ifndef VK_F9
#define VK_F9 0x78
#endif
#ifndef VK_F10
#define VK_F10 0x79
#endif
#ifndef VK_F11
#define VK_F11 0x7a
#endif
#ifndef VK_F12
#define VK_F12 0x7b
#endif
#ifndef VK_NUMLOCK
#define VK_NUMLOCK 0x90
#endif

/* The module's Register slot: keeps the LecShare service table and the config string, registers the module interface
   and the keyboard service table, and returns 0. */
int __cdecl rogue_keyboard_Register(LecShare_ServiceTable *lecshare, char *config)
{
    rogue_keyboard_lecshare = lecshare;
    rogue_keyboard_module_config = config;
    rogue_keyboard_lecshare->Register("LECMODULE=rogue_keyboard", &rogue_keyboard_lecmodule_interface);
    rogue_keyboard_lecshare->Register("KEYBOARD=rogue", &rogue_keyboard_interface);
    return 0;
}

/* The module's option entry point, which supports no option: 0 answers 0 and anything else -1. */
int __cdecl rogue_keyboard_config(int option, ...)
{
    va_list args;

    va_start(args, option);
    if (option != 0) {
        /* note: a switch with no case, since the module has no option. The option functions of other modules (registry_config, timer_config) loop here over pairs of an option and its value, reading each with va_arg; with no case there is nothing to read, and the original has no loop. */
        switch (option) {
        default:
            return -1;
        }
    }
    va_end(args);
    return 0;
}

/* The module's Unregister slot: unregisters the two names rogue_keyboard_Register published. */
void __cdecl rogue_keyboard_Unregister(void)
{
    rogue_keyboard_lecshare->Unregister("KEYBOARD=rogue");
    rogue_keyboard_lecshare->Unregister("LECMODULE=rogue_keyboard");
}

/* The module's Startup slot: opens the keyboard through rogue_keyboard_Open. */
int __cdecl rogue_keyboard_Startup(void)
{
    return rogue_keyboard_Open();
}

/* The module's Shutdown slot: closes the keyboard through rogue_keyboard_Close. */
void __cdecl rogue_keyboard_Shutdown(void)
{
    rogue_keyboard_Close();
}

/* Takes the keystrokes of gsys's last reading of the keyboard into the module's ring and its key-down table; returns 1
   when any key went down. */
int __cdecl rogue_keyboard_Update(void)
{
    int any_down;
    gsys_keystate *state;
    int i;
    uint vkey;
    ushort scancode;
    int down;
    int extended;
    int key;
    int slot;

    any_down = 0;
    state = rogue_keyboard_state;
    /* note: state->valid is not tested. Where gsys_ReadKeyboard fails it leaves count and the strokes as they were,
       and those of the last reading are taken again */
    for (i = 0; i < state->count; i++) {
        vkey = state->strokes[i].vkey;
        scancode = state->strokes[i].code & 0xff;
        down = state->strokes[i].code & KEYSTROKE_DOWN;
        extended = state->strokes[i].code & KEYSTROKE_EXTENDED;
        if (extended != 0)
            scancode |= 0x80; /* an extended key's DirectInput code */
        if (down != 0) {
            any_down = 1;
            if (rogue_keyboard_queue_write + 1 != rogue_keyboard_queue_read
                && rogue_keyboard_queue_write - 0xff != rogue_keyboard_queue_read) {
                key = rogue_keyboard_TranslateKey(vkey, scancode);
                /* note: rogue_keyboard_TranslateKey never gives the codes of the right alt and shift keys */
                if (key != 0 && key != KEY_RIGHT_ALT && key != KEY_RIGHT_SHIFT && key != VK_CAPITAL) {
                    /* note: tests the left alt key twice; the right one (DIK_RMENU, scan code 0xb8) is never tested */
                    if (rogue_keyboard_keydown[DIK_LMENU] != 0 || rogue_keyboard_keydown[DIK_LMENU] != 0) {
                        key = tolower(key);
                        key |= KEY_MOD_ALT;
                    }
                    if (rogue_keyboard_keydown[DIK_LCONTROL] != 0) {
                        key = tolower(key);
                        key |= KEY_MOD_CTRL;
                    }
                    slot = rogue_keyboard_queue_write;
                    rogue_keyboard_queue_write++;
                    if (rogue_keyboard_queue_write >= 0x100)
                        rogue_keyboard_queue_write = 0;
                    rogue_keyboard_queue[rogue_keyboard_queue_write].key = 0;
                    rogue_keyboard_queue[rogue_keyboard_queue_write].scancode = 0;
                    rogue_keyboard_queue[slot].key = key;
                    rogue_keyboard_queue[slot].scancode = scancode;
                }
            }
            if (scancode < 0x100)
                rogue_keyboard_keydown[scancode] = 0xff;
        } else {
            /* note: a key going up is queued for F10 alone, and without the full-ring test */
            if (vkey == VK_F10) {
                slot = rogue_keyboard_queue_write;
                rogue_keyboard_queue_write++;
                if (rogue_keyboard_queue_write >= 0x100)
                    rogue_keyboard_queue_write = 0;
                rogue_keyboard_queue[rogue_keyboard_queue_write].key = 0;
                rogue_keyboard_queue[rogue_keyboard_queue_write].scancode = 0;
                rogue_keyboard_queue[slot].key = rogue_keyboard_TranslateKey(vkey, scancode);
                rogue_keyboard_queue[slot].scancode = scancode;
            }
            if (scancode < 0x100)
                rogue_keyboard_keydown[scancode] = 0;
        }
    }
    return any_down;
}

/* Counts one more user of the keyboard and, on the first, points the module at gsys's keyboard_state and empties its
   keystroke ring. Returns 0. */
int __cdecl rogue_keyboard_Open(void)
{
    if (rogue_keyboard_use_count++ != 0)
        return 0;
    rogue_keyboard_state = &keyboard_state;
    rogue_keyboard_queue_write = 0;
    rogue_keyboard_queue_read = 0;
    rogue_keyboard_queue[0].key = 0;
    rogue_keyboard_queue[0].scancode = 0;
    return 0;
}

/* Counts one user of the keyboard off. */
void __cdecl rogue_keyboard_Close(void)
{
    rogue_keyboard_use_count--;
}

/* Empties the key buffer. */
void __cdecl rogue_keyboard_Flush(void)
{
    rogue_keyboard_queue_read = rogue_keyboard_queue_write;
}

/* Returns the next buffered key, removing it when asked. */
int __cdecl rogue_keyboard_Read(int remove)
{
    int key;

    key = rogue_keyboard_queue[rogue_keyboard_queue_read].key;
    if (key != 0 && remove != 0) {
        if (rogue_keyboard_queue_read == 0xff)
            rogue_keyboard_queue_read = 0;
        else
            rogue_keyboard_queue_read++;
    }
    return key;
}

/* Returns the scan code of the keystroke at the front of the ring, 0 when it is empty, and takes that entry off when
   remove is set. */
int __cdecl rogue_keyboard_ReadScanCode(int remove)
{
    int scancode;

    scancode = rogue_keyboard_queue[rogue_keyboard_queue_read].scancode;
    if (scancode != 0 && remove != 0) {
        if (rogue_keyboard_queue_read == 0xff)
            rogue_keyboard_queue_read = 0;
        else
            rogue_keyboard_queue_read++;
    }
    return scancode;
}

/* Returns gsys's key-down byte for one key. */
int __cdecl rogue_keyboard_GetKeyState(int key)
{
    return keyboard_state.keys[key];
}

/* Returns whether a key is down, as its byte in the module's key-down table: 0xff, or 0 when it is up. Only the codes
   with a case below are looked up as key codes; any other is taken for a scan code, which the characters that
   rogue_keyboard_Read returns are not. With KEY_MOD_ALT or KEY_MOD_CTRL in key it is 0 unless that key is down too. */
int __cdecl rogue_keyboard_Query(int key)
{
    /* note: tests the left alt key twice, as rogue_keyboard_Update does */
    if ((key & KEY_MOD_ALT) != 0 && rogue_keyboard_keydown[DIK_LMENU] == 0 && rogue_keyboard_keydown[DIK_LMENU] == 0)
        return 0;
    if ((key & KEY_MOD_CTRL) != 0 && rogue_keyboard_keydown[DIK_LCONTROL] == 0)
        return 0;
    key &= 0xfff;
    /* note: after the mask no code is above 0xfff, so the two KEY_PAD_ cases below never match; the keypad
       codes rogue_keyboard_TranslateKey makes (0x1030 to 0x1039, 0x102a to 0x102f) come to the range test without
       their 0x1000 bit and read the entries of other keys (0x102a reads DIK_LSHIFT's) */
    switch (key) {
    case KEY_LEFT_SHIFT:
        return rogue_keyboard_keydown[DIK_LSHIFT];
    case KEY_RIGHT_SHIFT:
        return rogue_keyboard_keydown[DIK_RSHIFT];
    case KEY_LEFT_ALT:
        return rogue_keyboard_keydown[DIK_LMENU];
    case KEY_RIGHT_ALT:
        return rogue_keyboard_keydown[DIK_LMENU]; /* note: the left alt key again, as for KEY_LEFT_ALT */
    case KEY_ctrl:
        return rogue_keyboard_keydown[DIK_LCONTROL];
    case KEY_NUMLOCK:
        return rogue_keyboard_keydown[DIK_NUMLOCK];
    case KEY_PAD_MULTIPLY:
        return rogue_keyboard_keydown[DIK_MULTIPLY];
    case KEY_PAD_SUBTRACT:
        return rogue_keyboard_keydown[DIK_SUBTRACT];
    }
    /* note: the table has 256 entries, so the codes from 0x100 to 0x15c, but for KEY_NUMLOCK, read past its end (those of the cursor and function keys are among them): in the original, the ring's indices and the use count, and behind them rogue_mouse's globals */
    if (key > 0 && key < 0x15d)
        return rogue_keyboard_keydown[key];
    return 0;
}

/* Turns a virtual key and scan code into the module's key code: ToAscii's character, or the code it keeps for a named
   key, or the virtual key itself; 0 where ToAscii gives two characters. */
int __cdecl rogue_keyboard_TranslateKey(UINT uVirtKey, UINT uScanCode)
{
    int count;
    int key_code;
    WORD chars[2];
    int shift;

    key_code = 0;
    chars[0] = 0; /* not in the original: ToAscii may write the low byte alone */
    shift = rogue_keyboard_keydown[DIK_LSHIFT] | rogue_keyboard_keydown[DIK_RSHIFT];
    rogue_keyboard_vkey_state[VK_SHIFT] = (byte)shift;
    count = ToAscii(uVirtKey, uScanCode, rogue_keyboard_vkey_state, chars, 0);
    if (count == 1)
        return (short)chars[0];
    if (count == 2)
        return 0;
    switch (uVirtKey) {
    case VK_BACK:
        key_code = KEY_BACKSPACE;
        break;
    case VK_TAB:
        key_code = KEY_TAB;
        break;
    case VK_RETURN:
        key_code = KEY_RETURN;
        break;
    case VK_CONTROL:
        key_code = KEY_ctrl;
        break;
    case VK_ESCAPE:
        key_code = KEY_ESCAPE;
        break;
    case VK_SPACE:
        key_code = KEY_SPACE;
        break;
    case VK_PRIOR:
        key_code = KEY_pgup;
        break;
    case VK_NEXT:
        key_code = KEY_pgdn;
        break;
    case VK_END:
        key_code = KEY_END;
        break;
    case VK_HOME:
        key_code = KEY_HOME;
        break;
    case VK_LEFT:
        key_code = KEY_left;
        break;
    case VK_UP:
        key_code = KEY_up;
        break;
    case VK_RIGHT:
        key_code = KEY_right;
        break;
    case VK_DOWN:
        key_code = KEY_down;
        break;
    case VK_INSERT:
        key_code = KEY_INSERT;
        break;
    case VK_DELETE:
        key_code = KEY_DELETE;
        break;
    case VK_NUMPAD0:
        key_code = KEY_PAD_0;
        break;
    case VK_NUMPAD1:
        key_code = KEY_PAD_1;
        break;
    case VK_NUMPAD2:
        key_code = KEY_PAD_2;
        break;
    case VK_NUMPAD3:
        key_code = KEY_PAD_3;
        break;
    case VK_NUMPAD4:
        key_code = KEY_PAD_4;
        break;
    case VK_NUMPAD5:
        key_code = KEY_PAD_5;
        break;
    case VK_NUMPAD6:
        key_code = KEY_PAD_6;
        break;
    case VK_NUMPAD7:
        key_code = KEY_PAD_7;
        break;
    case VK_NUMPAD8:
        key_code = KEY_PAD_8;
        break;
    case VK_NUMPAD9:
        key_code = KEY_PAD_9;
        break;
    case VK_MULTIPLY:
        key_code = KEY_PAD_MULTIPLY;
        break;
    case VK_ADD:
        key_code = KEY_PAD_ADD;
        break;
    case VK_SUBTRACT:
        key_code = KEY_PAD_SUBTRACT;
        break;
    case VK_DECIMAL:
        key_code = KEY_PAD_DECIMAL;
        break;
    case VK_DIVIDE:
        key_code = KEY_PAD_DIVIDE;
        break;
    case VK_F1:
        key_code = shift != 0 ? KEY_SHIFT_F1 : KEY_F1;
        break;
    case VK_F2:
        key_code = shift != 0 ? KEY_SHIFT_F2 : KEY_F2;
        break;
    case VK_F3:
        key_code = shift != 0 ? KEY_SHIFT_F3 : KEY_F3;
        break;
    case VK_F4:
        key_code = shift != 0 ? KEY_SHIFT_F4 : KEY_F4;
        break;
    case VK_F5:
        key_code = shift != 0 ? KEY_SHIFT_F5 : KEY_F5;
        break;
    case VK_F6:
        key_code = shift != 0 ? KEY_SHIFT_F6 : KEY_F6;
        break;
    case VK_F7:
        key_code = shift != 0 ? KEY_SHIFT_F7 : KEY_F7;
        break;
    case VK_F8:
        key_code = shift != 0 ? KEY_SHIFT_F8 : KEY_F8;
        break;
    case VK_F9:
        key_code = shift != 0 ? KEY_SHIFT_F9 : KEY_F9;
        break;
    case VK_F10:
        key_code = shift != 0 ? KEY_SHIFT_F10 : KEY_F10;
        break;
    case VK_F11:
        key_code = shift != 0 ? KEY_SHIFT_F11 : KEY_F11;
        break;
    case VK_F12:
        key_code = shift != 0 ? KEY_SHIFT_F12 : KEY_F12;
        break;
    case VK_NUMLOCK:
        key_code = KEY_NUMLOCK;
        break;
    default:
        key_code = uVirtKey;
        break;
    }
    return key_code;
}

/* Copies the name of the key with this scan code into dst, with its label in front ("/DIK_ESCAPE/ESC"), and returns 1,
   or returns 0 when the table has no row for it. */
int __cdecl ctl_KeyboardScanToString(int scancode, char *dst)
{
    int i;
    int found;

    i = 0;
    found = 0;
    while (rogue_keyboard_keys[i].scancode != -1) {
        if (rogue_keyboard_keys[i].scancode == scancode) {
            found = 1;
            strcpy(dst, rogue_keyboard_keys[i].name);
            break;
        }
        i++;
    }
    if (found != 0)
        return 1;
    return 0;
}
