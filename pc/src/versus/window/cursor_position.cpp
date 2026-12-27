// cursor_position.cpp -- WWindow::GetCursorPos
#include "window_objects.h"

// WWindow::ScreenToClient
inline FPoint WWindow::ScreenToClient(const FPoint &InP)
{
    POINT P;
    P.x = InP.X;
    P.y = InP.Y;
    ::ScreenToClient(hWnd, &P);
    return FPoint(P.x, P.y);
}

// WWindow::GetCursorPos: the mouse position within the window.
FPoint WWindow::GetCursorPos()
{
    FPoint Mouse;
    ::GetCursorPos(Mouse);
    return ScreenToClient(Mouse);
}

// Scaffolding for the link, not part of the unit.
void Driver_WindowCursorPosition(WWindow **Windows, FPoint *Points)
{
    Points[0] = Windows[0]->GetCursorPos();
    Points[1] = Windows[1]->GetCursorPos();
}
