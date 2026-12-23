// versus_window_control_events.cpp -- what the Window package's controls do when notified
#include "versus_window_control_events.h"

#define EN_KILLFOCUS 0x0200
#define EN_CHANGE 0x0300
#define LBN_SELCHANGE 1
#define LBN_DBLCLK 2
#define LBN_SELCANCEL 3
#define LBN_SETFOCUS 4
#define LBN_KILLFOCUS 5
#define VK_UP 0x26
#define VK_DOWN 0x28
#define CB_GETCOUNT 0x0146
#define CB_GETCURSEL 0x0147
#define CB_SETCURSEL 0x014e
#define WM_GETTEXTLENGTH 0x000e

// The command a pressed button sends to its owner.
#define COMMAND_CLICKED 0x801d

// WButton::NotifyClicked: tells the owner, naming the button.
void WButton::NotifyClicked()
{
    SendMessageX(*OwnerWindow, WM_COMMAND, COMMAND_CLICKED, ControlId);
}

// WCoolButton::OnDestroy: a destroyed button is no longer the highlighted one.
void WCoolButton::OnDestroy()
{
    if (Highlighted == this)
        Highlighted = 0;
    WWindow::OnDestroy();
}

// WComboBox::WndProc: the arrow keys go to the window's snoop alone.
LONG WComboBox::WndProc(UINT Message, UINT wParam, LONG lParam)
{
    if (Message == WM_KEYDOWN && (wParam == VK_UP || wParam == VK_DOWN)) {
        if (Snoop)
            Snoop->SnoopKeyDown(this, wParam);
        return 1;
    }
    return WWindow::WndProc(Message, wParam, lParam);
}

// WComboBox::GetCount
INT WComboBox::GetCount()
{
    return SendMessageX(*this, CB_GETCOUNT, 0, 0);
}

// WComboBox::SetCurrent: selects one entry.
void WComboBox::SetCurrent(INT Index)
{
    SendMessageX(*this, CB_SETCURSEL, Index, 0);
}

// WComboBox::GetCurrent
INT WComboBox::GetCurrent()
{
    return SendMessageX(*this, CB_GETCURSEL, 0, 0);
}

// WEdit::VirtualSlot9: calls the delegate of an edit box notification.
UBOOL WEdit::VirtualSlot9(UINT Message, UINT wParam, LONG lParam)
{
    if (HIWORD(wParam) == EN_CHANGE) {
        ChangeDelegate();
        return 1;
    } else if (HIWORD(wParam) == EN_KILLFOCUS) {
        KillFocusDelegate();
        return 1;
    }
    return 0;
}

// WListBox::VirtualSlot9: calls the delegate of a list box notification.
UBOOL WListBox::VirtualSlot9(UINT Message, UINT wParam, LONG lParam)
{
    if (HIWORD(wParam) == LBN_DBLCLK) {
        DoubleClickDelegate();
        return 1;
    } else if (HIWORD(wParam) == LBN_SELCHANGE) {
        SelectionChangeDelegate();
        return 1;
    } else if (HIWORD(wParam) == LBN_SELCANCEL) {
        SelectionCancelDelegate();
        return 1;
    } else if (HIWORD(wParam) == LBN_SETFOCUS) {
        SetFocusDelegate();
        return 1;
    } else if (HIWORD(wParam) == LBN_KILLFOCUS) {
        KillFocusDelegate();
        return 1;
    }
    return 0;
}

// WWindow::GetLength: the length of the window's text.
INT WWindow::GetLength()
{
    return SendMessageX(*this, WM_GETTEXTLENGTH, 0, 0);
}

// WWindow::CallDefaultProc: the system's own handling of a message.
LONG WWindow::CallDefaultProc(UINT Message, UINT wParam, LONG lParam)
{
    if (MdiChild)
        return DefMDIChildProcW(hWnd, Message, wParam, lParam);
    else
        return DefWindowProcW(hWnd, Message, wParam, lParam);
}
