// versus_window_tree_items.h -- the lines of the property windows (Versus)
//
// The includer brings FName, FString, TArray and FVector. The slots and offsets are the ones the
// retail tables (0x10bf2298, 0x10bf2440, 0x10bf24e8, 0x10bf2590, 0x10c0e1c0, 0x10c0e2f0, 0x10c0dbf8)
// and code show. The executable holds the names of the item classes as text and the script packages
// have EdFindable and the EditInline flags. The other names are ours or have no recorded source.
#ifndef VERSUS_WINDOW_TREE_ITEMS_H
#define VERSUS_WINDOW_TREE_ITEMS_H

#include "versus_window_types.h"

class UObject;
class UClass;
class UStruct;
class UProperty;
class UObjectProperty;
struct FVector;

class FTreeItemBase : public FCommandTarget {
public:
    virtual void Draw(HDC DC);
    virtual INT GetHeight();
    virtual void SetSelected(UBOOL bSelected);
    virtual UBOOL IsProperty();
};

// One line of a property window, with its buttons and its children.
class FTreeItem : public FTreeItemBase, public FControlSnoop {
public:
    WPropertiesBase *OwnerProperties;
    FTreeItem *Parent;
    UBOOL Expandable;
    UBOOL Expanded;
    UBOOL Sorted;
    UBOOL Selected;
    INT ButtonWidth;
    TArray<WControl *> Buttons;
    TArray<FTreeItem *> Children;

    virtual void SnoopChar(WWindow *Window, INT Char);
    virtual void SnoopKeyDown(WWindow *Window, INT Key);
    virtual void SetSelected(UBOOL bSelected);

    FTreeItem(WPropertiesBase *InOwnerProperties, FTreeItem *InParent, UBOOL InExpandable = 0)
        : OwnerProperties(InOwnerProperties), Parent(InParent), Expandable(InExpandable),
          Expanded(0), Sorted(1), Selected(0), ButtonWidth(0) {}
    virtual ~FTreeItem();
    virtual HBRUSH GetBackgroundBrush(UBOOL bSelected);
    virtual DWORD GetTextColor(UBOOL bSelected);
    virtual void Serialize(FArchive &Ar);
    virtual UBOOL SetCursor();
    virtual FRect GetRect();
    virtual void Redraw();
    virtual void OnItemSetFocus();
    virtual void OnItemKillFocus(UBOOL bAbort);
    virtual void AddButton(const TCHAR *Text, FDelegate Action);
    virtual void OnItemLeftMouseDown(FPoint Point);
    virtual void OnItemRightMouseDown(FPoint Point);
    virtual INT GetIndentPixels(UBOOL bText);
    virtual FRect GetExpanderRect();
    virtual UBOOL GetSelected();
    virtual void DrawTreeLines(HDC DC, FRect Rect, UBOOL bTop);
    virtual void Collapse();
    virtual void Expand();
    virtual void ToggleExpansion();
    virtual void OnItemDoubleClick();
    virtual BYTE *GetBase(BYTE *Base);
    virtual BYTE *GetContents(BYTE *Base);
    virtual BYTE *GetReadAddress(FTreeItem *Child, UBOOL bRequireSingle = 0);
    virtual void NotifyChange();
    virtual void SetProperty(FTreeItem *Child, const TCHAR *Value);
    virtual void GetStates(TArray<FName> &Names);
    virtual UBOOL AcceptFlags(DWORD Flags);
    virtual unsigned __int64 SortIndex();
    virtual FString GetCaption();
    virtual void OnItemHelp();
    virtual void SetFocusToItem();
    virtual void SetValue(const TCHAR *Value);
    virtual UObject *GetParentObject();

    // The value the line shows, as its parent finds it.
    BYTE *GetParentReadAddress(UBOOL bRequireSingle = 0)
    {
        return Parent ? Parent->GetReadAddress(this, bRequireSingle) : 0;
    }
    FVector RGBToHSV(FVector Color);
    FVector HSVToRGB(BYTE Hue, BYTE Saturation, BYTE Brightness);
    void OnChooseColor();
    void OnPickColor();
    INT GetDepth();
    void EmptyChildren();
    UBOOL Eval(FString Str, FLOAT *pResult);
    UBOOL SubEval(FString *pStr, FLOAT *pResult, INT Precedence);
    FString GrabChar(FString *pStr);
    FLOAT Val(FString Value);
};

// An item drawn as a raised bar above the items it heads.
class FHeaderItem : public FTreeItem {
public:
    FHeaderItem(WPropertiesBase *InOwnerProperties, FTreeItem *InParent, UBOOL InExpandable = 1)
        : FTreeItem(InOwnerProperties, InParent, InExpandable) {}
    virtual void Draw(HDC DC);
    virtual INT GetHeight();
    virtual void OnItemSetFocus();
    virtual void OnItemKillFocus(UBOOL bAbort);
};

