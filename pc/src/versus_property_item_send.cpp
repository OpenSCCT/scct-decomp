// versus_property_item_send.cpp -- what the controls of a property's line show
#include "versus_property_items.h"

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
            || (Cast<UByteProperty>(Property) && !Cast<UByteProperty>(Property)->Enum))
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
        } else if (Property->IsA(UNameProperty::StaticClass())
            && Name == NAME_InitialState) {
            INT Index = Value ? ComboControl->FindString(**(FName *)Value) : 0;
            ComboControl->SetCurrent(Index < 0 ? 0 : Index);
        }
        ComboChanged = 0;
    }
}
