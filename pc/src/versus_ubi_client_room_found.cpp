// versus_ubi_client_room_found.cpp -- the service describes a room to the ubi.com client
//
// Class, method and constant names are ours. The events are numbered: nothing names them.
#include "versus_ubi_arrays.h"
#include "versus_ubi_client_events.h"
#include "versus_gameservice_subsystem.h"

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
    if (Stats.unk_8[0] == RoomId && Stats.unk_8[2] == LobbyId) {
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
        Node->unk_4 = Stats.unk_8[1];
        Node->RoomId = Stats.unk_8[2];
        Node->GroupId = Stats.unk_8[0];
        appStrncpy(Node->Name, appFromAnsi(Name, 0), ROOM_NAME_LENGTH);
        Owner->Matches.Reset();
        Owner->Matches.AddItem(*Node);
        Owner->NotifyOnLineEvent(0x20);
    } else if (Stats.unk_38[0] == RoomId && Stats.unk_38[2] == LobbyId) {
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
        Node->unk_4 = Stats.unk_38[1];
        Node->RoomId = Stats.unk_38[2];
        Node->GroupId = Stats.unk_38[0];
        appStrncpy(Node->Name, appFromAnsi(Name, 0), ROOM_NAME_LENGTH);
        Owner->Matches.Reset();
        Owner->Matches.AddItem(*Node);
        Owner->NotifyOnLineEvent(0x6a);
    }
    INT Lobby = FindLobby(LobbyId, GroupId);
    if (Lobby == -1)
        return;
    for (FRoomNode *Node = (*Lobbies)(Lobby).Rooms.Begin();
         Node != (*Lobbies)(Lobby).Rooms.End(); Node = Node->Next) {
        if (Node->GroupId == RoomId) {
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
            bEvents[1] = 1;
            if (Info && InfoSize) {
                INT Ping = Node->Ping;
                appMemcpy(&Node->Ping, Info, Min(InfoSize, ROOM_INFO_SIZE));
                Node->Ping = Ping;
            }
            ((FRoomDirectory *)Owner)->UpdateRoom(Node, 0);
            if (Room.GroupId == RoomId) {
                BYTE bJoined = Room.unk_410;
                Room = *Node;
                Room.unk_410 = bJoined;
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
