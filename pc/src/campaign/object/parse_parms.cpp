// parse_parms.cpp -- the properties of an object from a line of text
#include "../core/app_text.h"
#include "../core/compiled_out_check.h"
#include "class.h"
#include "field_iterator.h"
#include "name.h"
#include "property.h"

// VIEW: part of UObject, to be joined with object.h. UFactory::ParseParms in factory.h is this function.
class UParsedObject : public UObject {
public:
    void ParseParms(const TCHAR *Parms);
};

// UObject::ParseParms (0x3dbdb0): every property that the line names with an equals sign behind it, apart from those of
// UObject
void UParsedObject::ParseParms(const TCHAR *Parms)
{
    if (!Parms)
        return;
    for (TFieldIterator<UProperty> It(GetClass()); It; ++It) {
        if (It->GetOuter() != UObject::StaticClass()) {
            check(Parms);
            FString Value;
            if (Parse(Parms, *(FString(*It->Name) + L"="), Value))
                It->ImportText(*Value, (BYTE *)this + It->Offset, 1);
        }
    }
}
