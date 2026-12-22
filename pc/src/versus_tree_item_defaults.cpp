// versus_tree_item_defaults.cpp -- what a line of a property window leaves to its parent
#include "versus_property_items.h"

// 0x217280: FTreeItem::OnItemLeftMouseDown: a click opens or closes a line with children.
void FTreeItem::OnItemLeftMouseDown(FPoint Point)
{
    if (Expandable)
        ToggleExpansion();
}

// 0x2178e0: FTreeItem::GetContents
BYTE *FTreeItem::GetContents(BYTE *Base)
{
    return GetBase(Base);
}

// 0x217910: FTreeItem::NotifyChange
void FTreeItem::NotifyChange()
{
    if (Parent)
        Parent->NotifyChange();
}

// 0x217920: FTreeItem::SetProperty
void FTreeItem::SetProperty(FTreeItem *Child, const TCHAR *Value)
{
    if (Parent)
        Parent->SetProperty(Child, Value);
}
