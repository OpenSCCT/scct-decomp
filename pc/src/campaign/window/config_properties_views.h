// config_properties_views.h -- the window for the preferences as its constructor makes it
//
// Retail calls the constructor of FHeaderItem here, which property_making_views.h puts in line.
#ifndef CAMPAIGN_WINDOW_CONFIG_PROPERTIES_VIEWS_H
#define CAMPAIGN_WINDOW_CONFIG_PROPERTIES_VIEWS_H

#include "property_making_views.h"

// VIEW: part of FPreferencesInfo, to be joined with core/preferences_info.h. The constructors are functions of their
// own here.
struct FPreferencesInfo {
    FString Caption;
    FString ParentCaption;
    FString Class;
    FName Category;
    UBOOL Immediate;

    FPreferencesInfo();                             // 0x1b520
    FPreferencesInfo(const FPreferencesInfo &);     // 0x1b5d0
    // FAKEMATCH: the destructor that the compiler makes by itself
    __forceinline ~FPreferencesInfo() {}
};

// VIEW: FHeaderItem with its constructor as a function of its own, to be joined with tree_item.h
class FHeaderLine : public FTreeItem {
public:
    // 0x1ad10. The original sees the body and knows that it throws nothing. Here throw() says so.
    FHeaderLine(WPropertiesBase *InOwnerProperties, FTreeItem *InParent, UBOOL InExpandable = 1) throw();
    virtual ~FHeaderLine();
};

// VIEW: part of FConfigItem, to be joined with property_window.h
class FConfigItem : public FHeaderLine {
public:
    FPreferencesInfo Prefs;             // 0x40

    // FAKEMATCH: an inline constructor without force
    __forceinline FConfigItem(const FPreferencesInfo &InPrefs, WPropertiesBase *InOwnerProperties,
                              FTreeItem *InParent)
        : FHeaderLine(InOwnerProperties, InParent), Prefs(InPrefs)
    {
    }
    virtual ~FConfigItem();
};

// VIEW: part of WConfigProperties, to be joined with property_window.h
class WConfigProperties : public WProperties {
public:
    FConfigItem Root;                   // 0xf4

    WConfigProperties(FName InPersistentName, const TCHAR *InTitle);        // 0x1b400
    virtual ~WConfigProperties();
};

#endif // CAMPAIGN_WINDOW_CONFIG_PROPERTIES_VIEWS_H
