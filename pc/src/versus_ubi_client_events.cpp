// versus_ubi_client_events.cpp -- what the ubi.com client does when the service calls it
//
// Class, method and constant names are ours. The events are numbered: nothing names them.
#include "versus_ubi_client_events.h"
#include "versus_app_from_ansi.h"
#include "versus_ubi_globals.h"

enum { PLAYER_Waiting = 0x10 };            // FUbiPlayer::Flags
enum { ROOM_ConfirmPlayers = 0x1000 };     // FRoomInfo::Flags
enum { GAME_InProgress = 4 };              // AGameReplicationInfo::Flags

extern "C" int __cdecl strcmp(const char *A, const char *B);
#pragma intrinsic(strcmp)

// Set when the service was lost during a match, to be reported after it.

// TArray::Remove: the requests can own memory. The unit is in versus_ubi_client_tick_requests.cpp.
template<> void TArray<FUbiRequest>::Remove(INT Index, INT Count)
{
    for (INT i = Index; i < Index + Count; i++)
        (&(*this)(i))->~FUbiRequest();
    FArray::Remove(Index, Count, sizeof(FUbiRequest));
}

// FUbiClient::Disconnected
void FUbiClient::Disconnected()
{
    BYTE bLoggedOn = Owner->CurrentAccount != -1;
    if (CurrentLobby != -1) {
        UnkFunc_10b3cb00((*Lobbies)(CurrentLobby).GroupId, (*Lobbies)(CurrentLobby).LobbyId);
        CurrentLobby = -1;
        WantedLobby = -1;
    }
    if (bLoggedOn && Owner->GameInfo && Owner->GameInfo->Flags & GAME_InProgress)
        GMatchCancelled = 1;
    if (LoginState)
        Owner->Logout(0);
    if (bLoggedOn && !GMatchCancelled)
        Owner->NotifyLogonEvent(9);
}

// FUbiClient::LobbyClosed
void FUbiClient::LobbyClosed(INT LobbyId)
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

// FUbiClient::LeaveLobbyAnswered
void FUbiClient::LeaveLobbyAnswered(BYTE Result, INT Reason, INT GroupId, INT LobbyId)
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

// FUbiClient::StartMatchAnswered
void FUbiClient::StartMatchAnswered(BYTE Result, INT Reason, INT C, INT D)
{
    if (Result != UBI_RESULT_Ok) {
        Owner->GameInfo = 0;
        Owner->unk_90 = GTimeNever;
        INT Event;
        if (Reason == 0x23)
            Event = 0xa5;
        else
            Event = 0xa6;
        Owner->NotifyMatchEvent((BYTE)Event);
    }
}

// FUbiClient::ConfirmPlayers: tells the service when no player keeps the match waiting.
void FUbiClient::ConfirmPlayers()
{
    if (State == 4 && Room.Flags & ROOM_ConfirmPlayers) {
        INT i;
        INT Waiting = 0;
        for (i = 0; i < Players.Num(); i++)
            Waiting |= Players(i).Flags & PLAYER_Waiting;
        if (!Waiting) {
            for (i = Requests.Num() - 1; i >= 0; i--)
                if (Requests(i).Type == UBIREQ_CreateRoomAnswer)
                    break;
            if (i >= 0) {
                UnkFunc_10b3cb30(Room.GroupId, GetLobbyId());
                Requests.Remove(i);
            }
        }
    }
}

// FUbiClient::LockRoomAnswered
void FUbiClient::LockRoomAnswered(BYTE Result, INT Reason, INT RoomId, INT LobbyId)
{
    if (Result == UBI_RESULT_Ok)
        UnkFunc_10b3cbd0(RoomId, LobbyId, 0, 0, 0, 0);
    else
        Owner->NotifyMatchEvent(0x18);
}

// FUbiClient::UnlockRoomAnswered
void FUbiClient::UnlockRoomAnswered(BYTE Result, INT Reason, INT RoomId, INT LobbyId)
{
    if (Result == UBI_RESULT_Ok)
        Owner->NotifyOnLineEvent(0x15);
    else
        Owner->NotifyOnLineEvent(0x18);
}

// FUbiClient::RoomChanged
void FUbiClient::RoomChanged(INT RoomId, INT LobbyId, INT C, INT D, INT E, INT F, INT G)
{
    if (State == 4 && LobbyId == GetLobbyId() && RoomId == Room.GroupId)
        UnkFunc_10b3cbf0(RoomId, LobbyId);
}

