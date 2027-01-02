// property_item_focus.cpp -- the controls and buttons of the property line with the focus
//
// The names of the functions and of the members are those of Versus. They stand in the original in a header: the
// compiler reaches them through the table of the class.
#include "tree_item.h"
#include "window_resources.h"
#include "../core/app_text.h"
#include "../core/memory_allocator.h"
#include "../object/object_iterator.h"
#include "../object/package.h"
#include "../object/registry_object_info.h"

// UClass::ClassFlags. Both names are invented.
#define CLASS_Hidden 0x00020000

#define CBS_DROPDOWNLIST 0x0003

// VIEW: part of WLabel, to be joined with window/window.h
class WFramedLabel : public WLabel {
public:
    WFramedLabel(WWindow *InOwner) : WLabel(InOwner) {}
    void OpenWindow(UBOOL bVisible, UBOOL bEdge, DWORD Style);      // 0x40c090
};

// CheckedCast: the object as a T (retail 0x1ede0 for UClassProperty). The name is invented.
// FAKEMATCH: the original reports a failed cast. What it reports with leaves no code in this build. The test that is
// left makes the function as dear to the compiler as the original, which CastChecked of object/checked_cast.h is not.
template<class T> inline T *CheckedCast(UObject *Src)
{
    if (Src && !Src->IsA(T::StaticClass())) {
    }
    return (T *)Src;
}

// FTreeItem::OnItemSetFocus: the items above learn of the focus too.
inline void FTreeItem::OnItemSetFocus()
{
    if (Parent && Parent != OwnerProperties->GetRoot())
        Parent->OnItemSetFocus();
}

