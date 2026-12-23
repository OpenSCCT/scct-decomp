// ubi_client_room_found.cpp -- the service describes a room to the ubi.com client
//
// Class, method and constant names are ours.
#include "../ubi/ubi_arrays.h"
#include "ubi_client_events.h"
#include "gameservice_subsystem.h"

#define ROOM_NAME_LENGTH 0x21
#define ROOM_ADDRESS_LENGTH 0x81
#define ROOM_INFO_SIZE 0xe8                // the part of FRoomInfo from Ping on a host sends

inline INT Min(INT A, INT B)
{
    return A < B ? A : B;
}

// FUbiClient::RoomFound: the service describes a room it was asked for.
void FUbiClient::RoomFound(INT A, const ANSICHAR *Name, INT RoomId, INT LobbyId, INT GroupId,
                           INT Flags, INT G, const ANSICHAR *Host, INT I, INT J,
                           const ANSICHAR *Version, const ANSICHAR *Game, const void *Info,
                           INT InfoSize, INT MaxPlayers, INT NumPlayers, INT Q, INT R,
                           const ANSICHAR *Address, const ANSICHAR *LocalAddress, INT Port)
{
    if (Stats.FriendRoom.Room == RoomId && Stats.FriendRoom.Lobby == LobbyId) {
        Rooms.Init();
        Rooms.RemoveAll();
        FRoomNode *Node = Rooms.Begin();
        Node->Flags = Flags;
        if (Node->bDedicated) {
            Node->NumPlayers = NumPlayers - 1;
            Node->MaxPlayers = MaxPlayers - 1;
        } else {
            Node->MaxPlayers = MaxPlayers;
            Node->NumPlayers = NumPlayers;
        }
        Node->Port = Port;
        appStrncpy(Node->Game, appFromAnsi(Game, 0), ROOM_NAME_LENGTH);
        appStrncpy(Node->Version, appFromAnsi(Version, 0), ROOM_NAME_LENGTH);
        appStrncpy(Node->AddressText, appFromAnsi(Address, 0), ROOM_ADDRESS_LENGTH);
        appStrncpy(Node->LocalAddressText, appFromAnsi(LocalAddress, 0), ROOM_ADDRESS_LENGTH);
        if (Info && InfoSize)
            appMemcpy(&Node->Ping, Info, Min(InfoSize, ROOM_INFO_SIZE));
        Node->GroupId = Stats.FriendRoom.Group;
        Node->LobbyId = Stats.FriendRoom.Lobby;
        Node->RoomId = Stats.FriendRoom.Room;
        appStrncpy(Node->Name, appFromAnsi(Name, 0), ROOM_NAME_LENGTH);
        ResetArray(Owner->Matches);
        Owner->Matches.AddItem(*Node);
        Owner->NotifyOnLineEvent(EVTLIVE_FRIEND_MATCHFOUND);
    } else if (Stats.InviteRoom.Room == RoomId && Stats.InviteRoom.Lobby == LobbyId) {
        FriendRooms.Init();
        FriendRooms.RemoveAll();
        FRoomNode *Node = FriendRooms.Begin();
        Node->Flags = Flags;
        if (Node->bDedicated) {
            Node->MaxPlayers = MaxPlayers - 1;
            Node->NumPlayers = NumPlayers - 1;
        } else {
            Node->MaxPlayers = MaxPlayers;
            Node->NumPlayers = NumPlayers;
        }
        Node->Port = Port;
        appStrncpy(Node->Game, appFromAnsi(Game, 0), ROOM_NAME_LENGTH);
        appStrncpy(Node->Version, appFromAnsi(Version, 0), ROOM_NAME_LENGTH);
        appStrncpy(Node->AddressText, appFromAnsi(Address, 0), ROOM_ADDRESS_LENGTH);
        appStrncpy(Node->LocalAddressText, appFromAnsi(LocalAddress, 0), ROOM_ADDRESS_LENGTH);
        if (Info && InfoSize)
            appMemcpy(&Node->Ping, Info, Min(InfoSize, ROOM_INFO_SIZE));
        Node->GroupId = Stats.InviteRoom.Group;
        Node->LobbyId = Stats.InviteRoom.Lobby;
        Node->RoomId = Stats.InviteRoom.Room;
        appStrncpy(Node->Name, appFromAnsi(Name, 0), ROOM_NAME_LENGTH);
        ResetArray(Owner->Matches);
        Owner->Matches.AddItem(*Node);
        Owner->NotifyOnLineEvent(EVTGS_INVITE_MATCHFOUND);
    }
    INT Lobby = FindLobby(LobbyId, GroupId);
    if (Lobby == -1)
        return;
    for (FRoomNode *Node = (*Lobbies)(Lobby).Rooms.Begin();
         Node != (*Lobbies)(Lobby).Rooms.End(); Node = Node->Next) {
        if (Node->RoomId == RoomId) {
            Node->Flags = Flags;
            if (Node->bDedicated) {
                Node->MaxPlayers = MaxPlayers - 1;
                Node->NumPlayers = NumPlayers - 1;
            } else {
                Node->NumPlayers = NumPlayers;
                Node->MaxPlayers = MaxPlayers;
            }
            Node->Port = Port;
            appStrncpy(Node->Game, appFromAnsi(Game, 0), ROOM_NAME_LENGTH);
            appStrncpy(Node->Version, appFromAnsi(Version, 0), ROOM_NAME_LENGTH);
            appStrncpy(Node->AddressText, appFromAnsi(Address, 0), ROOM_ADDRESS_LENGTH);
            appStrncpy(Node->LocalAddressText, appFromAnsi(LocalAddress, 0), ROOM_ADDRESS_LENGTH);
            bListChanged[UBILIST_Rooms] = 1;
            if (Info && InfoSize) {
                INT Ping = Node->Ping;
                appMemcpy(&Node->Ping, Info, Min(InfoSize, ROOM_INFO_SIZE));
                Node->Ping = Ping;
            }
            ((FRoomDirectory *)Owner)->UpdateRoom(Node, 0);
            if (Room.RoomId == RoomId) {
                BYTE bWasValid = Room.bValid;
                Room = *Node;
                Room.bValid = bWasValid;
            }
            return;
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
