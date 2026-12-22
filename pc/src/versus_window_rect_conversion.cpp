// versus_window_rect_conversion.cpp -- rectangles between the screen and a window's own area
#include "versus_window_objects.h"

inline FPoint WWindow::ClientToScreen(const FPoint &InP)
{
    POINT P;
    P.x = InP.X;
    P.y = InP.Y;
    ::ClientToScreen(hWnd, &P);
    return FPoint(P.x, P.y);
}

inline FPoint WWindow::ScreenToClient(const FPoint &InP)
{
    POINT P;
    P.x = InP.X;
    P.y = InP.Y;
    ::ScreenToClient(hWnd, &P);
    return FPoint(P.x, P.y);
}

// WWindow::ClientToScreen: converts a rectangle by its two corners.
FRect WWindow::ClientToScreen(const FRect &InR)
{
    return FRect(ClientToScreen(InR.Min), ClientToScreen(InR.Max));
}

// WWindow::ScreenToClient: converts a rectangle by its two corners.
FRect WWindow::ScreenToClient(const FRect &InR)
{
    return FRect(ScreenToClient(InR.Min), ScreenToClient(InR.Max));
}

// Scaffolding for the link, not part of the unit.
void Driver_RectConversion(WWindow **Windows, FRect *Rects)
{
    Rects[0] = Windows[0]->ClientToScreen(Rects[1]);
    Rects[2] = Windows[1]->ClientToScreen(Rects[3]);
    Rects[4] = Windows[2]->ScreenToClient(Rects[5]);
    Rects[6] = Windows[3]->ScreenToClient(Rects[7]);
}
