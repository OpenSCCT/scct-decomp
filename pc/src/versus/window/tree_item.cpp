// tree_item.cpp -- how a line of a property window finds, draws and passes on itself

#include "../build.h"
#include "property_items.h"
#include "../../unreal_types.h"

#define WM_KEYDOWN 0x0100
#define VK_TAB 0x09
#define VK_RETURN 0x0d
#define VK_SHIFT 0x10
#define VK_UP 0x26
#define VK_DOWN 0x28
extern "C" __declspec(dllimport) short __stdcall GetKeyState(INT Key);

extern "C" __declspec(dllimport) INT __stdcall PostMessageW(HWND Window, UINT Message, UINT wParam,
    LONG lParam);

#define SW_SHOWNOACTIVATE 4
#define CBFF_ShowOver 1
#define CBFF_NoCenter 4

extern "C" __declspec(dllimport) INT __stdcall GetTextExtentPoint32A(HDC DC, const ANSICHAR *Text,
    INT Count, SIZE *Size);

#define GetTextExtentPoint32X(DC, Text, Count, Size) \
    TCHAR_CALL_OS(GetTextExtentPoint32W(DC, Text, Count, Size), \
        GetTextExtentPoint32A(DC, TCHAR_TO_ANSI(Text), Count, Size))

// operator new
inline void *operator new(unsigned int Size, const TCHAR *Tag)
{
    return GMalloc->Malloc(Size, Tag);
}

void operator delete(void *Object);

// operator delete
inline void operator delete(void *Object, const TCHAR *Tag)
{
    operator delete(Object);
}

// FTreeItem::GetBackgroundBrush
HBRUSH FTreeItem::GetBackgroundBrush(UBOOL bSelected)
{
    return bSelected ? BrushGrayA0 : BrushGrayC5;
}

// FTreeItem::Serialize: the children keep their own references.
void FTreeItem::Serialize(FArchive &Ar)
{
    for (INT i = 0; i < Children.Num(); i++)
        Children(i)->Serialize(Ar);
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
    WCoolButton *Button = new(L"new") WCoolButton(&OwnerProperties->List, 0, Action,
        CBFF_ShowOver | CBFF_NoCenter);
    Buttons.AddItem(Button);
    Button->OpenWindow(1, Rect.Max.X - Width, Rect.Min.Y, Width, Rect.Height(), Text);
    ShowWindow(*Button, SW_SHOWNOACTIVATE);
    ButtonWidth += Width;
}

// FTreeItem::OnItemLeftMouseDown: a click opens or closes a line with children.
void FTreeItem::OnItemLeftMouseDown(FPoint Point)
{
    if (Expandable)
        ToggleExpansion();
}

// FTreeItem::GetDepth: how many levels the item is below the root. noinline
// stands for the callers this link does not have.
__declspec(noinline) INT FTreeItem::GetDepth()
{
    INT Depth = 0;
    for (FTreeItem *Item = Parent; Item != OwnerProperties->GetRoot(); Item = Item->Parent)
        Depth++;
    return Depth;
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

// FTreeItem::GetExpanderRect: the box that shows whether the item is open.
FRect FTreeItem::GetExpanderRect()
{
    return FRect(GetIndentPixels(0) + 4, 4, GetIndentPixels(0) + 13, 13);
}

// FTreeItem::SetSelected
void FTreeItem::SetSelected(UBOOL bSelected)
{
    Selected = bSelected;
}

// FTreeItem::Collapse: removes the items below this one from the list.
void FTreeItem::Collapse()
{
    OwnerProperties->SetItemFocus(0);
    INT Index = OwnerProperties->List.FindItem(this);
    INT Count = OwnerProperties->List.GetCount();
    while (++Index < Count) {
        FTreeItem *Item = OwnerProperties->List.GetItem(Index);
        FTreeItem *Above;
        for (Above = Item->Parent; Above && Above != this; Above = Above->Parent)
            ;
        if (!Above)
            break;
        Item->Expanded = 0;
        OwnerProperties->List.DeleteItem(Index--);
        Count--;
    }
    Expanded = 0;
    OwnerProperties->ResizeList();
}

// FTreeItem::ToggleExpansion
void FTreeItem::ToggleExpansion()
{
    if (Expandable) {
        SendMessageX(OwnerProperties->List, WM_SETREDRAW, 0, 0);
        if (Expanded)
            Collapse();
        else
            Expand();
        SendMessageX(OwnerProperties->List, WM_SETREDRAW, 1, 0);
        UpdateWindow(OwnerProperties->List);
    }
    OwnerProperties->SetItemFocus(1);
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
BYTE *FTreeItem::GetReadAddress(FTreeItem *Child, UBOOL bRequireSingle)
{
    return Parent ? Parent->GetReadAddress(Child, bRequireSingle) : 0;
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

// FPropertyItem::Serialize
void FPropertyItem::Serialize(FArchive &Ar)
{
    FTreeItem::Serialize(Ar);
    Ar << (UObject *&)Property << Name;
}

// FCategoryItem::Serialize
void FCategoryItem::Serialize(FArchive &Ar)
{
    FTreeItem::Serialize(Ar);
    Ar << Category << (UObject *&)BaseClass;
}

// FPropertyItemBase::Serialize
void FPropertyItemBase::Serialize(FArchive &Ar)
{
    FTreeItem::Serialize(Ar);
    Ar << (UObject *&)BaseClass;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);

void Driver_AddButton(FTreeItem *Item, const TCHAR *Text)
{
    Escape(&GMalloc);
    Item->FTreeItem::AddButton(Text, FDelegate(Item, 0));
}

// Scaffolding for the link, not part of the unit.
void Driver_17290(FTreeItem **Items, INT *Depths)
{
    for (INT i = 0; i < 8; i++)
        Depths[i] = Items[i]->GetDepth();
    Depths[8] = Items[8]->GetDepth();
    Depths[9] = Items[9]->GetDepth();
}

// Never units of their own here; noinline stands for the callers this link does not have.

// The link reads the functions below as context. Other sources record them.

// WControl::WControl
__declspec(noinline) WControl::WControl(WWindow *InOwnerWindow, INT InId, WNDPROC InSuperProc)
    : WWindow(FName(NAME_None), InOwnerWindow), WindowDefWndProc(InSuperProc)
{
    ControlId = InId ? InId : InOwnerWindow->NextControlId++;
    OwnerWindow->Controls.AddItem(this);
}

// WButton::WButton
__declspec(noinline) WButton::WButton(WWindow *InOwner, INT InId, FDelegate InClicked,
    WNDPROC InSuperProc)
    : WControl(InOwner, InId, InSuperProc ? InSuperProc : SuperProc), ClickDelegate(InClicked),
      bDown(0)
{
}

// WCoolButton::WCoolButton
__declspec(noinline) WCoolButton::WCoolButton(WWindow *InOwner, INT InId, FDelegate InClicked,
    DWORD InFrameFlags)
    : WButton(InOwner, InId, InClicked), unk_94(0), FrameFlags(InFrameFlags)
{
}
