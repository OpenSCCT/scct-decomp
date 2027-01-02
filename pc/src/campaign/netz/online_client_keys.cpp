// online_client_keys.cpp -- the online client and the CD key server
//
// All names are invented.
#include "online_client_callbacks.h"
#include "byte_copy.h"
#include <stdio.h>

// Unk_1095bb30: keeps the authorization for the session. guess: from its argument
void Unk_1095bb30(const BYTE *Id);

// Unk_10963c70: whether a player with this authorization is in the session. guess: from its use
UBOOL Unk_10963c70(const BYTE *Id);

// COnlineClient::SetCdKeyCallbacks: names the functions that take the answers.
void COnlineClient::SetCdKeyCallbacks()
{
    if (CdKeyProcess) {
        UbiCdKeySetActivationCallback(CdKeyProcess, OnCdKeyActivation);
        UbiCdKeySetAuthorizationCallback(CdKeyProcess, OnCdKeyAuthorization);
        UbiCdKeySetValidationCallback(CdKeyProcess, OnCdKeyValidation);
        UbiCdKeySetStatusCallback(CdKeyProcess, OnCdKeyStatus);
    }
}

// COnlineClient::ActivateWhenReady: sends the CD key with the next step of the client.
bool COnlineClient::ActivateWhenReady()
{
    PendingAction = PENDING_CdKey;
    RequestState = REQUEST_Activation;
    return true;
}

// COnlineClient::ReceiveAuthorization: with the permission of the CD key server the player enters
// the room or opens it.
void COnlineClient::ReceiveAuthorization(const CdKeyResult &Result, const UbiAddress *From,
                                         const BYTE *Id)
{
    if (Result.bSuccess) {
        CopyBytes(&Authorization, Id, sizeof(Authorization));
        bHasAuthorization = true;
        Unk_1095bb30(Id);
        switch (PendingAction) {
        case PENDING_JoinRoom:
            PendingAction = PENDING_None;
            SendJoinRoom(Join.RoomId, Lobby.ServerId, Join.Password, false,
                         appToAnsi(GOnlineVersionText), 0x1c0);
            break;
        case PENDING_CreateRoom:
            PendingAction = PENDING_None;
            SendCreateRoom(Lobby.GroupId, Lobby.ServerId, NewRoom.Name, GOnlineGameName, 5, 2, 0,
                           (const char *)&NewRoom.Match, sizeof(NewRoom.Match), 0, 0,
                           NewRoom.Password, appToAnsi(GOnlineVersionText), GOnlineGameVersion);
            break;
        }
    } else {
        PendingAction = PENDING_None;
        bHasAuthorization = false;
        SetError(ERRORFROM_CdKey, Result.Error, 1);
    }
}

// COnlineClient::ReceiveStatusQuestion: tells the CD key server whether a player is still there.
void COnlineClient::ReceiveStatusQuestion(const UbiAddress *From, const BYTE *Id)
{
    DWORD Status = 0;
    if (Unk_10963c70(Id)) {
        Status = 2;
    }
    UbiCdKeyAnswerStatus(CdKeyProcess, From, (BYTE *)Id, Status);
}

// COnlineClient::MakeHexText: writes bytes as digits. The caller frees the text.
char *COnlineClient::MakeHexText(const BYTE *Bytes, INT Count)
{
    INT Size = Count * 2 + 1;
    char *Text = (char *)GMalloc->Malloc(Size, L"GameService");
    if (!Text) {
        return Text;
    }

    appMemset(Text, 0, Size);
    for (INT i = 0; i < Count; i++) {
        if (Bytes[i] >= 0x10) {
            sprintf(Text, "%s%2x", Text, Bytes[i]);
        } else {
            sprintf(Text, "%s0%x", Text, Bytes[i]);
        }
    }
    return Text;
}

// COnlineClient::ForgetCheckedPlayers: tells the CD key server that the players have left.
bool COnlineClient::ForgetCheckedPlayers()
{
    if (!CdKeyProcess) {
        return false;
    }

    EnterCriticalSection(&GOnlineLock);
    std::list<FOnlineCheckedPlayer>::iterator i = CheckedPlayers.begin();
    while (i != CheckedPlayers.end()) {
        UbiCdKeyDisconnect(CdKeyProcess, &CdKeyServer, i->Authorization.Id);
        ++i;
    }
    CheckedPlayers.clear();
    LeaveCriticalSection(&GOnlineLock);
    return true;
}

// COnlineClient::IsPlayerChecked: whether the CD key server was asked about a player already.
bool COnlineClient::IsPlayerChecked(const FOnlineAuthorization *Id)
{
    EnterCriticalSection(&GOnlineLock);
    for (std::list<FOnlineCheckedPlayer>::iterator i = CheckedPlayers.begin();
         i != CheckedPlayers.end(); ++i) {
        if (appMemcmp(Id, &i->Authorization, sizeof(FOnlineAuthorization)) == 0) {
            LeaveCriticalSection(&GOnlineLock);
            return true;
        }
    }
    LeaveCriticalSection(&GOnlineLock);
    return false;
}
