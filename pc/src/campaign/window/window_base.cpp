// window_base.cpp -- WWindow: opens, shows and closes a window and hands its messages to virtual functions
//
// The names of the functions are those of Versus, most of them invented there.
#include "window.h"
#include "window_resources.h"
#include "../core/app_text.h"
#include "../core/config_cache.h"
#include "../core/program_state.h"
#include "../engine/client.h"
#include "../engine/editor_globals.h"

#define WM_CREATE 0x0001
#define WM_DESTROY 0x0002
#define WM_MOVE 0x0003
#define WM_SIZE 0x0005
#define WM_ACTIVATE 0x0006
#define WM_SETFOCUS 0x0007
#define WM_KILLFOCUS 0x0008
#define WM_GETTEXT 0x000d
#define WM_GETTEXTLENGTH 0x000e
#define WM_PAINT 0x000f
#define WM_CLOSE 0x0010
#define WM_SHOWWINDOW 0x0018
#define WM_ACTIVATEAPP 0x001c
#define WM_SETCURSOR 0x0020
#define WM_DRAWITEM 0x002b
#define WM_MEASUREITEM 0x002c
#define WM_WINDOWPOSCHANGING 0x0046
#define WM_COPYDATA 0x004a
#define WM_NOTIFY 0x004e
#define WM_NCCREATE 0x0081
#define WM_NCACTIVATE 0x0086
#define WM_KEYUP 0x0101
#define WM_CHAR 0x0102
#define WM_INITDIALOG 0x0110
#define WM_SYSCOMMAND 0x0112
#define WM_TIMER 0x0113
#define WM_HSCROLL 0x0114
#define WM_VSCROLL 0x0115
#define WM_ENTERIDLE 0x0121
#define WM_MOUSEMOVE 0x0200
#define WM_LBUTTONDOWN 0x0201
#define WM_LBUTTONUP 0x0202
#define WM_LBUTTONDBLCLK 0x0203
#define WM_RBUTTONDOWN 0x0204
#define WM_RBUTTONUP 0x0205
#define WM_RBUTTONDBLCLK 0x0206
#define WM_MBUTTONDBLCLK 0x0209
#define WM_CAPTURECHANGED 0x0215
#define WM_MDIDESTROY 0x0221
#define WM_MDIACTIVATE 0x0222
#define WM_CUT 0x0300
#define WM_COPY 0x0301
#define WM_PASTE 0x0302
#define WM_UNDO 0x0304
#define SC_CLOSE 0xf060
#define SW_HIDE 0
#define SW_SHOW 5
#define SW_RESTORE 9
#define SM_CXVIRTUALSCREEN 78
#define SM_CYVIRTUALSCREEN 79
#define SWP_NOOWNERZORDER 0x0200
#define WS_THICKFRAME 0x00040000
#define WS_EX_MDICHILD 0x0040
#define GWL_EXSTYLE (-20)

struct WINDOWPOS {
    HWND hwnd;
    HWND hwndInsertAfter;
    int x;
    int y;
    int cx;
    int cy;
    UINT flags;
};

struct CREATESTRUCT {
    LPVOID lpCreateParams;
};

struct MDICREATESTRUCT {
    const TCHAR *szClass;
    const TCHAR *szTitle;
    HANDLE hOwner;
    int x;
    int y;
    int cx;
    int cy;
    DWORD style;
    LPARAM lParam;
};

extern UClient *GClient;                    // 0x111f5fd4
void appRequestExit(UBOOL bForce);          // 0x3d0df0
void WindowLostFocus(HWND Other);
void WindowGainedFocus(HWND Other);

// WWindow::MaybeDestroy
void WWindow::MaybeDestroy()
{
    if (!Destroyed) {
        Destroyed = 1;
        DoDestroy();
    }
}

