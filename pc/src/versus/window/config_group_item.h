// config_group_item.h -- a heading of the configuration window and the record it shows
#ifndef VERSUS_WINDOW_CONFIG_GROUP_ITEM_H
#define VERSUS_WINDOW_CONFIG_GROUP_ITEM_H

#include "property_items.h"
#include "property_window.h"

void GetPreferences(TArray<FPreferencesInfo> &Results, const TCHAR *Category, UBOOL bForceRefresh);

#endif
