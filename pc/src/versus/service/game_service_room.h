// game_service_room.h -- a game room as the ubi.com game service lists it
//
// The room record is 0x414 bytes; the lists carry it with two links ("[GAMESERVICE] New Room
// object" is the tag of the 0x41c byte allocation). Member names are ours.
#ifndef VERSUS_SERVICE_GAME_SERVICE_ROOM_H
#define VERSUS_SERVICE_GAME_SERVICE_ROOM_H

#include "../../unreal_types.h"

#define ROOM_PING_UNKNOWN 999999

// An internet address as text and as numbers.
struct FUbiAddress {
    void Clear()
    {
        Address = 0;
        Port = 0xffff;
        Text[0] = 0;
    }

    ANSICHAR Text[0x10];
    DWORD Address;                 // network byte order
    _WORD Port;                    // network byte order in a room, host order elsewhere
};

struct FRoomInfo {
    INT RoomId;                            // 0x0
    INT GroupId;                           // 0x4: the group the lobby belongs to
    INT LobbyId;                           // 0x8
    INT NumPlayers;                        // 0xc: guess: equal to MaxPlayers when the room is full
    INT MaxPlayers;                        // 0x10
    DWORD Flags;                           // 0x14
    INT Ping;                              // 0x18: milliseconds, or ROOM_PING_UNKNOWN
    INT GameMode;                          // 0x1c: 4 is the first one
    INT LadderGame;                        // 0x20
    INT MapAmateur;                        // 0x24
    INT HostLevel;                         // 0x28
    INT GameState;                         // 0x2c
    INT bSpyAvailable;                     // 0x30
    INT bSentryAvailable;                  // 0x34
    INT TimeRemaining;                     // 0x38
    ANSICHAR MapName[0x20];                // 0x3c
    ANSICHAR MapPublicName[0x20];          // 0x5c
    FUbiAddress LocalAddresses[3];         // 0x7c
    FUbiAddress HostAddress;               // 0xc4
    INT bPunkBuster;                       // 0xdc
    INT bLocked;                           // 0xe0
    signed char Reliability;               // 0xe4: percent, or -1
    BYTE unk_e5[0xe8 - 0xe5];
    INT LevelRange;                        // 0xe8: how far a player may be from HostLevel
    INT bTutorMode;                        // 0xec
    INT bAlternateMode;                    // 0xf0
    INT bDedicated;                        // 0xf4: the host takes a place without playing
    INT bGamesInARow;                      // 0xf8
    INT PlayerTime;                        // 0xfc
    TCHAR Name[0x21];                      // 0x100
    TCHAR HostName[0x21];                  // 0x142
    TCHAR AddressText[0x81];               // 0x184
    TCHAR LocalAddressText[0x81];          // 0x286
    INT Port;                              // 0x388
    TCHAR Game[0x21];                      // 0x38c
    TCHAR Version[0x21];                   // 0x3ce
    BYTE bValid;                           // 0x410: the client's own Room is one it is in or enters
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
