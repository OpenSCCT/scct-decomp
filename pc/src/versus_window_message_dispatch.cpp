// versus_window_message_dispatch.cpp -- WWindow's window procedure
#include "versus_window_message_dispatch.h"
#include "versus_window_dialogs.h"

// guess: tells the client when the focus arrives from a window of another process
void WindowGainedFocus(HWND Other)
{
    if (GClient) {
        DWORD ProcessId;
        GetWindowThreadProcessId(Other, &ProcessId);
        if (ProcessId != GetCurrentProcessId())
            GClient->VirtualSlot24();
    }
}

// guess: tells the client when the focus leaves for a window of another process; with no
// window named, the foreground window stands for it
void WindowLostFocus(HWND Other)
{
    if (GClient) {
        if (!Other)
            Other = GetForegroundWindow();
        DWORD ProcessId;
        GetWindowThreadProcessId(Other, &ProcessId);
        if (ProcessId != GetCurrentProcessId())
            GClient->VirtualSlot25();
    }
}

// WWindow::Show (the name is ours): shows or hides the window, restoring a minimised one.
void WWindow::Show(UBOOL bShow)
{
    bShown = bShow;
    ShowWindow(hWnd, bShow ? (IsIconic(hWnd) ? SW_RESTORE : SW_SHOW) : SW_HIDE);
}

// WWindow::WndProc: hands one window message to the virtual function that handles it, then to
// the default procedure. A handler that throws a string keeps the message from the default
// procedure.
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

        // Activating the application activates every top-level window's caption with it.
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
                    Controls(i)->VirtualSlot36(Info);
                    break;
                }
            return 1;
        } else if (Message == WM_CLOSE) {
            if (!CloseWindow())
                return 0;
        } else if (Message == WM_CHAR) {
            VirtualSlot22(wParam);
        } else if (Message == WM_KEYDOWN) {
            VirtualSlot23(wParam);
        } else if (Message == WM_PAINT) {
            VirtualSlot33();
        } else if (Message == WM_CREATE) {
            VirtualSlot34();
        } else if (Message == WM_TIMER) {
            VirtualSlot42();
        } else if (Message == WM_INITDIALOG) {
            OnInitDialog();
        } else if (Message == WM_ENTERIDLE) {
            VirtualSlot38();
        } else if (Message == WM_SETFOCUS) {
            WindowGainedFocus((HWND)wParam);
            VirtualSlot14((HWND)wParam);
        } else if (Message == WM_ACTIVATE) {
            VirtualSlot21(LOWORD(wParam) != 0);
        } else if (Message == WM_KILLFOCUS) {
            WindowLostFocus((HWND)wParam);
            VirtualSlot15((HWND)wParam);
        } else if (Message == WM_SIZE) {
            VirtualSlot16(wParam, LOWORD(lParam), HIWORD(lParam));
        } else if (Message == WM_WINDOWPOSCHANGING) {
            WINDOWPOS *Position = (WINDOWPOS *)lParam;
            VirtualSlot17(&Position->x, &Position->y, &Position->cx, &Position->cy);
        } else if (Message == WM_MOVE) {
            VirtualSlot18(LOWORD(lParam), HIWORD(lParam));
        } else if (Message == WM_PASTE) {
            VirtualSlot26();
        } else if (Message == WM_SHOWWINDOW) {
            VirtualSlot27(wParam);
        } else if (Message == WM_COPYDATA) {
            VirtualSlot13((HWND)wParam, (COPYDATASTRUCT *)lParam);
        } else if (Message == WM_CAPTURECHANGED) {
            VirtualSlot43();
        } else if (Message == WM_MDIACTIVATE) {
            VirtualSlot44((HWND)lParam == hWnd);
        } else if (Message == WM_MOUSEMOVE) {
            VirtualSlot45(wParam, FPoint(LOWORD(lParam), HIWORD(lParam)));
        } else if (Message == WM_LBUTTONDOWN) {
            VirtualSlot46();
        } else if (Message == WM_LBUTTONDBLCLK) {
            VirtualSlot47();
        } else if (Message == WM_MBUTTONDBLCLK) {
            VirtualSlot48();
        } else if (Message == WM_RBUTTONDBLCLK) {
            VirtualSlot49();
        } else if (Message == WM_RBUTTONDOWN) {
            OnRightButtonDown();
        } else if (Message == WM_LBUTTONUP) {
            VirtualSlot51();
        } else if (Message == WM_RBUTTONUP) {
            VirtualSlot52();
        } else if (Message == WM_CUT) {
            VirtualSlot24();
        } else if (Message == WM_COPY) {
            VirtualSlot25();
        } else if (Message == WM_UNDO) {
            VirtualSlot28();
        } else if (Message == WM_ERASEBKGND) {
            if (VirtualSlot29())
                return 1;
        } else if (Message == WM_SETCURSOR) {
            if (VirtualSlot54())
                return 1;
        } else if (Message == WM_NOTIFY) {
            for (INT i = 0; i < Controls.Num(); i++)
                if (wParam == Controls(i)->ControlId
                    && Controls(i)->VirtualSlot9(Message, wParam, lParam))
                    return 1;
            VirtualSlot19(wParam);
        } else if (Message == WM_KEYUP) {
            VirtualSlot32(wParam, lParam);
        } else if (Message == WM_COMMAND || Message == WM_HSCROLL || Message == WM_VSCROLL) {
            if (Message == WM_HSCROLL)
                VirtualSlot31(wParam, lParam);
            if (Message == WM_VSCROLL)
                VirtualSlot30(wParam, lParam);
            for (INT i = 0; i < Controls.Num(); i++)
                if ((HWND)lParam == Controls(i)->hWnd
                    && Controls(i)->VirtualSlot9(Message, wParam, lParam))
                    return 1;
            VirtualSlot19(wParam);
        } else if (Message == WM_SYSCOMMAND) {
            if (VirtualSlot20(wParam))
                return 1;
        } else if (Message == 0x8034) {
            return unk_38;
        }
        return CallDefaultProc(Message, wParam, lParam);
    } catch (const TCHAR *) {
        return 0;
    }
}