// FUbiClient::RoomFlagsChanged
void FUbiClient::RoomFlagsChanged(INT RoomId, INT LobbyId, INT Flags)
{
    if (CurrentLobby != -1 && CurrentLobby < Lobbies->Num()
        && (*Lobbies)(CurrentLobby).LobbyId == LobbyId && RoomId < 0) {
        for (FRoomNode *Node = (*Lobbies)(CurrentLobby).Rooms.Begin();
             Node != (*Lobbies)(CurrentLobby).Rooms.End(); Node = Node->Next) {
            if (Node->GroupId == RoomId) {
                Node->Flags = Flags;
                if (Room.GroupId == RoomId)
                    Room.Flags = Flags;
                break;
            }
        }
    }
}

// FUbiClient::RoomNotFound
void FUbiClient::RoomNotFound(INT A, INT B, INT RoomId)
{
    if (Stats.unk_38[0] == RoomId)
        Owner->NotifyOnLineEvent(0x6b);
}

// FUbiClient::MatchStarted
void FUbiClient::MatchStarted(INT RoomId, INT LobbyId, INT Query)
{
    if (Room.unk_410 && RoomId == Room.GroupId && LobbyId == GetLobbyId()) {
        AddCreateRoomRequest(Query);
        UnkFunc_10b3cb80(RoomId, LobbyId);
        UnkFunc_10b3cb70();
        UnkFunc_10b3cb40(Query);
        if (Owner->unk_8c > 1 && State == 4)
            Owner->unk_90 = appSeconds() + 1.0;
        Scores.ArrayNum = 0;
    }
}

// FUbiClient::CreateMatchAnswered
void FUbiClient::CreateMatchAnswered(INT A, INT B, INT C)
{
    if (!Owner->GameInfo)
        CreateRoomFailed();
}

// FUbiClient::Kicked
void FUbiClient::Kicked(INT RoomId, INT LobbyId, const ANSICHAR *Why)
{
    if (Room.unk_410 && RoomId == Room.GroupId && LobbyId == GetLobbyId()) {
        if (strcmp(Why, "CDKEY_INV") == 0)
            NotifyOnLineEvent(0x9e);
        else if (strcmp(Why, "CDKEY_TIMEOUT") == 0)
            NotifyOnLineEvent(0x9d);
        else if (strcmp(Why, "CDKEY_USED") == 0)
            NotifyOnLineEvent(0xa0);
        else
            GTravelNotifyObject->eventErrorEventLAN(0x10);
    }
}

// FUbiClient::KickAnswered
void FUbiClient::KickAnswered(BYTE Result, INT Reason, const ANSICHAR *Name, INT RoomId,
                              INT LobbyId)
{
    if (Room.unk_410 && RoomId == Room.GroupId && LobbyId == GetLobbyId()
        && Result == UBI_RESULT_Ok)
        Owner->NotifyKickAck(0, Name);
}

// FUbiClient::RoomClosed
void FUbiClient::RoomClosed(INT RoomId, INT LobbyId, INT C)
{
    if (Room.unk_410) {
        // FAKEMATCH: the original most likely tests Room.GroupId directly, as Kicked does; the
        // local sets the operand order of the comparison.
        INT CurrentRoom = Room.GroupId;
        if (RoomId == CurrentRoom && LobbyId == GetLobbyId()) {
            // FAKEMATCH: the original most likely calls through GTravelNotifyObject directly, as
            // Kicked does; the local sets the register it is loaded in.
            UTravelNotify *Notify = GTravelNotifyObject;
            Notify->eventErrorEventLAN(0x11);
        }
    }
}

// FUbiClient::BanAnswered
void FUbiClient::BanAnswered(BYTE Result, INT Reason, INT RoomId, INT LobbyId,
                             const ANSICHAR *Name)
{
    if (Room.unk_410 && RoomId == Room.GroupId && LobbyId == GetLobbyId()
        && Result == UBI_RESULT_Ok)
        Owner->NotifyKickAck(1, Name);
}

// FUbiClient::PlayerFlagsChanged
void FUbiClient::PlayerFlagsChanged(const ANSICHAR *Name, _WORD Flags)
{
    if (Room.unk_410) {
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
