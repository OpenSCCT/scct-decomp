// versus_config_group_item.h -- a heading of the configuration window and the record it shows
#ifndef VERSUS_CONFIG_GROUP_ITEM_H
#define VERSUS_CONFIG_GROUP_ITEM_H

#include "versus_property_items.h"

// FAKEMATCH: the original is FString. The link calls its destructor for the members below and
// expands it for a temporary; this class stands for the strings whose destructor is called.
class FCalledString : public FString {
public:
    FCalledString(const FString &Other) : FString(Other) {}
    ~FCalledString();
};

// One line the configuration files register for the preferences window.
struct FPreferencesInfo {
    FCalledString Caption;
    FCalledString ParentCaption;
    FCalledString Class;
    FName Category;
    UBOOL Immediate;

    FPreferencesInfo(const FPreferencesInfo &Other);
};

// The heading above the lines whose parent it is.
class FConfigItem : public FHeaderItem {
public:
    FPreferencesInfo Prefs;

    FConfigItem(const FPreferencesInfo &InPrefs, WPropertiesBase *InOwnerProperties,
        FTreeItem *InParent);
    virtual void Expand();
};

void GetPreferences(TArray<FPreferencesInfo> &Results, const TCHAR *Category, UBOOL bForceRefresh);

#endif
