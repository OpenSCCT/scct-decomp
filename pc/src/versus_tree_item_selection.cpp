// versus_tree_item_selection.cpp -- selecting a line of a property window

#include "versus_build.h"
#include "unreal_types.h"
#include "versus_property_items.h"

// 0x217380: FTreeItem::SetSelected
void FTreeItem::SetSelected(UBOOL bSelected)
{
    Selected = bSelected;
}
