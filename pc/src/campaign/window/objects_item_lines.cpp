// objects_item_lines.cpp -- the lines below the one that heads the chosen objects
//
// The name of the function is that of Versus. FObjectsItem, FPropertyItem and FCategoryItem are allocation tags of the
// executable. The function stands in the original in a header: the compiler reaches it through the table of the class.
#include "tree_item.h"
#include "window_resources.h"
#include "../core/app_text.h"
#include "../core/memory_allocator.h"
#include "../core/notify_hook.h"
#include "../object/checked_cast.h"
#include "../object/field_iterator.h"

// FObjectsItem::Expand: a line for each property of the class, or one for each category when the window sorts by
// category. The blocks around the first loops end the life of their iterators: in this compiler a variable of a for
// statement lives on in the block around it.
inline void FObjectsItem::Expand()
{
    UBOOL OldSorted = Sorted;
    if (ByCategory) {
        if (BaseClass && (BaseClass->ClassFlags & CLASS_CollapseCategories)) {
            Sorted = 0;
            TArray<FName> Categories;
            {
                for (TFieldIterator<UProperty> It(BaseClass); It; ++It)
                    if (BaseClass->HideCategories.FindItemIndex(It->Category) == -1)
                        Categories.AddUniqueItem(It->Category);
            }
            for (INT i = 0; i < Categories.Num(); i++)
                for (TFieldIterator<UProperty> It(BaseClass); It; ++It)
                    if (It->Category == Categories(i) && AcceptFlags(It->PropertyFlags))
                        Children(Children.Add()) = new(L"FPropertyItem") FPropertyItem(OwnerProperties, this, *It,
                            It->GetFName(), It->Offset, -1, 666);
        } else {
            TArray<FName> Categories;
            {
                for (TFieldIterator<UProperty> It(BaseClass); It; ++It)
                    if (AcceptFlags(It->PropertyFlags) && BaseClass->HideCategories.FindItemIndex(It->Category) == -1)
                        Categories.AddUniqueItem(It->Category);
            }
            for (INT i = 0; i < Categories.Num(); i++)
                Children(Children.Add()) = new(L"FCategoryItem") FCategoryItem(OwnerProperties, this, BaseClass,
                    Categories(i));
        }
    } else {
        for (TFieldIterator<UProperty> It(BaseClass); It; ++It)
            if (AcceptFlags(It->PropertyFlags) && BaseClass->HideCategories.FindItemIndex(It->Category) == -1
                && It->GetOwnerClass() != UObject::StaticClass())
                Children(Children.Add()) = new(L"FPropertyItem") FPropertyItem(OwnerProperties, this, *It, It->GetFName(),
                    It->Offset, -1, 666);
    }
    FTreeItem::Expand();
    Sorted = OldSorted;
}

// Scaffolding: another function of the original file uses the storage of such an array before Expand does. That
// decides whether the compiler expands the destructor of the array there.
void UseNameStorage(void (*Use)(TArrayStorage<FName> &))
{
    TArrayStorage<FName> Names;
    Use(Names);
}

// Scaffolding: a caller of the constructor, which brings the table of the class into the file.
FTreeItem *NewObjectsItem(WPropertiesBase *OwnerProperties, FTreeItem *Parent)
{
    return new FObjectsItem(OwnerProperties, Parent, 0, L"", 0, 0);
}
