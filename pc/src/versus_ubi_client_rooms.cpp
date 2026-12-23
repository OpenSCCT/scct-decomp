// versus_ubi_client_rooms.cpp -- the ubi.com client keeps the list of the rooms of its lobby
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

// FUbiClient::RoomAdded
void FUbiClient::RoomAdded(INT A, const ANSICHAR *Name, INT RoomId, INT LobbyId, INT GroupId,
                           INT Flags, INT G, const ANSICHAR *Host, INT I, INT J,
                           const ANSICHAR *Version, const ANSICHAR *Game, const void *Info,
                           INT InfoSize, INT MaxPlayers, INT NumPlayers, INT Q, INT R,
                           const ANSICHAR *Address, const ANSICHAR *LocalAddress, INT Port)
{
    if (!Info)
        return;
    INT Lobby = FindLobby(LobbyId, GroupId);
    if (Lobby == -1)
        return;
    FRoomNode *Node = *(*Lobbies)(Lobby).Rooms.Add();
    appStrncpy(Node->Name, appFromAnsi(Name, 0), ROOM_NAME_LENGTH);
    Node->LevelRange = 100;
    Node->Reliability = -1;
    appMemcpy(&Node->Ping, Info, Min(InfoSize, ROOM_INFO_SIZE));
    Node->GroupId = RoomId;
    Node->RoomId = LobbyId;
    if (Node->bDedicated) {
        Node->NumPlayers = NumPlayers - 1;
        Node->MaxPlayers = MaxPlayers - 1;
    } else {
        Node->NumPlayers = NumPlayers;
        Node->MaxPlayers = MaxPlayers;
    }
    Node->unk_4 = GroupId;
    Node->Flags = Flags;
    Node->Port = Port;
    appStrncpy(Node->AddressText, appFromAnsi(Address, 0), ROOM_ADDRESS_LENGTH);
    appStrncpy(Node->LocalAddressText, appFromAnsi(LocalAddress, 0), ROOM_ADDRESS_LENGTH);
    appStrncpy(Node->HostName, appFromAnsi(Host, 0), ROOM_NAME_LENGTH);
    appStrncpy(Node->Version, appFromAnsi(Version, 0), ROOM_NAME_LENGTH);
    appStrncpy(Node->Game, appFromAnsi(Game, 0), ROOM_NAME_LENGTH);
    if (unk_90 == RoomId && unk_98 == LobbyId) {
        Room = *Node;
        ReadRoomStatus();
        Room.unk_410 = 1;
        unk_90 = 0;
        unk_98 = -1;
    }
    Pinger.AddRoom(Node);
    bEvents[1] = 1;
    ((FRoomDirectory *)Owner)->UpdateRoom(Node, 0);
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
