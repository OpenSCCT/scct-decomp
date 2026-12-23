// ubi_client.cpp -- what the ubi.com client does when the service calls it
//
// Class, method and constant names are ours.
#include "../ubi/ubi_arrays.h"
#include "ubi_client_events.h"
#include "../core/app_from_ansi.h"
#include "../ubi/ubi_globals.h"
#include "gameservice_subsystem.h"

enum { PLAYER_Waiting = 0x10 };            // FUbiPlayer::Flags
enum { ROOM_ConfirmPlayers = 0x1000 };     // FRoomInfo::Flags
enum { GAME_InProgress = 4 };              // AGameReplicationInfo::Flags

extern "C" int __cdecl strcmp(const char *A, const char *B);
#pragma intrinsic(strcmp)

// Set when the service was lost during a match, to be reported after it.

// Engine.GameReplicationInfo
class AGameReplicationInfo {
public:
    BYTE unk_0[0x310];
    BYTE Flags;                            // 0x310
};

// FUbiClient::OnRouterLost
void FUbiClient::OnRouterLost()
{
    BYTE bLoggedOn = Owner->CurrentAccount != -1;
    if (CurrentLobby != -1) {
        SendLeaveGroup((*Lobbies)(CurrentLobby).GroupId, (*Lobbies)(CurrentLobby).LobbyId);
        CurrentLobby = -1;
        WantedLobby = -1;
    }
    if (bLoggedOn && Owner->GameInfo && Owner->GameInfo->Flags & GAME_InProgress)
        GMatchCancelled = 1;
    if (LoginState)
        Owner->Logout(0);
    if (bLoggedOn && !GMatchCancelled)
        Owner->NotifyLogonEvent(EVTLIVE_LOGON_CONNECTIONLOST);
}

// FUbiClient::OnLobbyServerLeft
void FUbiClient::OnLobbyServerLeft(INT LobbyId)
{
    for (INT i = 0; i < Lobbies->Num(); i++) {
        if ((*Lobbies)(i).LobbyId == LobbyId) {
            if (CurrentLobby == i)
                CurrentLobby = -1;
            if (WantedLobby == i)
                WantedLobby = -1;
            Pinger.RemoveRoom((*Lobbies)(i).GroupId, (*Lobbies)(i).LobbyId);
            (*Lobbies)(i).Rooms.RemoveAll();
            break;
        }
    }
}

// FUbiClient::OnLeaveGroup
void FUbiClient::OnLeaveGroup(BYTE Result, INT Reason, INT GroupId, INT LobbyId)
{
    if (GroupId >= 0) {
        INT Lobby = FindLobby(LobbyId, GroupId);
        if (Lobby != -1 && Lobby == CurrentLobby) {
            FUbiLobby &Left = (*Lobbies)(Lobby);
            Pinger.RemoveAllRooms();
            Left.Rooms.RemoveAll();
        }
        if (Result == UBI_RESULT_Ok || Reason == 14 || Reason == 1)
            CurrentLobby = -1;
        else if (GroupId != 0 || LobbyId != 0)
            return;
        if (WantedLobby != -1) {
            FUbiLobby &Wanted = (*Lobbies)(WantedLobby);
            JoinLobby(FindLobby(Wanted.LobbyId, Wanted.GroupId));
        }
    }
}

// FUbiClient::OnStartMatch
void FUbiClient::OnStartMatch(BYTE Result, INT Reason, INT RoomId, INT ServerId)
{
    if (Result != UBI_RESULT_Ok) {
        Owner->GameInfo = 0;
        Owner->ResultsTimeout = GTimeNever;
        INT Event;
        if (Reason == 0x23)
            Event = EVTGS_MATCH_SUBMISSION_UNAVAILABLE;
        else
            Event = EVTGS_MATCH_GAMELOST;
        Owner->NotifyMatchEvent((BYTE)Event);
    }
}

// FUbiClient::ConfirmPlayers: tells the service when no player keeps the match waiting.
void FUbiClient::ConfirmPlayers()
{
    if (State == UBISTATE_Hosting && Room.Flags & ROOM_ConfirmPlayers) {
        INT i;
        INT Waiting = 0;
        for (i = 0; i < Players.Num(); i++)
            Waiting |= Players(i).Flags & PLAYER_Waiting;
        if (!Waiting) {
            for (i = Requests.Num() - 1; i >= 0; i--)
                if (Requests(i).Type == UBIREQ_CreateRoomAnswer)
                    break;
            if (i >= 0) {
                SendFinishMatch(Room.RoomId, GetLobbyId());
                Requests.Remove(i);
            }
        }
    }
}

// FUbiClient::OnStartGame
void FUbiClient::OnStartGame(BYTE Result, INT Reason, INT RoomId, INT LobbyId)
{
    if (Result == UBI_RESULT_Ok)
        SendGameReady(RoomId, LobbyId, 0, 0, 0, 0);
    else
        Owner->NotifyMatchEvent(EVTLIVE_MATCH_INVALID_MATCH);
}

// FUbiClient::OnGameReady
void FUbiClient::OnGameReady(BYTE Result, INT Reason, INT RoomId, INT LobbyId)
{
    if (Result == UBI_RESULT_Ok)
        Owner->NotifyOnLineEvent(EVTLIVE_MATCH_CREATED);
    else
        Owner->NotifyOnLineEvent(EVTLIVE_MATCH_INVALID_MATCH);
}

