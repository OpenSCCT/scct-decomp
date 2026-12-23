// versus_ubi_account.h -- an account of the ubi.com service that the player saved
//
// Class and member names are ours. The includer brings FString.
#ifndef VERSUS_UBI_ACCOUNT_H
#define VERSUS_UBI_ACCOUNT_H

#include "versus_build.h"
#include "unreal_types.h"

struct FUbiAccount {
    FString Name;
    FString Password;
    _WORD Flags;                   // bit 0: the password is not kept
};

#endif
