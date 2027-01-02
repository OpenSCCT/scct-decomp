// property_window.h -- the property windows of the program
//
// WObjectProperties, WConfigProperties and FConfigItem are texts of the executable. The other names are those of
// Versus.
#ifndef CAMPAIGN_WINDOW_PROPERTY_WINDOW_H
#define CAMPAIGN_WINDOW_PROPERTY_WINDOW_H

#include "tree_item.h"
#include "../core/preferences_info.h"

// The heading in the preferences above the lines whose parent it is (table 0x110ba5a0).
class FConfigItem : public FHeaderItem {
public:
    FPreferencesInfo Prefs;

    FConfigItem(const FPreferencesInfo &InPrefs, WPropertiesBase *InOwnerProperties, FTreeItem *InParent)
        : FHeaderItem(InOwnerProperties, InParent), Prefs(InPrefs)
    {
    }
    virtual void Collapse();
    virtual void Expand();
    virtual QWORD SortIndex();
    virtual FString GetCaption();
};

// The property window for objects (table 0x110b9820).
class WObjectProperties : public WProperties {
public:
    FObjectsItem Root;

    WObjectProperties(FName InPersistentName, DWORD InFlagMask, const TCHAR *InCaption, WWindow *InOwnerWindow,
        UBOOL InByCategory);
    ~WObjectProperties();
    virtual const TCHAR *GetPackageName();
    virtual void GetWindowClassName(TCHAR *Result);
    virtual FTreeItem *GetRoot();
};

// The property window for the preferences (table 0x110ba648).
class WConfigProperties : public WProperties {
public:
    FConfigItem Root;

    WConfigProperties(FName InPersistentName, const TCHAR *InTitle);
    ~WConfigProperties();
    virtual const TCHAR *GetPackageName();
    virtual void GetWindowClassName(TCHAR *Result);
    virtual FTreeItem *GetRoot();
};

#endif // CAMPAIGN_WINDOW_PROPERTY_WINDOW_H
