// versus_localized_prop_link.cpp -- LoadLocalizedProp, linked in as context
//
// Its callers pass three arguments in registers, as link-time code generation chose. The function
// is a unit of versus_vd2_item_0098.cpp; noinline stands for the callers this link does not have.
#include "versus_core_class.h"

const TCHAR *Localize(const TCHAR *Section, const TCHAR *Key, const TCHAR *Package,
    const TCHAR *LangExt, UBOOL bOptional);

// LoadLocalizedProp
__declspec(noinline) void LoadLocalizedProp(UProperty *Property, const TCHAR *IntName,
    const TCHAR *KeyName, FName Prefix, FName SectionName, BYTE *Data)
{
    if (Property->PropertyFlags & CPF_Localized) {
        const TCHAR *Value;
        if (Prefix.Index != NAME_None) {
            TCHAR Section[128];
            appSprintf(Section, L"%s.%s", Prefix, SectionName);
            Value = Localize(Section, KeyName, IntName, 0, 1);
        } else {
            Value = Localize(FName::Names(SectionName.Index)->Name, KeyName, IntName, 0, 1);
        }
        if (*Value)
            Property->ImportText(Value, Data, 0);
    }
}
