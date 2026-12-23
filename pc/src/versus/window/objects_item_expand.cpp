// objects_item_expand.cpp -- the lines below the item that heads a set of objects
#include "property_items.h"

// operator new
inline void *operator new(unsigned int Size, const TCHAR *Tag)
{
    return GMalloc->Malloc(Size, Tag);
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

// Scaffolding for the link, not part of the unit.
void Escape(void *);

void Driver_Expand(FObjectsItem *Item)
{
    Escape(&GMalloc);
    Item->FObjectsItem::Expand();
}