// WWindow::VerifyPosition: brings a window that lies outside the desktop back to its corner.
void WWindow::VerifyPosition()
{
    RECT Rect;
    ::GetWindowRect(hWnd, &Rect);
    INT ScreenWidth = GetSystemMetrics(SM_CXVIRTUALSCREEN);
    INT ScreenHeight = GetSystemMetrics(SM_CYVIRTUALSCREEN);
    if (Rect.left >= ScreenWidth + 4 || Rect.left < -4)
        Rect.left = 0;
    if (Rect.top >= ScreenHeight + 4 || Rect.top < -4)
        Rect.top = 0;
    SetWindowPos(hWnd, 0, Rect.left, Rect.top, Rect.right, Rect.bottom, 0x405);
}

// WWindow::StaticProc: the procedure of every window class. It finds the window of a handle. A new handle belongs
// to the window that the creation parameters name.
LRESULT __stdcall WWindow::StaticProc(HWND Window, UINT Msg, WPARAM WParam, LPARAM LParam)
{
    INT i;
    for (i = 0; i < GWindows.Num(); i++)
        if (GWindows(i)->hWnd == Window)
            break;
    if (i == GWindows.Num() && (Msg == WM_NCCREATE || Msg == WM_INITDIALOG)) {
        WWindow *Created = Msg == WM_INITDIALOG ? (WWindow *)LParam
            : (WINDOW_CALL(GetWindowLongW(Window, GWL_EXSTYLE), GetWindowLongA(Window, GWL_EXSTYLE)) & WS_EX_MDICHILD)
            ? (WWindow *)((MDICREATESTRUCT *)((CREATESTRUCT *)LParam)->lpCreateParams)->lParam
            : (WWindow *)((CREATESTRUCT *)LParam)->lpCreateParams;
        Created->hWnd = Window;
        for (i = 0; i < GWindows.Num(); i++)
            if (GWindows(i) == Created)
                break;
    }
    if (i == GWindows.Num() || GIsCriticalError)
        return DefWindowProcX(Window, Msg, WParam, LParam);
    return GWindows(i)->WndProc(Msg, WParam, LParam);
}

// WWindow::Show: shows or hides the window and restores a minimised one.
void WWindow::Show(UBOOL bShow)
{
    bShown = bShow;
    ShowWindow(hWnd, bShow ? (IsIconic(hWnd) ? SW_RESTORE : SW_SHOW) : SW_HIDE);
}

// WWindow::Serialize
void WWindow::Serialize(FArchive &Ar)
{
    Ar << PersistentName;
}

// WWindow::DrawEdges: draws a raised or a sunken frame.
void WWindow::DrawEdges(HDC UnusedDC, RECT *Rect, UBOOL bRaised)
{
    HPEN LightPen = CreatePen(0, 1, 0x9f9f9f);
    HPEN DarkPen = CreatePen(0, 1, 0x6a6a6a);
    HDC DC = GetDC(hWnd);
    RECT R = *Rect;
    R.right--;
    R.bottom--;
    HGDIOBJ Previous = SelectObject(DC, bRaised ? LightPen : DarkPen);
    MoveToEx(DC, R.left, R.top, 0);
    LineTo(DC, R.right, R.top);
    MoveToEx(DC, R.left, R.top, 0);
    LineTo(DC, R.left, R.bottom);
    SelectObject(DC, Previous);
    Previous = SelectObject(DC, bRaised ? DarkPen : LightPen);
    MoveToEx(DC, R.right, R.bottom, 0);
    LineTo(DC, R.right, R.top);
    MoveToEx(DC, R.right, R.bottom, 0);
    LineTo(DC, R.left, R.bottom);
    SelectObject(DC, Previous);
    DeleteObject(LightPen);
    DeleteObject(DarkPen);
    ReleaseDC(hWnd, DC);
}

