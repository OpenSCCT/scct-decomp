// load_localized.cpp -- an object's texts in the language of the player
#include "../core/app_text.h"
#include "../core/compiled_out_check.h"
#include "class.h"
#include "field_iterator.h"
#include "name.h"
#include "property.h"

extern UBOOL GIsEditor;

enum { CLASS_Localized = 0x20 };

// UObject::LoadLocalized (0x3db590): reads the properties that are marked for translation, in all but the editor. The
// file is named after the package, the section after the object or its class. Propagate reads those of the base
// classes first.
void UObject::LoadLocalized(UBOOL Propagate, UClass *InClass)
{
    if (!InClass)
        InClass = GetClass();
    if (!(InClass->ClassFlags & CLASS_Localized))
        return;
    if (GIsEditor)
        return;
    check(InClass);
    if (Propagate && InClass->GetSuperClass())
        LoadLocalized(Propagate, InClass->GetSuperClass());

    const TCHAR *Package = Index == -1 ? InClass->GetOuter()->GetName() : GetOuter()->GetName();
    const TCHAR *Section = Index == -1 ? InClass->GetName() : GetName();
    for (TFieldIterator<UProperty> It(InClass); It; ++It) {
        if (It->PropertyFlags & CPF_Localized) {
            for (INT i = 0; i < It->ArrayDim; i++) {
                const TCHAR *Key = *It->Name;
                TCHAR NumberedKey[256];
                if (It->ArrayDim != 1) {
                    appSprintf(NumberedKey, L"%s[%i]", It->GetName(), i);
                    Key = NumberedKey;
                }
                const TCHAR *Value = Localize(Section, Key, Package, 0, 1, 1);
                if (*Value)
                    It->ImportText(Value, (BYTE *)this + It->Offset + i * It->ElementSize, 0);
            }
        }
    }
}
