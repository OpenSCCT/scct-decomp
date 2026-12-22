// versus_property_item_arrays.cpp -- the buttons that change the length of an array property
#include "versus_property_items.h"
#include "versus_app_memzero.h"

// FPropertyItem::OnArrayAdd: adds an element, opens its line and moves the focus to it.
void FPropertyItem::OnArrayAdd()
{
    FArray *Array = (FArray *)GetReadAddress(this, 1);
    if (Array) {
        UArrayProperty *ArrayProperty = (UArrayProperty *)Property;
        Collapse();
        Array->AddZeroed(ArrayProperty->Inner->ElementSize, 1);
        Expand();
        NotifyChange();
        OwnerProperties->List.SetCurrent(OwnerProperties->List.FindItem(this) + Array->ArrayNum, 1);
        if (Children.Num()) {
            FTreeItem *Element = Children(Children.Num() - 1);
            if (Element->Expandable)
                Element->Expand();
        }
        OwnerProperties->SetItemFocus(1);
    }
}

// FPropertyItem::OnArrayInsert: puts an empty element before this one.
void FPropertyItem::OnArrayInsert()
{
    FArray *Array = (FArray *)GetReadAddress(Parent, 1);
    if (Array) {
        Array->Insert(ArrayIndex, 1, Property->GetSize());
        appMemzero((BYTE *)Array->Data + ArrayIndex * Property->GetSize(), Property->GetSize());
        FTreeItem *ArrayItem = Parent;
        ArrayItem->Collapse();
        ArrayItem->Expand();
        ArrayItem->NotifyChange();
    }
}

// FPropertyItem::OnArrayDelete: takes this element out.
void FPropertyItem::OnArrayDelete()
{
    FArray *Array = (FArray *)GetReadAddress(Parent, 1);
    if (Array) {
        UProperty *ElementProperty = Property;
        FTreeItem *ArrayItem = Parent;
        INT Index = ArrayIndex;
        ArrayItem->Collapse();
        Array->Remove(Index, 1, ElementProperty->GetSize());
        ArrayItem->Expand();
        ArrayItem->NotifyChange();
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_ItemArrays(TDelegate *Actions)
{
    Actions[0] = (TDelegate)&FPropertyItem::OnArrayAdd;
    Actions[1] = (TDelegate)&FPropertyItem::OnArrayInsert;
    Actions[2] = (TDelegate)&FPropertyItem::OnArrayDelete;
}
