// config_item_on_item_set_focus.cpp -- the configuration window's item for the defaults of one
// class
#include "property_items.h"

// FObjectConfigItem::OnItemSetFocus
void FObjectConfigItem::OnItemSetFocus()
{
    FHeaderItem::OnItemSetFocus();
    AddButton(L"Reset To Defaults",
        FDelegate(this, (TDelegate)&FObjectConfigItem::OnResetToDefaults));
}
