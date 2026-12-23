// object_language_change.cpp -- reading an object's localized text again
//
// Only what this file uses of UObject is declared. The function is slot 20 of the vtable
// 0x10c0d710.
#include "object.h"


// UObject::LanguageChange: name invented from what it does.
void UObject::LanguageChange()
{
    LoadLocalized();
}

// Scaffolding for the link, not part of the unit: an object, so that the vtable is written.
void KeepObject(UObject *Object);
void Driver_LanguageChange()
{
    UObject Object;
    KeepObject(&Object);
}
