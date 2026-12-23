// versus_objects_item_expand.cpp -- the lines below the item that heads a set of objects
#include "versus_property_items.h"

inline void *operator new(unsigned int Size, const TCHAR *Tag)
{
    return GMalloc->Malloc(Size, Tag);
}

// FAKEMATCH: the original is a plain TArray<FName>. The link calls the destructor of the first of
// two such arrays and expands the other; here a class whose destructor stays outside the file
// stands for the first.
class FCategoryNames : public TArray<FName> {
public:
    ~FCategoryNames();
};

// The core pools its literals and the window code does not, so the pooled ones are named here.
extern const TCHAR FArrayAddTag[];
extern const TCHAR FArrayTag[];

// FAKEMATCH: the original is TArray::AddItem. The link expands FArray::Add here and calls it in
// the last loop of Expand; this inline stands for the expanded copies.
inline void AddChild(TArray<FTreeItem *> &A, FTreeItem *Item)
{
    INT Index = A.ArrayNum;
    if ((A.ArrayNum += 1) > A.ArrayMax) {
        A.ArrayMax = A.ArrayNum + 3 * A.ArrayNum / 8 + 32;
        if (!A.Data)
            A.Data = GMalloc->Malloc(A.ArrayMax * sizeof(FTreeItem *), FArrayAddTag);
        else
            A.Data = GMalloc->Realloc(A.Data, A.ArrayMax * sizeof(FTreeItem *), FArrayTag);
    }
    A(Index) = Item;
}

// FObjectsItem::Expand: the properties of the class, below one item for each category when the
// window sorts by category.
void FObjectsItem::Expand()
{
    UBOOL OldSorted = Sorted;
    if (ByCategory) {
        if (BaseClass && (BaseClass->ClassFlags & CLASS_CollapseCategories)) {
            Sorted = 0;
            FCategoryNames Categories;
            for (TFieldIterator<UProperty, CLASS_IsAUProperty> It(BaseClass); It; ++It)
                if (BaseClass->HideCategories.FindItemIndex(It->Category) == -1)
                    Categories.AddUniqueItem(It->Category);
            for (INT i = 0; i < Categories.Num(); i++)
                for (TFieldIterator<UProperty, CLASS_IsAUProperty> It(BaseClass); It; ++It)
                    if (It->Category == Categories(i) && AcceptFlags(It->PropertyFlags))
                        AddChild(Children, new(L"FPropertyItem") FPropertyItem(OwnerProperties,
                            this, *It, It->GetFName(), It->Offset, -1, 666));
        } else {
            TArray<FName> Categories;
            for (TFieldIterator<UProperty, CLASS_IsAUProperty> It(BaseClass); It; ++It)
                if (AcceptFlags(It->PropertyFlags)
                    && BaseClass->HideCategories.FindItemIndex(It->Category) == -1)
                    Categories.AddUniqueItem(It->Category);
            for (INT i = 0; i < Categories.Num(); i++)
                AddChild(Children, new(L"FCategoryItem") FCategoryItem(OwnerProperties, this,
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
