// versus_config_group_item.h -- a heading of the configuration window and the record it shows
#ifndef VERSUS_CONFIG_GROUP_ITEM_H
#define VERSUS_CONFIG_GROUP_ITEM_H

#include "versus_property_items.h"
#include "versus_window_property_windows.h"

void GetPreferences(TArray<FPreferencesInfo> &Results, const TCHAR *Category, UBOOL bForceRefresh);

#endif
