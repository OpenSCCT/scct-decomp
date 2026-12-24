// category_item.cpp -- the line that heads the properties of one category
//
// The names of the functions are those of Versus. FCategoryItem is also an allocation tag of the executable.
#include "tree_item.h"
#include "window_resources.h"
#include "../object/field_iterator.h"

INT Compare(FTreeItem *A, FTreeItem *B);
#include "../core/quick_sort.h"

// FCategoryItem::GetCaption
FString FCategoryItem::GetCaption()
{
    return FString(*Category);
}

// FCategoryItem::Expand: a line for each property of the category, and below a category of the
// objects one for each of its sub-categories.
void FCategoryItem::Expand()
{
    for (TFieldIterator<UProperty> It(BaseClass); It; ++It)
        if (It->Category == Category && (GetDepth() ? 1 : It->unk_40 == NAME_None) && AcceptFlags(It->PropertyFlags))
            Children(Children.Add()) = new(L"FPropertyItem") FPropertyItem(OwnerProperties, this, *It, It->GetFName(),
                It->Offset, -1, 666);
    for (TFieldIterator<UProperty> It(BaseClass); It; ++It)
        if (GetDepth() == 1 && It->unk_40 == Category && AcceptFlags(It->PropertyFlags))
            Children(Children.Add()) = new(L"FPropertyItem") FPropertyItem(OwnerProperties, this, *It, It->GetFName(),
                It->Offset, -1, 666);

    TArray<FName> SubCategories;
    for (TFieldIterator<UProperty> It(BaseClass); It; ++It)
        if (It->Category == Category && It->unk_40 != NAME_None
            && BaseClass->HideCategories.FindItemIndex(It->unk_40) == -1)
            SubCategories.AddUniqueItem(It->unk_40);
    if (SubCategories.Num()) {
        Sorted = 0;
        Sort(&Children(0), Children.Num());
        for (INT i = 0; i < SubCategories.Num(); i++)
            Children(Children.Add()) = new(L"FCategoryItem") FCategoryItem(OwnerProperties, this, BaseClass, SubCategories(i));
        Sort(&Children(Children.Num() - SubCategories.Num()), SubCategories.Num());
    }
    FTreeItem::Expand();
}
