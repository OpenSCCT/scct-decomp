// tree_item.h -- the lines of the property windows
//
// Slots and offsets come from the tables (FTreeItem 0x110ba2a8, FHeaderItem 0x110ba4f8, FPropertyItemBase 0x110ba0a0,
// FObjectsItem 0x110b9ff8, FCategoryItem 0x110ba350, FPropertyItem 0x110ba430, FObjectConfigItem 0x110baa50,
// FNewObjectItem 0x111399a0) and the constructors. The executable holds most names of the classes as allocation tags.
// Those of the functions and members are taken over from Versus. They have no other source.
#ifndef CAMPAIGN_WINDOW_TREE_ITEM_H
#define CAMPAIGN_WINDOW_TREE_ITEM_H

#include "window.h"
#include "../object/class.h"
#include "../object/property.h"

#define CPF_Edit 0x00000001
#define CPF_EditInline 0x00040000
#define CPF_EdFindable 0x00080000
#define CPF_EditInlineUse 0x00100000
#define CPF_EditInlineNotify 0x02000000

#define VK_RETURN 0x0d

// UClass::ClassFlags. The first name follows Versus, the second is invented.
#define CLASS_CollapseCategories 0x00002000
#define CLASS_KeepCategoryOrder 0x00080000

typedef unsigned __int64 QWORD;

class FTreeItemBase : public FCommandTarget {
public:
    virtual void Draw(HDC DC) = 0;
    virtual INT GetHeight() = 0;
    virtual void SetSelected(UBOOL bSelected) = 0;
};

// One line of a property window, with its buttons and its children.
class FTreeItem : public FTreeItemBase, public FControlSnoop {
public:
    WPropertiesBase *OwnerProperties;
    FTreeItem *Parent;
    UBOOL Expandable;
    UBOOL Expanded;
    UBOOL RedChildren;                      // the captions of the lines below are red, name invented
    UBOOL Sorted;
    UBOOL Selected;
    INT ButtonWidth;
    TArray<WCoolButton *> Buttons;
    TArray<FTreeItem *> Children;

    FTreeItem(WPropertiesBase *InOwnerProperties, FTreeItem *InParent, UBOOL InExpandable = 0)
        : OwnerProperties(InOwnerProperties), Parent(InParent), Expandable(InExpandable), Expanded(0),
          RedChildren(0), Sorted(1), Selected(0), ButtonWidth(0)
    {
    }
    virtual void SetSelected(UBOOL bSelected);                                  // 3
    virtual ~FTreeItem();                                                       // 4
    virtual HBRUSH GetBackgroundBrush(UBOOL bSelected);
    virtual DWORD GetTextColor(UBOOL bSelected);
    virtual void Serialize(FArchive &Ar);
    virtual UBOOL SetCursor();                                                  // 8
    virtual FRect GetRect();
    virtual void Redraw();
    virtual void OnItemSetFocus();
    virtual void OnItemKillFocus(UBOOL bAbort);                                 // 12
    virtual void AddButton(const TCHAR *Text, FDelegate Action);
    virtual void OnItemLeftMouseDown(FPoint Point)
    {
        if (Expandable)
            ToggleExpansion();
    }
    virtual void OnItemRightMouseDown(FPoint Point);
    virtual INT GetIndentPixels(UBOOL bText);                                   // 16
    virtual FRect GetExpanderRect();
    virtual UBOOL GetSelected();
    virtual void DrawTreeLines(HDC DC, FRect Rect, UBOOL bTop);
    virtual void Collapse();                                                    // 20
    virtual void Expand();
    virtual void ToggleExpansion();
    virtual void OnItemDoubleClick();
    virtual BYTE *GetBase(BYTE *Base);                                          // 24
    virtual BYTE *GetContents(BYTE *Base);
    virtual BYTE *GetReadAddress(FTreeItem *Child, INT Index = 0, bool bOnlyThat = 0);
    virtual void NotifyChange();
    virtual void SetProperty(FTreeItem *Child, const TCHAR *Value);             // 28
    virtual void GetStates(TArray<FName> &Names);
    virtual UBOOL AcceptFlags(DWORD Flags);
    virtual QWORD SortIndex() = 0;
    virtual FString GetCaption() = 0;                                           // 32
    virtual void OnItemHelp();
    virtual void SetFocusToItem();
    virtual void SetValue(const TCHAR *Value);
    virtual UObject *GetParentObject();                                         // 36

