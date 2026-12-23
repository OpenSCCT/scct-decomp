#include "mgm_localize.h"
#include "../object/name_registry.h"
#include "../core/name_table.h"

const TCHAR *Localize(const TCHAR *Section, const TCHAR *Key, const TCHAR *Package);

const TCHAR *LocalizeMgm(FName Name)
{
    return Localize(GMgmLocalizationSection, FName::Names(Name.Index)->Name, GMgmLocalizationPackage);
}

const TCHAR *LocalizeMgm(FName Key, FName Section)
{
    return Localize(FName::Names(Section.Index)->Name, FName::Names(Key.Index)->Name, L"MagmaDynamic");
}
