// objects_item.cpp -- the line that heads the properties of the chosen objects
//
// The names of the functions are those of Versus. FObjectsItem, FPropertyItem and FCategoryItem are allocation tags of
// the executable.
#include "tree_item.h"
#include "window_resources.h"
#include "../core/app_text.h"
#include "../core/array_archive.h"
#include "../core/notify_hook.h"
#include "../object/field_iterator.h"

// FObjectsItem::GetReadAddress: where the child's value lies in the first object, or 0 when the
// objects do not all hold the same value. With bOnlyThat it is the value in the object of that index.
BYTE *FObjectsItem::GetReadAddress(FTreeItem *InChild, INT Index, bool bOnlyThat)
{
    FPropertyItem *Child = static_cast<FPropertyItem *>(InChild);
    if (!Objects.Num() || Index >= Objects.Num())
        return 0;
    if (bOnlyThat)
        return Child->GetBase((BYTE *)Objects(Index));
    if (Cast<UArrayProperty>(Child->Property->GetOuter())) {
        INT Num0 = ((FArray *)Child->Parent->GetBase((BYTE *)Objects(0)))->Num();
        for (INT i = 1; i < Objects.Num(); i++)
            if (Num0 != ((FArray *)Child->Parent->GetBase((BYTE *)Objects(i)))->Num())
                return 0;
    }
    BYTE *Base = Child->GetBase((BYTE *)Objects(0));
    for (INT i = 1; i < Objects.Num(); i++)
        if (!Child->Property->Identical(Base, Child->GetBase((BYTE *)Objects(i))))
            return 0;
    return Base;
}

// FObjectsItem::NotifyChange
void FObjectsItem::NotifyChange()
{
    for (INT i = 0; i < Objects.Num(); i++)
        Objects(i)->PostEditChange();
    if (NotifyParent)
        Parent->NotifyChange();
}

// FObjectsItem::SetProperty: gives every object the value.
void FObjectsItem::SetProperty(FTreeItem *InChild, const TCHAR *Value)
{
    FPropertyItem *Child = static_cast<FPropertyItem *>(InChild);
    if (OwnerProperties->NotifyHook)
        OwnerProperties->NotifyHook->NotifyPreChange(OwnerProperties);
    for (INT i = 0; i < Objects.Num(); i++) {
        Child->Property->ImportText(Value, Child->GetBase((BYTE *)Objects(i)), 1);
        Objects(i)->PostEditChange();
        Objects(i)->PostPropEditChange(Child->Property->GetFName());
    }
    if (OwnerProperties->NotifyHook)
        OwnerProperties->NotifyHook->NotifyPostChange(OwnerProperties);
    if (NotifyParent)
        Parent->NotifyChange();
}

// FObjectsItem::GetCaption: a given caption, or one made from the class of the objects.
FString FObjectsItem::GetCaption()
{
    if (Caption.Len())
        return Caption;
    else if (!BaseClass)
        return FString(LocalizeGeneral("PropNone", GPackage, 0));
    else if (Objects.Num() == 1)
        return FString::Printf(LocalizeGeneral("PropSingle", GPackage, 0), BaseClass->GetName());
    else
        return FString::Printf(LocalizeGeneral("PropMulti", GPackage, 0), BaseClass->GetName(), Objects.Num());
}

// FObjectsItem::SetObjects: shows other objects, and the properties of the class they share.
void FObjectsItem::SetObjects(UObject **InObjects, INT Count, UBOOL bRedChildren)
{
    RedChildren = bRedChildren;
    OwnerProperties->SetItemFocus(0);
    Objects.Empty();
    BaseClass = 0;
    for (INT i = 0; i < Count; i++) {
        if (InObjects[i]) {
            if (!BaseClass)
                BaseClass = InObjects[i]->GetClass();
            while (!InObjects[i]->GetClass()->IsChildOf(BaseClass))
                BaseClass = BaseClass->GetSuperClass();
            Objects(Objects.Add()) = InObjects[i];
        }
    }
    OwnerProperties->SetText(*GetCaption());
    if (Expanded || this == OwnerProperties->GetRoot())
        OwnerProperties->ForceRefresh();
}

// FObjectsItem::Serialize
void FObjectsItem::Serialize(FArchive &Ar)
{
    FPropertyItemBase::Serialize(Ar);
    Ar << Objects;
}
