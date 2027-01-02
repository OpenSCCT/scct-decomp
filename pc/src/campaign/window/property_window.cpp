// property_window.cpp -- the windows that list the properties of objects and the preferences
//
// The names of the functions are those of Versus. The vtables 0x110b9c88 and 0x110b9c74 give the class of each.
#include "property_window.h"
#include "window_resources.h"
#include "../core/config_cache.h"
#include "../core/notify_hook.h"

#define VK_TAB 0x09
#define VK_SHIFT 0x10
#define VK_UP 0x26
#define VK_DOWN 0x28
#define GWL_STYLE (-16)
#define WINDOW_STYLE_PROPERTIES 0x00ce0000      // a caption, a frame that can be moved and all its buttons

// WProperties::Serialize
void WProperties::Serialize(FArchive &Ar)
{
    Ar << PersistentName;
    GetRoot()->Serialize(Ar);
}

// WProperties::OnSetCursor: the line under the mouse chooses the cursor.
UBOOL WProperties::OnSetCursor()
{
    if (IsWindow(List.hWnd) && List.GetCount()) {
        FPoint Location = GetCursorPos();
        INT Index = List.ItemFromPoint(Location);
        if (Index > 0)
            return GetListItem(Index)->SetCursor();
    }
    return 0;
}

// WProperties::OnActivate
void WProperties::OnActivate(UBOOL bActive)
{
    if (bActive == 1) {
        SetFocus(List);
        if (!FocusItem)
            SetItemFocus(1);
    } else {
        SetItemFocus(0);
    }
}

// WProperties::OnSize
void WProperties::OnSize(DWORD Flags, INT Width, INT Height)
{
    if (List.hWnd) {
        SetItemFocus(0);
        InvalidateRect(List, 0, 0);
        ResizeList();
        SetItemFocus(1);
    }
}

// WProperties::OnPaint: fills the part below the list.
void WProperties::OnPaint()
{
    if (GetUpdateRect(*this, 0, 0)) {
        PAINTSTRUCT Paint;
        HDC DC = BeginPaint(*this, &Paint);
        FRect Rect = GetClientRect();
        Rect.Min.Y = List.GetClientRect().Max.Y;
        FillRect(DC, Rect, (HBRUSH)(COLOR_BTNFACE + 1));
        EndPaint(*this, &Paint);
    }
}

// WProperties::SnoopLeftMouseDown
void WProperties::SnoopLeftMouseDown(WWindow *Window, FPoint Location)
{
    if (Window == &List) {
        INT Index = List.ItemFromPoint(Location);
        if (Index >= 0) {
            List.SetCurrent(Index, 0);
            FTreeItem *Item = GetListItem(Index);
            Item->OnItemLeftMouseDown(Location - Item->GetRect().Min);
        }
    }
}

// WProperties::SnoopRightMouseDown
void WProperties::SnoopRightMouseDown(WWindow *Window, FPoint Location)
{
    if (Window == &List) {
        INT Index = List.ItemFromPoint(Location);
        if (Index >= 0) {
            List.SetCurrent(Index, 0);
            FTreeItem *Item = GetListItem(Index);
            Item->OnItemRightMouseDown(Location - Item->GetRect().Min);
        }
    }
}

// WProperties::SnoopChar
void WProperties::SnoopChar(WWindow *Window, INT Char)
{
    if (FocusItem)
        FocusItem->SnoopChar(Window, Char);
}

// WProperties::SnoopKeyDown: the tab key goes to the next line, with the shift key to the one before.
void WProperties::SnoopKeyDown(WWindow *Window, INT Key)
{
    if (Key == VK_TAB)
        PostMessageX(List, WM_KEYDOWN, (GetKeyState(VK_SHIFT) & 0x8000) ? VK_UP : VK_DOWN, 0);
}

// WProperties::GetDividerWidth
INT WProperties::GetDividerWidth()
{
    return DividerWidth;
}

// WProperties::SetValue
void WProperties::SetValue(const TCHAR *Value)
{
    if (FocusItem)
        FocusItem->SetValue(Value);
}

// WProperties::SetItemFocus
void WProperties::SetItemFocus(UBOOL bFocus)
{
    if (FocusItem)
        FocusItem->OnItemKillFocus(0);
    FocusItem = 0;
    if (bFocus && List.GetCount() > 0)
        FocusItem = GetListItem(List.GetCurrent());
    if (FocusItem)
        FocusItem->OnItemSetFocus();
}

WINDOW_FUNCTIONS(WObjectProperties)

// WObjectProperties::GetRoot
FTreeItem *WObjectProperties::GetRoot()
{
    return &Root;
}

// WProperties::ResizeList: the list is as high as its lines or as the window.
void WProperties::ResizeList()
{
    FRect Client = GetClientRect();
    FRect Rect(0, 0, 0, 4);
    for (INT i = List.GetCount() - 1; i >= 0; i--)
        Rect.Max.Y += List.GetItemHeight(i);
    AdjustWindowRect(Rect, GetWindowLongX(List, GWL_STYLE), 0);
    List.MoveWindow(FRect(0, 0, Client.Width(), Min(Client.Height(), Rect.Height())), 1);
}