// WWindow::WndProc: hands one message to the virtual function that handles it, then to the default procedure. A
// handler that throws a text keeps the message from the default procedure.
LONG WWindow::WndProc(UINT Message, UINT wParam, LONG lParam)
{
    try {
        LastwParam = wParam;
        LastlParam = lParam;

        if (Snoop) {
            if (Message == WM_CHAR)
                Snoop->SnoopChar(this, wParam);
            else if (Message == WM_KEYDOWN)
                Snoop->SnoopKeyDown(this, wParam);
            else if (Message == WM_LBUTTONDOWN)
                Snoop->SnoopLeftMouseDown(this, FPoint(LOWORD(lParam), HIWORD(lParam)));
            else if (Message == WM_RBUTTONDOWN)
                Snoop->SnoopRightMouseDown(this, FPoint(LOWORD(lParam), HIWORD(lParam)));
        }

        // The captions of all windows of the program follow its activation.
        if (!MdiChild && !ModalCount) {
            static UBOOL AppActive = 0;
            if (Message == WM_ACTIVATEAPP) {
                AppActive = wParam;
                SendMessageX(hWnd, WM_NCACTIVATE, wParam, 0);
            } else if (Message == WM_NCACTIVATE && AppActive && !wParam) {
                return 1;
            }
        }

        if (Message == WM_DESTROY) {
            OnDestroy();
        } else if (Message == WM_DRAWITEM) {
            DRAWITEMSTRUCT *Info = (DRAWITEMSTRUCT *)lParam;
            for (INT i = 0; i < Controls.Num(); i++)
                if (Controls(i)->hWnd == Info->hwndItem) {
                    Controls(i)->DrawItem(Info);
                    break;
                }
            return 1;
        } else if (Message == WM_MEASUREITEM) {
            MEASUREITEMSTRUCT *Info = (MEASUREITEMSTRUCT *)lParam;
            for (INT i = 0; i < Controls.Num(); i++)
                if (Controls(i)->ControlId == Info->CtlID) {
                    Controls(i)->MeasureItem(Info);
                    break;
                }
            return 1;
        } else if (Message == WM_CLOSE) {
            if (GIsEditor)
                OnClose();
            else
                appRequestExit(0);
        } else if (Message == WM_CHAR) {
            OnChar(wParam);
        } else if (Message == WM_KEYDOWN) {
            OnKeyDown(wParam);
        } else if (Message == WM_PAINT) {
            OnPaint();
        } else if (Message == WM_CREATE) {
            OnCreate();
        } else if (Message == WM_TIMER) {
            OnTimer();
        } else if (Message == WM_INITDIALOG) {
            OnInitDialog();
        } else if (Message == WM_ENTERIDLE) {
            OnEnterIdle();
        } else if (Message == WM_SETFOCUS) {
            WindowGainedFocus((HWND)wParam);
            OnSetFocus((HWND)wParam);
        } else if (Message == WM_ACTIVATE) {
            OnActivate(LOWORD(wParam) != 0);
        } else if (Message == WM_KILLFOCUS) {
            WindowLostFocus((HWND)wParam);
            OnKillFocus((HWND)wParam);
        } else if (Message == WM_SIZE) {
            OnSize(wParam, LOWORD(lParam), HIWORD(lParam));
        } else if (Message == WM_WINDOWPOSCHANGING) {
            WINDOWPOS *Position = (WINDOWPOS *)lParam;
            OnWindowPosChanging(&Position->x, &Position->y, &Position->cx, &Position->cy);
        } else if (Message == WM_MOVE) {
            OnMove(LOWORD(lParam), HIWORD(lParam));
        } else if (Message == WM_PASTE) {
            OnPaste();
        } else if (Message == WM_SHOWWINDOW) {
            OnShowWindow(wParam);
        } else if (Message == WM_COPYDATA) {
            OnCopyData((HWND)wParam, (tagCOPYDATASTRUCT *)lParam);
        } else if (Message == WM_CAPTURECHANGED) {
            OnReleaseCapture();
        } else if (Message == WM_MDIACTIVATE) {
            OnMdiActivate((HWND)lParam == hWnd);
        } else if (Message == WM_MOUSEMOVE) {
            OnMouseMove(wParam, FPoint(LOWORD(lParam), HIWORD(lParam)));
        } else if (Message == WM_LBUTTONDOWN) {
            OnLeftButtonDown();
        } else if (Message == WM_LBUTTONDBLCLK) {
            OnLeftButtonDoubleClick();
        } else if (Message == WM_MBUTTONDBLCLK) {
            OnMiddleButtonDoubleClick();
        } else if (Message == WM_RBUTTONDBLCLK) {
            OnRightButtonDoubleClick();
        } else if (Message == WM_RBUTTONDOWN) {
            OnRightButtonDown();
        } else if (Message == WM_LBUTTONUP) {
            OnLeftButtonUp();
        } else if (Message == WM_RBUTTONUP) {
            OnRightButtonUp();
        } else if (Message == WM_CUT) {
            OnCut();
        } else if (Message == WM_COPY) {
            OnCopy();
        } else if (Message == WM_UNDO) {
            OnUndo();
        } else if (Message == WM_SETCURSOR) {
            if (OnSetCursor())
                return 1;
        } else if (Message == WM_NOTIFY) {
            for (INT i = 0; i < Controls.Num(); i++)
                if (wParam == Controls(i)->ControlId && Controls(i)->InterceptControlCommand(Message, wParam, lParam))
                    return 1;
            OnCommand(wParam);
        } else if (Message == WM_KEYUP) {
            OnKeyUp(wParam, lParam);
        } else if (Message == WM_COMMAND || Message == WM_HSCROLL || Message == WM_VSCROLL) {
            if (Message == WM_HSCROLL)
                OnHScroll(wParam, lParam);
            if (Message == WM_VSCROLL)
                OnVScroll(wParam, lParam);
            for (INT i = 0; i < Controls.Num(); i++)
                if ((HWND)lParam == Controls(i)->hWnd && Controls(i)->InterceptControlCommand(Message, wParam, lParam))
                    return 1;
            OnCommand(wParam);
        } else if (Message == WM_SYSCOMMAND) {
            if (!GIsEditor && wParam == SC_CLOSE) {
                appRequestExit(0);
                return 1;
            }
            if (OnSysCommand(wParam))
                return 1;
        }
        return CallDefaultProc(Message, wParam, lParam);
    } catch (const TCHAR *) {
        return 0;
    }
}

