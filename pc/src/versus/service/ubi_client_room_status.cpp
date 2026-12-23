// ubi_client_room_status.cpp -- the ubi.com client tells the engine which room it is in
//
// Names are ours; those of the globals follow engine/travel.h.
#include "../build.h"
#include "../ubi/ubi_arrays.h"
#include "ubi_client.h"
#include "../object/known_match.h"
#include "../ubi/ubi_globals.h"
#include "travel_globals.h"

// FUbiClient::ReadRoomStatus
void FUbiClient::ReadRoomStatus()
{
    GKnownMatch = Room.RoomId;
    GKnownLobby = Room.LobbyId;
    GKnownGroup = Room.GroupId;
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
    Addresses[0] = &GKnownMatch;
    Addresses[1] = &GKnownLobby;
    Addresses[2] = &GKnownGroup;
    Addresses[3] = &_server_locked;
    Addresses[4] = &_server_punkbuster;
}
