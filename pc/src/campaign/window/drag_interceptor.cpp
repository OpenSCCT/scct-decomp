// drag_interceptor.cpp -- the window that takes the mouse while a split is dragged
//
// The class name is a text of the executable, the names of the functions are those of Versus.
#include "window.h"
#include "window_resources.h"

#define VK_ESCAPE 0x1b
#define PATINVERT 0x005a0049

// WDragInterceptor::WDragInterceptor
WDragInterceptor::WDragInterceptor(WWindow *InOwner, FPoint InUnk44, FRect InDragClamp, FPoint InDrawWidth)
    : WWindow(NAME_None, InOwner), unk_44(InUnk44), DragPos(0, 0), DrawWidth(InDrawWidth), DragClamp(InDragClamp),
      Success(1)
{
}

// WDragInterceptor::ToggleDraw: draws the lines, or takes them away when they are there.
void WDragInterceptor::ToggleDraw(HDC InDC)
{
    HDC DC = InDC ? InDC : GetDC(*OwnerWindow);
    HGDIOBJ OldBrush = SelectObject(DC, BrushDithered);
    if (unk_44.X != -1)
        PatBlt(DC, DragPos.X, 0, DrawWidth.X, OwnerWindow->GetClientRect().Height(), PATINVERT);
    if (unk_44.Y != -1)
        PatBlt(DC, 0, DragPos.Y, OwnerWindow->GetClientRect().Width(), DrawWidth.Y, PATINVERT);
    if (!InDC)
        ReleaseDC(*this, DC);
    SelectObject(DC, OldBrush);
}

// WDragInterceptor::OnKeyDown: the escape key gives the drag up.
void WDragInterceptor::OnKeyDown(TCHAR Key)
{
    if (Key == VK_ESCAPE) {
        Success = 0;
        ReleaseCapture();
    }
}

// WDragInterceptor::OnReleaseCapture: the drag is over when the mouse is lost.
void WDragInterceptor::OnReleaseCapture()
{
    ClipCursor(0);
    ToggleDraw(0);
    OwnerWindow->OnFinishSplitterDrag(this, Success);
    DestroyWindow(*this);
}

// WDragInterceptor::OnLeftButtonUp
void WDragInterceptor::OnLeftButtonUp()
{
    ReleaseCapture();
}

// WDragInterceptor::OnMouseMove: the lines follow the mouse inside their limits.
void WDragInterceptor::OnMouseMove(DWORD Flags, FPoint Location)
{
    ToggleDraw(0);
    if (unk_44.X != -1)
        DragPos.X = Clamp(DragPos.X + Location.X - OldMouseLocation.X, DragClamp.Min.X, DragClamp.Max.X);
    if (unk_44.Y != -1)
        DragPos.Y = Clamp(DragPos.Y + Location.Y - OldMouseLocation.Y, DragClamp.Min.Y, DragClamp.Max.Y);
    ToggleDraw(0);
    OldMouseLocation = Location;
}

// WDragInterceptor::OpenWindow: opens the window and keeps the mouse where the line may go.
void WDragInterceptor::OpenWindow()
{
    PerformCreateWindowEx(0, 0, WS_CHILD | WS_VISIBLE, 0, 0, 0, 0, *OwnerWindow, 0, hInstance);
    OldMouseLocation = OwnerWindow->GetCursorPos();
    DragStart = DragPos;
    SetCapture(*this);
    SetFocus(*this);
    ClipCursor(ClientToScreen(DragClamp - DragPos + OwnerWindow->GetCursorPos()));
    ToggleDraw(0);
}
