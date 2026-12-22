// versus_window_control_drawing.cpp -- how the Window package's own-drawn controls look
#include "versus_window_control_events.h"

typedef HANDLE HGDIOBJ;
typedef HANDLE HPEN;
typedef DWORD COLORREF;
struct tagBITMAP {
    LONG bmType, bmWidth, bmHeight, bmWidthBytes;
    _WORD bmPlanes, bmBitsPixel;
    void *bmBits;
};
typedef tagBITMAP BITMAP;
#define ODS_SELECTED 0x0001
#define PS_SOLID 0
#define SRCCOPY 0x00cc0020

extern "C" {
__declspec(dllimport) INT __stdcall FillRect(HDC DC, const RECT *Rect, HBRUSH Brush);
__declspec(dllimport) HDC __stdcall GetDC(HWND Window);
__declspec(dllimport) INT __stdcall ReleaseDC(HWND Window, HDC DC);
__declspec(dllimport) HPEN __stdcall CreatePen(INT Style, INT Width, COLORREF Color);
__declspec(dllimport) HGDIOBJ __stdcall SelectObject(HDC DC, HGDIOBJ Object);
__declspec(dllimport) BOOL __stdcall DeleteObject(HGDIOBJ Object);
__declspec(dllimport) BOOL __stdcall MoveToEx(HDC DC, INT X, INT Y, POINT *Previous);
__declspec(dllimport) BOOL __stdcall LineTo(HDC DC, INT X, INT Y);
__declspec(dllimport) HDC __stdcall CreateCompatibleDC(HDC DC);
__declspec(dllimport) BOOL __stdcall DeleteDC(HDC DC);
__declspec(dllimport) INT __stdcall GetObjectA(HGDIOBJ Object, INT Size, void *Data);
__declspec(dllimport) BOOL __stdcall BitBlt(HDC Dest, INT X, INT Y, INT Width, INT Height,
    HDC Source, INT SourceX, INT SourceY, DWORD Operation);
}
extern HBRUSH BrushGray80;

// WWindow::DrawEdges: a one-pixel frame lit from the upper left, or from the lower right.
void WWindow::DrawEdges(HDC DC, RECT *Rect, UBOOL bRaised)
{
    HPEN LightPen = CreatePen(PS_SOLID, 1, 0x9f9f9f);
    HPEN DarkPen = CreatePen(PS_SOLID, 1, 0x6a6a6a);
    HDC WindowDC = GetDC(*this);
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
    ReleaseDC(*this, WindowDC);
}

// WButton::DrawItem: the bitmap in the middle, moved a little and framed while pressed.
void WButton::DrawItem(DRAWITEMSTRUCT *Info)
{
    RECT Rect = Info->rcItem;
    UBOOL bPressed = (Info->itemState & ODS_SELECTED) != 0 || bDown;

    FillRect(Info->hDC, &Info->rcItem, BrushGray80);
    DrawEdges(Info->hDC, &Rect, !bPressed);

    HDC BitmapDC = CreateCompatibleDC(Info->hDC);
    HGDIOBJ OldBitmap = SelectObject(BitmapDC, Bitmap);
    BITMAP Description;
    GetObjectA(Bitmap, sizeof(Description), &Description);
    BitBlt(Info->hDC, Rect.right / 2 - Description.bmWidth / 2 + (bPressed ? 2 : 0),
        Rect.bottom / 2 - Description.bmHeight / 2 + (bPressed ? 2 : 0), Description.bmWidth,
        Description.bmHeight, BitmapDC, 0, 0, SRCCOPY);

    if (bPressed) {
        HPEN Pen = CreatePen(PS_SOLID, 1, 0xc6d291);
        RECT Frame = Rect;
        Frame.left++;
        Frame.top++;
        Frame.right--;
        Frame.bottom--;
        HGDIOBJ OldPen = SelectObject(Info->hDC, Pen);
        MoveToEx(Info->hDC, Frame.left, Frame.top, 0);
        LineTo(Info->hDC, Frame.right, Frame.top);
        LineTo(Info->hDC, Frame.right, Frame.bottom);
        LineTo(Info->hDC, Frame.left, Frame.bottom);
        LineTo(Info->hDC, Frame.left, Frame.top);
        SelectObject(Info->hDC, OldPen);
        DeleteObject(Pen);
    }

    SelectObject(BitmapDC, OldBitmap);
    DeleteDC(BitmapDC);
}
