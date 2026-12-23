// ubi_client_cd_key_callbacks.cpp -- what the CD key service's library calls
//
// Each answer comes with a reply that says whether the request succeeded and why not. Names are
// ours.
#include "../build.h"
#include "../ubi/ubi_arrays.h"
#include "ubi_client.h"
#include "../ubi/ubi_globals.h"
#include "gameservice_subsystem.h"

// How the service answered a request.
struct FCDKeyReply {
    BYTE unk_0[4];
    BYTE bSucceeded;
    BYTE unk_5;
    _WORD Reason;
};

// FAKEMATCH: the original is a method of FUbiClient, 0x1758c0; service/ubi_client.h, which many
// other sources share, does not declare it.
__declspec(noinline) void NotifyCDKeyEvent(FUbiClient *Client, INT Event)
{
    Client->Owner->NotifyCDKeyEvent(Event);
}

// ActivationAnswer: the service has activated the client's key, or refused to.
void __stdcall ActivationAnswer(const FCDKeyReply *Reply, INT Unused,
    const FGlobalId *ActivationId, const FGlobalId *GlobalId)
{
    if (Reply->bSucceeded) {
        GUbiClient->ActivationId = *ActivationId;
        GUbiClient->GlobalId = *GlobalId;
        GUbiClient->SaveCDKey();
        NotifyCDKeyEvent(GUbiClient, EVTGS_CDKEY_RCV_ACTIVATION_ID);
        return;
    }
    switch (Reply->Reason) {
    case 1:
        if (!GUbiClient->bRenewing)
            GUbiClient->ActivateCDKey("", 1);
        else
            NotifyCDKeyEvent(GUbiClient, EVTGS_CDKEY_ERROR_TIMEOUT);
        break;
    case 2:
        NotifyCDKeyEvent(GUbiClient, EVTGS_CDKEY_ERROR_INVALID_CDKEY);
        break;
    case 3:
        if (!GUbiClient->bRenewing)
            GUbiClient->ActivateCDKey("", 1);
        else
            NotifyCDKeyEvent(GUbiClient, EVTGS_CDKEY_ERROR_NOT_CHALLENGED);
        break;
    case 4:
        NotifyCDKeyEvent(GUbiClient, EVTGS_CDKEY_ERROR_ALREADY_ONLINE);
        break;
    case 5:
        if (!GUbiClient->bRenewing)
            GUbiClient->ActivateCDKey("", 1);
        else
            NotifyCDKeyEvent(GUbiClient, EVTGS_CDKEY_ERROR_INTERNAL_ERROR);
        break;
    default:
        NotifyCDKeyEvent(GUbiClient, EVTGS_CDKEY_ERROR_INTERNAL_ERROR);
        break;
    }
}

// AuthorizationAnswer: the service lets the key's owner play, or does not.
void __stdcall AuthorizationAnswer(const FCDKeyReply *Reply, INT Unused, const FAuthId *AuthId)
{
    if (Reply->bSucceeded) {
        if (AuthId) {
            GUbiClient->SetAuthId(AuthId);
            if (GUbiClient->State == UBISTATE_Joining)
                GUbiClient->JoinRoom();
        } else {
            GUbiClient->NotifyOnLineEvent(EVTGS_CDKEY_ERROR_AUTH_GENERROR);
        }
        return;
    }
    switch (Reply->Reason) {
    case 1:
        if (!GUbiClient->bAuthorizingServer)
            GUbiClient->AuthorizeCDKey(1);
        else
            GUbiClient->NotifyOnLineEvent(EVTGS_CDKEY_ERROR_AUTH_TIMEOUT);
        break;
    case 2:
        GUbiClient->NotifyOnLineEvent(EVTGS_CDKEY_ERROR_AUTH_INVALIDCDKEY);
        break;
    case 4:
        GUbiClient->NotifyOnLineEvent(EVTGS_CDKEY_ERROR_AUTH_ALREADYONLINE);
        break;
    case 3:
    case 5:
        if (GUbiClient->bAuthorizingServer)
            GUbiClient->AuthorizeCDKey(1);
        else
            GUbiClient->NotifyOnLineEvent(EVTGS_CDKEY_ERROR_AUTH_GENERROR);
        break;
    default:
        GUbiClient->NotifyOnLineEvent(EVTGS_CDKEY_ERROR_AUTH_GENERROR);
        break;
    }
}

// ValidationAnswer: how the check of a player's key, or of this machine's, came out.
void __stdcall ValidationAnswer(const FCDKeyReply *Reply, INT Unused, const FAuthId *AuthId,
    INT Status, const FGlobalId *GlobalId)
{
    FAuthId OwnId;
    FUbiClient *Client = GUbiClient;
    Client->GetAuthId(&OwnId);
    BYTE bOwn = memcmp(&OwnId, AuthId, sizeof(FAuthId)) == 0;
    Client->SetPlayerGlobalId(AuthId, GlobalId);
    if (Reply->bSucceeded) {
        switch (Status) {
        case 2:
            Client->CheckCDKey(AuthId);
            if (bOwn)
                GUbiClient->NotifyOnLineEvent(EVTGS_CDKEY_ERROR_AUTH_VALIDCDKEY);
            break;
        default:
            if (bOwn)
                Client->NotifyOnLineEvent(EVTGS_CDKEY_ERROR_AUTH_INVALIDCDKEY);
            else
                Client->RefuseCDKey(AuthId, 2);
            break;
        }
        return;
    }
    switch (Reply->Reason) {
    case 1:
        if (bOwn)
            Client->NotifyOnLineEvent(EVTGS_CDKEY_ERROR_AUTH_TIMEOUT);
        else
            Client->RefuseCDKey(AuthId, 1);
        break;
    case 3:
        if (!Client->DisconnectCDKey(AuthId)) {
            if (bOwn)
                GUbiClient->NotifyOnLineEvent(EVTGS_CDKEY_ERROR_AUTH_INVALIDCDKEY);
            else
                GUbiClient->RefuseCDKey(AuthId, 3);
        }
        break;
    case 4:
        if (bOwn)
            Client->NotifyOnLineEvent(EVTGS_CDKEY_ERROR_AUTH_INVALIDCDKEY);
        else
            Client->RefuseCDKey(AuthId, 4);
        break;
    case 5:
        if (!Client->DisconnectCDKey(AuthId)) {
            if (bOwn)
                GUbiClient->NotifyOnLineEvent(EVTGS_CDKEY_ERROR_AUTH_INVALIDCDKEY);
            else
                GUbiClient->RefuseCDKey(AuthId, 5);
        }
        break;
    default:
        if (bOwn)
            Client->NotifyOnLineEvent(EVTGS_CDKEY_ERROR_AUTH_INVALIDCDKEY);
        else
            Client->RefuseCDKey(AuthId, 2);
        break;
    }
}

// PlayerStateQuestion: the service asks how far the check of a player has come.
void __stdcall PlayerStateQuestion(INT Unused, const FAuthId *AuthId)
{
    GUbiClient->AnswerAuthState(Unused, AuthId);
}

// Scaffolding for the link, not part of the unit.
void Escape(void *Address);
void Driver_CDKeyCallbacks()
{
    Escape(ActivationAnswer);
    Escape(AuthorizationAnswer);
    Escape(ValidationAnswer);
    Escape(PlayerStateQuestion);
}
