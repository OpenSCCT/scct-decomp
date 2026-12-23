#include "versus_mgm_localize.h"
#include "versus_name_registry.h"
#include "versus_core_name_table.h"

const TCHAR *Localize(const TCHAR *Section, const TCHAR *Key, const TCHAR *Package);

const TCHAR *LocalizeMgm(FName Name)
{
    return Localize(GMgmLocalizationSection, FName::Names(Name.Index)->Name, GMgmLocalizationPackage);
}

const TCHAR *LocalizeMgm(FName Key, FName Section)
{
    return Localize(FName::Names(Section.Index)->Name, FName::Names(Key.Index)->Name, L"MagmaDynamic");
}
