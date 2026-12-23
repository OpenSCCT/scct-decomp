// ubi_client_cd_keys.cpp -- the ubi.com client's checks of the players' CD keys
//
// Class and method names are ours, taken from the data each routine handles.
#include "../build.h"
#include "../ubi/ubi_arrays.h"
#include "ubi_client.h"
#include "gameservice_subsystem.h"

// The CD key library.
int __stdcall UbiCdKeyValidate(void *Client, void *Game, const FAuthId *AuthId,
                               const ANSICHAR *Name, INT Version);
int __stdcall UbiCdKeyDisconnect(void *Client, void *Game, const FAuthId *AuthId);
int __stdcall UbiCdKeyAnswerState(void *Client, void *Game, const FAuthId *AuthId, INT State);

void StopServerReport();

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

// FUbiClient::AnswerAuthState: answers the CD key service's question about one identity.
void FUbiClient::AnswerAuthState(INT Unused, const FAuthId *InAuthId)
{
    if (State == UBISTATE_Joined || State == UBISTATE_Joining)
        return;
    INT Answer = 0;
    if (memcmp(InAuthId, &AuthId, sizeof(FAuthId)) == 0) {
        Answer = 2;
    } else {
        for (INT i = 0; i < Players.Num(); i++) {
            if (memcmp(InAuthId, &Players(i).AuthId, sizeof(FAuthId)) == 0) {
                Answer = Players(i).AuthState ? 2 : 1;
                break;
            }
        }
    }
    UbiCdKeyAnswerState(CDKeyClient, &CDKeyServer, InAuthId, Answer);
}

// FUbiClient::RefuseCDKey: removes the player whose CD key the service refused.
void FUbiClient::RefuseCDKey(const FAuthId *InAuthId, INT Reason)
{
    if (State != UBISTATE_Hosting)
        return;
    if (memcmp(InAuthId, &ActivationId, sizeof(FAuthId)) == 0)
        return;
    for (INT i = 0; i < Players.Num(); i++) {
        if (memcmp(InAuthId, &Players(i).AuthId, sizeof(FAuthId)) == 0) {
            const ANSICHAR *Text;
            switch (Reason) {
            case 1:
                Text = "CDKEY_TIMEOUT";
                break;
            case 4:
                Text = "CDKEY_USED";
                break;
            default:
                Text = "CDKEY_INV";
                break;
            }
            const ANSICHAR *Name = appToAnsi(Players(i).Name, 0);
            SendKickPlayer(Room.RoomId, GetLobbyId(), Name, Text);
            Players(i).AuthState = 0;
            return;
        }
    }
}

// FUbiClient::CheckWaitingCDKeys
void FUbiClient::CheckWaitingCDKeys()
{
    for (INT i = 0; i < Players.Num(); i++) {
        if (Players(i).AuthState == 2) {
            UbiCdKeyDisconnect(CDKeyClient, &CDKeyServer, &Players(i).AuthId);
            Players(i).AuthState = 1;
        }
    }
    UbiCdKeyDisconnect(CDKeyClient, &CDKeyServer, &AuthId);
    StopServerReport();
}

// FUbiClient::GetAuthId
void FUbiClient::GetAuthId(FAuthId *OutAuthId)
{
    *OutAuthId = AuthId;
}

// FUbiClient::SetAuthId
void FUbiClient::SetAuthId(const FAuthId *InAuthId)
{
    AuthId = *InAuthId;
    if (bAuthIdPending) {
        DisconnectedPlayers &= ~1;
        UbiCdKeyValidate(CDKeyClient, &CDKeyServer, InAuthId, UBI_CD_KEY_GAME_NAME, 3);
        bAuthIdPending = 0;
    }
}

