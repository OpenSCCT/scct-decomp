// versus_load_localized_struct.cpp -- a structure's localized properties, read from its file
#include "versus_core_class.h"

// Retail keeps these texts in writable data, apart from the pooled literals.
TCHAR LocalizedMemberArrayFormat[] = L"%s.%s[%d]";
TCHAR LocalizedMemberFormat[] = L"%s.%s";
TCHAR LocalizedArrayFormat[] = L"%s[%d]";

// LoadLocalizedStruct
__declspec(noinline) void LoadLocalizedStruct(UStruct *Struct, const TCHAR *IntName, FName Prefix,
    FName SectionName, FName KeyPrefix, BYTE *Data)
{
    for (TFieldIterator<UProperty, CLASS_IsAUProperty> It(Struct); It; ++It) {
        UProperty *Property = *It;
        UStruct *InnerStruct = 0;
        UBOOL bIsStruct = Property->IsA(UStructProperty::StaticClass());
        if (bIsStruct)
            InnerStruct = Cast<UStructProperty>(Property)->Struct;
        if (!bIsStruct && !(Property->PropertyFlags & CPF_Localized))
            continue;
        for (INT i = 0; i < Property->ArrayDim; i++) {
            BYTE *Value = Data + Property->Offset + i * Property->ElementSize;
            TCHAR Key[128];
            if (KeyPrefix != NAME_None) {
                if (Property->ArrayDim > 1) {
                    appSprintf(Key, LocalizedMemberArrayFormat, *KeyPrefix, Property->GetName(),
                        i);
                    LoadLocalizedProp(Property, IntName, Key, Prefix, SectionName, Value);
                } else {
                    appSprintf(Key, LocalizedMemberFormat, *KeyPrefix, Property->GetName());
                    LoadLocalizedProp(Property, IntName, Key, Prefix, SectionName, Value);
                }
            } else if (Property->ArrayDim > 1) {
                appSprintf(Key, LocalizedArrayFormat, Property->GetName(), i);
                LoadLocalizedProp(Property, IntName, Key, Prefix, SectionName, Value);
            } else if (bIsStruct) {
                LoadLocalizedStruct(InnerStruct, IntName, Prefix, SectionName,
                    Property->GetName(), Value);
            } else {
                // The array test is settled above and leaves no code. The registers of this call
                // show that its name came out of a choice, but not what the choice was.
                LoadLocalizedProp(Property, IntName,
                    Property->ArrayDim > 1 ? Key : Property->GetName(), Prefix, SectionName, Value);
            }
        }
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_LoadLocalizedStruct(UStruct *Struct, const TCHAR *IntName, FName A, FName B, FName C)
{
    LoadLocalizedStruct(Struct, IntName, A, B, C, 0);
    LoadLocalizedStruct(Struct, IntName, B, A, C, 0);
}