// FPropertyItem::OnItemSetFocus: the controls that suit the property's type, and its buttons.
inline void FPropertyItem::OnItemSetFocus()
{
    FTreeItem::OnItemSetFocus();
    if ((Property->ArrayDim == 1 || ArrayIndex != -1) && !(Property->PropertyFlags & 0x4000)) {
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
            TrackControl->OpenWindow(0, 1);
            TrackControl->SetTicFreq(32);
            TrackControl->SetRange(0, 255);
            TrackControl->MoveWindow(Rect, 0);
        }
        UBOOL bHasChoices = Property->IsA(UBoolProperty::StaticClass())
            || (Property->IsA(UByteProperty::StaticClass()) && Cast<UByteProperty>(Property)->Enum)
            || (Property->IsA(UNameProperty::StaticClass()) && Name == NAME_InitialState)
            || Cast<UClassProperty>(Property);
        if (bHasChoices) {
            // A list of the values the property can take.
            FRect Rect = GetRect() + FRect(0, 0, -1, -1);
            Rect.Min.X = OwnerProperties->GetDividerWidth();

            HolderControl = new WLabel(&OwnerProperties->List);
            HolderControl->Snoop = this;
            ((WFramedLabel *)HolderControl)->OpenWindow(0, 1, 0);
            FRect HolderRect = FRect(Max(Rect.Min.X, Rect.Max.X - 20), Rect.Min.Y, Rect.Max.X, Rect.Max.Y)
                + FRect(0, 0, 0, 1);
            HolderControl->MoveWindow(HolderRect, 0);

            Rect = Rect + FRect(-2, -6, -2, 0);
            ComboControl = new WComboBox(HolderControl);
            ComboControl->Snoop = this;
            ComboControl->SelectionEndOkDelegate =
                FDelegate(this, (TDelegate)&FPropertyItem::OnComboSelectionEndOk);
            ComboControl->SelectionEndCancelDelegate =
                FDelegate(this, (TDelegate)&FPropertyItem::OnComboSelectionEndCancel);
            ComboControl->OpenWindow(0, Cast<UClassProperty>(Property) != 0, CBS_DROPDOWNLIST);
            ComboControl->MoveWindow(FRect(Rect.Min - HolderRect.Min, Rect.Max - HolderRect.Min), 1);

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
                UClassProperty *ClassProperty = CheckedCast<UClassProperty>(Property);
                if (!appStricmp(*Property->Category, L"Drivers")) {
                    TArray<FRegistryObjectInfo> Classes;
                    UObject::GetRegistryObjects(Classes, UClass::StaticClass(), ClassProperty->MetaClass, 0);
                    for (INT i = 0; i < Classes.Num(); i++) {
                        FString Path = Classes(i).Object;
                        FString Package, ClassName;
                        if (Path.Split(L".", &Package, &ClassName))
                            ComboControl->AddString(Localize(*ClassName, L"ClassCaption", *Package, 0, 0, 1));
                        else
                            ComboControl->AddString(Localize("Language", "Language", L"Core", *Path, 0, 1));
                    }
                } else {
                    ComboControl->AddString(L"None");
                    for (TObjectIterator<UClass> It; It; ++It)
                        if (It->IsChildOf(ClassProperty->MetaClass) && !(It->ClassFlags & CLASS_Abstract)
                            && !(It->ClassFlags & CLASS_Hidden))
                            ComboControl->AddString(It->GetName());
                }
                goto ShowControls;
            }
        }

        if (Property->IsA(UArrayProperty::StaticClass()) && !(Property->PropertyFlags & 0x4000)) {
            if (Expandable)
                AddButton(LocalizeGeneral("AddButton", GPackage, 0),
                    FDelegate(this, (TDelegate)&FPropertyItem::OnArrayAdd));
            AddButton(LocalizeGeneral("EmptyButton", GPackage, 0),
                FDelegate(this, (TDelegate)&FPropertyItem::OnArrayEmpty));
        }
        if (Cast<UArrayProperty>(Property->GetOuter())
            && !(Cast<UArrayProperty>(Property->GetOuter())->PropertyFlags & 0x4000) && Parent->Expandable) {
            AddButton(LocalizeGeneral("InsertButton", GPackage, 0),
                FDelegate(this, (TDelegate)&FPropertyItem::OnArrayInsert));
            AddButton(LocalizeGeneral("DeleteButton", GPackage, 0),
                FDelegate(this, (TDelegate)&FPropertyItem::OnArrayDelete));
        }
        if (Property->IsA(UStructProperty::StaticClass())
            && !appStricmp(Cast<UStructProperty>(Property)->Struct->GetName(), L"Color")) {
            AddButton(LocalizeGeneral("BrowseButton", GPackage, 0),
                FDelegate(this, (TDelegate)&FPropertyItem::OnChooseColor));
            AddButton(LocalizeGeneral("PickButton", GPackage, 0),
                FDelegate(this, (TDelegate)&FPropertyItem::OnUseColor));
        }
        if (Property->IsA(UObjectProperty::StaticClass())) {
            if (EdFindable) {
                AddButton(LocalizeGeneral("ClearButton", GPackage, 0),
                    FDelegate(this, (TDelegate)&FPropertyItem::OnClear));
                AddButton(LocalizeGeneral("FindButton", GPackage, 0),
                    FDelegate(this, (TDelegate)&FPropertyItem::OnFindActor));
                AddButton(LocalizeGeneral("UseButton", GPackage, 0),
                    FDelegate(this, (TDelegate)&FPropertyItem::OnUseCurrent));
            } else {
                AddButton(LocalizeGeneral("PickButton", GPackage, 0),
                    FDelegate(this, (TDelegate)&FPropertyItem::OnPickObject));
                AddButton(LocalizeGeneral("BrowseButton", GPackage, 0),
                    FDelegate(this, (TDelegate)&FPropertyItem::OnBrowse));
                if (!EditInline || EditInlineUse)
                    AddButton(LocalizeGeneral("UseButton", GPackage, 0),
                        FDelegate(this, (TDelegate)&FPropertyItem::OnUseCurrent));
                AddButton(LocalizeGeneral("ClearButton", GPackage, 0),
                    FDelegate(this, (TDelegate)&FPropertyItem::OnClear));
            }
        }
        if (Property->IsA(UFloatProperty::StaticClass())
            || Property->IsA(UIntProperty::StaticClass())
            || (Property->IsA(UNameProperty::StaticClass()) && Name != NAME_InitialState)
            || Property->IsA(UStrProperty::StaticClass())
            || Property->IsA(UObjectProperty::StaticClass())
            || (Property->IsA(UByteProperty::StaticClass()) && !Cast<UByteProperty>(Property)->Enum)) {
            // A box to type the value in.
            FRect Rect = GetRect();
            Rect.Min.X = 1 + OwnerProperties->GetDividerWidth();
            Rect.Min.Y--;
            if (Property->IsA(UByteProperty::StaticClass()))
                Rect.Max.X = Rect.Min.X + 28;
            else
                Rect.Max.X -= ButtonWidth;
            EditControl = new WEdit(&OwnerProperties->List);
            EditControl->Snoop = this;
            EditControl->OpenWindow(0, 0, 0, 0, 0);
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

// Scaffolding: the constructor is 0x19c40. This one only brings the table of the class into the file, through which
// the compiler reaches OnItemSetFocus.
inline FPropertyItem::FPropertyItem(WPropertiesBase *InOwnerProperties, FTreeItem *InParent, UProperty *InProperty,
    FName InName, INT InOffset, INT InArrayIndex, INT InUnused)
    : FTreeItem(InOwnerProperties, InParent), Property(InProperty)
{
}

// Scaffolding: a caller of the constructor.
FTreeItem *NewPropertyItem(WPropertiesBase *OwnerProperties, FTreeItem *Parent, UProperty *Property)
{
    return new FPropertyItem(OwnerProperties, Parent, Property, NAME_None, 0, 0, 0);
}

// Scaffolding: other functions of the original file use these inline functions before OnItemSetFocus does. That
// decides which of their calls the compiler expands there.
void UseObjectIterator(void (*UseText)(const TCHAR *), void (*UseObject)(UObject *))
{
    UseText(*FName(NAME_None));
    UseObject(UClass::StaticClass());
    for (TObjectIterator<UPackage> It; It; ++It)
        UseObject(*It);
}
