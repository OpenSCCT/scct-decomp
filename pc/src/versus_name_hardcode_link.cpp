// versus_name_hardcode_link.cpp -- FName::Hardcode, linked in as context
//
// The body follows the unit versus-name-hardcode, so that the link gives it retail's register
// convention. noinline stands for the callers this link does not have. Never a unit of its own.

#include "versus_name_registry.h"

DWORD appStrihash(const TCHAR *Data);

inline INT appStrcmp(const TCHAR *A, const TCHAR *B)
{
    return wcscmp(A, B);
}

// FName::Hardcode
__declspec(noinline) void FName::Hardcode(FNameEntry *AutoName)
{
    for (INT i = FName_Names.Num(); i <= AutoName->Index; i++)
        FName_Names(FName_Names.AddInline(1)) = 0;

    if (FName_Names(AutoName->Index)
        && appStrcmp(FName_Names(AutoName->Index)->Name, AutoName->Name) == 0) {
        GMalloc->Free(AutoName);
        return;
    }
    FName_Names(AutoName->Index) = AutoName;

    INT Hash = appStrihash(AutoName->Name) & 4095;
    AutoName->HashNext = FName_NameHash[Hash];
    FName_NameHash[Hash] = AutoName;
}