// WWindow::SetText
void WWindow::SetText(const TCHAR *Text)
{
    if (IsWindow(hWnd))
        WINDOW_CALL(SendMessageW(*this, WM_SETTEXT, 0, (LPARAM)Text),
            SendMessageA(*this, WM_SETTEXT, 0, (LPARAM)TCHAR_TO_ANSI(Text)));
}

// WWindow::GetLength
INT WWindow::GetLength()
{
    return SendMessageX(*this, WM_GETTEXTLENGTH, 0, 0);
}

// WWindow::OnClose: the owner destroys an MDI child, any other window destroys itself.
UBOOL WWindow::OnClose()
{
    if (MdiChild)
        return SendMessageW(OwnerWindow->hWnd, WM_MDIDESTROY, (WPARAM)hWnd, 0);
    else
        return DestroyWindow(hWnd);
}

// WWindow::GetText
FString WWindow::GetText()
{
    INT Length = GetLength();
    if (GUnicode && !GUnicodeOS) {
        ANSICHAR *Text = (ANSICHAR *)appAlloca((Length + 1) * sizeof(ANSICHAR));
        SendMessageA(*this, WM_GETTEXT, Length + 1, (LPARAM)Text);
        return FString(appFromAnsi(Text));
    } else {
        TCHAR *Text = (TCHAR *)appAlloca((Length + 1) * sizeof(TCHAR));
        SendMessageW(*this, WM_GETTEXT, Length + 1, (LPARAM)Text);
        return FString(Text);
    }
}

// WWindow::DoDestroy
void WWindow::DoDestroy()
{
    if (NotifyHook)
        NotifyHook->NotifyDestroy(this);
    if (hWnd)
        DestroyWindow(hWnd);
    GWindows.RemoveItem(this);
}

