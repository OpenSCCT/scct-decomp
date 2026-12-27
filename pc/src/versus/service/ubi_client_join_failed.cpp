// ubi_client_join_failed.cpp -- why the service did not let the player into a room
//
// The method's name is ours.
#include "../ubi/ubi_arrays.h"
#include "ubi_client_events.h"
#include "gameservice_subsystem.h"

// FUbiClient::JoinFailed: tells the player why.
void FUbiClient::JoinFailed(_WORD Reason)
{
    switch (Reason) {
    case 1:
        Owner->NotifyOnLineEvent(EVTGS_LOBBY_ERROR_GROUPNOTEXIST);
        break;
    case 2:
        Owner->NotifyOnLineEvent(EVTGS_LOBBY_ERROR_GAMENOTALLOWED);
        break;
    case 4:
        Owner->NotifyOnLineEvent(EVTGS_LOBBY_ERROR_SPECTATORNOTALLOWED);
        break;
    case 5:
        Owner->NotifyOnLineEvent(EVTGS_LOBBY_ERROR_NOMOREPLAYERS);
        break;
    case 6:
        Owner->NotifyOnLineEvent(EVTGS_LOBBY_ERROR_NOMORESPECTATORS);
        break;
    case 7:
        Owner->NotifyOnLineEvent(EVTGS_LOBBY_ERROR_NOMOREMEMBERS);
        break;
    case 8:
        Owner->NotifyOnLineEvent(EVTGS_LOBBY_ERROR_MEMBERNOTREGISTERED);
        break;
    case 9:
        Owner->NotifyOnLineEvent(EVTGS_LOBBY_ERROR_GAMEINPROGRESS);
        break;
    case 10:
        Owner->NotifyOnLineEvent(EVTGS_LOBBY_ERROR_WRONGGAMEVERSION);
        break;
    case 11:
        Owner->NotifyOnLineEvent(EVTGS_LOBBY_ERROR_PASSWORDNOTCORRECT);
        break;
    case 12:
        Owner->NotifyOnLineEvent(EVTGS_LOBBY_ERROR_ALREADYINGROUP);
        break;
    case 13:
        Owner->NotifyOnLineEvent(EVTGS_LOBBY_ERROR_NOTMASTER);
        break;
    case 14:
        Owner->NotifyOnLineEvent(EVTGS_LOBBY_ERROR_NOTINGROUP);
        break;
    case 15:
        Owner->NotifyOnLineEvent(EVTGS_LOBBY_ERROR_MINPLAYERSNOTREACH);
        break;
    case 16:
        Owner->NotifyOnLineEvent(EVTGS_LOBBY_ERROR_CONNECTADDCONNECTION);
        break;
    case 17:
        Owner->NotifyOnLineEvent(EVTGS_LOBBY_ERROR_CONNECTSENDLOGINMSG);
        break;
    case 18:
        Owner->NotifyOnLineEvent(EVTGS_LOBBY_ERROR_ERRORLOGINMESSAGE);
        break;
    case 19:
        Owner->NotifyOnLineEvent(EVTGS_LOBBY_ERROR_NOHOSTLOBBYSERVER);
        break;
    case 20:
        Owner->NotifyOnLineEvent(EVTGS_LOBBY_ERROR_LOBBYSRVDISCONNECTED);
        break;
    case 21:
        Owner->NotifyOnLineEvent(EVTGS_LOBBY_ERROR_INVALIDGROUPNAME);
        break;
    case 22:
        Owner->NotifyOnLineEvent(EVTGS_LOBBY_ERROR_INVALIDGAMETYPE);
        break;
    case 23:
        Owner->NotifyOnLineEvent(EVTGS_LOBBY_ERROR_NOMOREGAMEMODULE);
        break;
    case 24:
        Owner->NotifyOnLineEvent(EVTGS_LOBBY_ERROR_CREATENOTALLOWED);
        break;
    case 25:
        Owner->NotifyOnLineEvent(EVTGS_LOBBY_ERROR_GROUPCLOSE);
        break;
    case 26:
        Owner->NotifyOnLineEvent(EVTGS_LOBBY_ERROR_WRONGGROUPTYPE);
        break;
    case 27:
        Owner->NotifyOnLineEvent(EVTGS_LOBBY_ERROR_MEMBERNOTFOUND);
        break;
    case 30:
        Owner->NotifyOnLineEvent(EVTGS_LOBBY_ERROR_MATCHNOTEXIST);
        break;
    case 31:
        Owner->NotifyOnLineEvent(EVTGS_LOBBY_ERROR_MATCHNOTFINISHED);
        break;
    case 32:
        Owner->NotifyOnLineEvent(EVTGS_LOBBY_ERROR_GAMENOTINITIATED);
        break;
    case 33:
        Owner->NotifyOnLineEvent(EVTGS_LOBBY_ERROR_BEGINALREADYDONE);
        break;
    case 34:
        Owner->NotifyOnLineEvent(EVTGS_LOBBY_ERROR_MATCHALREADYFINISHEDFORYOU);
        break;
    case 35:
        Owner->NotifyOnLineEvent(EVTGS_LOBBY_ERROR_MATCHSCORESSUBMISSIONEVENTFAIL);
        break;
    case 36:
        Owner->NotifyOnLineEvent(EVTGS_LOBBY_ERROR_MATCHSCORESSUBMISSIONALREDYSENT);
        break;
    case 37:
        Owner->NotifyOnLineEvent(EVTGS_LOBBY_ERROR_MATCHRESULTSPROCESSNOTFINISHED);
        break;
    case 38:
        GTravelNotifyObject->eventErrorEventLAN(0x11);
        break;
    case 39:
        Owner->NotifyOnLineEvent(EVTGS_LOBBY_ERROR_PASSPORTFAIL);
        break;
    case 40:
        Owner->NotifyOnLineEvent(EVTGS_LOBBY_ERROR_NOTCREATOR);
        break;
    case 41:
        Owner->NotifyOnLineEvent(EVTGS_LOBBY_ERROR_GAMENOTFINISHED);
        break;
    case 42:
        Owner->NotifyOnLineEvent(EVTGS_LOBBY_ERROR_PASSPORTTIMEOUT);
        break;
    case 43:
        Owner->NotifyOnLineEvent(EVTGS_LOBBY_ERROR_PASSPORTNOTFOUND);
        break;
    case 44:
        Owner->NotifyOnLineEvent(EVTGS_LOBBY_ERROR_GROUPALREADYEXIST);
        break;
    default:
        Owner->NotifyOnLineEvent(EVTGS_LOBBY_ERROR_UNKNOWNERROR);
        break;
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_JoinFailed(FUbiClient *Client, const _WORD *Reasons)
{
    Client[0].JoinFailed(Reasons[0]);
    Client[1].JoinFailed(Reasons[1]);
}
void Driver_TravelNotify(ULANErrorHandler **Notify, const BYTE *Events)
{
    Notify[0]->eventErrorEventLAN(Events[0]);
    Notify[1]->eventErrorEventLAN(Events[1]);
}
