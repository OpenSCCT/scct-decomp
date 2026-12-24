// property_sheet.cpp -- a row of tabs and the pages it chooses from
//
// The names of the functions are invented. Those of the classes are the names of their window classes.
#include <string.h>

#include "window.h"
#include "window_resources.h"
#include "../core/app_strings.h"
#include "../core/app_text.h"

#define TCM_GETITEMRECT 0x130a
#define TCS_TABS 0x4dbc
#define HWND_TOP ((HWND)0)
#define GWL_STYLE (-16)
#define GWL_EXSTYLE (-20)
#define GW_HWNDNEXT 2
#define GW_CHILD 5
#define RT_DIALOG ((LPCSTR)5)
#define TCM_GETITEMCOUNT 0x1304
#define TCM_DELETEALLITEMS 0x1309
#define TCM_SETCURSEL 0x130c
#define TCM_GETCURSEL 0x132f
#define TCM_GETITEMW 0x133c
#define TCM_INSERTITEMW 0x133e
#define TCIF_TEXT 1
#define TCIF_PARAM 8
#define TCN_SELCHANGE (-551)

struct tagTCITEM {
    UINT mask;
    DWORD dwState;
    DWORD dwStateMask;
    TCHAR *pszText;
    int cchTextMax;
    int iImage;
    LPARAM lParam;
};
typedef tagTCITEM TCITEM;

// WTabControl::Empty: removes all tabs.
void WTabControl::Empty()
{
    SendMessageX(*this, TCM_DELETEALLITEMS, 0, 0);
}

// WTabControl::GetCount
INT WTabControl::GetCount()
{
    return SendMessageX(*this, TCM_GETITEMCOUNT, 0, 0);
}

// WTabControl::SetCurrent: selects one tab.
INT WTabControl::SetCurrent(INT Index)
{
    return SendMessageX(*this, TCM_SETCURSEL, Index, 0);
}

// WTabControl::GetCurrent
INT WTabControl::GetCurrent()
{
    return SendMessageX(*this, TCM_GETCURSEL, 0, 0);
}

// WTabControl::FindTab: the tab with the given value, or -1.
INT WTabControl::FindTab(DWORD Data)
{
    TCITEM Item;
    Item.mask = TCIF_PARAM;
    for (INT i = 0; i < GetCount(); i++) {
        SendMessageX(*this, TCM_GETITEMW, i, (LPARAM)&Item);
        if (Item.lParam == Data)
            return i;
    }
    return -1;
}

// WTabControl::GetTabData: the value of a tab.
DWORD WTabControl::GetTabData(INT Index)
{
    TCITEM Item;
    Item.mask = TCIF_PARAM;
    SendMessageX(*this, TCM_GETITEMW, Index, (LPARAM)&Item);
    return Item.lParam;
}

// WTabControl::AddTab: puts a tab behind the last one.
void WTabControl::AddTab(FString Text, DWORD Data)
{
    TCHAR Buffer[256] = L"";
    appStrcpy(Buffer, *Text);
    TCITEM Item;
    Item.mask = TCIF_TEXT | TCIF_PARAM;
    Item.pszText = Buffer;
    Item.lParam = Data;
    INT Index;
    if (GUnicodeOS) {
        Index = SendMessageW(*this, TCM_GETITEMCOUNT, 0, 0);
        SendMessageW(*this, TCM_INSERTITEMW, Index, (LPARAM)&Item);
    } else {
        Index = SendMessageA(*this, TCM_GETITEMCOUNT, 0, 0);
        SendMessageA(*this, TCM_INSERTITEMW, Index, (LPARAM)&Item);
    }
}

// WTabControl::GetTabText
FString WTabControl::GetTabText(INT Index)
{
    TCHAR Buffer[256] = L"";
    TCITEM Item;
    Item.mask = TCIF_TEXT;
    Item.pszText = Buffer;
    Item.cchTextMax = 256;
    SendMessageX(*this, TCM_GETITEMW, Index, (LPARAM)&Item);
    return FString(Buffer);
}

// WTabControl::InterceptControlCommand: calls the delegate after another tab was chosen.
UBOOL WTabControl::InterceptControlCommand(UINT Message, UINT wParam, LONG lParam)
{
    LastwParam = wParam;
    LastlParam = lParam;
    if (((NMHDR *)lParam)->code == TCN_SELCHANGE)
        SelectionChangeDelegate();
    return 0;
}

