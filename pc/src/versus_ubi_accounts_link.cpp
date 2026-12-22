// versus_ubi_accounts_link.cpp -- the list of accounts, linked in as context
//
// The body follows the unit versus-vd-1705c0. noinline stands for the callers this link does not
// have. Never a unit of its own.
#include "versus_build.h"
#include "versus_ubi_client.h"

// FUbiAccounts::Remove
__declspec(noinline) void FUbiAccounts::Remove(INT Index, INT Count)
{
    for (INT i = Index; i < Index + Count; i++)
        (&(*this)(i))->~FUbiAccount();
    FArray::Remove(Index, Count, sizeof(FUbiAccount));
}
