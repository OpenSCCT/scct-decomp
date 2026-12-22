// versus_window_control_notifications.cpp -- a button's and a track bar's answers to their messages
#include "versus_window_control_events.h"

#define BN_CLICKED 0
#define BN_PUSHED 2
#define BN_UNPUSHED 3
#define BN_DOUBLECLICKED 5
#define BN_SETFOCUS 6
#define BN_KILLFOCUS 7
#define TB_THUMBTRACK 5

// WButton::VirtualSlot9: calls the delegate of a button notification.
UBOOL WButton::VirtualSlot9(UINT Message, UINT wParam, LONG lParam)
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

// WTrackBar::VirtualSlot9: calls the delegate for a moving or a released thumb.
UBOOL WTrackBar::VirtualSlot9(UINT Message, UINT wParam, LONG lParam)
{
    if (Message == WM_HSCROLL) {
        if (LOWORD(wParam) == TB_THUMBTRACK)
            ThumbTrackDelegate();
        else
            ThumbPositionDelegate();
        return 1;
    } else if (Message == WM_VSCROLL) {
        if (LOWORD(wParam) == TB_THUMBTRACK)
            ThumbTrackDelegate();
        else
            ThumbPositionDelegate();
        return 1;
    } else {
        return 0;
    }
}
