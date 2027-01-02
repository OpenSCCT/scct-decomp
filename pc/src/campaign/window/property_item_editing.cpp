// property_item_editing.cpp -- what the controls and buttons of a property line do with its value
//
// The names of the functions are those of Versus.
#include "tree_item.h"
#include "window_resources.h"
#include "../core/app_text.h"
#include "../core/memory_allocator.h"
#include "../core/notify_hook.h"
#include "../object/checked_cast.h"

// VIEW: part of FArray, to be joined with core/containers.h. This file calls the function, whose body the header puts
// into the class.
class FArrayInsertion : public FArray {
public:
    void Insert(INT Index, INT Count, INT ElementSize);                         // 0x1f6d0
};

// UObject::GetName: the name of the object as text. The original expands it in OnPickObject, which the declaration in
// object/object.h does not allow.
inline const TCHAR *UObject::GetName() const
{
    return *Name;
}

// FPropertyItem::SendToControl: shows the value in the controls of the line.
inline void FPropertyItem::SendToControl()
{
    ComboChanged = 0;
    BYTE *Address = GetReadAddress(this, 0, 0);
    if (EditControl) {
        TCHAR Text[4096] = L"";
        if (Address)
            GetPropertyText(Text);
        EditControl->SetText(Text);
        EditControl->SetSelection(0, appStrlen(Text));
    }
    if (TrackControl && Address)
        TrackControl->SetPos(*Address);
    if (ComboControl) {
        UBoolProperty *BoolProperty = Cast<UBoolProperty>(Property);
        if (BoolProperty) {
            ComboControl->SetCurrent(Address ? (BoolProperty->BitMask & *(DWORD *)Address) != 0 : -1);
        } else if (Property->IsA(UByteProperty::StaticClass())) {
            ComboControl->SetCurrent(Address ? *Address : -1);
        } else if (Property->IsA(UNameProperty::StaticClass()) && Name == NAME_InitialState) {
            INT Index = Address ? ComboControl->FindString(**(FName *)Address) : 0;
            ComboControl->SetCurrent(Index >= 0 ? Index : 0);
        }
        ComboChanged = 0;
    }
}

// FPropertyItem::OnComboSelectionEndCancel: shows the property's value again.
void FPropertyItem::OnComboSelectionEndCancel()
{
    SendToControl();
}

// FPropertyItem::OnPickObject: asks the editor to let the user point at an object of the property's class.
void FPropertyItem::OnPickObject()
{
    TCHAR Command[256];
    UObjectProperty *ObjectProperty = CastChecked<UObjectProperty>(Property);
    appSprintf(Command, L"PICKOBJECT CLASS=%s", ObjectProperty->PropertyClass->GetName());
    if (OwnerProperties->NotifyHook)
        OwnerProperties->NotifyHook->NotifyExec(OwnerProperties, Command);
    Redraw();
    if (EditInline) {
        Collapse();
        Expand();
        if (Children.Num())
            Children(0)->Expand();
    }
}

// FPropertyItem::OnArrayInsert: puts an empty element before this one, in the array of every chosen object.
void FPropertyItem::OnArrayInsert()
{
    INT Index = 0;
    TArray<FArray *> Arrays;
    FArray *Array = (FArray *)GetReadAddress(Parent, Index, 1);
    do {
        Arrays(Arrays.Add()) = Array;
        Array = (FArray *)GetReadAddress(Parent, ++Index, 1);
    } while (Array);

    FTreeItem *ArrayItem = Parent;
    UProperty *ElementProperty = Property;
    INT ElementIndex = ArrayIndex;
    for (INT i = 0; i < Arrays.Num(); i++) {
        ((FArrayInsertion *)Arrays(i))->Insert(ElementIndex, 1, ElementProperty->GetSize());
        BYTE *Data = (BYTE *)Arrays(i)->Data;
        appMemzero(Data + ElementIndex * ElementProperty->GetSize(), ElementProperty->GetSize());
        ArrayItem->Collapse();
        ArrayItem->Expand();
        ArrayItem->NotifyChange();
    }
    Arrays.Empty();
}

// Scaffolding: the constructor is 0x19c40. This one only brings the table of the class into the file, through which
// the compiler reaches SendToControl.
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
