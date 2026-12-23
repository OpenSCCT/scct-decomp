// versus_window_control_events.h -- controls that answer the messages of their owner
//
// Offsets and slots are the ones the retail vtables (WWindow 0x10c0f458,
// WButton 0x10c0f368, WCoolButton 0x10c0e828, WComboBox 0x10bf2180, WTrackBar 0x10bf2098,
// WListBox 0x10c0df60, WEdit 0x10c0ed78) and code show.
// The class names come from the window classes the package registers. The delegates are named after
// the notification that calls them; those names and the ones of the functions are invented.
#ifndef VERSUS_WINDOW_CONTROL_EVENTS_H
#define VERSUS_WINDOW_CONTROL_EVENTS_H

#include "versus_build.h"
#include "unreal_types.h"
#include "windows_dispatch_types.h"
#include "versus_stats_arrays.h"
#include "versus_windows_gdi_types.h"
#include "versus_window_geometry.h"
#include "versus_window_delegate.h"

#define WM_KEYDOWN 0x0100
#define WM_COMMAND 0x0111
#define WM_HSCROLL 0x0114
#define WM_VSCROLL 0x0115
#define LB_ITEMFROMPOINT 0x01a9
#define MAKELONG(Low, High) ((LONG)(((_WORD)(Low)) | ((DWORD)((_WORD)(High))) << 16))
#define LOWORD(Value) ((_WORD)(Value))
#define HIWORD(Value) ((_WORD)(((DWORD)(Value) >> 16) & 0xffff))

extern "C" {
__declspec(dllimport) BOOL __stdcall MoveWindow(HWND Window, INT X, INT Y, INT Width, INT Height,
    BOOL bRepaint);
__declspec(dllimport) BOOL __stdcall GetCursorPos(POINT *Point);
__declspec(dllimport) BOOL __stdcall ScreenToClient(HWND Window, POINT *Point);
__declspec(dllimport) LONG __stdcall DefWindowProcW(HWND Window, UINT Message, UINT wParam,
    LONG lParam);
__declspec(dllimport) LONG __stdcall DefMDIChildProcW(HWND Window, UINT Message, UINT wParam,
    LONG lParam);
}
__declspec(dllimport) LONG __stdcall SendMessageX(HWND Window, UINT Message, UINT wParam,
    LONG lParam);

class WWindow;

#include "versus_window_types.h"

inline FPoint WWindow::ScreenToClient(const FPoint &InP)
{
    POINT P;
    P.x = InP.X;
    P.y = InP.Y;
    ::ScreenToClient(hWnd, &P);
    return FPoint(P.x, P.y);
}

inline FPoint WWindow::GetCursorPos()
{
    FPoint Mouse;
    ::GetCursorPos((POINT *)&Mouse);
    return ScreenToClient(Mouse);
}

inline INT WListBox::ItemFromPoint(FPoint Point)
{
    LONG Result = SendMessageX(*this, LB_ITEMFROMPOINT, 0, MAKELONG(Point.X, Point.Y));
    return HIWORD(Result) ? -1 : LOWORD(Result);
}

inline void WWindow::Resize(INT Width, INT Height, UBOOL bRepaint)
{
    FRect Rect = GetWindowRect();
    ::MoveWindow(*this, Rect.Min.X, Rect.Min.Y, Width, Height, bRepaint);
}

#endif // VERSUS_WINDOW_CONTROL_EVENTS_H
