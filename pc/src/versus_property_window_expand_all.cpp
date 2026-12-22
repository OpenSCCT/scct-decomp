// versus_property_window_expand_all.cpp -- opening every line of a property window
#include "versus_property_items.h"

// WPropertiesBase::ExpandAll
void WPropertiesBase::ExpandAll()
{
    for (INT i = 0; i < List.GetCount(); i++) {
        FTreeItem *Item = List.GetItem(i);
        if (Item->Expandable && !Item->Expanded)
            Item->Expand();
    }
}
