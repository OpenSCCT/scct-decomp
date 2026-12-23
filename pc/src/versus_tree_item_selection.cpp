// versus_tree_item_selection.cpp -- selecting a line of a property window
//
// The layout is that of versus_property_items.h, whose FTreeItem does not declare the function.

#include "versus_build.h"
#include "unreal_types.h"

class FTreeItemBase {
public:
    virtual void SetSelected(UBOOL bSelected);
};

class FControlSnoop {
public:
    virtual void SnoopChar(class WWindow *Window, INT Char);
};

class FTreeItem : public FTreeItemBase, public FControlSnoop {
public:
    virtual void SetSelected(UBOOL bSelected);

    class WPropertiesBase *OwnerProperties;     // 0x08
    FTreeItem *Parent;                          // 0x0c
    UBOOL Expandable;                           // 0x10
    UBOOL Expanded;                             // 0x14
    UBOOL Sorted;                               // 0x18
    UBOOL Selected;                             // 0x1c
};

// 0x217380: FTreeItem::SetSelected
void FTreeItem::SetSelected(UBOOL bSelected)
{
    Selected = bSelected;
}
