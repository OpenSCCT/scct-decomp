// versus_gameservice_keys_link.cpp -- the client's CD key and identity functions as link context
//
// This file is never a unit of its own. The linker picks the registers a caller passes from the
// function it calls, so the functions of versus_gameservice_keys.cpp name this file as
// ltcg_context. The bodies follow the units of versus_ubi_client_*.cpp.
#include "versus_gameservice.h"

extern "C" int __cdecl memcmp(const void *A, const void *B, unsigned int Count);

struct FServiceAuthId {
    BYTE Bytes[20];
};

struct FServiceGlobalId {
    DWORD Words[4];
};

// What the CD key service needs to activate a key.
struct FServiceActivation {
    ANSICHAR Game[0x21];
    ANSICHAR Key[0x18];
};

// What the CD key service needs to let the owner of an activated key play.
struct FServiceAuthorization {
    FServiceGlobalId ActivationId;
    ANSICHAR         Key[0x18];
};

int __stdcall UnkFunc_10b357e0(void *Client, void *Game, const FServiceActivation *Request, INT Kind) throw();
int __stdcall UnkFunc_10b357f0(void *Client, void *Game, const FServiceAuthorization *Request, INT Kind);

FString FormatServiceBytes(UGameServiceSubsystem *Owner, const void *Bytes, INT Count);
void ParseServiceAuthId(UGameServiceSubsystem *Owner, FString Text, FServiceAuthId *AuthId);

// The members from 0x734 on: the CD key client, the key, the activation, the game's record.
struct FServiceKeys {
    void            *Client;
    ANSICHAR         Key[0x18];
    FServiceGlobalId ActivationId;
    FServiceGlobalId GlobalId;
    BYTE             Game[0x84];
    BYTE             bRenewing;
    BYTE             bAuthorizingServer;
};

// FGameServiceClient::GetAuthState (0x178620)
INT FGameServiceClient::GetAuthState(FString AuthIdText)
{
    FServiceAuthId Wanted;
    ParseServiceAuthId(Owner, AuthIdText, &Wanted);
    for (INT i = 0; i < unk_62c.Num(); i++) {
        if (memcmp(&Wanted, &unk_62c(i).unk_0[0x24], sizeof(FServiceAuthId)) == 0)
            return *(INT *)&unk_62c(i).unk_68[4];
    }
    return 0;
}

// FGameServiceClient::GetPlayerGlobalId (0x178ae0)
BYTE FGameServiceClient::GetPlayerGlobalId(FString PlayerName, void *GlobalId)
{
    for (INT i = 0; i < unk_62c.Num(); i++) {
        if (appStricmp(unk_62c(i).Name, *PlayerName) == 0) {
            *(FServiceGlobalId *)GlobalId = *(FServiceGlobalId *)&unk_62c(i).unk_0[0x38];
            return 1;
        }
    }
    return 0;
}

// FGameServiceClient::GetGlobalIdText (0x178c50)
FString FGameServiceClient::GetGlobalIdText()
{
    return FormatServiceBytes(Owner, &((FServiceKeys *)unk_734)->GlobalId, sizeof(FServiceGlobalId));
}

// FGameServiceClient::ActivateCdKey (0x177a40)
void FGameServiceClient::ActivateCdKey(FString Key, BYTE bRenew)
{
    FServiceKeys *Keys = (FServiceKeys *)unk_734;
    if (!Keys->Client)
        return;
    Keys->bRenewing = bRenew;
    INT Kind = 9;
    if (!bRenew) {
        Kind = 6;
        strncpy(Keys->Key, appToAnsi(*Key, 0), sizeof(Keys->Key));
    }
    FServiceActivation Request;
    strncpy(Request.Key, Keys->Key, sizeof(Request.Key));
    strncpy(Request.Game, "SPLINTERCELL3PCADVERS", sizeof(Request.Game));
    UnkFunc_10b357e0(Keys->Client, Keys->Game, &Request, Kind);
}

// FGameServiceClient::AuthorizeCDKey (0x177b40)
BYTE FGameServiceClient::AuthorizeCDKey(BYTE bServer)
{
    FServiceKeys *Keys = (FServiceKeys *)unk_734;
    if (!Keys->Client)
        return 0;
    Keys->bAuthorizingServer = bServer;
    INT Kind = 9;
    if (!bServer)
        Kind = 6;
    FServiceAuthorization Request;
    strncpy(Request.Key, Keys->Key, sizeof(Request.Key));
    Request.ActivationId = Keys->ActivationId;
    UnkFunc_10b357f0(Keys->Client, Keys->Game, &Request, Kind);
    return 1;
}

// FGameServiceClient::UnkFunc_10a78ca0 (0x178ca0)
void FGameServiceClient::UnkFunc_10a78ca0(BYTE bSet)
{
    unk_4b6 = bSet;
}

// FGameServiceClient::AuthorizeServerCDKey (0x178c80)
void FGameServiceClient::AuthorizeServerCDKey()
{
    UnkFunc_10a78ca0(0);
    unk_8c[0x429] = 1;
    AuthorizeCDKey(0);
}
