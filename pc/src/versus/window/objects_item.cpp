// objects_item.cpp -- the objects a property window shows and what it calls them
#include "property_items.h"

// operator new
inline void *operator new(unsigned int Size, const TCHAR *Tag)
{
    return GMalloc->Malloc(Size, Tag);
}

// FObjectsItem::AcceptFlags
UBOOL FObjectsItem::AcceptFlags(DWORD Flags)
{
    return (Flags & FlagMask) == FlagMask;
}

// FObjectConfigItem::GetCaption
FString FObjectConfigItem::GetCaption()
{
    return Caption;
}

// FObjectsItem::NotifyChange
void FObjectsItem::NotifyChange()
{
    for (INT i = 0; i < Objects.Num(); i++)
        Objects(i)->PostEditChange();
    if (NotifyParent)
        Parent->NotifyChange();
}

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

// FObjectsItem::Expand: the properties of the class, below one item for each category when the
// window sorts by category.
void FObjectsItem::Expand()
{
    UBOOL OldSorted = Sorted;
    if (ByCategory) {
        if (BaseClass && (BaseClass->ClassFlags & CLASS_CollapseCategories)) {
            Sorted = 0;
            TArray<FName> Categories;
            for (TFieldIterator<UProperty, CLASS_IsAUProperty> It(BaseClass); It; ++It)
                if (BaseClass->HideCategories.FindItemIndex(It->Category) == -1)
                    Categories.AddUniqueItem(It->Category);
            for (INT i = 0; i < Categories.Num(); i++)
                for (TFieldIterator<UProperty, CLASS_IsAUProperty> It(BaseClass); It; ++It)
                    if (It->Category == Categories(i) && AcceptFlags(It->PropertyFlags))
                        Children.AddItem(new(L"FPropertyItem") FPropertyItem(OwnerProperties,
                            this, *It, It->GetFName(), It->Offset, -1, 666));
        } else {
            TArray<FName> Categories;
            for (TFieldIterator<UProperty, CLASS_IsAUProperty> It(BaseClass); It; ++It)
                if (AcceptFlags(It->PropertyFlags)
                    && BaseClass->HideCategories.FindItemIndex(It->Category) == -1)
                    Categories.AddUniqueItem(It->Category);
            for (INT i = 0; i < Categories.Num(); i++)
                Children.AddItem(new(L"FCategoryItem") FCategoryItem(OwnerProperties, this,
                    BaseClass, Categories(i)));
        }
    } else {
        for (TFieldIterator<UProperty, CLASS_IsAUProperty> It(BaseClass); It; ++It)
            if (AcceptFlags(It->PropertyFlags)
                && BaseClass->HideCategories.FindItemIndex(It->Category) == -1
                && It->GetOwnerClass() != UObject::StaticClass())
                Children(Children.Add()) = new(L"FPropertyItem") FPropertyItem(OwnerProperties,
                    this, *It, It->GetFName(), It->Offset, -1, 666);
    }
    FTreeItem::Expand();
    Sorted = OldSorted;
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

// Scaffolding for the link, not part of the unit.
void Escape(void *);

void Driver_Expand(FObjectsItem *Item)
{
    Escape(&GMalloc);
    Item->FObjectsItem::Expand();
}

void Driver_ObjectsItemSet(FObjectsItem *Item, FTreeItem *Child, const TCHAR *Value)
{
    Escape(&GMalloc);
    Item->FObjectsItem::SetProperty(Child, Value);
}
