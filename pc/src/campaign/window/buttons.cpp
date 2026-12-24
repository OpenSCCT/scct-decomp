// buttons.cpp -- the buttons of the Window package
//
// The messages identify the functions. Their names are invented.
#include "window.h"
#include "window_resources.h"

#define BN_CLICKED 0
#define BN_PUSHED 2
#define BN_UNPUSHED 3
#define BN_DOUBLECLICKED 5
#define BN_SETFOCUS 6
#define BN_KILLFOCUS 7
#define BM_GETCHECK 0x00f0
#define BM_SETCHECK 0x00f1
#define BM_SETIMAGE 0x00f7
#define BST_CHECKED 1
#define BS_CHECKBOX 2
#define SW_SHOWNORMAL 1
// The commands a button sends to its owner and to its parent.
#define COMMAND_CLICKED 0x801d
#define COMMAND_TOGGLED 0x801b
#define RGB(R, G, B) ((COLORREF)(((BYTE)(R) | ((_WORD)((BYTE)(G)) << 8)) | (((DWORD)(BYTE)(B)) << 16)))

// WButton::ShowText: shows a text, or hides the button without one.
void WButton::ShowText(const TCHAR *Text)
{
    if (Text)
        SetText(Text);
    Show(Text != 0);
}

// WButton::SetBitmap: shows a picture in place of the text.
void WButton::SetBitmap(HANDLE NewBitmap)
{
    SendMessageA(*this, BM_SETIMAGE, 0, (LPARAM)NewBitmap);
    Bitmap = NewBitmap;
    InvalidateRect(*this, 0, 1);
}

// WButton::NotifyClicked: tells the owner, naming the button.
void WButton::NotifyClicked()
{
    SendMessageX(*OwnerWindow, WM_COMMAND, COMMAND_CLICKED, ControlId);
}

// WButton::DrawItem: draws the picture in the middle of the button. A line runs around it while it is down.
void WButton::DrawItem(DRAWITEMSTRUCT *Info)
{
    RECT Rect = Info->rcItem;
    UBOOL bPressed = (Info->itemState & ODS_SELECTED) || bDown;
    FillRect(Info->hDC, &Info->rcItem, BrushGray80);
    DrawEdges(Info->hDC, &Rect, !bPressed);
    HDC PictureDC = CreateCompatibleDC(Info->hDC);
    HGDIOBJ Previous = SelectObject(PictureDC, Bitmap);
    BITMAP Picture;
    GetObjectA(Bitmap, sizeof(BITMAP), &Picture);
    INT Offset = bPressed ? 2 : 0;
    BitBlt(Info->hDC, Rect.right / 2 - Picture.bmWidth / 2 + Offset, Rect.bottom / 2 - Picture.bmHeight / 2 + Offset,
        Picture.bmWidth, Picture.bmHeight, PictureDC, 0, 0, SRCCOPY);
    if (bPressed) {
        HPEN Pen = CreatePen(PS_SOLID, 1, RGB(0x91, 0xd2, 0xc6));
        RECT Line = Rect;
        Line.left++;
        Line.top++;
        Line.right--;
        Line.bottom--;
        HGDIOBJ PreviousPen = SelectObject(Info->hDC, Pen);
        MoveToEx(Info->hDC, Line.left, Line.top, 0);
        LineTo(Info->hDC, Line.right, Line.top);
        LineTo(Info->hDC, Line.right, Line.bottom);
        LineTo(Info->hDC, Line.left, Line.bottom);
        LineTo(Info->hDC, Line.left, Line.top);
        SelectObject(Info->hDC, PreviousPen);
        DeleteObject(Pen);
    }
    SelectObject(PictureDC, Previous);
    DeleteDC(PictureDC);
}

// WButton::IsChecked
UBOOL WButton::IsChecked()
{
    if (bOwnerDraw)
        return bDown;
    return SendMessageTextX(*this, BM_GETCHECK, 0, 0) == BST_CHECKED;
}

// WButton::SetCheck
void WButton::SetCheck(INT Check)
{
    SendMessageTextX(*this, BM_SETCHECK, Check, 0);
    bDown = Check == BST_CHECKED;
    InvalidateRect(*this, 0, 1);
}

// WButton::InterceptControlCommand: calls the delegate of a notification.
UBOOL WButton::InterceptControlCommand(UINT Message, UINT wParam, LONG lParam)
{
    if (HIWORD(wParam) == BN_CLICKED) {
        NotifyClicked();
        ClickDelegate();
        return 0;
    } else if (HIWORD(wParam) == BN_DOUBLECLICKED) {
        DoubleClickDelegate();
        return 1;
    } else if (HIWORD(wParam) == BN_PUSHED) {
        PushDelegate();
        return 1;
    } else if (HIWORD(wParam) == BN_UNPUSHED) {
        UnPushDelegate();
        return 1;
    } else if (HIWORD(wParam) == BN_SETFOCUS) {
        SetFocusDelegate();
        return 1;
    } else if (HIWORD(wParam) == BN_KILLFOCUS) {
        UnPushDelegate();
        return 1;
    } else {
        return 0;
    }
}

