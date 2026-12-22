// versus_objects_item_caption.cpp -- the objects a property window shows and what it calls them
#include "versus_property_items.h"

// FObjectsItem::AcceptFlags
UBOOL FObjectsItem::AcceptFlags(DWORD Flags)
{
    return (Flags & FlagMask) == FlagMask;
}

// FObjectsItem::GetCaption: a given caption, or one made from the class of the objects.
FString FObjectsItem::GetCaption()
{
    if (Caption.Len())
        return Caption;
    else if (!BaseClass)
        return FString(L"Nothing Selected");
    else if (Objects.Num() == 1)
        return FString::Printf(L"%s Properties", BaseClass->GetName());
    else
        return FString::Printf(L"%s Properties (%i selected)", BaseClass->GetName(),
            Objects.Num());
}

// FObjectsItem::SetObjects: shows other objects, and the properties of the class they share.
void FObjectsItem::SetObjects(UObject **InObjects, INT Count)
{
    OwnerProperties->SetItemFocus(0);
    Objects.Empty();
    BaseClass = 0;
    for (INT i = 0; i < Count; i++) {
        if (InObjects[i]) {
            if (!BaseClass)
                BaseClass = InObjects[i]->GetClass();
            while (!InObjects[i]->IsA(BaseClass))
                BaseClass = BaseClass->GetSuperClass();
            Objects.AddItem(InObjects[i]);
        }
    }
    OwnerProperties->SetText(*GetCaption());
    if (Expanded || this == OwnerProperties->GetRoot())
        OwnerProperties->ForceRefresh();
}

// FObjectConfigItem::GetCaption
FString FObjectConfigItem::GetCaption()
{
    return Caption;
}

// FObjectConfigItem::GetReadAddress: the value in the class's defaults.
BYTE *FObjectConfigItem::GetReadAddress(FTreeItem *Child, UBOOL bRequireSingle)
{
    return Child->GetBase(&Class->Defaults(0));
}

// FObjectConfigItem::Serialize
void FObjectConfigItem::Serialize(FArchive &Ar)
{
    FPropertyItemBase::Serialize(Ar);
    Ar << Category << (UObject *&)Class;
}
