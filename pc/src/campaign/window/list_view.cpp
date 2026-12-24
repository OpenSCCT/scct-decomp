// list_view.cpp -- what the program sends to a tree view or a list view and what they answer
//
// The messages identify the functions. Their names are invented.
#include "window.h"
#include "../core/app_text.h"

#define TVM_DELETEITEM 0x1101
#define TVM_INSERTITEMW 0x1132
// Buttons, lines, lines at the root, visible selection, no drags and constant selection.
#define TVS_ALL 0x0037
#define TVI_ROOT 0xffff0000
#define TVI_SORT 0xffff0003
#define TVIF_TEXT 0x0001
#define TVIF_CHILDREN 0x0040
#define TVN_SELCHANGEDA (-402)
#define TVN_SELCHANGEDW (-451)
#define TVN_ITEMEXPANDINGA (-405)
#define TVN_ITEMEXPANDINGW (-454)
#define LVM_DELETEALLITEMS 0x1009
#define LVM_GETNEXTITEM 0x100c
#define LVN_ITEMCHANGED (-101)
#define NM_DBLCLK (-3)
#define COMMAND_TREE_VIEW 0x801e

struct tagTVITEMEXW {
    UINT mask;
    DWORD hItem;
    UINT state;
    UINT stateMask;
    TCHAR *pszText;
    int cchTextMax;
    int iImage;
    int iSelectedImage;
    int cChildren;
    LPARAM lParam;
    int iIntegral;
};

struct tagTVINSERTSTRUCTW {
    DWORD hParent;
    DWORD hInsertAfter;
    tagTVITEMEXW itemex;
};
typedef tagTVINSERTSTRUCTW TVINSERTSTRUCT;

// WTreeView::Empty: removes all entries.
void WTreeView::Empty()
{
    SendMessageX(*this, TVM_DELETEITEM, 0, TVI_ROOT);
}

// WTreeView::AddItem: adds an entry below another one, in the order of the texts.
INT WTreeView::AddItem(const TCHAR *Text, INT Parent, UBOOL bHasChildren)
{
    TCHAR Buffer[256] = L"\0";
    appStrcpy(Buffer, Text);
    TVINSERTSTRUCT Insert;
    Insert.hParent = Parent;
    Insert.hInsertAfter = TVI_SORT;
    Insert.itemex.mask = TVIF_TEXT;
    Insert.itemex.pszText = Buffer;
    if (bHasChildren) {
        Insert.itemex.mask |= TVIF_CHILDREN;
        Insert.itemex.cChildren = 1;
    }
    return SendMessageX(*this, TVM_INSERTITEMW, 0, (LPARAM)&Insert);
}

// WTreeView::NotifyOwner
void WTreeView::NotifyOwner()
{
    WINDOW_CALL(PostMessageW(*OwnerWindow, WM_COMMAND, COMMAND_TREE_VIEW, 0),
        PostMessageA(*OwnerWindow, WM_COMMAND, COMMAND_TREE_VIEW, 0));
}

// WTreeView::InterceptControlCommand: calls the delegate of a notification.
UBOOL WTreeView::InterceptControlCommand(UINT Message, UINT wParam, LONG lParam)
{
    LastwParam = wParam;
    LastlParam = lParam;
    NMHDR *Header = (NMHDR *)lParam;
    if (Header->code == TVN_SELCHANGEDA || Header->code == TVN_SELCHANGEDW)
        SelectionChangeDelegate();
    if (Header->code == TVN_ITEMEXPANDINGA || Header->code == TVN_ITEMEXPANDINGW)
        ExpandDelegate();
    if (Header->code == NM_DBLCLK) {
        DoubleClickDelegate();
        return 1;
    }
    return 0;
}

// WListView::Empty: removes all entries.
void WListView::Empty()
{
    SendMessageX(*this, LVM_DELETEALLITEMS, 0, 0);
}

// WListView::InterceptControlCommand: calls the delegate of a notification.
UBOOL WListView::InterceptControlCommand(UINT Message, UINT wParam, LONG lParam)
{
    LastwParam = wParam;
    LastlParam = lParam;
    NMHDR *Header = (NMHDR *)lParam;
    if (Header->code == NM_DBLCLK) {
        DoubleClickDelegate();
        return 1;
    } else if (Header->code == LVN_ITEMCHANGED) {
        SelectionChangeDelegate();
    }
    return 0;
}

// WListView::FindCurrent: asks for the selected entry with the focus. The answer is lost.
void WListView::FindCurrent()
{
    SendMessageX(*this, LVM_GETNEXTITEM, -1, 3);
}

// WTreeView::OpenWindow
void WTreeView::OpenWindow(UBOOL bVisible, INT X, INT Y, INT Width, INT Height, DWORD Style)
{
    PerformCreateWindowEx(WS_EX_CLIENTEDGE, 0, WS_CHILD | TVS_ALL | Style,
        X, Y, Width, Height, *OwnerWindow, (HMENU)ControlId, hInstance);
    SendMessageX(*this, WM_SETFONT, (WPARAM)GetStockObject(DEFAULT_GUI_FONT), 0);
    if (bVisible)
        ShowWindow(*this, SW_SHOWNOACTIVATE);
}

// WListView::OpenWindow
void WListView::OpenWindow(UBOOL bVisible, DWORD Style)
{
    PerformCreateWindowEx(WS_EX_CLIENTEDGE, 0, WS_CHILD | (bVisible ? WS_VISIBLE : 0) | Style,
        0, 0, 0, 0, *OwnerWindow, (HMENU)ControlId, hInstance);
    SendMessageX(*this, WM_SETFONT, (WPARAM)GetStockObject(DEFAULT_GUI_FONT), 0);
}
