// versus_gameservice_keys_link.cpp -- the client's CD key and identity functions as link context
//
// This file is never a unit of its own. The linker picks the registers a caller passes from the
// function it calls, so the functions of versus_gameservice_keys.cpp name this file as
// ltcg_context. The bodies are those of versus_ubi_client_*.cpp.
#include "versus_gameservice.h"

// What the service needs to activate a key.
struct FCDKeyActivation {
    ANSICHAR Game[0x21];
    ANSICHAR Key[0x18];
};

// What the service needs to let the owner of an activated key play.
struct FCDKeyAuthorization {
    FGlobalId ActivationId;
    ANSICHAR Key[0x18];
};

// The CD key library.
int __stdcall UnkFunc_10b357e0(void *Client, void *Game,
                               const FCDKeyActivation *Request, INT Kind) throw();
int __stdcall UnkFunc_10b357f0(void *Client, void *Game,
                               const FCDKeyAuthorization *Request, INT Kind);

// FUbiClient::GetAuthState: how far the check of the player with this identity has come.
INT FUbiClient::GetAuthState(FString AuthIdText)
{
    FAuthId Wanted;
    Owner->ParseAuthId(AuthIdText, &Wanted);
    for (INT i = 0; i < Players.Num(); i++) {
        if (memcmp(&Wanted, &Players(i).AuthId, sizeof(FAuthId)) == 0)
            return Players(i).AuthState;
    }
    return 0;
}

// FUbiClient::GetPlayerGlobalId
BYTE FUbiClient::GetPlayerGlobalId(FString Name, FGlobalId *OutGlobalId)
{
    for (INT i = 0; i < Players.Num(); i++) {
        if (appStricmp(Players(i).Name, *Name) == 0) {
            *OutGlobalId = Players(i).GlobalId;
            return 1;
        }
    }
    return 0;
}

// FUbiClient::GetGlobalIdText
FString FUbiClient::GetGlobalIdText()
{
    return Owner->FormatBytes(&GlobalId, sizeof(GlobalId));
}

// FUbiClient::ActivateCDKey: takes a new key, or renews the one the client has.
void FUbiClient::ActivateCDKey(FString Key, BYTE bRenew)
{
    if (!CDKeyClient)
        return;
    bRenewing = bRenew;
    INT Kind = 9;
    if (!bRenew) {
        Kind = 6;
        strncpy(CDKey, appToAnsi(*Key, 0), sizeof(CDKey));
    }
    FCDKeyActivation Request;
    strncpy(Request.Key, CDKey, sizeof(Request.Key));
    strncpy(Request.Game, UBI_CD_KEY_GAME_NAME, sizeof(Request.Game));
    UnkFunc_10b357e0(CDKeyClient, &CDKeyServer, &Request, Kind);
}

// FUbiClient::AuthorizeCDKey
BYTE FUbiClient::AuthorizeCDKey(BYTE bServer)
{
    if (!CDKeyClient)
        return 0;
    bAuthorizingServer = bServer;
    INT Kind = 9;
    if (!bServer)
        Kind = 6;
    FCDKeyAuthorization Request;
    strncpy(Request.Key, CDKey, sizeof(Request.Key));
    Request.ActivationId = ActivationId;
    UnkFunc_10b357f0(CDKeyClient, &CDKeyServer, &Request, Kind);
    return 1;
}

// FUbiClient::UnkFunc_10a78ca0
void FUbiClient::UnkFunc_10a78ca0(BYTE bSet)
{
    unk_4b6 = bSet;
}

// FUbiClient::AuthorizeServerCDKey
void FUbiClient::AuthorizeServerCDKey()
{
    UnkFunc_10a78ca0(0);
    bAuthIdPending = 1;
    AuthorizeCDKey(0);
}
