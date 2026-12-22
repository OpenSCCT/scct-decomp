// versus_config_item.cpp -- the configuration window's item for the defaults of one class
#include "versus_property_items.h"

// FObjectConfigItem::OnItemSetFocus
void FObjectConfigItem::OnItemSetFocus()
{
    FHeaderItem::OnItemSetFocus();
    AddButton(L"Reset To Defaults",
        FDelegate(this, (TDelegate)&FObjectConfigItem::OnResetToDefaults));
}
