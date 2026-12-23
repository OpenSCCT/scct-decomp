// versus_window_draw_edges.cpp -- a one-pixel raised or sunken frame in a window
#include "versus_window_control_events.h"
#include "versus_windows_gdi_types.h"

typedef HANDLE HPEN;
typedef DWORD COLORREF;
#define PS_SOLID 0

extern "C" {
__declspec(dllimport) HDC __stdcall GetDC(HWND Window);
__declspec(dllimport) INT __stdcall ReleaseDC(HWND Window, HDC DC);
__declspec(dllimport) HPEN __stdcall CreatePen(INT Style, INT Width, COLORREF Color);
__declspec(dllimport) HGDIOBJ __stdcall SelectObject(HDC DC, HGDIOBJ Object);
__declspec(dllimport) BOOL __stdcall DeleteObject(HGDIOBJ Object);
__declspec(dllimport) BOOL __stdcall MoveToEx(HDC DC, INT X, INT Y, POINT *Previous);
__declspec(dllimport) BOOL __stdcall LineTo(HDC DC, INT X, INT Y);
}

// WWindow::DrawEdges: a frame lit from the upper left when it is raised, or else from the lower
// right. It draws on the window's own device context and leaves the one it is given alone.
void WWindow::DrawEdges(HDC DC, RECT *Rect, UBOOL bRaised)
{
    HPEN LightPen = CreatePen(PS_SOLID, 1, 0x9f9f9f);
    HPEN DarkPen = CreatePen(PS_SOLID, 1, 0x6a6a6a);
    HDC WindowDC = GetDC(hWnd);
    RECT Edges = *Rect;
    Edges.right--;
    Edges.bottom--;

    HGDIOBJ OldPen = SelectObject(WindowDC, bRaised ? LightPen : DarkPen);
    MoveToEx(WindowDC, Edges.left, Edges.top, 0);
    LineTo(WindowDC, Edges.right, Edges.top);
    MoveToEx(WindowDC, Edges.left, Edges.top, 0);
    LineTo(WindowDC, Edges.left, Edges.bottom);
    SelectObject(WindowDC, OldPen);

    OldPen = SelectObject(WindowDC, bRaised ? DarkPen : LightPen);
    MoveToEx(WindowDC, Edges.right, Edges.bottom, 0);
    LineTo(WindowDC, Edges.right, Edges.top);
    MoveToEx(WindowDC, Edges.right, Edges.bottom, 0);
    LineTo(WindowDC, Edges.left, Edges.bottom);
    SelectObject(WindowDC, OldPen);

    DeleteObject(LightPen);
    DeleteObject(DarkPen);
    ReleaseDC(hWnd, WindowDC);
}
