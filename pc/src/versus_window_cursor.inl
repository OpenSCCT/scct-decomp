// versus_window_cursor.inl -- where the mouse is in a window, for the units that expand it
//
// WWindow::GetCursorPos is a unit of versus_window_geometry.cpp. Include this file only where the
// executable has the body in the caller.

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