// WWindow::GetText (the name is ours): the window's text, read through a buffer on the stack.
FString WWindow::GetText()
{
    INT Length = GetLength();
    TCHAR *Text = (TCHAR *)appAlloca((Length + 1) * sizeof(TCHAR));
    SendMessageX(hWnd, WM_GETTEXT, Length + 1, (LONG)Text);
    return FString(Text);
}

// WWindow::SetText (the name is ours): sets the window's text while the window exists.
void WWindow::SetText(const TCHAR *Text)
{
    if (IsWindow(hWnd))
        TCHAR_CALL_OS(SendMessageX(hWnd, WM_SETTEXT, 0, (LONG)Text),
            SendMessageX(hWnd, WM_SETTEXT, 0, (LONG)TCHAR_TO_ANSI(Text)));
}

// WWindow::CloseWindow (the name is ours): an MDI child asks its owner to destroy it, any other
// window destroys its handle.
UBOOL WWindow::CloseWindow()
{
    if (MdiChild) {
        SendMessageX(OwnerWindow->hWnd, WM_MDIDESTROY, (UINT)hWnd, 0);
    } else if (hWnd) {
        DestroyWindow(hWnd);
        hWnd = 0;
    }
    return 1;
}

// WControl's default procedure, virtual function 8: the original procedure of the control's
// window class, while the window exists.
LONG WControl::CallDefaultProc(UINT Message, UINT wParam, LONG lParam)
{
    if (IsWindow(hWnd))
        return CallWindowProcX(WindowDefWndProc, hWnd, Message, wParam, lParam);
    else
        return 1;
}

// The drag window's mouse-move handler, virtual function 45: moves each dragged position by the
// mouse's movement, within its limits, between two calls of virtual function 59.
void WDragInterceptor::VirtualSlot45(DWORD Flags, FPoint Location)
{
    VirtualSlot59(0);
    for (INT i = 0; i < 2; i++)
        if (unk_44(i) != -1)
            DragPos(i) = Clamp(DragPos(i) + Location(i) - OldMouseLocation(i), DragClamp.Min(i),
                DragClamp.Max(i));
    VirtualSlot59(0);
    OldMouseLocation = Location;
}

// The dialog's virtual function 58: runs the dialog template numbered by the control identifier
// as a modal dialog over the owner window, and counts it as modal while it runs.
INT WDialog::VirtualSlot58(HINSTANCE Instance)
{
    GWindows.AddItem(this);
    ModalCount++;
    INT Result = DialogBoxParamX(Instance, (const TCHAR *)ControlId,
        OwnerWindow ? OwnerWindow->hWnd : 0, (DLGPROC)StaticProc, (LONG)this);
    ModalCount--;
    return Result;
}

// The property window's size handler, virtual function 16: redraws the list between two calls
// of virtual function 61.
void WProperties::VirtualSlot16(DWORD Flags, INT Width, INT Height)
{
    if (List.hWnd) {
        SetItemFocus(0);
        InvalidateRect(List.hWnd, 0, 0);
        ResizeList();
        SetItemFocus(1);
    }
}
