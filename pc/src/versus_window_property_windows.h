// versus_window_property_windows.h -- the property windows of the program (Versus)
//
// The includer brings FName, FString, TArray and FVector. The slots are the ones of the retail
// table 0x10c0dbf8.
#ifndef VERSUS_WINDOW_PROPERTY_WINDOWS_H
#define VERSUS_WINDOW_PROPERTY_WINDOWS_H

#include "versus_window_tree_items.h"
#include "versus_core_preferences_info.h"

// The heading above the lines whose parent it is.
class FConfigItem : public FHeaderItem {
public:
    FPreferencesInfo Prefs;

    FConfigItem(const FPreferencesInfo &InPrefs, WPropertiesBase *InOwnerProperties,
        FTreeItem *InParent);
    virtual void Collapse();
    virtual void Expand();
    virtual unsigned __int64 SortIndex();
    virtual FString GetCaption();
};

// The property window for objects.
class WObjectProperties : public WProperties {
public:
    FObjectsItem Root;

    WObjectProperties(FName InPersistentName, DWORD InFlagMask, const TCHAR *InCaption,
        WWindow *InOwnerWindow, UBOOL InByCategory);
    ~WObjectProperties();
    virtual void GetWindowClassName(TCHAR *Result);
    virtual FTreeItem *GetRoot();
};

// The property window for the preferences.
class WConfigProperties : public WProperties {
public:
    FConfigItem Root;

    WConfigProperties(FName InPersistentName, const TCHAR *InTitle);
    ~WConfigProperties();
    virtual void GetWindowClassName(TCHAR *Result);
    virtual FTreeItem *GetRoot();
};

#endif // VERSUS_WINDOW_PROPERTY_WINDOWS_H
