#include "rs3d_platform.h"
#include "rs3d_decls.h"

/* shell: the log windows of HAL and GSYS (class 'ShellClass'), of which boot.c opens one, "Main log", when
   logging to a window is asked for. A window shows part of a text buffer of up to 256 rows of 128 characters
   in the system's fixed font, with scroll bars, and can follow the text as it is written. Windows are named
   by their slot in shell_windows, 1 to 8; slot 0 only serves the messages a window gets before it knows its
   number. */

/* The platform's values the code passes and compares, as the platform documents them. */
#ifndef TRUE
#define TRUE 1
#endif
#ifndef FALSE
#define FALSE 0
#endif
#ifndef LOWORD
#define LOWORD(l) ((WORD)((DWORD)(l) & 0xffff))   /* of a message's parameter: a width, a column or a scroll code */
#endif
#ifndef HIWORD
#define HIWORD(l) ((WORD)((DWORD)(l) >> 16))      /* of a message's parameter: a height, a row or a thumb position */
#endif
#ifndef SYSTEM_FIXED_FONT
#define SYSTEM_FIXED_FONT 16                      /* GetStockObject's object: the font of the text */
#endif
#ifndef WHITE_BRUSH
#define WHITE_BRUSH 0                             /* GetStockObject's object: the background of the windows */
#endif
#ifndef WM_CREATE
#define WM_CREATE 0x0001                          /* the messages */
#endif
#ifndef WM_DESTROY
#define WM_DESTROY 0x0002                         /* sent by shell_DestroyWindows; shell_WindowProc has no case for it */
#endif
#ifndef WM_SIZE
#define WM_SIZE 0x0005
#endif
#ifndef WM_PAINT
#define WM_PAINT 0x000f
#endif
#ifndef WM_CLOSE
#define WM_CLOSE 0x0010
#endif
#ifndef WM_HSCROLL
#define WM_HSCROLL 0x0114                         
#endif
#ifndef WM_VSCROLL
#define WM_VSCROLL 0x0115
#endif
#ifndef WM_USER
#define WM_USER 0x0400                            /* the window's own messages: WM_USER, WM_USER + 1 */
#endif
#ifndef SB_HORZ
#define SB_HORZ 0                                 /* the scroll bars and the scroll codes: SetScrollPos, */
#endif                                            /* SetScrollInfo, ShowScrollBar, WM_HSCROLL and WM_VSCROLL */
#ifndef SB_VERT
#define SB_VERT 1
#endif
#ifndef SB_LINEUP
#define SB_LINEUP 0
#endif
#ifndef SB_LINELEFT
#define SB_LINELEFT 0
#endif
#ifndef SB_LINEDOWN
#define SB_LINEDOWN 1
#endif
#ifndef SB_LINERIGHT
#define SB_LINERIGHT 1
#endif
#ifndef SB_PAGEUP
#define SB_PAGEUP 2
#endif
#ifndef SB_PAGELEFT
#define SB_PAGELEFT 2
#endif
#ifndef SB_PAGEDOWN
#define SB_PAGEDOWN 3
#endif
#ifndef SB_PAGERIGHT
#define SB_PAGERIGHT 3
#endif
#ifndef SB_THUMBPOSITION
#define SB_THUMBPOSITION 4
#endif
#ifndef SB_THUMBTRACK
#define SB_THUMBTRACK 5
#endif
#ifndef SIF_RANGE
#define SIF_RANGE 0x0001                          /* SCROLLINFO.fMask, with SIF_PAGE */
#endif
#ifndef SIF_PAGE
#define SIF_PAGE 0x0002
#endif
#ifndef WS_EX_APPWINDOW
#define WS_EX_APPWINDOW 0x00040000                /* CreateWindowExA's extended style */
#endif
#ifndef WS_CLIPCHILDREN
#define WS_CLIPCHILDREN 0x02000000                /* its style, with WS_CAPTION and WS_THICKFRAME */
#endif
#ifndef WS_CAPTION
#define WS_CAPTION 0x00c00000
#endif
#ifndef WS_THICKFRAME
#define WS_THICKFRAME 0x00040000
#endif
#ifndef CW_USEDEFAULT
#define CW_USEDEFAULT ((int)0x80000000)           /* the place and the size at the creation; SetWindowPos then sets both */
#endif
#ifndef SM_CXVSCROLL
#define SM_CXVSCROLL 2                            /* GetSystemMetrics' indexes */
#endif
#ifndef SM_CYHSCROLL
#define SM_CYHSCROLL 3
#endif
#ifndef SM_CYCAPTION
#define SM_CYCAPTION 4
#endif
#ifndef SM_CXBORDER
#define SM_CXBORDER 5
#endif
#ifndef SM_CXFRAME
#define SM_CXFRAME 32
#endif
#ifndef SM_CYFRAME
#define SM_CYFRAME 33
#endif
#ifndef SW_SHOWNORMAL
#define SW_SHOWNORMAL 1                           /* ShowWindow's command */
#endif
#ifndef IDI_APPLICATION
#define IDI_APPLICATION ((LPCSTR)32512)           /* MAKEINTRESOURCE(32512) */
#endif
#ifndef IDC_ARROW
#define IDC_ARROW ((LPCSTR)32512)                 /* MAKEINTRESOURCE(32512) */
#endif