// WWindow::OnDestroy: keeps the place of a window with a name.
void WWindow::OnDestroy()
{
    if (PersistentName != NAME_None) {
        FRect Rect = GetWindowRect();
        if (!IsZoomed(hWnd)) {
            GConfig->SetString(L"WindowPositions", *PersistentName, *FString::Printf(L"(X=%i,Y=%i,XL=%i,YL=%i)",
                Rect.Min.X, Rect.Min.Y, Rect.Width(), Rect.Height()));
        }
    }
    GWindows.RemoveItem(this);
    hWnd = 0;
}

// WWindow::GetWindowRect: the place on the screen, or in the owner.
FRect WWindow::GetWindowRect(UBOOL bConvert)
{
    RECT R;
    ::GetWindowRect(hWnd, &R);
    if (bConvert)
        return OwnerWindow ? OwnerWindow->ScreenToClient(R) : FRect(R);
    else
        return R;
}

// WWindow::ScreenToClient
FRect WWindow::ScreenToClient(const FRect &InR)
{
    return FRect(ScreenToClient(InR.Min), ScreenToClient(InR.Max));
}

// WWindow::PerformCreateWindowEx: a window with a name opens where it was last, one step further for every window of
// that name that is already open.
void WWindow::PerformCreateWindowEx(DWORD ExStyle, const TCHAR *WindowName, DWORD Style, INT X, INT Y, INT Width,
    INT Height, HWND Parent, HMENU Menu, HINSTANCE Instance)
{
    if (PersistentName != NAME_None) {
        TCHAR Position[256];
        if (GConfig->GetString(L"WindowPositions", *PersistentName, Position, 256)) {
            Parse(Position, L"X=", X);
            Parse(Position, L"Y=", Y);
            if (Style & WS_THICKFRAME) {
                Parse(Position, L"XL=", Width);
                Parse(Position, L"YL=", Height);
            }
            INT Count = 0;
            for (INT i = 0; i < GWindows.Num(); i++)
                Count += GWindows(i)->PersistentName == PersistentName;
            if (Count) {
                X += Count * 16;
                Y += Count * 16;
            }
            VerifyPosition();
        }
    }
    GWindows.AddItem(this);
    TCHAR ClassName[256];
    GetWindowClassName(ClassName);
    WINDOW_CALL(CreateWindowExW(ExStyle, ClassName, WindowName, Style, X, Y, Width, Height, Parent, Menu,
        hInstanceWindow, this),
        CreateWindowExA(ExStyle, TCHAR_TO_ANSI(ClassName), TCHAR_TO_ANSI(WindowName), Style, X, Y, Width, Height,
            Parent, Menu, hInstanceWindow, this));
}

// WControl::CallDefaultProc: hands the message to the procedure of the system class.
LONG WControl::CallDefaultProc(UINT Message, UINT wParam, LONG lParam)
{
    if (IsWindow(hWnd))
        return CallWindowProcX(WindowDefWndProc, hWnd, Message, wParam, lParam);
    else
        return 1;
}

// WindowLostFocus: the display returns to its own brightness when the focus leaves for another program. When no
// window is named the foreground window stands for it. The names of the functions are guesses.
void WindowLostFocus(HWND Other)
{
    if (GClient) {
        if (!Other)
            Other = GetForegroundWindow();
        DWORD ProcessId;
        GetWindowThreadProcessId(Other, &ProcessId);
        if (ProcessId != GetCurrentProcessId())
            GClient->RestoreGamma();
    }
}

// WindowGainedFocus: the display takes the brightness of the game when the focus arrives from another program.
void WindowGainedFocus(HWND Other)
{
    if (GClient) {
        DWORD ProcessId;
        GetWindowThreadProcessId(Other, &ProcessId);
        if (ProcessId != GetCurrentProcessId())
            GClient->UpdateGamma();
    }
}
