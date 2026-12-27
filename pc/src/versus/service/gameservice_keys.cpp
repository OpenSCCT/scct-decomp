// gameservice_keys.cpp -- the game service's CD keys, identities and version

#include "gameservice.h"

extern "C" __declspec(dllimport) char *__cdecl _itoa(int Value, char *Text, int Radix);

#define GAME_VERSION 167

// UGameServiceSubsystem::GetCurrentVersion
FString UGameServiceSubsystem::GetCurrentVersion()
{
    ANSICHAR Version[0x21];
    _itoa(GAME_VERSION, Version, 10);
    return FString(Version);
}

// UGameServiceSubsystem::ActivateCdKey
void UGameServiceSubsystem::ActivateCdKey(FString CdKeyId)
{
    Client->ActivateCDKey(CdKeyId, 0);
}

// UGameServiceSubsystem::GetCdKeyGlobalId
FString UGameServiceSubsystem::GetCdKeyGlobalId()
{
    return Client->GetGlobalIdText();
}

// UGameServiceSubsystem::AuthorizeServerCdKey
void UGameServiceSubsystem::AuthorizeServerCdKey()
{
    Client->AuthorizeServerCDKey();
}

// UGameServiceSubsystem::GetAuthState
INT UGameServiceSubsystem::GetAuthState(FString AuthIdText)
{
    return Client->GetAuthState(AuthIdText);
}

// UGameServiceSubsystem::GetPlayerGlobalId
BYTE UGameServiceSubsystem::GetPlayerGlobalId(FString PlayerName, void *GlobalId)
{
    return Client->GetPlayerGlobalId(PlayerName, (FGlobalId *)GlobalId);
}

// Scaffolding for the link, not part of the unit.
void Driver_Keys(UGameServiceSubsystem *Service, FString *Texts, void *GlobalId)
{
    Texts[0] = Service->UGameServiceSubsystem::GetCurrentVersion();
    Texts[1] = Service->UGameServiceSubsystem::GetCdKeyGlobalId();
    Service->UGameServiceSubsystem::ActivateCdKey(Texts[2]);
    Service->UGameServiceSubsystem::AuthorizeServerCdKey();
    Service->UGameServiceSubsystem::GetAuthState(Texts[3]);
    Service->UGameServiceSubsystem::GetPlayerGlobalId(Texts[4], GlobalId);
}

// This file is never a unit of its own. The linker picks the registers a caller passes from the
// function it calls, so the functions of service/gameservice_keys.cpp name this file as
// ltcg_context. The bodies are those of versus_ubi_client_*.cpp.

// The link reads the functions below as context. Other sources record them.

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
int __stdcall UbiCdKeyActivate(void *Client, void *Game,
                               const FCDKeyActivation *Request, INT Kind) throw();
int __stdcall UbiCdKeyAuthorize(void *Client, void *Game,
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
    UbiCdKeyActivate(CDKeyClient, &CDKeyServer, &Request, Kind);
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
    UbiCdKeyAuthorize(CDKeyClient, &CDKeyServer, &Request, Kind);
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