/* WM_CREATE work for a log window: reads the system fixed font's metrics into its record, fills its text with
   spaces and resets the write and scroll positions. */
void __fastcall shell_InitWindow(HDC hdc)
{
    HGDIOBJ font;
    shell_window *window;

    font = GetStockObject(SYSTEM_FIXED_FONT);
    SelectObject(hdc, font);
    /* the window being created is shell_new_window_id's: WM_CREATE arrives before shell_CreateWindow stores the
       id in the window's word */
    GetTextMetricsA(hdc, &shell_windows[shell_new_window_id].tm);
    window = &shell_windows[shell_new_window_id];   /* the id is read again after the call */
    memset(window->text, ' ', sizeof(window->text));
    window->cursor_y = 0;
    window->cursor_x = 0;
    window->scroll_x = 0;
    window->scroll_y = 0;
}

/* Returns how many text columns fit in a log window's client area, limited to the columns left after the
   horizontal scroll position. */
ushort __fastcall shell_GetVisibleColumns(ushort id)
{
    shell_window *window = &shell_windows[id];
    int char_width;
    ushort fit;

    char_width = window->tm.tmMaxCharWidth;
    /* a partly visible column counts: the width rounded up to whole characters, truncated to 16 bits */
    fit = (ushort)((window->client_width + char_width - 1) / char_width);
    if (window->scroll_x + fit > window->columns) {
        fit = window->columns - window->scroll_x;
    }
    return fit;
}

/* Returns how many text rows fit in a log window's client area, limited to the rows left after the vertical
   scroll position. */
ushort __fastcall shell_GetVisibleRows(ushort id)
{
    shell_window *window = &shell_windows[id];
    int line_height;
    ushort fit;

    line_height = window->tm.tmHeight;
    /* a partly visible row counts: the height rounded up to whole lines, truncated to 16 bits */
    fit = (ushort)((window->client_height + line_height - 1) / line_height);
    if (window->scroll_y + fit > window->rows) {
        fit = window->rows - window->scroll_y;
    }
    return fit;
}

/* Asks a log window to redraw its text now (WM_USER). */
void __fastcall shell_Redraw(ushort id)
{
    SendMessageA(shell_windows[id].hwnd, WM_USER, 0, 0);
}

/* Draws the visible part of a log window's text, one TextOutA per row, in the system fixed font. */
void __fastcall shell_DrawText(HDC hdc, ushort id)
{
    HGDIOBJ font;
    ushort visible_columns;
    ushort visible_rows;
    shell_window *window;
    int row;

    font = GetStockObject(SYSTEM_FIXED_FONT);
    SelectObject(hdc, font);
    visible_columns = shell_GetVisibleColumns(id);
    visible_rows = shell_GetVisibleRows(id);
    if (visible_columns != 0) {
        window = &shell_windows[id];
        for (row = 0; row < visible_rows; row++) {
            TextOutA(hdc, 0, window->tm.tmHeight * row,
                     &window->text[window->scroll_y + row][window->scroll_x], visible_columns);
        }
    }
}