// FUbiClient::OnGameStarted
void FUbiClient::OnGameStarted(INT RoomId, INT LobbyId, ANSICHAR *Info, INT InfoSize,
    const ANSICHAR *Address, const ANSICHAR *LocalAddress, _WORD Port)
{
    if (State == UBISTATE_Hosting && LobbyId == GetLobbyId() && RoomId == Room.RoomId)
        SendGameConnected(RoomId, LobbyId);
}

// FUbiClient::OnGroupConfigUpdate
void FUbiClient::OnGroupConfigUpdate(INT RoomId, INT LobbyId, INT Flags)
{
    if (CurrentLobby != -1 && CurrentLobby < Lobbies->Num()
        && (*Lobbies)(CurrentLobby).LobbyId == LobbyId && RoomId < 0) {
        for (FRoomNode *Node = (*Lobbies)(CurrentLobby).Rooms.Begin();
             Node != (*Lobbies)(CurrentLobby).Rooms.End(); Node = Node->Next) {
            if (Node->RoomId == RoomId) {
                Node->Flags = Flags;
                if (Room.RoomId == RoomId)
                    Room.Flags = Flags;
                break;
            }
        }
    }
}

// FUbiClient::OnGetGroupInfo
void FUbiClient::OnGetGroupInfo(BYTE Result, INT Error, INT RoomId)
{
    if (Stats.InviteRoom.Room == RoomId)
        Owner->NotifyOnLineEvent(EVTGS_INVITE_MATCHNOTFOUND);
}

// FUbiClient::OnMatchStarted
void FUbiClient::OnMatchStarted(INT RoomId, INT LobbyId, INT Query)
{
    if (Room.bValid && RoomId == Room.RoomId && LobbyId == GetLobbyId()) {
        AddCreateRoomRequest(Query);
        SendPlayerMatchStarted(RoomId, LobbyId);
        CloseResults();
        OpenResults(Query);
        if (Owner->PlayerCount > 1 && State == UBISTATE_Hosting)
            Owner->ResultsTimeout = appSeconds() + 1.0;
        Scores.ArrayNum = 0;
    }
}

// FUbiClient::OnSubmitMatchResults
void FUbiClient::OnSubmitMatchResults(BYTE Result, INT Error, INT MatchId)
{
    if (!Owner->GameInfo)
        CreateRoomFailed();
}

// FUbiClient::OnKicked
void FUbiClient::OnKicked(INT RoomId, INT LobbyId, const ANSICHAR *Why)
{
    if (Room.bValid && RoomId == Room.RoomId && LobbyId == GetLobbyId()) {
        if (strcmp(Why, "CDKEY_INV") == 0)
            NotifyOnLineEvent(EVTGS_CDKEY_ERROR_AUTH_INVALIDCDKEY);
        else if (strcmp(Why, "CDKEY_TIMEOUT") == 0)
            NotifyOnLineEvent(EVTGS_CDKEY_ERROR_AUTH_TIMEOUT);
        else if (strcmp(Why, "CDKEY_USED") == 0)
            NotifyOnLineEvent(EVTGS_CDKEY_ERROR_AUTH_ALREADYONLINE);
        else
            GTravelNotifyObject->eventErrorEventLAN(0x10);
    }
}

// FUbiClient::OnKickPlayer
void FUbiClient::OnKickPlayer(BYTE Result, INT Reason, const ANSICHAR *Name, INT RoomId,
    INT LobbyId)
{
    if (Room.bValid && RoomId == Room.RoomId && LobbyId == GetLobbyId()
        && Result == UBI_RESULT_Ok)
        Owner->NotifyKickAck(0, Name);
}

// FUbiClient::OnRoomClosed
void FUbiClient::OnRoomClosed(INT RoomId, INT LobbyId, const ANSICHAR *Text)
{
    if (Room.bValid) {
        // FAKEMATCH: the original most likely tests Room.RoomId directly, as Kicked does; the
        // local sets the operand order of the comparison.
        INT CurrentRoom = Room.RoomId;
        if (RoomId == CurrentRoom && LobbyId == GetLobbyId()) {
            // FAKEMATCH: the original most likely calls through GTravelNotifyObject directly, as
            // Kicked does; the local sets the register it is loaded in.
            UTravelNotify *Notify = GTravelNotifyObject;
            Notify->eventErrorEventLAN(0x11);
        }
    }
}

// FUbiClient::OnBanPlayer
void FUbiClient::OnBanPlayer(BYTE Result, INT Reason, INT RoomId, INT LobbyId, const ANSICHAR *Name)
{
    if (Room.bValid && RoomId == Room.RoomId && LobbyId == GetLobbyId()
        && Result == UBI_RESULT_Ok)
        Owner->NotifyKickAck(1, Name);
}

// FUbiClient::OnPlayerStatusChanged
void FUbiClient::OnPlayerStatusChanged(const ANSICHAR *Name, _WORD Flags)
{
    if (Room.bValid) {
        for (INT i = 0; i < Players.Num(); i++) {
            if (appStricmp(Players(i).Name, appAnsiToText(Name, 0)) == 0) {
                Players(i).Flags = Flags;
                if (!(Flags & PLAYER_Waiting))
                    ConfirmPlayers();
                break;
            }
        }
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_Events(FUbiClient *Client, const ANSICHAR *Name, INT *Values)
{
    Client[0].ConfirmPlayers();
    Client[1].ConfirmPlayers();
    Client[0].Requests.Remove(Values[0], Values[1]);
}
FUbiClient *Driver_NewClient(UGameServiceSubsystem *Service)
{
    return new FUbiClient(Service);
}