// WProperties::OnFinishSplitterDrag: keeps the new place of the split.
void WProperties::OnFinishSplitterDrag(WDragInterceptor *Drag, UBOOL bSuccess)
{
    if (bSuccess) {
        DividerWidth += Drag->DragPos.X - Drag->DragStart.X;
        if (PersistentName != NAME_None)
            GConfig->SetInt(L"WindowPositions", *(FString(*PersistentName) + L".Split"), DividerWidth);
        InvalidateRect(*this, 0, 1);
        InvalidateRect(List, 0, 1);
        UpdateWindow(*this);
    }
    DragInterceptor = 0;
}

// WProperties::ForceRefresh: builds the lines anew, then opens and chooses the same ones again.
void WProperties::ForceRefresh()
{
    if (!bAllowRefresh)
        return;
    SetItemFocus(0);
    if (List.GetCount()) {
        Remembered.Empty();
        RememberedTop = GetListItem(List.GetTop())->SortIndex();
        RememberedCurrent = List.GetSelected(List.GetCurrent())
            ? GetListItem(List.GetCurrent())->SortIndex() : 0;
        for (INT i = 0; i < List.GetCount(); i++) {
            FTreeItem *Item = GetListItem(i);
            if (Item->Expanded) {
                QWORD Id = Item->SortIndex();
                Remembered(Remembered.Add()) = Id;
            }
        }
    }
    List.Empty();
    GetRoot()->EmptyChildren();
    GetRoot()->Expanded = 0;
    GetRoot()->Expand();
    INT Current = -1;
    INT Top = -1;
    for (INT i = 0; i < List.GetCount(); i++) {
        FTreeItem *Item = GetListItem(i);
        QWORD Id = Item->SortIndex();
        if (Item->Expandable && !Item->Expanded) {
            for (INT j = 0; j < Remembered.Num(); j++) {
                if (Remembered(j) == Id) {
                    Item->Expand();
                    break;
                }
            }
        }
        if (Id == RememberedTop)
            Top = i;
        if (Id == RememberedCurrent)
            Current = i;
    }
    ResizeList();
    if (Top >= 0)
        List.SetTop(Top);
    if (Current >= 0)
        List.SetCurrent(Current, 1);
}

WINDOW_FUNCTIONS(WProperties)

// WProperties::WProperties
WProperties::WProperties(FName InPersistentName, WWindow *InOwnerWindow)
    : WPropertiesBase(InPersistentName, InOwnerWindow), DragInterceptor(0), DividerWidth(128)
{
    if (PersistentName != NAME_None)
        GConfig->GetInt(L"WindowPositions", *(FString(*PersistentName) + L".Split"), DividerWidth);
    GPropertiesWindows(GPropertiesWindows.Add()) = this;
    List.DoubleClickDelegate = FDelegate(this, (TDelegate)&WProperties::OnDoubleClick);
    List.SelectionChangeDelegate = FDelegate(this, (TDelegate)&WProperties::OnSelectionChange);
    bAllowRefresh = 1;
}

// WProperties::OnDoubleClick
void WProperties::OnDoubleClick()
{
    if (FocusItem)
        FocusItem->OnItemDoubleClick();
}

// WProperties::OnSelectionChange
void WProperties::OnSelectionChange()
{
    SetItemFocus(1);
}

// WProperties::DoDestroy
void WProperties::DoDestroy()
{
    GPropertiesWindows.RemoveItem(this);
    WWindow::DoDestroy();
}

// WProperties::OnDestroy
void WProperties::OnDestroy()
{
    WWindow::OnDestroy();
    GClosedWindows.AddItem(this);
}

// WProperties::OpenWindow
void WProperties::OpenWindow(HWND ParentWindow)
{
    PerformCreateWindowEx(0, *GetRoot()->GetCaption(), WINDOW_STYLE_PROPERTIES, CW_USEDEFAULT, CW_USEDEFAULT, 352, 512,
        ParentWindow ? ParentWindow : OwnerWindow ? OwnerWindow->hWnd : 0, 0, hInstance);
    List.OpenWindow(1, 1, 0, 1, 0, 0);
}

// WProperties::BeginSplitterDrag
void WProperties::BeginSplitterDrag()
{
    SetItemFocus(0);
    DragInterceptor = new WDragInterceptor(this, FPoint(0, -1), GetClientRect(), FPoint(3, 3));
    DragInterceptor->DragPos = FPoint(GetDividerWidth(), GetCursorPos().Y);
    DragInterceptor->DragClamp = GetClientRect().Inner(FPoint(64, 0));
    DragInterceptor->OpenWindow();
}

WINDOW_FUNCTIONS(WConfigProperties)

// WConfigProperties::GetRoot
FTreeItem *WConfigProperties::GetRoot()
{
    return &Root;
}