/* Ends the current line of a log window (pads it with spaces) and moves to the next, scrolling the text buffer
   up a line when it is full. */
void __fastcall shell_NewLine(ushort id)
{
    shell_window *window = &shell_windows[id];
    int row;

    while (window->cursor_x < window->columns) {
        window->text[window->cursor_y][window->cursor_x] = ' ';
        window->cursor_x++;
    }
    window->cursor_x = 0;
    window->cursor_y++;
    if (window->cursor_y == window->rows) {
        for (row = 1; row < window->rows; row++) {
            memcpy(window->text[row - 1], window->text[row], sizeof(window->text[row]));
        }
        window->cursor_y = window->rows - 1;
        memset(window->text[window->rows - 1], ' ', sizeof(window->text[0]));
    }
}

/* Writes a string into a log window's text buffer at the write position, wrapping at the column count and
   breaking lines at newlines. */
void __fastcall shell_PutText(ushort id, char *text)
{
    shell_window *window = &shell_windows[id];
    char c;

    for (c = *text; c != '\0'; c = *++text) {
        if (c != '\n') {
            window->text[window->cursor_y][window->cursor_x] = c;
            window->cursor_x++;
            if (window->cursor_x != window->columns) {
                continue;
            }
        }
        shell_NewLine(id);   /* a newline, or the row is full */
    }
}

/* When the window scrolls automatically and its write row is below the visible rows, asks it (WM_USER+1) to
   scroll to column 0 and down until the write row is the bottom one, and returns true; else returns false. */
bool __fastcall shell_ScrollToCursor(ushort id)
{
    shell_window *window = &shell_windows[id];
    ushort visible_rows;

    if (window->autoscroll) {
        visible_rows = shell_GetVisibleRows(id);
        if (window->cursor_y - window->scroll_y >= visible_rows) {
            visible_rows = shell_GetVisibleRows(id);
            /* lParam: the new horizontal position in its low word (0), the new top row in its high word */
            SendMessageA(window->hwnd, WM_USER + 1, 0, (window->cursor_y - visible_rows + 1) << 16);
            return true;
        }
    }
    return false;
}

/* Appends text to an open log window and shows it: a window that scrolls automatically scrolls to its write row when
   that is below the visible rows; else the window draws again the rows it already shows. */
void __fastcall shell_Print(ushort id, char *text)
{
    if (shell_windows[id].hwnd != NULL) {
        shell_PutText(id, text);
        if (!shell_ScrollToCursor(id)) {
            shell_Redraw(id);
        }
    }
}

/* Window procedure of the 'ShellClass' log windows: create, size (scroll bars), paint, scroll, WM_USER redraw and
   WM_USER+1 set scroll position; ignores WM_CLOSE. */
