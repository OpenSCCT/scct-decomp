// list_box.cpp -- what the program sends to a list box and what the box answers
//
// The messages identify the functions. Their names are invented.
#include "window.h"
#include "../core/app_text.h"

#define LBN_SELCHANGE 1
#define LBN_DBLCLK 2
#define LBN_SELCANCEL 3
#define LBN_SETFOCUS 4
#define LBN_KILLFOCUS 5
#define LBS_NOTIFY 0x0001
#define LBS_SORT 0x0002
#define LBS_MULTIPLESEL 0x0008
#define LBS_OWNERDRAWFIXED 0x0010
#define LBS_OWNERDRAWVARIABLE 0x0020
#define LBS_HASSTRINGS 0x0040
#define LBS_NOINTEGRALHEIGHT 0x0100
#define LBS_EXTENDEDSEL 0x0800
#define LB_ERR (-1)
#define ODA_DRAWENTIRE 1
#define ODA_SELECT 2
#define ODA_FOCUS 4
#define COLOR_WINDOW 5
#define COLOR_WINDOWTEXT 8
#define COLOR_HIGHLIGHT 13
#define COLOR_HIGHLIGHTTEXT 14
#define ETO_OPAQUE 2
#define MAKELONG(Low, High) ((LONG)(((_WORD)(Low)) | ((DWORD)((_WORD)(High))) << 16))
#define COMMAND_CHECKED 0x8021

// WListBox::InterceptControlCommand: calls the delegate of a notification.
UBOOL WListBox::InterceptControlCommand(UINT Message, UINT wParam, LONG lParam)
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

// WListBox::GetItemData: the value that belongs to an entry.
DWORD WListBox::GetItemData(INT Index)
{
    return SendMessageX(*this, LB_GETITEMDATA, Index, 0);
}

// WListBox::SetItemData
void WListBox::SetItemData(INT Index, DWORD Data)
{
    SendMessageX(*this, LB_SETITEMDATA, Index, Data);
}

// WListBox::SetItemData: the same for a pointer.
void WListBox::SetItemData(INT Index, void *Data)
{
    SendMessageX(*this, LB_SETITEMDATA, Index, (LPARAM)Data);
}

// WListBox::GetCurrent: the entry with the caret.
INT WListBox::GetCurrent()
{
    return SendMessageX(*this, LB_GETCARETINDEX, 0, 0);
}

// WListBox::ClearSelection: selects no entry of a list with several selected ones.
void WListBox::ClearSelection()
{
    SendMessageX(*this, LB_SETSEL, 0, -1);
}

// WListBox::SetCurrent: selects one entry and moves the caret to it.
INT WListBox::SetCurrent(INT Index, UBOOL bScrollIntoView)
{
    if (bMultiSelect) {
        ClearSelection();
        INT Result = SendMessageX(*this, LB_SETSEL, 1, Index);
        SendMessageX(*this, LB_SETCARETINDEX, Index, bScrollIntoView);
        return Result;
    } else {
        INT Result = SendMessageX(*this, LB_SETCURSEL, Index, 0);
        SendMessageX(*this, LB_SETCARETINDEX, Index, bScrollIntoView);
        return Result;
    }
}

// WListBox::GetTop: the first visible entry.
INT WListBox::GetTop()
{
    return SendMessageX(*this, LB_GETTOPINDEX, 0, 0);
}

// WListBox::SetTop
void WListBox::SetTop(INT Index)
{
    SendMessageX(*this, LB_SETTOPINDEX, Index, 0);
}

// WListBox::GetString: the text of one entry, empty when there is no such entry.
FString WListBox::GetString(INT Index)
{
    INT Length = SendMessageX(*this, LB_GETTEXTLEN, Index, 0);
    if (Length == LB_ERR)
        return FString(L"");
    if (GUnicode && !GUnicodeOS) {
        ANSICHAR *Text = (ANSICHAR *)appAlloca((Length + 1) * sizeof(ANSICHAR));
        SendMessageA(*this, LB_GETTEXT, Index, (LPARAM)Text);
        Text[Length] = 0;
        return FString(appFromAnsi(Text));
    } else {
        TCHAR *Text = (TCHAR *)appAlloca((Length + 1) * sizeof(TCHAR));
        SendMessageW(*this, LB_GETTEXT, Index, (LPARAM)Text);
        Text[Length] = 0;
        return FString(Text);
    }
}

// WListBox::DeleteString
void WListBox::DeleteString(INT Index)
{
    SendMessageX(*this, LB_DELETESTRING, Index, 0);
}

// WListBox::GetCount
INT WListBox::GetCount()
{
    return SendMessageX(*this, LB_GETCOUNT, 0, 0);
}