// WBitmapButton::DrawItem: draws the part of the picture that belongs to the state of the button.
void WBitmapButton::DrawItem(DRAWITEMSTRUCT *Info)
{
    RECT Rect = Info->rcItem;
    UBOOL bPressed = (Info->itemState & ODS_SELECTED) || bDown;
    FillRect(Info->hDC, &Info->rcItem, BrushGray80);
    FRect *Part = &NormalPart;
    if (!IsWindowEnabled(hWnd))
        Part = &DisabledPart;
    else if (bPressed)
        Part = &DownPart;
    INT Width = NormalPart.Max.X - NormalPart.Min.X;
    INT Height = NormalPart.Max.Y - NormalPart.Min.Y;
    INT Offset = bPressed ? 2 : 0;
    HDC PictureDC = CreateCompatibleDC(Info->hDC);
    HGDIOBJ Previous = SelectObject(PictureDC, Picture);
    BitBlt(Info->hDC, Offset, Offset, Width, Height, PictureDC, Part->Min.X, Part->Min.Y, SRCCOPY);
    DrawEdges(Info->hDC, &Rect, !bPressed);
    if (bPressed) {
        HPEN Pen = CreatePen(PS_SOLID, 1, RGB(0x91, 0xd2, 0xc6));
        RECT Line = Rect;
        Line.left++;
        Line.top++;
        Line.right--;
        Line.bottom--;
        HGDIOBJ PreviousPen = SelectObject(Info->hDC, Pen);
        MoveToEx(Info->hDC, Line.left, Line.top, 0);
        LineTo(Info->hDC, Line.right, Line.top);
        LineTo(Info->hDC, Line.right, Line.bottom);
        LineTo(Info->hDC, Line.left, Line.bottom);
        LineTo(Info->hDC, Line.left, Line.top);
        SelectObject(Info->hDC, PreviousPen);
        DeleteObject(Pen);
    }
    SelectObject(PictureDC, Previous);
    DeleteDC(PictureDC);
}

// WBitmapButton::Toggle: a button that keeps its state changes it, another one is up again.
void WBitmapButton::Toggle()
{
    if (bToggles)
        bDown = !bDown;
    else
        bDown = 0;
    InvalidateRect(*this, 0, 0);
}

// WColorButton::DrawItem: draws a rectangle in the colour of the button.
void WColorButton::DrawItem(DRAWITEMSTRUCT *Info)
{
    UBOOL bPressed = Info->itemState & ODS_SELECTED;
    RECT Rect = Info->rcItem;
    HBRUSH Brush = CreateSolidBrush(RGB(R, G, B));
    FillRect(Info->hDC, &Info->rcItem, BrushGray80);
    DrawEdge(Info->hDC, &Rect, bPressed ? EDGE_SUNKEN : EDGE_RAISED, BF_RECT);
    HGDIOBJ Previous = SelectObject(Info->hDC, Brush);
    INT Offset = bPressed ? 2 : 0;
    Rect.left += 2 + Offset;
    Rect.top += 2 + Offset;
    Rect.right += -2 - Offset;
    Rect.bottom += -2 - Offset;
    Rectangle(Info->hDC, Rect.left, Rect.top, Rect.right, Rect.bottom);
    SelectObject(Info->hDC, Previous);
    DeleteObject(Brush);
}

// WColorButton::SetColor
void WColorButton::SetColor(INT InR, INT InG, INT InB)
{
    R = InR;
    G = InG;
    B = InB;
    InvalidateRect(*this, 0, 0);
}

// WColorButton::GetColor
void WColorButton::GetColor(INT &OutR, INT &OutG, INT &OutB)
{
    OutR = R;
    OutG = G;
    OutB = B;
}

// WPictureButton::OnPaint: draws the picture of the state in the middle of the window.
void WPictureButton::OnPaint()
{
    PAINTSTRUCT PS;
    HDC DC = BeginPaint(*this, &PS);
    RECT Client;
    ::GetClientRect(hWnd, &Client);
    HDC PictureDC = CreateCompatibleDC(DC);
    HGDIOBJ Previous = SelectObject(PictureDC, bDown ? DownPicture : NormalPicture);
    FRect Part = bDown ? DownPart : NormalPart;
    BitBlt(DC, (Client.right - Part.Max.X) / 2, (Client.bottom - Part.Max.Y) / 2, Part.Max.X, Part.Max.Y,
        PictureDC, Part.Min.X, Part.Min.Y, SRCCOPY);
    SelectObject(PictureDC, Previous);
    DeleteDC(PictureDC);
    EndPaint(*this, &PS);
}

