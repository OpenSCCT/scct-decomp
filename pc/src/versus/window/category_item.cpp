// category_item.cpp -- the item that heads the properties of one category
#include "property_items.h"

// operator new
inline void *operator new(unsigned int Size, const TCHAR *Tag)
{
    return GMalloc->Malloc(Size, Tag);
}

// FCategoryItem::GetCaption
FString FCategoryItem::GetCaption()
{
    return FString(*Category);
}

// FCategoryItem::Expand: a line for each property of the category.
void FCategoryItem::Expand()
{
    for (TFieldIterator<UProperty, CLASS_IsAUProperty> It(BaseClass); It; ++It)
        if (It->Category == Category && AcceptFlags(It->PropertyFlags))
            Children.AddItem(new(L"FPropertyItem") FPropertyItem(OwnerProperties, this, *It,
                It->GetFName(), It->Offset, -1, 666));
    FTreeItem::Expand();
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_CategoryItem(FCategoryItem *Item, FString *Text)
{
    Escape(&GMalloc);
    Item->FCategoryItem::Expand();
    *Text = Item->FCategoryItem::GetCaption();
}