// WTabControl::OpenWindow
void WTabControl::OpenWindow(UBOOL bVisible, DWORD Style)
{
    PerformCreateWindowEx(0, 0, WS_CHILD | (bVisible ? WS_VISIBLE : 0) | Style, 0, 0, 0, 0, *OwnerWindow,
        (HMENU)ControlId, hInstance);
    SendMessageX(*this, WM_SETFONT, (WPARAM)GetStockObject(DEFAULT_GUI_FONT), 0);
}

// WTabControl::GetWindowClassName
void WTabControl::GetWindowClassName(TCHAR *Result)
{
    MAKE_WINDOW_CLASS_NAME(Result, L"WTabControl");
}

// WPropertyPage::DestroyLabels
void WPropertyPage::DestroyLabels()
{
    for (INT i = 0; i < Labels.Num(); i++) {
        DestroyWindow(*Labels(i));
        delete Labels(i);
    }
}

// WPropertySheet::ShowCurrent: shows the page of the selected tab and hides the others.
void WPropertySheet::ShowCurrent()
{
    if (Pages.Num()) {
        INT Current = Tabs->GetCurrent();
        if (Current == -1)
            Current = 0;
        RECT Client;
        ::GetClientRect(hWnd, &Client);
        RECT Tab;
        SendMessageX(*Tabs, TCM_GETITEMRECT, Current, (LPARAM)&Tab);
        for (INT i = 0; i < Pages.Num(); i++) {
            if (i == Current)
                Pages(i)->Show(1);
            else
                Pages(i)->Show(0);
            Pages(i)->VirtualSlot58();
            if (bFitPages)
                SetWindowPos(*Pages(Current), HWND_TOP, 0, 0, Client.right - 24, Client.bottom - Tab.bottom - 24,
                    SWP_NOMOVE);
        }
        SetWindowPos(*Pages(Current), HWND_TOP, 8, Tab.bottom + 8, 0, 0, SWP_NOSIZE);
    }
}

// WPropertySheet::OnSize: fits the tabs and the pages into the new size.
void WPropertySheet::OnSize(DWORD Flags, INT Width, INT Height)
{
    RECT Client;
    ::GetClientRect(hWnd, &Client);
    ::MoveWindow(*Tabs, 4, 4, Client.right - 8, Client.bottom - 8, 1);
    ShowCurrent();
    InvalidateRect(*this, 0, 1);
}

// FDialogControl::FDialogControl
FDialogControl::FDialogControl(INT InId, FRect InPlace, FString InText, DWORD InStyle, DWORD InExStyle)
{
    Id = InId;
    Place = InPlace;
    Text = InText;
    Style = InStyle;
    ExStyle = InExStyle;
}

// WPropertyPage::GetTitle
FString WPropertyPage::GetTitle()
{
    return Title;
}

// WPropertySheet::SetCurrent: selects a tab and shows its page.
INT WPropertySheet::SetCurrent(INT Index)
{
    INT Previous = Tabs->SetCurrent(Index);
    ShowCurrent();
    if (Anchors)
        Anchors->Apply();
    return Previous;
}

// WPropertySheet::SetCurrent: the same for a page.
INT WPropertySheet::SetCurrent(WPropertyPage *Page)
{
    INT Index = Pages.FindItemIndex(Page);
    if (Index != -1)
        return SetCurrent(Index);
    return -1;
}

// WPropertyPage::ShowLabels: makes a label for each control of the dialog that nothing else was made for.
void WPropertyPage::ShowLabels()
{
    for (INT i = 0; i < DialogControls.Num(); i++) {
        WLabel *Label = new(L"new") WLabel(this, DialogControls(i).Id);
        Labels.AddItem(Label);
        Label->OpenWindow(1);
        Label->MoveWindow(DialogControls(i).Place, 1);
        Label->SetText(*DialogControls(i).Text);
        SetWindowLongX(*Label, GWL_STYLE, DialogControls(i).Style);
        SetWindowLongX(*Label, GWL_EXSTYLE, DialogControls(i).ExStyle);
    }
}

