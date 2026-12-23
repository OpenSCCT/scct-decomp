// versus_ubi_client_room_removed.cpp -- the ubi.com client learns that a room is gone
//
// Class, method and constant names are ours. The events are numbered: nothing names them.
#include "versus_ubi_arrays.h"
#include "versus_ubi_client_events.h"
#include "versus_array_iterator.h"
#include "versus_gameservice_subsystem.h"

// FUbiClient::RoomRemoved: a room closed, or a whole lobby.
void FUbiClient::RoomRemoved(INT RoomId, INT LobbyId)
{
    if (CurrentLobby >= 0 && Lobbies->Num() && CurrentLobby < Lobbies->Num()) {
        if (LobbyId == GetLobbyId()) {
            FRoomNode *Node = (*Lobbies)(CurrentLobby).Rooms.Begin();
            while (Node != (*Lobbies)(CurrentLobby).Rooms.End()) {
                if (Node->GroupId == RoomId) {
                    ((FRoomDirectory *)Owner)->UpdateRoom(Node, 1);
                    if (Room.unk_410 && Room.GroupId == RoomId && Room.RoomId == LobbyId) {
                        if (State == 4)
                            CheckWaitingCDKeys();
                        ResetAddressQueries();
                        Room.unk_410 = 0;
                        State = 0;
                        LeaveRoom();
                        Players.Reset();
                        Owner->NotifyMatchEvent(0x16);
                    }
                    Pinger.RemoveRoom(Node);
                    (*Lobbies)(CurrentLobby).Rooms.Remove(Node);
                    return;
                }
                Node = Node->Next;
            }
        }
        if (!unk_82c) {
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
                        Owner->NotifyMatchEvent(0x63);
                        if (Lobbies->Num() > 1)
                            JoinLobby(0);
                    } else if (i == WantedLobby) {
                        WantedLobby = -1;
                        Owner->NotifyMatchEvent(0x63);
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