LRESULT __stdcall shell_WindowProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    WORD id;
    shell_window *window;
    HDC hdc;
    ushort visible;
    ushort old_scroll;
    ushort old_scroll_x;
    ushort old_scroll_y;
    SCROLLINFO si;
    PAINTSTRUCT ps;

    /* 0 until shell_CreateWindow stores the window's id: the messages of its creation use slot 0, whose font
       metrics shell_RegisterClass sets to 1 */
    id = GetWindowWord(hWnd, 0);
    window = &shell_windows[id];
    switch (msg) {
    case WM_CREATE:
        hdc = GetDC(hWnd);
        shell_InitWindow(hdc);
        ReleaseDC(hWnd, hdc);
        return 0;

    case WM_SIZE:
        window->client_width = LOWORD(lParam);
        window->client_height = HIWORD(lParam);
        visible = shell_GetVisibleRows(id);
        if (visible < window->rows) {
            si.cbSize = sizeof(si);
            si.fMask = SIF_RANGE | SIF_PAGE;
            si.nMin = 0;
            si.nMax = window->rows - 1;
            si.nPage = visible;
            SetScrollInfo(hWnd, SB_VERT, &si, TRUE);
            ShowScrollBar(hWnd, SB_VERT, TRUE);
        } else {
            ShowScrollBar(hWnd, SB_VERT, FALSE);
        }
        visible = shell_GetVisibleColumns(id);
        if (visible < window->columns) {
            si.cbSize = sizeof(si);
            si.fMask = SIF_RANGE | SIF_PAGE;
            si.nMin = 0;
            si.nMax = window->columns - 1;
            si.nPage = visible;
            SetScrollInfo(hWnd, SB_HORZ, &si, TRUE);
            ShowScrollBar(hWnd, SB_HORZ, TRUE);
        } else {
            ShowScrollBar(hWnd, SB_HORZ, FALSE);
        }
        return 0;

    case WM_PAINT:
        BeginPaint(hWnd, &ps);
        shell_DrawText(ps.hdc, id);
        EndPaint(hWnd, &ps);
        return 0;

    case WM_CLOSE:
        return 0;   /* the user cannot close a log window */

    case WM_HSCROLL:
        old_scroll = window->scroll_x;
        switch ((short)LOWORD(wParam)) {
        case SB_LINELEFT:
            if (window->scroll_x != 0) {
                window->scroll_x--;
            }
            break;
        case SB_LINERIGHT:
            visible = shell_GetVisibleColumns(id);
            if (old_scroll < window->columns - visible) {
                window->scroll_x = old_scroll + 1;
            }
            break;
        case SB_PAGELEFT:
            if (shell_GetVisibleColumns(id) < window->scroll_x) {
                window->scroll_x -= shell_GetVisibleColumns(id);
            } else {
                window->scroll_x = 0;
            }
            break;
        case SB_PAGERIGHT:
            if (shell_GetVisibleColumns(id) * 2 + window->scroll_x > window->columns) {
                visible = shell_GetVisibleColumns(id);
                window->scroll_x = window->columns - visible;
            } else {
                window->scroll_x += shell_GetVisibleColumns(id);
            }
            break;
        case SB_THUMBPOSITION:
        case SB_THUMBTRACK:
            window->scroll_x = HIWORD(wParam);
            break;
        }
        SetScrollPos(hWnd, SB_HORZ, window->scroll_x, TRUE);
        if (old_scroll != window->scroll_x) {
            shell_Redraw(id);
        }
        return 0;

    case WM_VSCROLL:
        old_scroll = window->scroll_y;
        switch ((short)LOWORD(wParam)) {
        case SB_LINEUP:
            if (window->scroll_y != 0) {
                window->scroll_y--;
            }
            break;
        case SB_LINEDOWN:
            visible = shell_GetVisibleRows(id);
            if (old_scroll < window->rows - visible) {
                window->scroll_y = old_scroll + 1;
            }
            break;
        case SB_PAGEUP:
            if (shell_GetVisibleRows(id) < window->scroll_y) {
                window->scroll_y -= shell_GetVisibleRows(id);
            } else {
                window->scroll_y = 0;
            }
            break;
        case SB_PAGEDOWN:
            if (shell_GetVisibleRows(id) * 2 + window->scroll_y > window->rows) {
                visible = shell_GetVisibleRows(id);
                window->scroll_y = window->rows - visible;
            } else {
                window->scroll_y += shell_GetVisibleRows(id);
            }
            break;
        case SB_THUMBPOSITION:
        case SB_THUMBTRACK:
            window->scroll_y = HIWORD(wParam);
            break;
        }
        SetScrollPos(hWnd, SB_VERT, window->scroll_y, TRUE);
        if (old_scroll != window->scroll_y) {
            shell_Redraw(id);
        }
        return 0;

    case WM_USER:   /* shell_Redraw: draw now */
        hdc = GetDC(hWnd);
        shell_DrawText(hdc, id);
        ReleaseDC(hWnd, hdc);
        return 0;

    case WM_USER + 1:   /* shell_ScrollToCursor: the new position, horizontal in the low word, vertical in the high */
        old_scroll_x = window->scroll_x;
        old_scroll_y = window->scroll_y;
        window->scroll_y = HIWORD(lParam);
        window->scroll_x = LOWORD(lParam);
        SetScrollPos(hWnd, SB_VERT, window->scroll_y, TRUE);
        SetScrollPos(hWnd, SB_HORZ, window->scroll_x, TRUE);
        if (old_scroll_y != window->scroll_y || old_scroll_x != window->scroll_x) {
            shell_Redraw(id);
        }
        return 0;

    default:
        /* note: the MDI child default, though the windows are top-level ones with no MDI client */
        return DefMDIChildProcA(hWnd, msg, wParam, lParam);
    }
}

