// versus_ubi_lobby_room.h -- the ubi.com lobby client as the handler of a room sees it
//
// clLobbyCallbacks, clLobbyCB and clDataList are named by the type information of the image. The
// client has none: its name, the names of its members and those of the callbacks are invented.

#ifndef VERSUS_UBI_LOBBY_ROOM_H
#define VERSUS_UBI_LOBBY_ROOM_H

#include "versus_ubi_message_data.h"

// A message taken from the lobby client's queue.
class LobbyMessage {
public:
    unsigned char unk_00[4];
    unsigned char Type;
    unsigned char unk_05[3];
    clDataList* Data;
};

// clLobbyCallbacks: what the game implements to hear from the lobby. It has 45 slots; the ones up
// to the last one used here are declared.
class clLobbyCallbacks {
public:
    virtual void UnkCallback_00() = 0;
    virtual void UnkCallback_04() = 0;
    virtual void UnkCallback_08() = 0;
    virtual void UnkCallback_0c() = 0;
    virtual void UnkCallback_10() = 0;
    virtual void UnkCallback_14() = 0;
    virtual void OnChildRoomEx( unsigned short Kind, const char* Name, int RoomId, int ServerId,
        int Field_4, int Field_5, unsigned short Field_6, const char* Address,
        const char* Field_8, const char* Field_9, const char* Field_10, const char* Field_11,
        const void* Block, int BlockSize, int Field_c, int Field_d, int Field_e, int Field_f,
        const char* Field_12, const char* Field_13, int Field_b ) = 0;
    virtual void OnChildRoom( unsigned short Kind, const char* Name, int RoomId, int ServerId,
        int Field_4, int Field_5, unsigned short Field_6, const char* Address,
        const char* Field_8, const char* Field_9, const void* Block, int BlockSize, int Field_b,
        int Field_c, int Field_d ) = 0;
};

// clLobbyCB: the callbacks the library falls back on.
class clLobbyCB : public clLobbyCallbacks {
};

// The object the facade of the library holds at +0x158.
class LobbyClient {
public:
    // OnMessage36: hands the description of a room to the game.
    bool OnMessage36();

    // WaitFor: makes the next message of a type the current one, or none.
    void WaitFor( int MessageType );

    unsigned short ReadLeft();
    int GetBlockSize( const clDataList* Data );

    // HasName: whether the names asked for hold a name, or there are none.
    bool HasName( const char* Name );

    // EnterRoom: reads the description of a room and makes its server the room server.
    bool EnterRoom( const clDataList* Data, unsigned short* Kind, char* Name, int* RoomId,
        int* ServerId, int* Field_4, int* Field_5, unsigned short* Field_6, char* Address,
        char* Field_8, char* Field_9, void* Block, int BlockSize, int* Field_b, int* Field_c,
        int* Field_d );
    bool EnterRoom( const clDataList* Data, unsigned short* Kind, char* Name, int* RoomId,
        int* ServerId, int* Field_4, int* Field_5, unsigned short* Field_6, char* Address,
        char* Field_8, char* Field_9, char* Field_10, char* Field_11, void* Block,
        int BlockSize, int* Field_c, int* Field_d, int* Field_e, int* Field_f, char* Field_12,
        char* Field_13, int* Field_b );

    unsigned char unk_00[8];
    LobbyMessage* Message;
    unsigned char unk_0c[8];
    clLobbyCB* Callbacks;
};

#endif
