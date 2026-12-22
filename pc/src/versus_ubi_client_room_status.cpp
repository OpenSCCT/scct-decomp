// versus_ubi_client_room_status.cpp -- the ubi.com client tells the engine which room it is in
//
// Names are ours; those of the globals follow versus_travel.h.
#include "versus_build.h"
#include "versus_ubi_client.h"

extern INT GKnownRoom;                     // these three: the numbers of the player's room
extern INT GKnownLobby;
extern INT GKnownGroup;
extern INT _server_locked;
extern INT _server_punkbuster;
extern FString GKnownMapName;
extern FString GKnownServerName;

// FUbiClient::ReadRoomStatus
void FUbiClient::ReadRoomStatus()
{
    GKnownRoom = Room.GroupId;
    GKnownLobby = Room.RoomId;
    GKnownGroup = Room.unk_4;
    {
        FString MapName(Room.MapName);
        GKnownMapName = MapName;
    }
    GKnownServerName = Room.Name;
    _server_punkbuster = 0;
    _server_locked = Room.bLocked;
}

// Scaffolding for the link, not part of the unit.
void Driver_ReadRoomStatus(FUbiClient *Client)
{
    Client->ReadRoomStatus();
    Client->ReadRoomStatus();
}
void Driver_Addresses(INT **Addresses)
{
    Addresses[0] = &GKnownRoom;
    Addresses[1] = &GKnownLobby;
    Addresses[2] = &GKnownGroup;
    Addresses[3] = &_server_locked;
    Addresses[4] = &_server_punkbuster;
}
