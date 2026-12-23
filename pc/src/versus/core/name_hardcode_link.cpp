// name_hardcode_link.cpp -- FName::Hardcode, linked in as context
//
// The body follows the unit versus-name-hardcode, so that the link gives it retail's register
// convention. noinline stands for the callers this link does not have. Never a unit of its own.

#include "../object/name_registry.h"
#include "name_table.h"
#include "array_add.h"

DWORD appStrihash(const TCHAR *Data);

inline INT appStrcmp(const TCHAR *A, const TCHAR *B)
{
    return wcscmp(A, B);
}

// FName::Hardcode
__declspec(noinline) void FName::Hardcode(FNameEntry *AutoName)
{
    for (INT i = FName::Names.Num(); i <= AutoName->Index; i++)
        FName::Names(FName::Names.Add(1)) = 0;

    if (FName::Names(AutoName->Index)
        && appStrcmp(FName::Names(AutoName->Index)->Name, AutoName->Name) == 0) {
        GMalloc->Free(AutoName);
        return;
    }
    FName::Names(AutoName->Index) = AutoName;

    INT Hash = appStrihash(AutoName->Name) & 4095;
    AutoName->HashNext = FName::NameHash[Hash];
    FName::NameHash[Hash] = AutoName;
}
