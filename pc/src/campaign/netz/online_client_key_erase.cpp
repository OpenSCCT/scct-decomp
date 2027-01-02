// online_client_key_erase.cpp -- forgets the CD key, and tells whether the player must type it
//
// All names are invented.
#include "online_client_keys.h"
#include "../core/config_cache.h"

extern FConfigCache *GConfig;

// EraseCdKey: takes the CD key out of the player's file.
void EraseCdKey()
{
    FString FileName;
    GetAccountsFileName(&FileName);
    GConfig->EmptySection(L"CDKEY", *FileName);
}

// COnlineClient::NeedsCdKey: whether the file lacks the CD key or its activation.
bool COnlineClient::NeedsCdKey()
{
    if (LoadCdKey() && LoadActivation()) {
        return false;
    }
    return true;
}
