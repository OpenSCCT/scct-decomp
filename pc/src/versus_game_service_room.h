// versus_game_service_room.h -- a game room as the ubi.com game service lists it
//
// The room record is 0x414 bytes; the lists carry it with two links ("[GAMESERVICE] New Room
// object" is the tag of the 0x41c byte allocation). Member names are ours.
#ifndef VERSUS_GAME_SERVICE_ROOM_H
#define VERSUS_GAME_SERVICE_ROOM_H

#include "unreal_types.h"

#define ROOM_PING_UNKNOWN 999999

// An internet address as text and as numbers.
struct FUbiAddress {
    ANSICHAR Text[0x10];
    DWORD Address;                 // network byte order
    _WORD Port;                    // network byte order in a room, host order elsewhere
};

struct FRoomInfo {
    INT GroupId;                           // 0x0: guess: compared together with RoomId
    INT unk_4;                             // 0x4
    INT RoomId;                            // 0x8
    INT NumPlayers;                        // 0xc: guess: equal to MaxPlayers when the room is full
    INT MaxPlayers;                        // 0x10
    DWORD Flags;                           // 0x14
    INT Ping;                              // 0x18: milliseconds, or ROOM_PING_UNKNOWN
    BYTE unk_1c[0x2c - 0x1c];
    INT unk_2c;                            // 0x2c
    BYTE unk_30[0x3c - 0x30];
    ANSICHAR Name[0x40];                   // 0x3c
    FUbiAddress LocalAddresses[3];         // 0x7c
    FUbiAddress HostAddress;               // 0xc4
    BYTE unk_dc[0xe0 - 0xdc];
    INT bLocked;                           // 0xe0
    BYTE unk_e4[0x100 - 0xe4];
    TCHAR MapName[1];                      // 0x100: longer; its end is not known
    BYTE unk_102[0x410 - 0x102];
    BYTE unk_410;                          // 0x410
    BYTE unk_411[0x414 - 0x411];
};

// The rooms the player's lists show.
class FRoomDirectory {
public:
    void UpdateRoom(FRoomInfo *Room, bool bInvalidatePort);

    BYTE unk_0[0x48];
    FRoomInfo *Rooms;              // the storage of an array
    INT NumRooms;
};

#endif
