// versus_window_combo_notification.cpp -- what a combo box does when notified
#include "versus_window_control_events.h"

#define CBN_SELCHANGE 1
#define CBN_DBLCLK 2
#define CBN_SETFOCUS 3
#define CBN_KILLFOCUS 4
#define CBN_EDITCHANGE 5
#define CBN_EDITUPDATE 6
#define CBN_DROPDOWN 7
#define CBN_CLOSEUP 8
#define CBN_SELENDOK 9
#define CBN_SELENDCANCEL 10
#define CB_GETITEMHEIGHT 0x0154

inline INT Min(INT A, INT B) { return A <= B ? A : B; }

// WComboBox::VirtualSlot9: calls the delegate of a notification. The list is made as high as its
// entries before it drops down.
UBOOL WComboBox::VirtualSlot9(UINT Message, UINT wParam, LONG lParam)
{
    if (HIWORD(wParam) == CBN_DBLCLK) {
        DoubleClickDelegate();
        return 1;
    } else if (HIWORD(wParam) == CBN_DROPDOWN) {
        INT ItemHeight = SendMessageX(*this, CB_GETITEMHEIGHT, 0, 0);
        INT EditHeight = SendMessageX(*this, CB_GETITEMHEIGHT, -1, 0);
        INT Height = Min((GetCount() + 1) * ItemHeight + EditHeight, 384);
        Resize(GetWindowRect().Width(), Height, 0);
        DropDownDelegate();
        return 1;
    } else if (HIWORD(wParam) == CBN_CLOSEUP) {
        CloseComboDelegate();
        return 1;
    } else if (HIWORD(wParam) == CBN_EDITCHANGE) {
        EditChangeDelegate();
        return 1;
    } else if (HIWORD(wParam) == CBN_EDITUPDATE) {
        EditUpdateDelegate();
        return 1;
    } else if (HIWORD(wParam) == CBN_SETFOCUS) {
        SetFocusDelegate();
        return 1;
    } else if (HIWORD(wParam) == CBN_KILLFOCUS) {
        KillFocusDelegate();
        return 1;
    } else if (HIWORD(wParam) == CBN_SELCHANGE) {
        SelectionChangeDelegate();
        return 1;
    } else if (HIWORD(wParam) == CBN_SELENDOK) {
        SelectionEndOkDelegate();
        return 1;
    } else if (HIWORD(wParam) == CBN_SELENDCANCEL) {
        SelectionEndCancelDelegate();
        return 1;
    }
    return 0;
}
