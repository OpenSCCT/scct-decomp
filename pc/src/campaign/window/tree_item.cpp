// tree_item.cpp -- how a line of a property window finds, draws and passes on itself
//
// The names of the functions are those of Versus.
#include "tree_item.h"
#include "window_resources.h"
#include "../core/quick_sort.h"

#define VK_TAB 0x09
#define VK_SHIFT 0x10
#define VK_UP 0x26
#define VK_DOWN 0x28
#define CBFF_ShowOver 1
#define CBFF_NoCenter 4
#define COLOR_RED 0x0000ff

// Compare: orders lines by their captions.
INT Compare(FTreeItem *A, FTreeItem *B)
{
    return appStricmp(*A->GetCaption(), *B->GetCaption());
}

// FTreeItem::EmptyChildren
void FTreeItem::EmptyChildren()
{
    for (INT i = 0; i < Children.Num(); i++)
        delete Children(i);
    Children.Empty();
}

// FTreeItem::GetBackgroundBrush
HBRUSH FTreeItem::GetBackgroundBrush(UBOOL bSelected)
{
    return bSelected ? BrushGrayA0 : BrushGrayC5;
}

// FTreeItem::GetTextColor
DWORD FTreeItem::GetTextColor(UBOOL bSelected)
{
    return Parent && Parent->RedChildren ? COLOR_RED : 0;
}

// FTreeItem::Serialize: the children keep their own references.
void FTreeItem::Serialize(FArchive &Ar)
{
    for (INT i = 0; i < Children.Num(); i++)
        Children(i)->Serialize(Ar);
}

// FTreeItem::SetCursor
UBOOL FTreeItem::SetCursor()
{
    return 0;
}

// FTreeItem::GetRect: the item's place in the list.
FRect FTreeItem::GetRect()
{
    return OwnerProperties->List.GetItemRect(OwnerProperties->List.FindItem(this));
}

// FTreeItem::Redraw: draws the item and those it hangs from again.
void FTreeItem::Redraw()
{
    InvalidateRect(OwnerProperties->List, GetRect(), 0);
    UpdateWindow(OwnerProperties->List);
    if (Parent != OwnerProperties->GetRoot())
        Parent->Redraw();
}

// FTreeItem::OnItemRightMouseDown
void FTreeItem::OnItemRightMouseDown(FPoint Point)
{
}

// FTreeItem::GetIndentPixels: how far the item is set in, with or without its expander.
INT FTreeItem::GetIndentPixels(UBOOL bText)
{
    return (bText ? (OwnerProperties->ShowTreeLines ? 20 : 16) : 0)
        + GetDepth() * (OwnerProperties->ShowTreeLines ? 12 : 8);
}

// FTreeItem::GetExpanderRect: the box that shows whether the item is open.
FRect FTreeItem::GetExpanderRect()
{
    return FRect(GetIndentPixels(0) + 4, 4, GetIndentPixels(0) + 13, 13);
}

// FTreeItem::GetSelected
UBOOL FTreeItem::GetSelected()
{
    return Selected;
}

// FTreeItem::SetSelected
void FTreeItem::SetSelected(UBOOL bSelected)
{
    Selected = bSelected;
}

// FTreeItem::ToggleExpansion
void FTreeItem::ToggleExpansion()
{
    if (Expandable) {
        OwnerProperties->List.SetRedraw(0);
        if (Expanded)
            Collapse();
        else
            Expand();
        OwnerProperties->List.SetRedraw(1);
        UpdateWindow(OwnerProperties->List);
    }
    OwnerProperties->SetItemFocus(1);
}

// FTreeItem::OnItemDoubleClick
void FTreeItem::OnItemDoubleClick()
{
    ToggleExpansion();
}

// FTreeItem::GetBase
BYTE *FTreeItem::GetBase(BYTE *Base)
{
    return Parent ? Parent->GetContents(Base) : 0;
}

// FTreeItem::GetContents
BYTE *FTreeItem::GetContents(BYTE *Base)
{
    return GetBase(Base);
}

// FTreeItem::GetReadAddress
BYTE *FTreeItem::GetReadAddress(FTreeItem *Child, INT Index, bool bOnlyThat)
{
    return Parent ? Parent->GetReadAddress(Child, Index, bOnlyThat) : 0;
}

// FTreeItem::NotifyChange
void FTreeItem::NotifyChange()
{
    if (Parent)
        Parent->NotifyChange();
}

// FTreeItem::SetProperty
void FTreeItem::SetProperty(FTreeItem *Child, const TCHAR *Value)
{
    if (Parent)
        Parent->SetProperty(Child, Value);
}

