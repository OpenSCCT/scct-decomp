// combo_box.cpp -- what the program sends to a combo box and what the box answers
//
// The messages identify the functions. Their names are invented.
#include "window.h"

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
#define CB_ERR (-1)
#define VK_UP 0x26
#define VK_DOWN 0x28

inline INT Min(INT A, INT B)
{
    return A <= B ? A : B;
}

// WComboBox::AddString
void WComboBox::AddString(const TCHAR *Text)
{
    SendMessageTextX(*this, CB_ADDSTRING, 0, Text);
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

// WComboBox::SelectText: selects the entry with exactly this text.
void WComboBox::SelectText(const TCHAR *Text)
{
    INT Index = FindStringExact(Text);
    SendMessageX(*this, CB_SETCURSEL, Index, 0);
}

// WComboBox::GetCurrent
INT WComboBox::GetCurrent()
{
    return SendMessageX(*this, CB_GETCURSEL, 0, 0);
}

// WComboBox::FindString: the entry that starts with a text, or -1.
INT WComboBox::FindString(const TCHAR *Text)
{
    INT Index = SendMessageTextX(*this, CB_FINDSTRING, -1, Text);
    return Index != CB_ERR ? Index : -1;
}

// WComboBox::FindStringExact: the entry with exactly this text, or -1.
INT WComboBox::FindStringExact(const TCHAR *Text)
{
    INT Index = SendMessageTextX(*this, CB_FINDSTRINGEXACT, -1, Text);
    return Index != CB_ERR ? Index : -1;
}

// WComboBox::Empty: removes all entries.
void WComboBox::Empty()
{
    SendMessageTextX(*this, CB_RESETCONTENT, 0, 0);
}

// WComboBox::GetString: the text of one entry, empty when there is no such entry.
FString WComboBox::GetString(INT Index)
{
    INT Length = SendMessageX(*this, CB_GETLBTEXTLEN, Index, 0);
    if (Length == CB_ERR)
        return FString(L"");
    if (GUnicode && !GUnicodeOS) {
        ANSICHAR *Text = (ANSICHAR *)appAlloca((Length + 1) * sizeof(ANSICHAR));
        SendMessageA(*this, CB_GETLBTEXT, Index, (LPARAM)Text);
        return FString(appFromAnsi(Text));
    } else {
        TCHAR *Text = (TCHAR *)appAlloca((Length + 1) * sizeof(TCHAR));
        SendMessageW(*this, CB_GETLBTEXT, Index, (LPARAM)Text);
        return FString(Text);
    }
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

// WComboBox::InterceptControlCommand: calls the delegate of a notification. The list is made as high as its
// entries before it drops down.
UBOOL WComboBox::InterceptControlCommand(UINT Message, UINT wParam, LONG lParam)
{
    if (HIWORD(wParam) == CBN_DBLCLK) {
        DoubleClickDelegate();
        return 1;
    } else if (HIWORD(wParam) == CBN_DROPDOWN) {
        INT ItemHeight = SendMessageW(*this, CB_GETITEMHEIGHT, 0, 0);
        INT EditHeight = SendMessageW(*this, CB_GETITEMHEIGHT, -1, 0);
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

// WComboBox::OpenWindow
void WComboBox::OpenWindow(UBOOL bVisible, UBOOL bSort, DWORD Style)
{
    PerformCreateWindowEx(0, 0, WS_CHILD | WS_VSCROLL | (bVisible ? WS_VISIBLE : 0) | (bSort ? CBS_SORT : 0) | Style,
        0, 0, 64, 384, *OwnerWindow, (HMENU)ControlId, hInstance);
    SendMessageX(*this, WM_SETFONT, (WPARAM)GetStockObject(DEFAULT_GUI_FONT), 0);
}
