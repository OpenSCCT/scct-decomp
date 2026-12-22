// versus_game_service_room_update.cpp -- replaces a listed game room by its new description
//
// Class and member names are ours.
#include "versus_build.h"
#include "versus_game_service_room.h"

// FRoomDirectory::UpdateRoom: copies Room over the listed room with the same identity.
void FRoomDirectory::UpdateRoom(FRoomInfo *Room, bool bInvalidatePort)
{
    for (INT i = 0; i < NumRooms; i++) {
        FRoomInfo *Listed = &Rooms[i];
        if (Room->RoomId == Listed->RoomId && Room->GroupId == Listed->GroupId) {
            *Listed = *Room;
            if (bInvalidatePort)
                Listed->HostAddress.Port = 0xffff;
            return;
        }
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_UpdateRoom(FRoomDirectory *Directory, FRoomInfo *Room)
{
    Directory->UpdateRoom(Room, 0);
    Directory->UpdateRoom(Room + 1, 1);
}