// An item with a caption that stands for a structure.
class FPropertyItemBase : public FHeaderItem {
public:
    FString Caption;
    DWORD FlagMask;
    UClass *BaseClass;

    FPropertyItemBase(WPropertiesBase *InOwnerProperties, FTreeItem *InParent,
        const TCHAR *InCaption, DWORD InFlagMask);

    virtual void Serialize(FArchive &Ar);
    virtual unsigned __int64 SortIndex();
};

// The item that heads a set of objects.
class FObjectsItem : public FPropertyItemBase {
public:
    UBOOL ByCategory;
    UBOOL NotifyParent;
    TArray<UObject *> Objects;

    FObjectsItem(WPropertiesBase *InOwnerProperties, FTreeItem *InParent,
        const TCHAR *InCaption, DWORD InFlagMask, UBOOL InByCategory, UBOOL InNotifyParent);
    virtual void Serialize(FArchive &Ar);
    virtual void Expand();
    virtual BYTE *GetReadAddress(FTreeItem *Child, UBOOL bRequireSingle = 0);
    virtual void NotifyChange();
    virtual void SetProperty(FTreeItem *Child, const TCHAR *Value);
    virtual void GetStates(TArray<FName> &Names);
    virtual UBOOL AcceptFlags(DWORD Flags);
    virtual FString GetCaption();
    virtual UObject *GetParentObject();
    virtual void SetObjects(UObject **InObjects, INT Count);
};

// The configuration window's item for the defaults of one class.
class FObjectConfigItem : public FPropertyItemBase {
public:
    FString ClassName;
    FName Category;
    UClass *Class;
    UBOOL Failed;
    UBOOL Immediate;

    FObjectConfigItem(WPropertiesBase *InOwnerProperties, FTreeItem *InParent,
        const TCHAR *InCaption, const TCHAR *InClassName, UBOOL InImmediate, FName InCategory);
    virtual void Serialize(FArchive &Ar);
    virtual void OnItemSetFocus();
    virtual void Expand();
    virtual BYTE *GetReadAddress(FTreeItem *Child, UBOOL bRequireSingle = 0);
    virtual void SetProperty(FTreeItem *Child, const TCHAR *Value);
    virtual void GetStates(TArray<FName> &Names);
    virtual UBOOL AcceptFlags(DWORD Flags);
    virtual FString GetCaption();
    void LazyLoadClass();
    void OnResetToDefaults();
};

// The item that heads the properties of one category.
class FCategoryItem : public FHeaderItem {
public:
    FName Category;
    UStruct *BaseClass;

    FCategoryItem(WPropertiesBase *InOwnerProperties, FTreeItem *InParent, UStruct *InBaseClass,
        FName InCategory)
        : FHeaderItem(InOwnerProperties, InParent), Category(InCategory), BaseClass(InBaseClass)
    {
    }
    virtual void Serialize(FArchive &Ar);
    virtual void Collapse();
    virtual void Expand();
    virtual unsigned __int64 SortIndex();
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
    UBOOL SingleSelect;
    FName Name;
    FString Equation;

    FPropertyItem(WPropertiesBase *InOwnerProperties, FTreeItem *InParent, UProperty *InProperty,
        FName InName, INT InOffset, INT InArrayIndex, INT InUnused);

    virtual void Draw(HDC DC);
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
    virtual unsigned __int64 SortIndex();
    virtual FString GetCaption();
    virtual void SetFocusToItem();
    virtual void SnoopChar(WWindow *Window, INT Char);
    virtual void Advance();
    virtual void ReceiveFromControl();
    virtual void SendToControl();

    void GetPropertyText(TCHAR *Text);
    void OnTrackBarThumbTrack();
    void OnTrackBarThumbPosition();
    void OnArrayAdd();
    void OnArrayInsert();
    void OnArrayDelete();
    void OnBrowse();
    void OnUseCurrent();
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

    FNewObjectItem(WPropertiesBase *InOwnerProperties, FTreeItem *InParent,
        UObjectProperty *InProperty);
    virtual void Draw(HDC DC);
    virtual INT GetHeight();
    virtual void OnItemSetFocus();
    virtual void OnItemKillFocus(UBOOL bAbort);
    virtual unsigned __int64 SortIndex();
    virtual FString GetCaption();

    void OnNew();
    void OnComboSelectionEndOk();
    void OnComboSelectionEndCancel();
};

#endif // VERSUS_WINDOW_TREE_ITEMS_H
