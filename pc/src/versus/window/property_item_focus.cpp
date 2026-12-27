// property_item_focus.cpp -- the controls and buttons of the property line with the focus

#include "property_item_focus.h"
#include "../core/localize_globals.h"

// Property flags, named by their values: the first keeps a property from getting any control or
// button, the second an array from being resized.
#define CPF_00020000 0x20000
#define CPF_00000040 0x40

// operator new
inline void *operator new(unsigned int Size)
{
    return GMalloc->Malloc(Size, L"new");
}
void operator delete(void *Object);

// FRect::operator+, as in math/rect_add.cpp
inline FRect FRect::operator+(const FRect &R) const
{
    return FRect(Min + R.Min, Max + R.Max);
}

// FTreeItem::OnItemSetFocus: the items above learn of the focus too.
inline void FTreeItem::OnItemSetFocus()
{
    if (Parent && Parent != OwnerProperties->GetRoot())
        Parent->OnItemSetFocus();
}

// FPropertyItem::OnItemSetFocus: the controls that suit the property's type, and its buttons.
void FPropertyItem::OnItemSetFocus()
{
    FTreeItem::OnItemSetFocus();
    UBOOL bOneValue = Property->ArrayDim == 1 || ArrayIndex != -1;
    if (bOneValue && !(Property->PropertyFlags & CPF_00020000)) {
        if (Property->IsA(UByteProperty::StaticClass()) && !Cast<UByteProperty>(Property)->Enum) {
            // A slider for a number of one byte.
            FRect Rect = GetRect();
            Rect.Min.X = 28 + OwnerProperties->GetDividerWidth();
            Rect.Min.Y--;
            TrackControl = new WTrackBar(&OwnerProperties->List);
            TrackControl->ThumbTrackDelegate =
                FDelegate(this, (TDelegate)&FPropertyItem::OnTrackBarThumbTrack);
            TrackControl->ThumbPositionDelegate =
                FDelegate(this, (TDelegate)&FPropertyItem::OnTrackBarThumbPosition);
            TrackControl->OpenWindow(0);
            TrackControl->SetTicFreq(32);
            TrackControl->SetRange(0, 255);
            TrackControl->MoveWindow(Rect, 0);
        }
        if (Property->IsA(UBoolProperty::StaticClass())
            || (Property->IsA(UByteProperty::StaticClass()) && Cast<UByteProperty>(Property)->Enum)
            || (Property->IsA(UNameProperty::StaticClass()) && Name == NAME_InitialState)
            || Cast<UClassProperty>(Property)) {
            // A list of the values the property can take.
            FRect Rect = GetRect() + FRect(0, 0, -1, -1);
            Rect.Min.X = OwnerProperties->GetDividerWidth();

            HolderControl = new WLabel(&OwnerProperties->List);
            HolderControl->Snoop = static_cast<FControlSnoop *>(this);
            HolderControl->OpenWindow(0);
            FRect HolderRect =
                FRect(Max(Rect.Min.X, Rect.Max.X - 20), Rect.Min.Y, Rect.Max.X, Rect.Max.Y)
                + FRect(0, 0, 0, 1);
            HolderControl->MoveWindow(HolderRect, 0);

            FRect ComboRect = Rect + FRect(-2, -6, -2, 0);
            ComboControl = new WComboBox(HolderControl);
            ComboControl->Snoop = static_cast<FControlSnoop *>(this);
            ComboControl->SelectionEndOkDelegate =
                FDelegate(this, (TDelegate)&FPropertyItem::OnComboSelectionEndOk);
            ComboControl->SelectionEndCancelDelegate =
                FDelegate(this, (TDelegate)&FPropertyItem::OnComboSelectionEndCancel);
            ComboControl->OpenWindow(0, Cast<UClassProperty>(Property) != 0);
            ComboControl->MoveWindow(
                FRect(ComboRect.Min - HolderRect.Min, ComboRect.Max - HolderRect.Min), 1);

            if (Property->IsA(UBoolProperty::StaticClass())) {
                ComboControl->AddString(GFalse);
                ComboControl->AddString(GTrue);
            } else if (Property->IsA(UByteProperty::StaticClass())) {
                for (INT i = 0; i < Cast<UByteProperty>(Property)->Enum->Names.Num(); i++)
                    ComboControl->AddString(*Cast<UByteProperty>(Property)->Enum->Names(i));
            } else if (Property->IsA(UNameProperty::StaticClass()) && Name == NAME_InitialState) {
                TArray<FName> States;
                GetStates(States);
                ComboControl->AddString(*FName(NAME_None));
                for (INT i = 0; i < States.Num(); i++)
                    ComboControl->AddString(*States(i));
            } else if (Cast<UClassProperty>(Property)) {
                UClassProperty *ClassProperty = static_cast<UClassProperty *>(Property);
                if (appStricmp(*ClassProperty->Category, L"Drivers") == 0) {
                    TArray<FRegistryObjectInfo> Classes;
                    GetRegistryObjects(Classes, UClass::StaticClass(), ClassProperty->MetaClass, 0);
                    for (INT i = 0; i < Classes.Num(); i++) {
                        FString Path = Classes(i).Object;
                        FString Left, Right;
                        if (Path.Split(L".", &Left, &Right))
                            ComboControl->AddString(Localize(*Right, L"ClassCaption", *Left));
                        else
                            ComboControl->AddString(
                                Localize("Language", "Language", L"Core", *Path));
                    }
                } else {
                    ComboControl->AddString(L"None");
                    for (TObjectIterator<UClass> It; It; ++It)
                        if (It->IsChildOf(ClassProperty->MetaClass))
                            ComboControl->AddString(It->GetName());
                }
                goto ShowControls;
            }
        }

        if (Property->IsA(UArrayProperty::StaticClass()) && SingleSelect
            && !(Property->PropertyFlags & CPF_00000040)) {
            AddButton(L"Add", FDelegate(this, (TDelegate)&FPropertyItem::OnArrayAdd));
            AddButton(L"Empty", FDelegate(this, (TDelegate)&FPropertyItem::OnArrayEmpty));
        }
        if (Cast<UArrayProperty>(Property->GetOuter()) && SingleSelect
            && !(Cast<UArrayProperty>(Property->GetOuter())->PropertyFlags & CPF_00000040)) {
            AddButton(L"Insert", FDelegate(this, (TDelegate)&FPropertyItem::OnArrayInsert));
            AddButton(L"Delete", FDelegate(this, (TDelegate)&FPropertyItem::OnArrayDelete));
        }
        if (Property->IsA(UStructProperty::StaticClass())
            && appStricmp(Cast<UStructProperty>(Property)->Struct->GetName(), L"Color") == 0) {
            AddButton(L"...", FDelegate(this, (TDelegate)&FPropertyItem::OnChooseColor));
            AddButton(L"Pick", FDelegate(this, (TDelegate)&FPropertyItem::OnUseColor));
        }
        if (Property->IsA(UObjectProperty::StaticClass())) {
            if (EdFindable) {
                AddButton(L"Clear", FDelegate(this, (TDelegate)&FPropertyItem::OnClear));
                AddButton(L"Find", FDelegate(this, (TDelegate)&FPropertyItem::OnFindActor));
                AddButton(L"Use", FDelegate(this, (TDelegate)&FPropertyItem::OnUseCurrent));
            } else {
                AddButton(L"...", FDelegate(this, (TDelegate)&FPropertyItem::OnBrowse));
                if (!EditInline || EditInlineUse)
                    AddButton(L"Use", FDelegate(this, (TDelegate)&FPropertyItem::OnUseCurrent));
                AddButton(L"Clear", FDelegate(this, (TDelegate)&FPropertyItem::OnClear));
            }
        }
        if (Property->IsA(UFloatProperty::StaticClass())
            || Property->IsA(UIntProperty::StaticClass())
            || (Property->IsA(UNameProperty::StaticClass()) && Name != NAME_InitialState)
            || Property->IsA(UStrProperty::StaticClass())
            || Property->IsA(UObjectProperty::StaticClass())
            || (Property->IsA(UByteProperty::StaticClass())
                && !Cast<UByteProperty>(Property)->Enum)) {
            // A box to type the value in.
            FRect Rect = GetRect();
            Rect.Min.X = 1 + OwnerProperties->GetDividerWidth();
            Rect.Min.Y--;
            if (Property->IsA(UByteProperty::StaticClass()))
                Rect.Max.X = Rect.Min.X + 28;
            else
                Rect.Max.X -= ButtonWidth;
            EditControl = new WEdit(&OwnerProperties->List);
            EditControl->Snoop = static_cast<FControlSnoop *>(this);
            EditControl->OpenWindow(0, 0, 0);
            EditControl->MoveWindow(Rect + FRect(0, 1, 0, 1), 0);
        }
ShowControls:
        SendToControl();
        Redraw();
        if (EditControl)
            EditControl->Show(1);
        if (TrackControl)
            TrackControl->Show(1);
        if (ComboControl)
            ComboControl->Show(1);
        if (HolderControl)
            HolderControl->Show(1);
        SetFocusToItem();
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_PropertyFocus(FPropertyItem *Item)
{
    Escape(&GMalloc);
    Item->FPropertyItem::OnItemSetFocus();
}

// The link reads the functions below as context. Other sources record them.

extern TArray<FRegistryObjectInfo> GObjDrivers;
void CacheDrivers(UBOOL bForceRefresh);

// operator new
template <class T> inline void *operator new(unsigned int, TArray<T> &Array)
{
    INT Index = Array.FArray::Add(1, sizeof(T));
    return &Array(Index);
}

// GetRegistryObjects
__declspec(noinline) void GetRegistryObjects(TArray<FRegistryObjectInfo> &Results, UClass *Class,
    UClass *MetaClass, UBOOL bForceRefresh)
{
    CacheDrivers(bForceRefresh);
    const TCHAR *ClassName = Class->GetName();
    const TCHAR *MetaClassName = MetaClass ? MetaClass->GetPathName() : L"";
    for (INT i = 0; i < GObjDrivers.Num(); i++)
        if (appStricmp(*GObjDrivers(i).Class, ClassName) == 0
            && appStricmp(*GObjDrivers(i).MetaClass, MetaClassName) == 0)
            new(Results) FRegistryObjectInfo(GObjDrivers(i));
}

// TArray<FRegistryObjectInfo>::~TArray
template <> __declspec(noinline) inline TArray<FRegistryObjectInfo>::~TArray()
{
    Remove(0, ArrayNum);
}

// TArray<FName>::~TArray
template <> __declspec(noinline) inline TArray<FName>::~TArray()
{
    Remove(0, ArrayNum);
}
