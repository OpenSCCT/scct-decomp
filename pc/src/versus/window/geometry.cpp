// geometry.cpp -- WWindow's conversions between the screen and its own area
#include "window_objects.h"

// WWindow::MoveWindow: gives the window a new place and size.
void WWindow::MoveWindow(FRect R, UBOOL bRepaint)
{
    ::MoveWindow(hWnd, R.Min.X, R.Min.Y, R.Width(), R.Height(), bRepaint);
}

// WWindow::GetWindowRect: the window's place on the screen or within its owner.
FRect WWindow::GetWindowRect(UBOOL bConvert)
{
    RECT R;
    ::GetWindowRect(hWnd, &R);
    if (bConvert)
        return OwnerWindow ? OwnerWindow->ScreenToClient(FRect(R)) : FRect(R);
    else
        return FRect(R);
}

// WWindow::ScreenToClient
inline FPoint WWindow::ScreenToClient(const FPoint &InP)
{
    POINT P;
    P.x = InP.X;
    P.y = InP.Y;
    ::ScreenToClient(hWnd, &P);
    return FPoint(P.x, P.y);
}

// WWindow::ClientToScreen
inline FPoint WWindow::ClientToScreen(const FPoint &InP)
{
    POINT P;
    P.x = InP.X;
    P.y = InP.Y;
    ::ClientToScreen(hWnd, &P);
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

// WWindow::GetCursorPos: the mouse position within the window.
FPoint WWindow::GetCursorPos()
{
    FPoint Mouse;
    ::GetCursorPos(Mouse);
    return ScreenToClient(Mouse);
}

// WWindow::VerifyPosition: brings a window that lies outside the desktop back to its edge.
void WWindow::VerifyPosition()
{
    RECT R;
    ::GetWindowRect(hWnd, &R);
    INT Width = GetSystemMetrics(78);
    INT Height = GetSystemMetrics(79);
    if (R.left >= Width + 4 || R.left < -4)
        R.left = 0;
    if (R.top >= Height + 4 || R.top < -4)
        R.top = 0;
    SetWindowPos(hWnd, 0, R.left, R.top, R.right, R.bottom, 0x0405);
}

// Scaffolding for the link, not part of the unit.
void Driver_WindowGeometry(WWindow **Windows, FRect *Rects, FPoint *Points)
{
    Windows[0]->MoveWindow(Rects[0], 1);
    Rects[1] = Windows[1]->GetWindowRect(1);
    Rects[2] = Windows[2]->GetWindowRect(0);
    Rects[3] = Windows[3]->ClientToScreen(Rects[4]);
    Rects[5] = Windows[4]->ClientToScreen(Rects[6]);
    Points[0] = Windows[5]->GetCursorPos();
    Points[1] = Windows[6]->GetCursorPos();
    Windows[7]->VerifyPosition();
    Windows[8]->VerifyPosition();
    Windows[9]->MoveWindow(Rects[7], 0);
    Rects[8] = Windows[10]->ScreenToClient(Rects[9]);
}
