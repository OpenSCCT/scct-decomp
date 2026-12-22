// versus_window_properties.h -- the Window package's property windows and their tree items
//
// The layouts are the ones the constructors show. The classes are named from their role; members
// nothing identifies keep their offsets.
#ifndef VERSUS_WINDOW_PROPERTIES_H
#define VERSUS_WINDOW_PROPERTIES_H

#define WINDOW_PROPERTIES
#include "versus_window_controls.h"

class UStruct;
class UObject;
class FTreeItem;

// Receives the input of the control it is attached to.
class FControlSnoop
{
public:
    virtual void SnoopSlot0();
    virtual void SnoopSlot1();
    virtual void SnoopSlot2();
    virtual void SnoopSlot3();
};

// A window that lists tree items.
class WPropertiesBase : public WWindow, public FControlSnoop
{
public:
    UBOOL ShowTreeLines;
    WItemBox List;
    FTreeItem *FocusItem;
    WPropertiesBase(FName InPersistentName, WWindow *InOwnerWindow);
    ~WPropertiesBase();
};

// A property window: two columns with a movable split, kept in a list of all such windows.
class WProperties : public WPropertiesBase
{
public:
    TArray<UObject *> unk_d4;
    INT unk_e0[4];
    INT unk_f0;
    INT DividerWidth;
    INT unk_f8;
    INT unk_fc;
    INT unk_100;
    WProperties(FName InPersistentName, WWindow *InOwnerWindow);
    ~WProperties();
    void OnSelectionChange();
    void OnDoubleClick();
};

class FTreeItemBase
{
public:
    virtual void TreeSlot0();
    virtual void TreeSlot1();
    virtual void TreeSlot2();
    virtual void TreeSlot3();
    virtual void TreeSlot4();
};

// One line of a property window, with its buttons and its children.
class FTreeItem : public FTreeItemBase, public FControlSnoop
{
public:
    WPropertiesBase *OwnerProperties;
    FTreeItem *Parent;
    UBOOL unk_10;
    UBOOL unk_14;
    UBOOL unk_18;
    UBOOL unk_1c;
    UBOOL unk_20;
    TArray<void *> Buttons;
    TArray<FTreeItem *> Children;
    FTreeItem(WPropertiesBase *InOwnerProperties, FTreeItem *InParent)
        : OwnerProperties(InOwnerProperties), Parent(InParent), unk_10(1), unk_14(0), unk_18(1),
          unk_1c(0), unk_20(0) {}
    virtual ~FTreeItem();
    void EmptyChildren();
};

// An item with a caption that stands for a structure.
class FPropertyItemBase : public FTreeItem
{
public:
    FString Caption;
    UStruct *BaseClass;
    INT unk_4c;
    FPropertyItemBase(WPropertiesBase *InOwnerProperties, FTreeItem *InParent,
        const TCHAR *InCaption, UStruct *InBaseClass);
};

// The item that heads a set of objects.
class FObjectsItem : public FPropertyItemBase
{
public:
    UBOOL ByCategory;
    UBOOL NotifyParent;
    TArray<UObject *> Objects;
    FObjectsItem(WPropertiesBase *InOwnerProperties, FTreeItem *InParent, const TCHAR *InCaption,
        UStruct *InBaseClass, UBOOL InByCategory, UBOOL InNotifyParent);
};

struct FPreferencesInfo
{
    FString Caption;
    FString Class;
    FString Category;
    UBOOL Immediate;
    UBOOL unk_28;
    FPreferencesInfo() : Immediate(0), unk_28(0) {}
    ~FPreferencesInfo();
};

// The item that heads a page of preferences.
class FConfigItem : public FTreeItem
{
public:
    FPreferencesInfo Prefs;
    FConfigItem(const FPreferencesInfo &InPrefs, WPropertiesBase *InOwnerProperties,
        FTreeItem *InParent);
};

// The property window for objects.
class WObjectProperties : public WProperties
{
public:
    FObjectsItem Root;
    WObjectProperties(FName InPersistentName, UStruct *InBaseClass, const TCHAR *InCaption,
        WWindow *InOwnerWindow, UBOOL InByCategory);
    ~WObjectProperties();
};

// The property window for the preferences.
class WConfigProperties : public WProperties
{
public:
    FConfigItem Root;
    WConfigProperties(FName InPersistentName, const TCHAR *InTitle);
    ~WConfigProperties();
};

#endif // VERSUS_WINDOW_PROPERTIES_H
