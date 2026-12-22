// versus_ubi_lobby_block_event.h -- the lobby client of the ubi.com library, as message 0x38 needs it
//
// clLobbyCallbacks and clLobbyCB are named by the type information of the image. The client has
// none: its name and the names of its members are invented, as is the name of the callback. A
// reader carries the number of the message type it waits for.

#ifndef VERSUS_UBI_LOBBY_BLOCK_EVENT_H
#define VERSUS_UBI_LOBBY_BLOCK_EVENT_H

#include "versus_ubi_lobby_data.h"

// clLobbyCallbacks: what the game implements to hear from the lobby. It has 45 slots; the ones up
// to the one used here are declared.
class clLobbyCallbacks {
public:
    virtual void UnkCallback_00() = 0;
    virtual void UnkCallback_04() = 0;
    virtual void UnkCallback_08() = 0;
    virtual void UnkCallback_0c() = 0;
    virtual void UnkCallback_10() = 0;
    virtual void UnkCallback_14() = 0;
    virtual void UnkCallback_18() = 0;
    virtual void UnkCallback_1c() = 0;
    virtual void UnkCallback_20() = 0;
    virtual void UnkCallback_24() = 0;
    virtual void UnkCallback_28() = 0;
    virtual void UnkCallback_2c() = 0;
    virtual void UnkCallback_30() = 0;
    virtual void UnkCallback_34() = 0;
    virtual void UnkCallback_38() = 0;
    virtual void UnkCallback_3c() = 0;
    virtual void UnkCallback_40() = 0;
    virtual void UnkCallback_44() = 0;
    virtual void UnkCallback_48() = 0;
    virtual void UnkCallback_4c() = 0;
    virtual void UnkCallback_50() = 0;
    virtual void UnkCallback_54() = 0;
    virtual void UnkCallback_58() = 0;
    virtual void UnkCallback_5c() = 0;
    virtual void UnkCallback_60() = 0;
    virtual void UnkCallback_64() = 0;
    virtual void UnkCallback_68() = 0;
    virtual void UnkCallback_6c() = 0;
    virtual void UnkCallback_70() = 0;
    virtual void UnkCallback_74() = 0;
    virtual void OnBlock( int Number, int ServerId, char* Block, int BlockSize, const char* First,
        const char* Second, unsigned short Kind ) = 0;
};

// clLobbyCB: the callbacks the library falls back on.
class clLobbyCB : public clLobbyCallbacks {
};

// The lobby client: how it takes message 0x38 apart and hands it to the callbacks.
class LobbyClient : public virtual ExtAlloc::OverrideAllocOperators {
public:
    bool ReadBlockSize( int* Size );
    bool ReadBinary( int* Number, int* ServerId, char* Buffer, const int* Size, char* Text,
        char* Second, unsigned short* Kind );
    bool OnMessage38();

private:
    // WaitFor: makes the next message of a type the current one, or none.
    void WaitFor( int MessageType );

    unsigned char unk_04[4];
    CCurMessage* Message;
    unsigned char unk_0c[8];
    clLobbyCB* Callbacks;
};

#endif
