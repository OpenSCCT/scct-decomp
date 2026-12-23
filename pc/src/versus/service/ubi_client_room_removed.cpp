// ubi_client_room_removed.cpp -- the ubi.com client learns that a room is gone
//
// Class, method and constant names are ours.
#include "../ubi/ubi_arrays.h"
#include "ubi_client_events.h"
#include "../core/array_iterator.h"
#include "gameservice_subsystem.h"

// FUbiClient::RoomRemoved: a room closed, or a whole lobby.
void FUbiClient::RoomRemoved(INT RoomId, INT LobbyId)
{
    if (CurrentLobby >= 0 && Lobbies->Num() && CurrentLobby < Lobbies->Num()) {
        if (LobbyId == GetLobbyId()) {
            FRoomNode *Node = (*Lobbies)(CurrentLobby).Rooms.Begin();
            while (Node != (*Lobbies)(CurrentLobby).Rooms.End()) {
                if (Node->RoomId == RoomId) {
                    ((FRoomDirectory *)Owner)->UpdateRoom(Node, 1);
                    if (Room.bValid && Room.RoomId == RoomId && Room.LobbyId == LobbyId) {
                        if (State == UBISTATE_Hosting)
                            CheckWaitingCDKeys();
                        ResetAddressQueries();
                        Room.bValid = 0;
                        State = UBISTATE_None;
                        LeaveRoom();
                        ResetArray(Players);
                        Owner->NotifyMatchEvent(EVTLIVE_MATCH_TERMINATED);
                    }
                    Pinger.RemoveRoom(Node);
                    (*Lobbies)(CurrentLobby).Rooms.Remove(Node);
                    return;
                }
                Node = Node->Next;
            }
        }
        if (!bInRoom) {
            for (TArrayIterator<FUbiLobby> Lobby(*Lobbies); Lobby.IsValid(); Lobby.Next()) {
                if (Lobby->GroupId == RoomId && Lobby->LobbyId == LobbyId) {
                    INT i = Lobby.GetIndex();
                    Pinger.RemoveRoom(RoomId, LobbyId);
                    Lobbies->Remove(i);
                    if (i < CurrentLobby)
                        CurrentLobby--;
                    if (i < WantedLobby)
                        WantedLobby--;
                    if (i == CurrentLobby) {
                        CurrentLobby = -1;
                        Owner->NotifyMatchEvent(EVTGS_LOBBY_LOGOUT);
                        if (Lobbies->Num() > 1)
                            JoinLobby(0);
                    } else if (i == WantedLobby) {
                        WantedLobby = -1;
                        Owner->NotifyMatchEvent(EVTGS_LOBBY_LOGOUT);
                    }
                    return;
                }
            }
        }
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