// FTreeItem::OnItemHelp
void FTreeItem::OnItemHelp()
{
}

// FTreeItem::SetFocusToItem
void FTreeItem::SetFocusToItem()
{
}

// FTreeItem::SnoopKeyDown: the arrows and Tab move through the list.
void FTreeItem::SnoopKeyDown(WWindow *Window, INT Key)
{
    if (Key == VK_UP || Key == VK_DOWN)
        PostMessageX(OwnerProperties->List, WM_KEYDOWN, Key, 0);
    if (Key == VK_TAB)
        PostMessageX(OwnerProperties->List, WM_KEYDOWN, (GetKeyState(VK_SHIFT) & 0x8000) ? VK_UP : VK_DOWN, 0);
}

// FTreeItem::GetParentObject
UObject *FTreeItem::GetParentObject()
{
    return Parent->GetParentObject();
}

// FTreeItem::Expand
void FTreeItem::Expand()
{
    if (Sorted)
        Sort(&Children(0), Children.Num());
    if (this == OwnerProperties->GetRoot()) {
        for (INT i = 0; i < Children.Num(); i++)
            OwnerProperties->List.AddItem(Children(i));
    } else {
        for (INT i = Children.Num() - 1; i >= 0; i--)
            OwnerProperties->List.InsertItemAfter(this, Children(i));
    }
    OwnerProperties->SetItemFocus(0);
    OwnerProperties->ResizeList();
    Expanded = 1;
}

// FTreeItem::OnPickColor
void FTreeItem::OnPickColor()
{
    if (OwnerProperties->NotifyHook)
        OwnerProperties->NotifyHook->NotifyExec(OwnerProperties, L"USECOLOR");
    Redraw();
}

// FTreeItem::Collapse: removes the items below this one from the list.
void FTreeItem::Collapse()
{
    OwnerProperties->SetItemFocus(0);
    INT Index = OwnerProperties->List.FindItem(this);
    INT Count = OwnerProperties->List.GetCount();
    while (++Index < Count) {
        FTreeItem *Item = OwnerProperties->GetListItem(Index);
        FTreeItem *Above;
        for (Above = Item->Parent; Above && Above != this; Above = Above->Parent)
            ;
        if (!Above)
            break;
        Item->Expanded = 0;
        OwnerProperties->List.DeleteString(Index--);
        Count--;
    }
    Expanded = 0;
    OwnerProperties->ResizeList();
}

// FTreeItem::OnItemSetFocus: the items above learn of the focus too.
void FTreeItem::OnItemSetFocus()
{
    if (Parent && Parent != OwnerProperties->GetRoot())
        Parent->OnItemSetFocus();
}

// FTreeItem::GetStates: a line has the states of the line it hangs from.
void FTreeItem::GetStates(TArray<FName> &Names)
{
    if (Parent)
        Parent->GetStates(Names);
}

// FTreeItem::AcceptFlags
UBOOL FTreeItem::AcceptFlags(DWORD Flags)
{
    return Parent ? Parent->AcceptFlags(Flags) : 0;
}

// FTreeItem::SetValue
void FTreeItem::SetValue(const TCHAR *Value)
{
}

// FTreeItem::OnItemKillFocus: takes the buttons away and gives the focus back to the parent.
void FTreeItem::OnItemKillFocus(UBOOL bAbort)
{
    for (INT i = 0; i < Buttons.Num(); i++)
        delete Buttons(i);
    Buttons.Empty();
    ButtonWidth = 0;
    Redraw();
    if (Parent && Parent != OwnerProperties->GetRoot())
        Parent->OnItemKillFocus(bAbort);
}

// FTreeItem::AddButton: another button left of those the item has, as wide as its text.
void FTreeItem::AddButton(const TCHAR *Text, FDelegate Action)
{
    FRect Rect = GetRect();
    Rect.Max.X -= ButtonWidth;
    HDC DC = GetDC(*OwnerProperties);
    SIZE Size;
    GetTextExtentPoint32X(DC, Text, appStrlen(Text), &Size);
    ReleaseDC(*OwnerProperties, DC);
    INT Width = Size.cx + 2;
    WCoolButton *Button = new(L"new") WCoolButton(&OwnerProperties->List, 0, Action, CBFF_ShowOver | CBFF_NoCenter);
    Buttons(Buttons.Add()) = Button;
    Button->OpenWindow(1, Rect.Max.X - Width, Rect.Min.Y, Width, Rect.Height(), Text);
    ButtonWidth += Width;
}

// FTreeItem::~FTreeItem
FTreeItem::~FTreeItem()
{
    EmptyChildren();
}
