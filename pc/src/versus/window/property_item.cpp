// property_item.cpp -- how property lines sort, and the calls they hand on
//
// The high half of a sort index is the kind of the line, the low half its place within the kind.
#include "property_item_order.h"

// FTreeItem::GetStates: a line has the states of the line it hangs from.
void FTreeItem::GetStates(TArray<FName> &Names)
{
    if (Parent)
        Parent->GetStates(Names);
}

// FTreeItem::GetParentObject
UObject *FTreeItem::GetParentObject()
{
    return Parent->GetParentObject();
}

// FPropertyItem::SortIndex: by the name index of the property.
QWORD FPropertyItem::SortIndex()
{
    return (QWORD)Name.Index + ((QWORD)1 << 32);
}

// FPropertyItem::OnItemDoubleClick
void FPropertyItem::OnItemDoubleClick()
{
    Advance();
}

// FPropertyItem::OnComboSelectionEndCancel: shows the property's value again.
void FPropertyItem::OnComboSelectionEndCancel()
{
    SendToControl();
}

// FPropertyItem::OnComboSelectionEndOk: takes the choice, shows it and draws the line again.
void FPropertyItem::OnComboSelectionEndOk()
{
    ComboChanged = 1;
    ReceiveFromControl();
    SendToControl();
    Redraw();
}

// FCategoryItem::SortIndex: by the category's name index.
QWORD FCategoryItem::SortIndex()
{
    return (QWORD)Category.Index + ((QWORD)2 << 32);
}

// FNewObjectItem::SortIndex
QWORD FNewObjectItem::SortIndex()
{
    return (QWORD)this + ((QWORD)4 << 32);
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

// WProperties::GetDividerWidth
INT WProperties::GetDividerWidth()
{
    return DividerWidth;
}

// FPropertyItemBase::SortIndex: by the class.
QWORD FPropertyItemBase::SortIndex()
{
    return (QWORD)BaseClass + 4;
}

// FObjectsItem::GetParentObject
UObject *FObjectsItem::GetParentObject()
{
    return Objects(0);
}

// WObjectProperties::GetRoot
FTreeItem *WObjectProperties::GetRoot()
{
    return &Root;
}

// FConfigItem::SortIndex
QWORD FConfigItem::SortIndex()
{
    return (QWORD)this + ((QWORD)3 << 32);
}
