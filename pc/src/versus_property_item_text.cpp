// versus_property_item_text.cpp -- the value of a property as text
#include "versus_property_items.h"

TCHAR *appFromAnsi(const ANSICHAR *Str, TCHAR *UCh = 0);
const TCHAR *Localize(const TCHAR *Section, const TCHAR *Key, const TCHAR *Package,
    const TCHAR *LangExt = 0, UBOOL bOptional = 0);

// Localize, with a narrow section and key
inline const TCHAR *Localize(const ANSICHAR *Section, const ANSICHAR *Key, const TCHAR *Package,
    const TCHAR *LangExt = 0, UBOOL bOptional = 0)
{
    return Localize(appFromAnsi(Section), appFromAnsi(Key), Package, LangExt, bOptional);
}

// FPropertyItem::GetPropertyText: the caption of the class a driver property names, otherwise the
// value as the property itself exports it.
__declspec(noinline) void FPropertyItem::GetPropertyText(TCHAR *Text)
{
    if (Cast<UClassProperty>(Property) && !appStricmp(*Property->Category, L"Drivers")) {
        FString Value;
        FString Package;
        FString ClassName;
        const TCHAR *Configured =
            GConfig->GetStr(Property->GetOwnerClass()->GetPathName(), 0, *Property->GetFName(), 0);
        if (Configured)
            Value = Configured;
        if (Value.Split(L".", &Package, &ClassName))
            appStrcpy(Text, Localize(*ClassName, L"ClassCaption", *Package));
        else
            appStrcpy(Text, Localize("Language", "Language", L"Core", *Value));
    } else if (GetReadAddress(this)) {
        Property->ExportText(0, Text, GetReadAddress(this) - Property->Offset,
            GetReadAddress(this) - Property->Offset, 1);
    } else {
        appStrcpy(Text, L"");
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);

void Driver_Text(FPropertyItem **Items)
{
    TCHAR Text[4096];
    Items[0]->GetPropertyText(Text);
    Escape(Text);
    Items[1]->GetPropertyText(Text);
    Escape(Text);
}
