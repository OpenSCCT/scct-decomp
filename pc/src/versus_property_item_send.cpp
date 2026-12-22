// versus_property_item_send.cpp -- what the controls of a property's line show
#include "versus_property_items.h"

// FAKEMATCH: the original is the plain Cast template. The link calls the copy for byte properties
// here and expands others; this template stands for the called one.
template <class T> __declspec(noinline) T *CalledCast(UObject *Object)
{
    return Object && Object->IsA(T::StaticClass()) ? (T *)Object : 0;
}

// FAKEMATCH: the original is UObject::IsA, which the link calls once here and expands elsewhere;
// this copy stands for the called one.
class UCalledObject : public UObject {
public:
    UBOOL CalledIsA(const UClass *Base) const;
};

__declspec(noinline) UBOOL UCalledObject::CalledIsA(const UClass *Base) const
{
    if (!Base)
        return 1;
    for (const UClass *Type = Class; Type; Type = Type->GetSuperClass())
        if (Type == Base)
            return 1;
    return 0;
}

// FPropertyItem::SendToControl
void FPropertyItem::SendToControl()
{
    ComboChanged = 0;
    BYTE *Value = GetReadAddress(this);
    if (EditControl) {
        TCHAR Text[4096] = L"";
        if (Value)
            GetPropertyText(Text);
        if (Cast<UFloatProperty>(Property) || Cast<UIntProperty>(Property)
            || (CalledCast<UByteProperty>(Property) && !CalledCast<UByteProperty>(Property)->Enum))
            EditControl->SetText(*Equation);
        else
            EditControl->SetText(Text);
        EditControl->SetSelection(0, appStrlen(Text));
    }
    if (TrackControl && Value)
        TrackControl->SetPos(*Value);
    if (ComboControl) {
        if (Cast<UBoolProperty>(Property)) {
            ComboControl->SetCurrent(
                Value ? (*(DWORD *)Value & ((UBoolProperty *)Property)->BitMask) != 0 : -1);
        } else if (Property->IsA(UByteProperty::StaticClass())) {
            ComboControl->SetCurrent(Value ? *Value : -1);
        } else if (((UCalledObject *)Property)->CalledIsA(UNameProperty::StaticClass())
            && Name == NAME_InitialState) {
            INT Index = Value ? ComboControl->FindString(**(FName *)Value) : 0;
            ComboControl->SetCurrent(Index < 0 ? 0 : Index);
        }
        ComboChanged = 0;
    }
}
