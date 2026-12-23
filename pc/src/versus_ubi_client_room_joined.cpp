// versus_ubi_client_room_joined.cpp -- the answer to the ubi.com client's wish to join a room
//
// Class, method and constant names are ours. The events are numbered: nothing names them.
#include "versus_ubi_arrays.h"
#include "versus_ubi_client_events.h"
#include "versus_array_iterator.h"
#include "versus_gameservice_subsystem.h"

// FUbiClient::JoinRoomAnswered
void FUbiClient::JoinRoomAnswered(BYTE Result, INT Reason, INT C, INT RoomId, INT LobbyId)
{
    if (Result == UBI_RESULT_Ok) {
        unk_82c = 1;
        for (TArrayIterator<FUbiLobby> Lobby(*Lobbies); Lobby.IsValid(); Lobby.Next()) {
            if (Lobby->LobbyId != LobbyId)
                UnkFunc_10b3cab0(Lobby->LobbyId);
        }
        Players.Empty(4);
        for (INT i = Invites.Num() - 1; i >= 0; i--) {
            if (Invites(i).GroupId == RoomId && Invites(i).RoomId == LobbyId)
                Invites.Remove(i);
        }
        if (State == 1) {
            State = 3;
            EnterRoom();
        } else if (State == 4) {
            unk_530 = RoomId;
            unk_534 = LobbyId;
            UnkFunc_10b3cc00(RoomId, LobbyId);
        }
    } else {
        Room.unk_410 = 0;
        ResetAddressQueries();
        JoinFailed(Reason);
        State = 0;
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
