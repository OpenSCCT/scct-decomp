// versus_tree_item_add_button.cpp -- a button on a line of a property window
#include "versus_property_items.h"

#define SW_SHOWNOACTIVATE 4
#define CBFF_ShowOver 1
#define CBFF_NoCenter 4

extern "C" __declspec(dllimport) INT __stdcall GetTextExtentPoint32A(HDC DC, const ANSICHAR *Text,
    INT Count, SIZE *Size);
#define GetTextExtentPoint32X(DC, Text, Count, Size) \
    TCHAR_CALL_OS(GetTextExtentPoint32W(DC, Text, Count, Size), \
        GetTextExtentPoint32A(DC, TCHAR_TO_ANSI(Text), Count, Size))

extern const TCHAR NewTag[];         // L"new", the tag of every allocation here

inline void *operator new(unsigned int Size, const TCHAR *Tag)
{
    return GMalloc->Malloc(Size, Tag);
}
void operator delete(void *Object);
inline void operator delete(void *Object, const TCHAR *Tag)
{
    operator delete(Object);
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
    WCoolButton *Button = new(NewTag) WCoolButton(&OwnerProperties->List, 0, Action,
        CBFF_ShowOver | CBFF_NoCenter);
    Buttons.AddItem(Button);
    Button->OpenWindow(1, Rect.Max.X - Width, Rect.Min.Y, Width, Rect.Height(), Text);
    ShowWindow(*Button, SW_SHOWNOACTIVATE);
    ButtonWidth += Width;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_AddButton(FTreeItem *Item, const TCHAR *Text)
{
    Escape(&GMalloc);
    Item->FTreeItem::AddButton(Text, FDelegate(Item, 0));
}
