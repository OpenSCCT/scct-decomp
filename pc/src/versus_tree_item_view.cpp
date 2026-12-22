// versus_tree_item_view.cpp -- how a line of a property window finds, draws and passes on itself
#include "versus_property_items.h"

#define WM_KEYDOWN 0x0100
#define VK_TAB 0x09
#define VK_RETURN 0x0d
#define VK_SHIFT 0x10
#define VK_UP 0x26
#define VK_DOWN 0x28

extern "C" __declspec(dllimport) short __stdcall GetKeyState(INT Key);
extern "C" __declspec(dllimport) INT __stdcall PostMessageW(HWND Window, UINT Message, UINT wParam,
    LONG lParam);

// FTreeItem::GetBackgroundBrush
HBRUSH FTreeItem::GetBackgroundBrush(UBOOL bSelected)
{
    return bSelected ? BrushGrayA0 : BrushGrayC5;
}

// FTreeItem::GetRect: the item's place in the list.
FRect FTreeItem::GetRect()
{
    INT Index = OwnerProperties->List.FindItem(this);
    RECT Rect;
    Rect.left = Rect.right = Rect.top = Rect.bottom = 0;
    SendMessageX(OwnerProperties->List, LB_GETITEMRECT, Index, (LONG)&Rect);
    return FRect(Rect.left, Rect.top, Rect.right, Rect.bottom);
}

// FTreeItem::Redraw: draws the item and those it hangs from again.
void FTreeItem::Redraw()
{
    InvalidateRect(OwnerProperties->List, GetRect(), 0);
    UpdateWindow(OwnerProperties->List);
    if (Parent != OwnerProperties->GetRoot())
        Parent->Redraw();
}

// FTreeItem::OnItemSetFocus: the items above learn of the focus too.
void FTreeItem::OnItemSetFocus()
{
    if (Parent && Parent != OwnerProperties->GetRoot())
        Parent->OnItemSetFocus();
}

// FTreeItem::GetIndentPixels: how far the item is set in, with or without its expander.
INT FTreeItem::GetIndentPixels(UBOOL bText)
{
    INT Result = bText ? (OwnerProperties->ShowTreeLines ? 20 : 16) : 0;
    INT Depth = 0;
    for (FTreeItem *Item = Parent; Item != OwnerProperties->GetRoot(); Item = Item->Parent)
        Depth++;
    return Result + Depth * (OwnerProperties->ShowTreeLines ? 12 : 8);
}

// FTreeItem::GetBase
BYTE *FTreeItem::GetBase(BYTE *Base)
{
    return Parent ? Parent->GetContents(Base) : 0;
}

// FTreeItem::GetReadAddress
BYTE *FTreeItem::GetReadAddress(FTreeItem *Child, UBOOL bRequireSingle)
{
    return Parent ? Parent->GetReadAddress(Child, bRequireSingle) : 0;
}

// FTreeItem::AcceptFlags
UBOOL FTreeItem::AcceptFlags(DWORD Flags)
{
    return Parent ? Parent->AcceptFlags(Flags) : 0;
}

// FTreeItem::SnoopChar: Enter opens and closes the item.
void FTreeItem::SnoopChar(WWindow *Window, INT Char)
{
    if (Char == VK_RETURN && Expandable)
        ToggleExpansion();
}

// FTreeItem::SnoopKeyDown: the arrows and Tab move through the list.
void FTreeItem::SnoopKeyDown(WWindow *Window, INT Key)
{
    if (Key == VK_UP || Key == VK_DOWN)
        PostMessageW(OwnerProperties->List, WM_KEYDOWN, Key, 0);
    if (Key == VK_TAB)
        PostMessageW(OwnerProperties->List, WM_KEYDOWN,
            (GetKeyState(VK_SHIFT) & 0x8000) ? VK_UP : VK_DOWN, 0);
}