// WPropertyPage::OpenWindow: takes the title and the controls of the page from a dialog template.
void WPropertyPage::OpenWindow(INT InDialogId, HMODULE Module)
{
    MdiChild = 0;
    DialogId = InDialogId;
    PerformCreateWindowEx(0, 0, WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS | WS_CLIPCHILDREN, 0, 0, 0, 0,
        OwnerWindow ? OwnerWindow->hWnd : 0, 0, hInstance);
    SendMessageX(hWnd, WM_SETFONT, (WPARAM)GetStockObject(DEFAULT_GUI_FONT), 0);
    if (InDialogId) {
        ANSICHAR Name[80] = "";
        strcpy(Name, appToAnsi(*FString::Printf(L"#%d", InDialogId)));
        HRSRC Resource = FindResourceA(Module, Name, RT_DIALOG);
        const void *Template = LockResource(LoadResource(Module, Resource));
        HWND Dialog = CreateDialogIndirectParamA(hInstance, Template, hWnd, 0, 0);
        ANSICHAR Text[80] = "";
        GetWindowTextA(Dialog, Text, 80);
        Title = appFromAnsi(Text);
        for (HWND Control = GetWindow(Dialog, GW_CHILD); Control; Control = GetWindow(Control, GW_HWNDNEXT)) {
            FRect Rect;
            ::GetWindowRect(Control, Rect);
            ::ScreenToClient(Dialog, Rect.Min);
            ::ScreenToClient(Dialog, Rect.Max);
            INT Id = GetDlgCtrlID(Control);
            GetWindowTextA(Control, Text, 80);
            DWORD Style = GetWindowLongX(Control, GWL_STYLE);
            DWORD ExStyle = GetWindowLongX(Control, GWL_EXSTYLE);
            new(DialogControls) FDialogControl(Id, Rect, appFromAnsi(Text), Style, ExStyle);
        }
        RECT Client;
        ::GetClientRect(Dialog, &Client);
        ::MoveWindow(hWnd, 0, 0, Client.right, Client.bottom, 1);
    }
}

// WPropertySheet::OpenWindow
void WPropertySheet::OpenWindow(UBOOL bVisible, UBOOL bInFitPages, DWORD Style)
{
    bFitPages = bInFitPages;
    bTabEdge = 0;
    Anchors = 0;
    PerformCreateWindowEx(0, 0, WS_CHILD | (bVisible ? WS_VISIBLE : 0) | Style, 0, 0, 0, 0, *OwnerWindow,
        (HMENU)ControlId, hInstance);
    SendMessageX(*this, WM_SETFONT, (WPARAM)GetStockObject(DEFAULT_GUI_FONT), 0);
}

// WPropertySheet::OnCreate: makes the row of tabs.
void WPropertySheet::OnCreate()
{
    Tabs = new(L"new") WTabControl(this, TCS_TABS);
    Tabs->OpenWindow(1, bTabEdge ? 0x200 : 0);
    Tabs->SelectionChangeDelegate = FDelegate(this, (TDelegate)&WPropertySheet::ShowCurrent);
}

// WPropertySheet::AddPage: gives a page its tab.
void WPropertySheet::AddPage(WPropertyPage *Page)
{
    Pages.AddItem(Page);
    Tabs->AddTab(Page->GetTitle(), Page->DialogId);
}

// WPropertyPage::PlaceControl: gives a control the place, the text and the style of the dialog.
void WPropertyPage::PlaceControl(WWindow *Control)
{
    for (INT i = 0; i < DialogControls.Num(); i++) {
        if (DialogControls(i).Id == Control->ControlId) {
            Control->SetText(*DialogControls(i).Text);
            SetWindowLongX(*Control, GWL_STYLE, DialogControls(i).Style);
            SetWindowLongX(*Control, GWL_EXSTYLE, DialogControls(i).ExStyle);
            ::MoveWindow(*Control, DialogControls(i).Place.Min.X, DialogControls(i).Place.Min.Y,
                DialogControls(i).Place.Max.X - DialogControls(i).Place.Min.X,
                DialogControls(i).Place.Max.Y - DialogControls(i).Place.Min.Y, 1);
            DialogControls.Remove(i);
            break;
        }
    }
}