// WListBox::GetItemHeight
INT WListBox::GetItemHeight(INT Index)
{
    return SendMessageX(*this, LB_GETITEMHEIGHT, Index, 0);
}

// WListBox::ItemFromPoint: the entry under a point, or -1.
INT WListBox::ItemFromPoint(FPoint Point)
{
    LONG Result = SendMessageX(*this, LB_ITEMFROMPOINT, 0, MAKELONG(Point.X, Point.Y));
    return HIWORD(Result) ? LB_ERR : LOWORD(Result);
}

// WListBox::GetItemRect: where an entry stands in the window.
FRect WListBox::GetItemRect(INT Index)
{
    RECT R;
    R.left = R.right = R.top = R.bottom = 0;
    SendMessageX(*this, LB_GETITEMRECT, Index, (LPARAM)&R);
    return FRect(R);
}

// WListBox::Empty: removes all entries.
void WListBox::Empty()
{
    SendMessageX(*this, LB_RESETCONTENT, 0, 0);
}

// WListBox::GetSelected
UBOOL WListBox::GetSelected(INT Index)
{
    return SendMessageX(*this, LB_GETSEL, Index, 0);
}

// WListBox::GetSelectedItems: fills an array with the numbers of the selected entries.
INT WListBox::GetSelectedItems(INT Count, INT *Items)
{
    return SendMessageX(*this, LB_GETSELITEMS, Count, (LPARAM)Items);
}

// WListBox::GetSelectedCount
INT WListBox::GetSelectedCount()
{
    return SendMessageX(*this, LB_GETSELCOUNT, 0, 0);
}

// WListBox::AddString
INT WListBox::AddString(const TCHAR *Text)
{
    return SendMessageTextX(*this, LB_ADDSTRING, 0, Text);
}

// WListBox::InsertString
void WListBox::InsertString(INT Index, const TCHAR *Text)
{
    SendMessageTextX(*this, LB_INSERTSTRING, Index, Text);
}

// WListBox::FindStringExact: the entry with exactly this text, or -1.
INT WListBox::FindStringExact(const TCHAR *Text)
{
    return SendMessageTextX(*this, LB_FINDSTRINGEXACT, -1, Text);
}

// WListBox::FindString: the entry that starts with a text, or -1.
INT WListBox::FindString(const TCHAR *Text)
{
    return SendMessageTextX(*this, LB_FINDSTRING, -1, Text);
}

// WListBox::FindStringAgain: the same.
INT WListBox::FindStringAgain(const TCHAR *Text)
{
    return SendMessageTextX(*this, LB_FINDSTRING, -1, Text);
}

// WListBox::InsertStringAfter: puts a text behind the entry that starts with another one.
void WListBox::InsertStringAfter(const TCHAR *Previous, const TCHAR *Text)
{
    InsertString(FindStringAgain(Previous) + 1, Text);
}

// WListBox::AddItem
INT WListBox::AddItem(const void *Item)
{
    return SendMessageX(*this, LB_ADDSTRING, 0, (LPARAM)Item);
}

// WListBox::InsertItem
void WListBox::InsertItem(INT Index, const void *Item)
{
    SendMessageX(*this, LB_INSERTSTRING, Index, (LPARAM)Item);
}

// WListBox::FindItem: the entry with this object, or -1.
INT WListBox::FindItem(const void *Item)
{
    return SendMessageX(*this, LB_FINDSTRING, -1, (LPARAM)Item);
}

// WListBox::FindItemExact: the same.
INT WListBox::FindItemExact(const void *Item)
{
    return SendMessageX(*this, LB_FINDSTRING, -1, (LPARAM)Item);
}

// WListBox::InsertItemAfter: puts an object behind another one.
void WListBox::InsertItemAfter(const void *Previous, const void *Item)
{
    INT Index = SendMessageX(*this, LB_FINDSTRING, -1, (LPARAM)Previous);
    SendMessageX(*this, LB_INSERTSTRING, Index + 1, (LPARAM)Item);
}

// WCheckListBox::OnLeftButtonDown: a click into the check box of an entry changes it.
void WCheckListBox::OnLeftButtonDown()
{
    FPoint P;
    ::GetCursorPos(P);
    ::ScreenToClient(hWnd, P);
    if (P.X <= 16) {
        INT Index = ItemFromPoint(P);
        SetItemData(Index, (DWORD)!GetItemData(Index));
    }
    WINDOW_CALL(PostMessageW(*OwnerWindow, WM_COMMAND, COMMAND_CHECKED, 0),
        PostMessageA(*OwnerWindow, WM_COMMAND, COMMAND_CHECKED, 0));
    InvalidateRect(*this, 0, 0);
}

