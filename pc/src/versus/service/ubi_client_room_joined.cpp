// ubi_client_room_joined.cpp -- the answer to the ubi.com client's wish to join a room
//
// Class, method and constant names are ours.
#include "../ubi/ubi_arrays.h"
#include "ubi_client_events.h"
#include "../core/array_iterator.h"
#include "gameservice_subsystem.h"

// FUbiClient::JoinRoomAnswered
void FUbiClient::JoinRoomAnswered(BYTE Result, INT Reason, INT C, INT RoomId, INT LobbyId)
{
    if (Result == UBI_RESULT_Ok) {
        bInRoom = 1;
        for (TArrayIterator<FUbiLobby> Lobby(*Lobbies); Lobby.IsValid(); Lobby.Next()) {
            if (Lobby->LobbyId != LobbyId)
                ConfirmLobbyServer(Lobby->LobbyId);
        }
        Players.Empty(4);
        for (INT i = Invites.Num() - 1; i >= 0; i--) {
            if (Invites(i).RoomId == RoomId && Invites(i).LobbyId == LobbyId)
                Invites.Remove(i);
        }
        if (State == UBISTATE_Joining) {
            State = UBISTATE_Joined;
            EnterRoom();
        } else if (State == UBISTATE_Hosting) {
            HostedRoomId = RoomId;
            HostedLobbyId = LobbyId;
            SendLobbyRequest0f(RoomId, LobbyId);
        }
    } else {
        Room.bValid = 0;
        ResetAddressQueries();
        JoinFailed(Reason);
        State = UBISTATE_None;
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
