// tree_item_selection.cpp -- selecting a line of a property window

#include "../build.h"
#include "../../unreal_types.h"
#include "property_items.h"

// 0x217380: FTreeItem::SetSelected
void FTreeItem::SetSelected(UBOOL bSelected)
{
    Selected = bSelected;
}