// WPictureButton::NotifyClicked: tells the owner, naming the command of the window.
void WPictureButton::NotifyClicked()
{
    SendMessageX(*OwnerWindow, WM_COMMAND, COMMAND_CLICKED, Command);
}

// WCheckBox::NotifyParent
void WCheckBox::NotifyParent()
{
    SendMessageX(GetParent(hWnd), WM_COMMAND, COMMAND_TOGGLED, ControlId);
}

// WCheckBox::NotifyClicked: tells the owner and changes the state.
void WCheckBox::NotifyClicked()
{
    WButton::NotifyClicked();
    if (bToggles)
        bDown = !bDown;
    else
        bDown = 0;
}

// WButton::OpenWindow
void WButton::OpenWindow(UBOOL bVisible, INT X, INT Y, INT Width, INT Height, const TCHAR *Text, UBOOL bPicture,
    DWORD Style)
{
    PerformCreateWindowEx(0, 0, WS_CHILD | (bPicture ? BS_BITMAP : 0) | Style,
        X, Y, Width, Height, *OwnerWindow, (HMENU)ControlId, hInstance);
    SendMessageX(*this, WM_SETFONT, (WPARAM)GetStockObject(DEFAULT_GUI_FONT), 0);
    SetText(Text);
    if (bVisible)
        ShowWindow(*this, SW_SHOWNOACTIVATE);
    bOwnerDraw = Style & BS_OWNERDRAW;
}

// WBitmapButton::OpenWindow
void WBitmapButton::OpenWindow(UBOOL bVisible, INT Kind, DWORD Style, HBITMAP InPicture, FRect InNormalPart,
    FRect InDownPart, FRect InDisabledPart)
{
    bToggles = Kind == BS_AUTOCHECKBOX;
    PerformCreateWindowEx(0, 0, WS_CHILD | WS_CLIPCHILDREN | BS_OWNERDRAW | (bVisible ? WS_VISIBLE : 0) | Kind | Style,
        0, 0, 0, 0, *OwnerWindow, (HMENU)ControlId, hInstance);
    Picture = InPicture;
    NormalPart = InNormalPart;
    DownPart = InDownPart;
    DisabledPart = InDisabledPart;
}

// WColorButton::OpenWindow
void WColorButton::OpenWindow(UBOOL bVisible, DWORD Style)
{
    PerformCreateWindowEx(0, 0, WS_CHILD | WS_CLIPCHILDREN | BS_OWNERDRAW | (bVisible ? WS_VISIBLE : 0) | Style,
        0, 0, 0, 0, *OwnerWindow, (HMENU)ControlId, hInstance);
}

// WCheckBox::OpenWindow
void WCheckBox::OpenWindow(UBOOL bVisible, INT X, INT Y, INT Width, INT Height, const TCHAR *Text, UBOOL bInToggles,
    UBOOL bPicture, DWORD Style)
{
    bToggles = bInToggles;
    PerformCreateWindowEx(0, 0, WS_CHILD | BS_CHECKBOX | (bPicture ? BS_BITMAP : 0) | (bToggles ? BS_AUTOCHECKBOX : 0) | Style,
        X, Y, Width, Height, *OwnerWindow, (HMENU)ControlId, hInstance);
    SetText(Text);
    SendMessageX(*this, WM_SETFONT, (WPARAM)GetStockObject(DEFAULT_GUI_FONT), 0);
    if (bVisible)
        ShowWindow(*this, SW_SHOWNOACTIVATE);
    bOwnerDraw = Style & BS_OWNERDRAW;
}

// WCoolButton::OpenWindow: the window class BUTTON stands where the text belongs. SetText corrects that.
void WCoolButton::OpenWindow(UBOOL bVisible, INT X, INT Y, INT Width, INT Height, const TCHAR *Text)
{
    PerformCreateWindowEx(0, L"BUTTON", WS_CHILD | WS_VISIBLE,
        X, Y, Width, Height, *OwnerWindow, (HMENU)ControlId, hInstance);
    SetText(Text);
    SendMessageX(*this, WM_SETFONT, (WPARAM)GetStockObject(DEFAULT_GUI_FONT), 0);
    if (bVisible)
        ShowWindow(*this, SW_SHOWNOACTIVATE);
}

// WCoolButton::OnDestroy: a destroyed button is no longer the highlighted one.
void WCoolButton::OnDestroy()
{
    if (Highlighted == this)
        Highlighted = 0;
    WWindow::OnDestroy();
}

// WUrlButton::OpenPage: opens the page in the program for web pages.
void WUrlButton::OpenPage()
{
    WINDOW_CALL(ShellExecuteW(GetActiveWindow(), L"open", *Address, L"", L"", SW_SHOWNORMAL),
        ShellExecuteA(GetActiveWindow(), TCHAR_TO_ANSI(L"open"), TCHAR_TO_ANSI(*Address), TCHAR_TO_ANSI(L""),
            TCHAR_TO_ANSI(L""), SW_SHOWNORMAL));
}
