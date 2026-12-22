// versus_ubi_lobby_events.h -- what the lobby client of the ubi.com library tells the game
//
// clLobbyCallbacks, clLobbyCB, clDataList and clDataBin are named by the type information of the
// image. The client has none: its name and the names of its members are invented, as are the
// names of the callbacks. A reader carries the number of the message type it waits for.

#ifndef VERSUS_UBI_LOBBY_EVENTS_H
#define VERSUS_UBI_LOBBY_EVENTS_H

#include "versus_ubi_string.h"

namespace _STL {
    // The vector under clDataBin. Its destructor stays a call in the lobby client: the image
    // has it on its own, at 0x2bff70. With the body in sight the compiler drops exception
    // states around a clDataBin.
    template <>
    class vector<char, ExtAlloc::Allocator<char> >
        : public _Vector_base<char, ExtAlloc::Allocator<char> > {
    public:
        explicit vector( const ExtAlloc::Allocator<char>& Allocator = ExtAlloc::Allocator<char>() )
            : _Vector_base<char, ExtAlloc::Allocator<char> >( Allocator )
        {
        }

        ~vector();

        char* begin()
        {
            return _M_start;
        }

        const char* begin() const
        {
            return _M_start;
        }

        char* end()
        {
            return _M_finish;
        }

        const char* end() const
        {
            return _M_finish;
        }

        size_t size() const
        {
            return end() - begin();
        }

        void insert( char* Position, const char* First, const char* Last );
    };
}

#include "versus_ubi_connection.h"

// The numbers a member is given with, in message 0x47.
struct LobbyNumberList {
    char Name[0x21];
    unsigned short Count;
    int* Numbers;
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
        int unk_a4, int unk_a5, unsigned short unk_a6, const char* Address, const char* unk_a8,
        const char* unk_a9, const char* unk_a10, const char* unk_a11, char* Block, int BlockSize,
        int unk_a14, int unk_a15, int unk_a16, int unk_a17, const char* unk_a18,
        const char* unk_a19, int unk_a20 ) = 0;
    virtual void OnChildRoom( unsigned short Kind, const char* Name, int RoomId, int ServerId,
        int unk_a4, int unk_a5, unsigned short unk_a6, const char* Address, const char* unk_a8,
        const char* unk_a9, char* Block, int BlockSize, int unk_a12, int unk_a13, int unk_a14 ) = 0;
    virtual void OnRoomEx( unsigned short Kind, const char* Name, int RoomId, int ServerId,
        int unk_a4, int unk_a5, unsigned short unk_a6, const char* Address, const char* unk_a8,
        const char* unk_a9, const char* unk_a10, const char* unk_a11, char* Block, int BlockSize,
        int unk_a14, int unk_a15, int unk_a16, int unk_a17, const char* unk_a18,
        const char* unk_a19, int unk_a20 ) = 0;
    virtual void OnRoom( unsigned short Kind, const char* Name, int RoomId, int ServerId,
        int unk_a4, int unk_a5, unsigned short unk_a6, const char* Address, const char* unk_a8,
        const char* unk_a9, char* Block, int BlockSize, int unk_a12, int unk_a13, int unk_a14 ) = 0;
    virtual void UnkCallback_28() = 0;
    virtual void UnkCallback_2c() = 0;
    virtual void OnGroup( const char* Name, bool bFlag, int* Rooms, int Count, int ServerId,
        const char* First, const char* Second, unsigned short unk_a7, char* Block, int BlockSize,
        bool bSingle, unsigned short unk_ab ) = 0;
    virtual void OnMember( const char* Name, int RoomId, int ServerId ) = 0;
    virtual void UnkCallback_38() = 0;
    virtual void UnkCallback_3c() = 0;
    virtual void UnkCallback_40() = 0;
    virtual void OnAnswer2d( unsigned short Result, int First, int Second, int ServerId ) = 0;
    virtual void UnkCallback_48() = 0;
    virtual void UnkCallback_4c() = 0;
    virtual void UnkCallback_50() = 0;
    virtual void OnAnswer2e( unsigned short Result, int First, char* Block, int BlockSize, int Second,
        int ServerId ) = 0;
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
    virtual void OnMemberFlag( int RoomId, int ServerId, const char* Name, bool bFlag ) = 0;
    virtual void UnkCallback_80() = 0;
    virtual void UnkCallback_84() = 0;
    virtual void UnkCallback_88() = 0;
    virtual void OnMemberName( int RoomId, int ServerId, const char* Name ) = 0;
    virtual void UnkCallback_90() = 0;
    virtual void UnkCallback_94() = 0;
    virtual void UnkCallback_98() = 0;
    virtual void UnkCallback_9c() = 0;
    virtual void OnNamedBlock( const char* Name, char* Block, int BlockSize ) = 0;
    virtual void OnNameEntry( const char* Name, int First, int Second ) = 0;
    virtual void OnNameNumber( const char* Name, unsigned short Number ) = 0;
    virtual void OnNumberLists( int Number, unsigned char Result, int Error, LobbyNumberList* Lists,
        int Count ) = 0;
};

// clLobbyCB: the callbacks the library falls back on.
class clLobbyCB : public clLobbyCallbacks {
};

// The lobby client: the messages it hands to the callbacks.
class LobbyClient : public virtual ExtAlloc::OverrideAllocOperators {
public:
    bool OnMessage36();
    bool OnMessage35();
    bool OnMessage32();
    bool OnMessage33();
    bool OnMessage2d();
    bool OnMessage45();
    bool OnMessage2e();
    bool OnMessage38();
    bool OnMessage97();
    bool OnMessage40();
    bool OnMessage42();
    bool OnMessage6a();
    bool OnMessage47();

private:
    bool HasMessage() const { return Message != 0; }
    clDataList* GetData() const { return Message->Data; }
    clLobbyCB* GetCallbacks() const { return Callbacks; }
    int GetServerId() const { return Message->ServerId; }

    // WaitFor: makes the next message of a type the current one, or none.
    void WaitFor( int MessageType );

    bool ReadJoined( int* Parts, unsigned short* Kind, int* RoomId );
    int GetBlockSize( const clDataList* Data );
    unsigned short ReadLeft();

    // HasName: whether the names asked for hold a name, or there are none.
    bool HasName( const char* Name );

    bool ReadBlockSize( int* Size );
    bool ReadBinary( int* Number, int* ServerId, char* Buffer, const int* Size, char* Text,
        char* Second, unsigned short* Kind );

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

    unsigned char unk_04[4];
    CCurMessage* Message;
    CConnection* Router;
    unsigned char unk_10[4];
    clLobbyCB* Callbacks;
};

#endif