    // Enter opens and closes the line.
    virtual void SnoopChar(WWindow *Window, INT Char)
    {
        if (Char == VK_RETURN && Expandable)
            ToggleExpansion();
    }
    virtual void SnoopKeyDown(WWindow *Window, INT Key);

    // The value the line shows, as its parent finds it.
    BYTE *GetParentReadAddress() { return Parent ? Parent->GetReadAddress(this) : 0; }
    // How many lines stand above this one, below the root.
    INT GetDepth()                                                              // 0x16700
    {
        INT Depth = 0;
        for (FTreeItem *Item = Parent; Item != OwnerProperties->GetRoot(); Item = Item->Parent)
            Depth++;
        return Depth;
    }
    void EmptyChildren();                                                       // 0x155e0
    FVector RGBToHSV(FVector Color);                                             // 0x17ec0
    FVector HSVToRGB(BYTE Hue, BYTE Saturation, BYTE Brightness);                // 0x18840
    void OnChooseColor();                                                       // 0x181b0
    void OnPickColor();                                                         // 0x18180
};

// An item drawn as a raised bar above the items it heads.
class FHeaderItem : public FTreeItem {
public:
    FHeaderItem(WPropertiesBase *InOwnerProperties, FTreeItem *InParent, UBOOL InExpandable = 1);  // 0x1ad10
    virtual void Draw(HDC DC);
    virtual INT GetHeight();
    virtual void OnItemSetFocus();
    virtual void OnItemKillFocus(UBOOL bAbort);
    virtual void SetValue(const TCHAR *Value);
};

// An item with a caption that stands for a structure.
class FPropertyItemBase : public FHeaderItem {
public:
    FString Caption;
    DWORD FlagMask;
    UClass *BaseClass;

    FPropertyItemBase(WPropertiesBase *InOwnerProperties, FTreeItem *InParent, DWORD InFlagMask,
        const TCHAR *InCaption);                                                // 0x1d0b0
    virtual void Serialize(FArchive &Ar);
    virtual void GetStates(TArray<FName> &Names);
    virtual UBOOL AcceptFlags(DWORD Flags);
    virtual QWORD SortIndex();
    virtual FString GetCaption();
};

// The item that heads a set of objects.
class FObjectsItem : public FPropertyItemBase {
public:
    UBOOL ByCategory;
    UBOOL NotifyParent;
    TArray<UObject *> Objects;

    FObjectsItem(WPropertiesBase *InOwnerProperties, FTreeItem *InParent, DWORD InFlagMask, const TCHAR *InCaption,
        UBOOL InByCategory, UBOOL InNotifyParent)
        : FPropertyItemBase(InOwnerProperties, InParent, InFlagMask, InCaption), ByCategory(InByCategory),
          NotifyParent(InNotifyParent)
    {
    }
    virtual void Serialize(FArchive &Ar);
    virtual void Collapse();
    virtual void Expand();
    virtual BYTE *GetContents(BYTE *Base);
    virtual BYTE *GetReadAddress(FTreeItem *Child, INT Index = 0, bool bOnlyThat = 0);
    virtual void NotifyChange();
    virtual void SetProperty(FTreeItem *Child, const TCHAR *Value);
    virtual FString GetCaption();
    virtual UObject *GetParentObject();
    // Shows other objects. The name of the last parameter is invented.
    virtual void SetObjects(UObject **InObjects, INT Count, UBOOL bRedChildren);    // 37
};

// The configuration window's item for the defaults of one class.
class FObjectConfigItem : public FPropertyItemBase {
public:
    FString ClassName;
    FName Category;
    UClass *Class;
    UBOOL Failed;
    UBOOL Immediate;

