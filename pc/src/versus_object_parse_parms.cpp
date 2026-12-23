// versus_object_parse_parms.cpp -- sets an object's properties from a line of name=value pairs

#include "versus_property_core.h"
#include "versus_core_class.h"

UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, FString &Value);

extern UClass UObject_PrivateStaticClass;

// UObject::ParseParms, written with its object as a plain argument: retail passes both on the
// stack and the function removes them.
void __stdcall ParseParms(UObject *Object, const TCHAR *Parms)
{
    if (!Parms)
        return;
    for (TFieldIterator<UProperty, CLASS_IsAUProperty> It(Object->GetClass()); It; ++It) {
        // Properties of the object class itself keep their values.
        if (It->GetOuter() != &UObject_PrivateStaticClass) {
            FString Value;
            if (Parse(Parms, *(FString(It->GetName()) + L"="), Value))
                It->ImportText(*Value, (BYTE *)Object + It->Offset, 1);
        }
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_ParseParms(UObject **Objects, const TCHAR *Parms)
{
    ParseParms(Objects[0], Parms);
    ParseParms(Objects[1], Parms + 1);
}