// WListBox::OnRightButtonDown: selects the entry under the mouse before the delegate opens its menu.
void WListBox::OnRightButtonDown()
{
    INT Index = ItemFromPoint(GetCursorPos());
    SetCurrent(Index, 1);
    RightClickDelegate();
}

// WCheckListBox::DrawItem: draws the check box, the text and the frame of an entry.
void WCheckListBox::DrawItem(DRAWITEMSTRUCT *Info)
{
    if ((INT)Info->itemID >= 0 && (Info->itemAction & (ODA_DRAWENTIRE | ODA_SELECT))) {
        UBOOL bDisabled = !IsWindowEnabled(hWnd);
        COLORREF TextColor = SetTextColor(Info->hDC, bDisabled ? 0x808080 : GetSysColor(COLOR_WINDOWTEXT));
        COLORREF BackColor = SetBkColor(Info->hDC, GetSysColor(COLOR_WINDOW));
        if (!bDisabled && (Info->itemState & ODS_SELECTED)) {
            SetTextColor(Info->hDC, GetSysColor(COLOR_HIGHLIGHTTEXT));
            SetBkColor(Info->hDC, GetSysColor(COLOR_HIGHLIGHT));
        }
        FString Text = GetString(Info->itemID);
        ExtTextOutA(Info->hDC, Info->rcItem.left + 18, Info->rcItem.top + 2, ETO_OPAQUE, &Info->rcItem,
            appToAnsi(*Text), Text.Len(), 0);
        SetTextColor(Info->hDC, TextColor);
        SetBkColor(Info->hDC, BackColor);
        HDC PictureDC = CreateCompatibleDC(Info->hDC);
        HGDIOBJ Previous = SelectObject(PictureDC, GetItemData(Info->itemID) ? CheckedPicture : ClearPicture);
        BitBlt(Info->hDC, Info->rcItem.left + 2, Info->rcItem.top + 3, 13, 13, PictureDC, 0, 0, SRCCOPY);
        SelectObject(PictureDC, Previous);
        DeleteDC(PictureDC);
    }
    if (Info->itemAction & ODA_FOCUS)
        DrawFocusRect(Info->hDC, &Info->rcItem);
}

// WListBox::OpenWindow
void WListBox::OpenWindow(UBOOL bVisible, UBOOL bIntegralHeight, UBOOL bInMultiSelect, UBOOL bOwnerDraw, UBOOL bSort,
    DWORD Style)
{
    bMultiSelect = bInMultiSelect;
    PerformCreateWindowEx(WS_EX_CLIENTEDGE, 0, WS_CHILD | WS_BORDER | WS_VSCROLL | WS_CLIPCHILDREN | LBS_NOTIFY
        | (bVisible ? WS_VISIBLE : 0) | (bMultiSelect ? LBS_EXTENDEDSEL | LBS_MULTIPLESEL : 0)
        | (bIntegralHeight ? 0 : LBS_NOINTEGRALHEIGHT) | (bOwnerDraw ? LBS_OWNERDRAWVARIABLE : 0)
        | (bSort ? LBS_SORT : 0) | Style, 0, 0, 0, 0, *OwnerWindow, (HMENU)ControlId, hInstance);
    SendMessageX(*this, WM_SETFONT, (WPARAM)GetStockObject(DEFAULT_GUI_FONT), 0);
}

// WCheckListBox::OpenWindow
void WCheckListBox::OpenWindow(UBOOL bVisible, UBOOL bIntegralHeight, UBOOL bInMultiSelect, UBOOL bSort, DWORD Style)
{
    bMultiSelect = bInMultiSelect;
    PerformCreateWindowEx(WS_EX_CLIENTEDGE, 0, WS_CHILD | WS_BORDER | WS_VSCROLL | WS_CLIPCHILDREN | LBS_NOTIFY
        | LBS_HASSTRINGS | LBS_OWNERDRAWFIXED
        | (bVisible ? WS_VISIBLE : 0) | (bMultiSelect ? LBS_EXTENDEDSEL | LBS_MULTIPLESEL : 0)
        | (bIntegralHeight ? 0 : LBS_NOINTEGRALHEIGHT) | (bSort ? LBS_SORT : 0) | Style,
        0, 0, 0, 0, *OwnerWindow, (HMENU)ControlId, hInstance);
    SendMessageX(*this, WM_SETFONT, (WPARAM)GetStockObject(DEFAULT_GUI_FONT), 0);
}

// WCheckListBox::OnDestroy
void WCheckListBox::OnDestroy()
{
    WWindow::OnDestroy();
    DeleteObject(ClearPicture);
    DeleteObject(CheckedPicture);
}
