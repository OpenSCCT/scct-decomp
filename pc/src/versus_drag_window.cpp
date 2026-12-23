// versus_drag_window.cpp -- the window that takes the mouse while a splitter is dragged
#include "versus_property_items.h"
#include "versus_window_globals.h"

#define VK_ESCAPE 0x1b
#define PATINVERT 0x005a0049

extern "C" {
__declspec(dllimport) HWND __stdcall SetCapture(HWND Window);
__declspec(dllimport) INT __stdcall ReleaseCapture();
__declspec(dllimport) INT __stdcall ClipCursor(const RECT *Rect);
__declspec(dllimport) HANDLE __stdcall SelectObject(HDC DC, HANDLE Object);
__declspec(dllimport) INT __stdcall PatBlt(HDC DC, INT X, INT Y, INT Width, INT Height,
    DWORD Operation);
}

// FAKEMATCH: the original is WWindow::GetCursorPos, 0x214910. The link expands it here and calls it in
// other functions, so this copy has its body.
inline FPoint CursorPosition(WWindow *Window)
{
    POINT Location;
    ::GetCursorPos(&Location);
    POINT Point;
    Point.x = Location.x;
    Point.y = Location.y;
    ::ScreenToClient(Window->hWnd, &Point);
    return FPoint(Point.x, Point.y);
}

// WDragInterceptor::VirtualSlot58: opens the window and keeps the mouse where the line may go.
void WDragInterceptor::VirtualSlot58()
{
    PerformCreateWindowEx(0, 0, WS_CHILD | WS_VISIBLE, 0, 0, 0, 0, *OwnerWindow, 0,
        (HINSTANCE)hInstance);
    OldMouseLocation = CursorPosition(OwnerWindow);
    DragStart = DragPos;
    SetCapture(*this);
    SetFocus(*this);
    ClipCursor(ClientToScreen(DragClamp - DragPos + CursorPosition(OwnerWindow)));
    VirtualSlot59(0);
}

// WDragInterceptor::VirtualSlot59: draws the lines, or takes them away when they are there.
void WDragInterceptor::VirtualSlot59(HDC InDC)
{
    HDC DC = InDC ? InDC : GetDC(*OwnerWindow);
    HANDLE OldBrush = SelectObject(DC, BrushWhite);
    if (unk_44.X != -1)
        PatBlt(DC, DragPos.X, 0, DrawWidth.X, OwnerWindow->GetClientRect().Height(), PATINVERT);
    if (unk_44.Y != -1)
        PatBlt(DC, 0, DragPos.Y, OwnerWindow->GetClientRect().Width(), DrawWidth.Y, PATINVERT);
    if (!InDC)
        ReleaseDC(*this, DC);
    SelectObject(DC, OldBrush);
}

// WDragInterceptor::VirtualSlot23: the escape key gives the drag up.
void WDragInterceptor::VirtualSlot23(TCHAR Key)
{
    if (Key == VK_ESCAPE) {
        Success = 0;
        ReleaseCapture();
    }
}

// WDragInterceptor::VirtualSlot43: the drag is over when the mouse is lost.
void WDragInterceptor::VirtualSlot43()
{
    ClipCursor(0);
    VirtualSlot59(0);
    OwnerWindow->VirtualSlot53(this, Success);
    DestroyWindow(*this);
}
