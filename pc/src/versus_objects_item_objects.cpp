// versus_objects_item_objects.cpp -- the objects a property window shows and what is typed for them
#include "versus_property_items.h"

// FObjectsItem::SetProperty: gives every object the value; a number may be an equation.
void FObjectsItem::SetProperty(FTreeItem *InChild, const TCHAR *Value)
{
    FPropertyItem *Child = static_cast<FPropertyItem *>(InChild);
    if (OwnerProperties->NotifyHook)
        OwnerProperties->NotifyHook->NotifyPreChange(OwnerProperties);
    for (INT i = 0; i < Objects.Num(); i++) {
        if (Cast<UFloatProperty>(Child->Property) || Cast<UIntProperty>(Child->Property)
            || (Cast<UByteProperty>(Child->Property)
                && !Cast<UByteProperty>(Child->Property)->Enum)) {
            FString Equation = Child->Equation = Value;
            FLOAT Result;
            if (Eval(Equation, &Result)) {
                Child->Property->ImportText(*FString::Printf(L"%f", Result),
                    Child->GetBase((BYTE *)Objects(i)), 1);
            } else {
                Child->Equation = Value;
                Child->Property->ImportText(Value, Child->GetBase((BYTE *)Objects(i)), 1);
            }
        } else {
            Child->Property->ImportText(Value, Child->GetBase((BYTE *)Objects(i)), 1);
        }
        Objects(i)->PostEditChange();
    }
    if (OwnerProperties->NotifyHook)
        OwnerProperties->NotifyHook->NotifyPostChange(OwnerProperties);
    if (NotifyParent)
        Parent->NotifyChange();
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_ObjectsItemSet(FObjectsItem *Item, FTreeItem *Child, const TCHAR *Value)
{
    Escape(&GMalloc);
    Item->FObjectsItem::SetProperty(Child, Value);
}
