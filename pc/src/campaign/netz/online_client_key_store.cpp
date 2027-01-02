// online_client_key_store.cpp -- how the ubi.com client keeps the CD key in a file of the player
//
// The file is UbiAccounts.ini in the player's folder. Everything in it is scrambled and written as
// hexadecimal digits. The names of the section and of its entries are those of the file. All other
// names are invented.
#include "online_client_keys.h"
#include "../core/config_cache.h"
#include "../core/config_cache_ini.h"

extern FConfigCache *GConfig;

#define KEY_SECTION L"CDKEY"
#define SCRAMBLE_KEY (const BYTE *)"SomeMacAddress"
enum { SCRAMBLE_KEY_SIZE = 4 };             // no more of it is used

// GetAccountsFileName: the file that keeps the CD key.
void GetAccountsFileName(FString *FileName)
{
    TCHAR Folder[260];
    appGetWindowsProfileFolder(Folder);
    *FileName = FString::Printf(L"%s\\%s", Folder, L"UbiAccounts.ini");
}

// COnlineClient::LoadCdKey: takes the CD key from the file. false when it has none.
bool COnlineClient::LoadCdKey()
{
    // BUG: the size is that of half the text.
    TCHAR Text[0x80];
    appMemset(Text, 0, 0x80);
    FString FileName;
    GetAccountsFileName(&FileName);
    if (!GConfig->GetString(KEY_SECTION, L"KEYID", Text, 0x80, *FileName)) {
        bHasCdKey = false;
        return false;
    }

    char Key[0x18];
    ParseHexString(Text, (BYTE *)Key);
    Scramble((BYTE *)Key, 0x17, SCRAMBLE_KEY, SCRAMBLE_KEY_SIZE);
    Key[0x17] = 0;
    appStrcpy(CdKey.Key, Key);
    appStrcpy(Activation.Key, Key);
    bHasCdKey = true;
    return true;
}

// COnlineClient::LoadActivation: takes the number that the CD key server gave for the key.
bool COnlineClient::LoadActivation()
{
    FString FileName;
    GetAccountsFileName(&FileName);
    TCHAR Text[0x80];
    appMemset(Text, 0, 0x80);
    if (!GConfig->GetString(KEY_SECTION, L"ACTID", Text, 0x80, *FileName)) {
        bHasActivation = false;
        return false;
    }

    ParseHexString(Text, Activation.Id);
    Scramble(Activation.Id, sizeof(Activation.Id), SCRAMBLE_KEY, SCRAMBLE_KEY_SIZE);
    bHasActivation = true;
    return true;
}

// COnlineClient::LoadGlobalId: takes the number that stays the same for the key.
bool COnlineClient::LoadGlobalId()
{
    FString FileName;
    GetAccountsFileName(&FileName);
    TCHAR Text[0x80];
    appMemset(Text, 0, 0x80);
    if (!GConfig->GetString(KEY_SECTION, L"GLOID", Text, 0x80, *FileName)) {
        return false;
    }

    ParseHexString(Text, GlobalId.Id);
    Scramble(GlobalId.Id, sizeof(GlobalId.Id), SCRAMBLE_KEY, SCRAMBLE_KEY_SIZE);
    return true;
}