/* Creates and shows a 'ShellClass' log window sized to width x height characters at (x, y), with a text buffer of
   columns x rows; returns its id (1..8), 0 on failure. */
ushort __fastcall shell_CreateWindow(char *title, short x, short y, short width, short height, ushort columns,
                                     ushort rows, bool autoscroll)
{
    ushort id;
    shell_window *window;
    int frame_h;
    int caption_h;
    int hscroll_h;
    int win_h;
    int frame_w;
    int border_w;
    int vscroll_w;
    int win_w;

    for (id = 1; id < 9; id++) {
        if (shell_windows[id].hwnd == NULL) {
            window = &shell_windows[id];
            shell_new_window_id = id;   /* shell_InitWindow's window, at WM_CREATE */
            window->columns = columns;
            window->rows = rows;
            window->autoscroll = autoscroll;
            window->hwnd = CreateWindowExA(WS_EX_APPWINDOW, "ShellClass", title,
                                           WS_CLIPCHILDREN | WS_CAPTION | WS_THICKFRAME,
                                           CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT,
                                           NULL, NULL, boot_hInstance, NULL);
            if (window->hwnd == NULL) {
                return 0;
            }
            SetWindowWord(window->hwnd, 0, id);
            /* the window's size: the text's in characters of the font WM_CREATE read, plus the frame, the
               caption and the scroll bars (note: the width adds SM_CXBORDER, the height no SM_CYBORDER) */
            frame_h = GetSystemMetrics(SM_CYFRAME);
            caption_h = GetSystemMetrics(SM_CYCAPTION);
            hscroll_h = GetSystemMetrics(SM_CYHSCROLL);
            win_h = frame_h * 2 + caption_h + hscroll_h + window->tm.tmHeight * height;
            frame_w = GetSystemMetrics(SM_CXFRAME);
            border_w = GetSystemMetrics(SM_CXBORDER);
            vscroll_w = GetSystemMetrics(SM_CXVSCROLL);
            win_w = frame_w * 2 + border_w + vscroll_w + window->tm.tmMaxCharWidth * width;
            SetWindowPos(window->hwnd, NULL, x, y, win_w, win_h, 0);
            ShowWindow(window->hwnd, SW_SHOWNORMAL);
            UpdateWindow(window->hwnd);
            return id;
        }
    }
    return 0;
}

/* Marks every log-window slot free (its hwnd NULL) and registers the 'ShellClass' window class; returns whether the
   class was registered. */
bool __cdecl shell_RegisterClass(void)
{
    int i;

    for (i = 0; i < 9; i++) {
        shell_windows[i].hwnd = NULL;
    }
    /* slot 0 serves the messages a window gets before it has its id (shell_WindowProc): no division by 0 */
    shell_windows[0].tm.tmMaxCharWidth = 1;
    shell_windows[0].tm.tmHeight = 1;
    shell_wndclass.style = 0;
    shell_wndclass.lpfnWndProc = shell_WindowProc;
    shell_wndclass.cbClsExtra = 0;
    shell_wndclass.cbWndExtra = 2;   /* the window's id, a WORD at index 0 */
    shell_wndclass.hInstance = boot_hInstance;
    shell_wndclass.hIcon = LoadIconA(NULL, IDI_APPLICATION);
    shell_wndclass.hCursor = LoadCursorA(NULL, IDC_ARROW);
    shell_wndclass.hbrBackground = GetStockObject(WHITE_BRUSH);
    shell_wndclass.lpszMenuName = NULL;
    shell_wndclass.lpszClassName = "ShellClass";
    return RegisterClassA(&shell_wndclass) != 0;
}

/* Sends WM_DESTROY to every open log window. */
void __cdecl shell_DestroyWindows(void)
{
    int i;

    for (i = 0; i < 9; i++) {
        if (shell_windows[i].hwnd != NULL) {
            /* note: a sent WM_DESTROY destroys no window (DestroyWindow does); here it reaches DefMDIChildProcA */
            SendMessageA(shell_windows[i].hwnd, WM_DESTROY, 0, 0);
        }
    }
}
