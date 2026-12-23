// ubi_client_player_info.cpp -- the service tells what it knows of a player
//
// Class, method and constant names are ours.
#include "../ubi/ubi_arrays.h"
#include "ubi_client_events.h"
#include "../core/app_from_ansi.h"
#include "../ubi/array_zero.h"
#include "gameservice_subsystem.h"

#define PLAYER_NAME_LENGTH 0x10

// FUbiClient::OnPlayerInfoChanged
void FUbiClient::OnPlayerInfoChanged(const ANSICHAR *Name, ANSICHAR *Info, INT Size)
{
    const FUbiPlayerInfo *Player = (const FUbiPlayerInfo *)Info;
    for (INT i = 0; i < Players.Num(); i++) {
        if (appStricmp(Players(i).Name, appAnsiToText(Name, 0)) == 0) {
            Players(i).AuthId = Player->AuthId;
            Players(i).Addresses[0].Address = Player->Addresses[0].Address;
            Players(i).Addresses[0].Port = Player->Addresses[0].Port;
            Players(i).Addresses[1].Address = Player->Addresses[1].Address;
            Players(i).Addresses[1].Port = Player->Addresses[1].Port;
            Players(i).Addresses[2].Address = Player->Addresses[2].Address;
            Players(i).Addresses[2].Port = Player->Addresses[2].Port;
            return;
        }
    }
}

// FUbiClient::OnGetPlayerGroup: a negative number names a group, any other a room.
void FUbiClient::OnGetPlayerGroup(const ANSICHAR *Name, INT GroupId, INT LobbyId)
{
    if (!GroupId)
        return;
    INT Index = -1;
    for (INT i = 0; i < Friends.Num(); i++) {
        if (_stricmp(Name, appToAnsi(Friends(i).Name, 0)) == 0) {
            Index = i;
            break;
        }
    }
    if (Index == -1) {
        FArray *List = &Friends;
        INT New = List->FArray::Add(1, sizeof(FUbiFriend));
        ZeroItems(*List, New, 1, sizeof(FUbiFriend));
        Index = New;
        appStrncpy(Friends(Index).Name, appAnsiToText(Name, 0), PLAYER_NAME_LENGTH);
        bListChanged[UBILIST_Friends] = 1;
    }
    if (GroupId > 0) {
        Friends(Index).LobbyId = LobbyId;
        Stats.FriendRoom.Group = GroupId;
    } else {
        Friends(Index).RoomId = GroupId;
        Stats.FriendRoom.Room = GroupId;
    }
    Stats.FriendRoom.Lobby = LobbyId;
    appStrncpy(Stats.PlayerName, appAnsiToText(Name, 0), PLAYER_NAME_LENGTH);
    if (GroupId < 0) {
        if (Room.bValid && LobbyId != Room.LobbyId)
            Owner->NotifyOnLineEvent(EVTLIVE_FRIEND_MATCHFOUND);
        else
            SendGetGroupInfo(GroupId, LobbyId, 0x40);
    }
}

// Scaffolding for the link, not part of the unit.
FUbiClient *Driver_NewClient(UGameServiceSubsystem *Service)
{
    return new FUbiClient(Service);
}
FMalloc **Driver_MallocAddress()
{
    return &GMalloc;
}