// FUbiClient::SetPlayerGlobalId
void FUbiClient::SetPlayerGlobalId(const FAuthId *InAuthId, const FGlobalId *InGlobalId)
{
    for (INT i = 0; i < Players.Num(); i++) {
        if (memcmp(InAuthId, &Players(i).AuthId, sizeof(FAuthId)) == 0)
            Players(i).GlobalId = *InGlobalId;
    }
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

// FUbiClient::CheckCDKey: has a player's key checked; a listed player's waits for the next tick.
void FUbiClient::CheckCDKey(const FAuthId *InAuthId)
{
    if (memcmp(InAuthId, &AuthId, sizeof(FAuthId)) == 0)
        return;
    for (INT i = 0; i < Players.Num(); i++) {
        if (memcmp(InAuthId, &Players(i).AuthId, sizeof(FAuthId)) == 0) {
            Players(i).AuthState = 2;
            return;
        }
    }
    UbiCdKeyDisconnect(CDKeyClient, &CDKeyServer, InAuthId);
}

// FUbiClient::GetGlobalIdText
FString FUbiClient::GetGlobalIdText()
{
    return Owner->FormatBytes(&GlobalId, sizeof(GlobalId));
}

struct FCDKeyHeader { BYTE unk_0[4]; BYTE Kind; BYTE unk_5; _WORD Code; };
void ReportCDKeyError(FUbiClient *Client, INT Code);
// Scaffolding for the link, not part of the unit.
static FUbiClient *GUbiClient;
void __stdcall Driver_Status(FCDKeyHeader *Header, INT B, FAuthId *InAuthId, INT Result,
                             FGlobalId *InGlobalId)
{
    FAuthId Own;
    FUbiClient *Client = GUbiClient;
    Client->GetAuthId(&Own);
    BYTE bOwn = memcmp(&Own, InAuthId, sizeof(FAuthId)) == 0;
    Client->SetPlayerGlobalId(InAuthId, InGlobalId);
    if (Header->Kind) {
        if (Result == 2) {
            Client->CheckCDKey(InAuthId);
            if (bOwn) ReportCDKeyError(GUbiClient, EVTGS_CDKEY_ERROR_AUTH_VALIDCDKEY);
            return;
        }
    } else {
        switch (Header->Code) {
        case 1:
            if (bOwn) ReportCDKeyError(Client, EVTGS_CDKEY_ERROR_AUTH_TIMEOUT);
            else Client->RefuseCDKey(InAuthId, 1);
            return;
        case 2:
            if (!Client->DisconnectCDKey(InAuthId)) {
                if (bOwn) ReportCDKeyError(GUbiClient, EVTGS_CDKEY_ERROR_AUTH_INVALIDCDKEY);
                else GUbiClient->RefuseCDKey(InAuthId, 3);
            }
            return;
        case 4:
            if (bOwn) ReportCDKeyError(Client, EVTGS_CDKEY_ERROR_AUTH_INVALIDCDKEY);
            else Client->RefuseCDKey(InAuthId, 4);
            return;
        case 5:
            if (!Client->DisconnectCDKey(InAuthId)) {
                if (bOwn) ReportCDKeyError(GUbiClient, EVTGS_CDKEY_ERROR_AUTH_INVALIDCDKEY);
                else GUbiClient->RefuseCDKey(InAuthId, 5);
            }
            return;
        }
    }
    if (bOwn) ReportCDKeyError(Client, EVTGS_CDKEY_ERROR_AUTH_INVALIDCDKEY);
    else Client->RefuseCDKey(InAuthId, 2);
}
void __stdcall Driver_Question(INT A, FAuthId *InAuthId)
{
    GUbiClient->AnswerAuthState(A, InAuthId);
}
void Driver_Set(FUbiClient *C) { GUbiClient = C; }
void Driver_CDKeys(FUbiClient *Client, FAuthId *AuthId, FGlobalId *GlobalId, INT *Values,
                   FString *Texts)
{
    for (INT i = 0; i < 2; i++) {
        Values[0] = Client->GetAuthState(Texts[0]);
        Values[1] = Client->DisconnectCDKey(AuthId);
        Client->RefuseCDKey(AuthId, Values[2]);
        Client->CheckWaitingCDKeys();
        Client->GetAuthId(AuthId);
        Client->SetAuthId(AuthId);
        Client->SetPlayerGlobalId(AuthId, GlobalId);
        Values[3] = Client->GetPlayerGlobalId(Texts[1], GlobalId);
        Texts[2] = Client->GetGlobalIdText();
    }
    Values[1] = Client[1].DisconnectCDKey(AuthId + 1);
    Client[1].RefuseCDKey(AuthId + 1, Values[4]);
    Client[1].CheckWaitingCDKeys();
    Client[1].GetAuthId(AuthId + 1);
    Client[1].SetAuthId(AuthId + 1);
    Client[1].SetPlayerGlobalId(AuthId + 1, GlobalId + 1);
    Values[3] = Client[1].GetPlayerGlobalId(Texts[4], GlobalId + 1);
    Values[0] = Client[1].GetAuthState(Texts[3]);
    Texts[2] = Client[1].GetGlobalIdText();
}