    FObjectConfigItem(WPropertiesBase *InOwnerProperties, FTreeItem *InParent, const TCHAR *InCaption,
        const TCHAR *InClassName, UBOOL InImmediate, FName InCategory);
    virtual void Serialize(FArchive &Ar);
    virtual void OnItemSetFocus();
    virtual void Collapse();
    virtual void Expand();
    virtual BYTE *GetContents(BYTE *Base);
    virtual BYTE *GetReadAddress(FTreeItem *Child, INT Index = 0, bool bOnlyThat = 0);
    virtual void SetProperty(FTreeItem *Child, const TCHAR *Value);
    void LazyLoadClass();                                                       // 0x1cfb0
    void OnResetToDefaults();                                                   // 0x1cf60
};

// The item that heads the properties of one category.
class FCategoryItem : public FHeaderItem {
public:
    FName Category;
    UClass *BaseClass;

    FCategoryItem(WPropertiesBase *InOwnerProperties, FTreeItem *InParent, UClass *InBaseClass, FName InCategory)
        : FHeaderItem(InOwnerProperties, InParent), Category(InCategory), BaseClass(InBaseClass)
    {
        if (BaseClass && (BaseClass->ClassFlags & CLASS_KeepCategoryOrder))
            Sorted = 0;
    }
    virtual void Serialize(FArchive &Ar);
    virtual void Collapse();
    virtual void Expand();
    virtual QWORD SortIndex();
    virtual FString GetCaption();
};

// The line of one property.
class FPropertyItem : public FTreeItem {
public:
    UProperty *Property;
    INT _Offset;
    INT ArrayIndex;
    WEdit *EditControl;
    WTrackBar *TrackControl;
    WComboBox *ComboControl;
    WLabel *HolderControl;
    UBOOL ComboChanged;
    UBOOL EditInline;
    UBOOL EditInlineUse;
    UBOOL EditInlineNotify;
    UBOOL EdFindable;
    FName Name;

    FPropertyItem(WPropertiesBase *InOwnerProperties, FTreeItem *InParent, UProperty *InProperty, FName InName,
        INT InOffset, INT InArrayIndex, INT InUnused);                          // 0x19c40
    virtual void Draw(HDC DC);
    virtual INT GetHeight();
    virtual void Serialize(FArchive &Ar);
    virtual UBOOL SetCursor();
    virtual void OnItemSetFocus();
    virtual void OnItemKillFocus(UBOOL bAbort);
    virtual void OnItemLeftMouseDown(FPoint Point);
    virtual void Collapse();
    virtual void Expand();
    virtual void OnItemDoubleClick();
    virtual BYTE *GetBase(BYTE *Base);
    virtual BYTE *GetContents(BYTE *Base);
    virtual QWORD SortIndex();
    virtual FString GetCaption();
    virtual void SetFocusToItem();
    virtual void SetValue(const TCHAR *Value);
    virtual void Advance();                                                     // 37
    virtual void ReceiveFromControl();
    virtual void SendToControl();
    virtual void SnoopChar(WWindow *Window, INT Char);

    // The caption and, by way of the device context, the colour of the line. The name is invented.
    void GetCaptionText(TCHAR *Text, const TCHAR *InName, HDC DC);              // 0x4067d0
    void GetPropertyText(TCHAR *Text);                                          // 0x189e0
    void OnTrackBarThumbTrack();
    void OnTrackBarThumbPosition();
    void OnArrayAdd();
    void OnArrayInsert();
    void OnArrayDelete();
    void OnBrowse();
    void OnUseCurrent();
    void OnPickObject();
    void OnArrayEmpty();
    void OnChooseColor();
    void OnUseColor();
    void OnFindActor();
    void OnClear();
    void OnComboSelectionEndOk();
    void OnComboSelectionEndCancel();
};

// The line that offers to make a new object for an empty object property.
class FNewObjectItem : public FHeaderItem {
public:
    UObjectProperty *Property;
    WComboBox *ComboControl;
    WLabel *HolderControl;
    FString ClassName;

    FNewObjectItem(WPropertiesBase *InOwnerProperties, FTreeItem *InParent, UObjectProperty *InProperty);
    virtual void Draw(HDC DC);
    virtual INT GetHeight();
    virtual void OnItemSetFocus();
    virtual void OnItemKillFocus(UBOOL bAbort);
    virtual QWORD SortIndex();
    virtual FString GetCaption();

    void OnNew();
    void OnComboSelectionEndOk();
    void OnComboSelectionEndCancel();
};

#endif // CAMPAIGN_WINDOW_TREE_ITEM_H
