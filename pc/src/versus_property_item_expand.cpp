// versus_property_item_expand.cpp -- the lines below a property
#include "versus_property_items.h"

#define CPF_Edit 1

inline void *operator new(unsigned int Size, const TCHAR *Tag)
{
    return GMalloc->Malloc(Size, Tag);
}

// FPropertyItem::Expand: a line for each element of an array, for each member of a structure, or
// for the object the property points to.
void FPropertyItem::Expand()
{
    if (Property->ArrayDim > 1 && ArrayIndex == -1) {
        Sorted = 0;
        for (INT i = 0; i < Property->ArrayDim; i++)
            Children.AddItem(new(L"FPropertyItem") FPropertyItem(OwnerProperties, this, Property,
                Name, i * Property->ElementSize, i, 666));
    } else if (UArrayProperty *ArrayProperty = Cast<UArrayProperty>(Property)) {
        Sorted = 0;
        FArray *Array = (FArray *)GetReadAddress(this, 0);
        if (Array)
            for (INT i = 0; i < Array->ArrayNum; i++)
                Children.AddItem(new(L"FPropertyItem") FPropertyItem(OwnerProperties, this,
                    ArrayProperty->Inner, Name, i * ArrayProperty->Inner->ElementSize, i, 666));
    } else if (UStructProperty *StructProperty = Cast<UStructProperty>(Property)) {
        for (TFieldIterator<UProperty, CLASS_IsAUProperty> It(StructProperty->Struct); It; ++It)
            if (AcceptFlags(It->PropertyFlags))
                Children.AddItem(new(L"FPropertyItem") FPropertyItem(OwnerProperties, this, *It,
                    It->GetFName(), It->Offset, -1, 666));
    } else if (UObjectProperty *ObjectProperty = Cast<UObjectProperty>(Property)) {
        UObject *Object = *(UObject **)GetReadAddress(this, 0);
        if (Object) {
            // FAKEMATCH: the flag mask is a number. The constructor's unit, 0x5f20, declares the
            // parameter as a pointer, and the call must name that function.
            FObjectsItem *Item = new(L"FObjectsItem") FObjectsItem(OwnerProperties, this,
                Object->GetFullName(), (UStruct *)CPF_Edit, 1, EditInlineNotify);
            Item->SetObjects(&Object, 1);
            Children.AddItem(Item);
        } else {
            Children.AddItem(new(L"FNewObjectItem") FNewObjectItem(OwnerProperties, this,
                ObjectProperty));
        }
    }
    FTreeItem::Expand();
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_PropertyExpand(FPropertyItem *Item)
{
    Escape(&GMalloc);
    Item->FPropertyItem::Expand();
}
