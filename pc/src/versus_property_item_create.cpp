// versus_property_item_create.cpp -- how the property windows' items begin
#include "versus_property_items.h"

// FPropertyItem::FPropertyItem: the property's flags say which buttons the line offers.
FPropertyItem::FPropertyItem(WPropertiesBase *InOwnerProperties, FTreeItem *InParent,
    UProperty *InProperty, FName InName, INT InOffset, INT InArrayIndex, INT InUnused)
    : FTreeItem(InOwnerProperties, InParent), Property(InProperty), _Offset(InOffset),
      ArrayIndex(InArrayIndex), EditControl(0), TrackControl(0), ComboControl(0),
      HolderControl(0), ComboChanged(0), Name(InName)
{
    EdFindable = (InProperty->PropertyFlags & CPF_EdFindable) && InProperty->IsA(
        UObjectProperty::StaticClass()) && GetParentReadAddress();
    EditInline = (InProperty->PropertyFlags & CPF_EditInline) && InProperty->IsA(
        UObjectProperty::StaticClass()) && GetParentReadAddress();
    EditInlineUse = (InProperty->PropertyFlags & CPF_EditInlineUse) && InProperty->IsA(
        UObjectProperty::StaticClass()) && GetParentReadAddress();
    EditInlineNotify = (InProperty->PropertyFlags & CPF_EditInlineNotify) && InProperty->IsA(
        UObjectProperty::StaticClass());
    SingleSelect = GetParentReadAddress(1) != 0;
    if (InProperty->IsA(UStructProperty::StaticClass())
        || (InProperty->IsA(UArrayProperty::StaticClass()) && GetParentReadAddress())
        || EditInline || (InProperty->ArrayDim > 1 && InArrayIndex == -1))
        Expandable = 1;
}

// Scaffolding for the link, not part of the unit.
inline void *operator new(unsigned int, void *Mem) { return Mem; }
void Driver_1eef0(void **Mem, WPropertiesBase *Owner, FTreeItem **Items, UProperty **Properties,
    FName *Names, INT *Values)
{
    new (Mem[0]) FPropertyItem(Owner, Items[0], Properties[0], Names[0], Values[0], -1, 666);
    new (Mem[1]) FPropertyItem(Owner, Items[1], Properties[1], Names[1], Values[1], Values[4],
        666);
}
