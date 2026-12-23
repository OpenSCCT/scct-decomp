// versus_windows_viewport_cursor.cpp -- the mouse cursor an editor viewport shows
#include "versus_windows_viewport.h"
#include "versus_core_globals.h"

#define MAKEINTRESOURCE(Id) ((const TCHAR *)(Id))
#define IDC_ARROW MAKEINTRESOURCE(32512)
#define IDC_WAIT MAKEINTRESOURCE(32514)
#define IDC_CROSS MAKEINTRESOURCE(32515)

// UWindowsViewport::SetModeCursor: the engine says which cursor its editing mode wants. The
// numbers are the engine's; no table names them in this program.
void UWindowsViewport::SetModeCursor()
{
    if (GIsSlowTask) {
        SetCursor(LoadCursorW(0, IDC_WAIT));
        return;
    }
    HCURSOR Cursor = 0;
    switch (GetOuterUClient()->Engine->EdGetCursor(this)) {
    case 2:
        Cursor = LoadCursorW(hInstanceWindow, MAKEINTRESOURCE(101));
        break;
    case 5:
        Cursor = LoadCursorW(hInstanceWindow, MAKEINTRESOURCE(104));
        break;
    case 8:
        Cursor = LoadCursorW(hInstanceWindow, MAKEINTRESOURCE(105));
        break;
    case 18:
        Cursor = LoadCursorW(hInstanceWindow, MAKEINTRESOURCE(123));
        break;
    case 11:
        Cursor = LoadCursorW(hInstanceWindow, MAKEINTRESOURCE(113));
        break;
    case 13:
        Cursor = LoadCursorW(hInstanceWindow, MAKEINTRESOURCE(115));
        break;
    case 14:
        Cursor = LoadCursorW(hInstanceWindow, MAKEINTRESOURCE(114));
        break;
    case 25:
        Cursor = LoadCursorW(hInstanceWindow, MAKEINTRESOURCE(124));
        break;
    case 24:
        Cursor = LoadCursorW(hInstanceWindow, MAKEINTRESOURCE(125));
        break;
    case 26:
        Cursor = LoadCursorW(hInstanceWindow, MAKEINTRESOURCE(126));
        break;
    case 27:
        Cursor = LoadCursorW(hInstanceWindow, MAKEINTRESOURCE(122));
        break;
    case 36:
        Cursor = LoadCursorW(hInstanceWindow, MAKEINTRESOURCE(124));
        break;
    case 30:
        Cursor = LoadCursorW(hInstanceWindow, MAKEINTRESOURCE(128));
        break;
    case 31:
        Cursor = LoadCursorW(hInstanceWindow, MAKEINTRESOURCE(130));
        break;
    case 33:
        Cursor = LoadCursorW(hInstanceWindow, MAKEINTRESOURCE(138));
        break;
    case 35:
        Cursor = LoadCursorW(hInstanceWindow, MAKEINTRESOURCE(139));
        break;
    case 0:
    case 1:
    case 21:
    case 22:
    case 29:
    case 32:
    case 50:
        Cursor = LoadCursorW(0, IDC_CROSS);
        break;
    case 19:
    case 20:
        Cursor = LoadCursorW(0, IDC_ARROW);
        break;
    case 28:
        break;
    default:
        Cursor = LoadCursorW(0, IDC_ARROW);
        break;
    }
    SetCursor(Cursor);
}
