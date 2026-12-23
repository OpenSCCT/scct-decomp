// versus_ubi_lobby_requests.h -- the lobby client of the ubi.com library: requests and answers

#ifndef VERSUS_UBI_LOBBY_REQUESTS_H
#define VERSUS_UBI_LOBBY_REQUESTS_H

#include "versus_ubi_message_data.h"

// A message taken from the lobby client's queue. Every member name is invented.
class LobbyMessage {
public:
    unsigned char unk_00[4];
    unsigned char Type;
    unsigned char unk_05[3];
    clDataList* Data;
    unsigned char unk_0c[0xc];
    int ServerId;
};

// clExtalloc_Override_Baseclass: gives an object a virtual destructor and the library's allocator.
class clExtalloc_Override_Baseclass : public virtual ExtAlloc::OverrideAllocOperators {
public:
    virtual ~clExtalloc_Override_Baseclass();
};

// clLobbyCallbacks: what the game implements to hear from the lobby. The class name is the
// original one (type information). It has 45 slots; the ones up to the last one used here are
// declared. The names of the functions are invented.
class clLobbyCallbacks {
public:
    virtual void UnkCallback_00() = 0;
    virtual void OnLobbyServerLeft( int ServerId ) = 0;
    virtual void OnDisconnected() = 0;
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
    virtual void OnPeerAddress( int RoomId, int ServerId, const char* Address,
        unsigned short Port ) = 0;
};

// clLobbyCB: the callbacks the library falls back on, which it owns.
class clLobbyCB : public clLobbyCallbacks, public virtual clExtalloc_Override_Baseclass {
};

class CConnection;

// The connection to a lobby server. Every name is invented.
class LobbyConnection {
public:
    bool Send( int ServerId, int RoomId, int MessageType, int Priority, clDataList Data );
    bool SendToServer( int MessageType, int Priority, clDataList Data );
    void SetRoomServer( int RoomId, int ServerId );
    void AddServer( int LobbyId, int ServerId );
    void SetLobbyServer( int LobbyId, int ServerId );
    void RemoveServer( int LobbyId );
    void Connect( int LobbyId, const char* Address, int Port, signed char Flag,
        unsigned short LocalPort );

    unsigned char unk_00[0xa0];
    clPointerList<CConnection*> Servers;
    unsigned char unk_ac[4];
    int unk_b0;
};

// The router connection the lobby client falls back on. Every name is invented.
class RouterConnection {
public:
    bool Send( int MessageType, int Priority, const clDataList& Data );
};

// The object the facade of the library holds at +0x158. Every name is invented; a request and a
// reader carry the number of their message type.
class LobbyClient {
public:
    bool SendRequest2c( int ServerId, int RoomId );
    bool SendRequest46( int ServerId, int RoomId );
    bool SendRequest0a( int ServerId, int RoomId, const char* First, const char* Second );
    bool SendRequest1f( int ServerId, int RoomId, signed char Flag4000, signed char Flag10,
        signed char Flag800, int First, int Second, const char* Text, const void* Block,
        int BlockSize, const void* SecondBlock, int SecondBlockSize );
    bool SendRequest1e( int ServerId, int RoomId, const clDataList* Data );
    bool SendRequest21( int ServerId, int RoomId, const void* Block, int BlockSize,
        const char* Text, unsigned short Number );
    bool SendRequest23( int ServerId, int RoomId );
    bool SendRequest22( int ServerId, int RoomId );
    bool SendRequest0f( int ServerId, int RoomId );
    bool SendRequest09( int ServerId, int RoomId, int Number );
    bool SendRequest24( int ServerId, int RoomId, const char* First, const char* Second );
    bool SendRequest28( int ServerId, int RoomId, const char* Text );
    bool SendRequest2a( const void* Block, int BlockSize );
    bool SendRequest6a( const char* Text );
    bool SendRequest6d( const char* Text );
    void ForgetName( const char* Name );

    // WaitFor: makes the next message of a type the current one, or none.
    void WaitFor( int MessageType );

    // CheckReply: whether the current message answers a request, with its result and error.
    bool CheckReply( unsigned short MessageType, unsigned char* Result, int* Error );

    // ReadRoom: takes the description of a room apart (0x2428f0, 0x242710).
    bool ReadRoom( const clDataList* Data, unsigned short* Kind, char* Name, int* RoomId,
        int* ServerId, int* Field_4, int* Field_5, unsigned short* Field_6, char* Address,
        char* Field_8, char* Field_9, void* Block, int BlockSize, int* Field_b, int* Field_c,
        int* Field_d );
    bool ReadRoom( const clDataList* Data, unsigned short* Kind, char* Name, int* RoomId,
        int* ServerId, int* Field_4, int* Field_5, unsigned short* Field_6, char* Address,
        char* Field_8, char* Field_9, char* Field_10, char* Field_11, void* Block,
        int BlockSize, int* Field_c, int* Field_d, int* Field_e, int* Field_f, char* Field_12,
        char* Field_13, int* Field_b );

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

    bool ReadAnswer09( unsigned char* Result, int* Number, int* Second );
    bool ReadBinary( int* Number, int* ServerId, char* Buffer, const int* Size, char* Text,
        char* Second, unsigned short* Kind );
    bool SetCallbacks( clLobbyCB* InCallbacks );
    bool CheckIdle();
    bool HandleAnswer12();
    bool HandleDisconnect();

    void SetConnected( bool bInConnected )
    {
        bConnected = bInConnected;
    }

    bool ReadAnswer17( unsigned char* Result, int* Error, char* Text, int* Number, int* ServerId );
    bool ReadAnswer18( unsigned char* Result, int* Error, char* Text, int* Number, int* ServerId );
    bool ReadLeave();
    bool ReadAnswer03( unsigned char* Result, int* Error );
    bool ReadAnswer37( int* LobbyId, int* ServerId );
    bool ReadAnswer0c( unsigned char* Result, int* Error, char* Text, int* Number, int* Second );
    bool ReadAnswer11( unsigned char* Result, int* Error, int* Number, int* ServerId );
    bool ReadAnswer3b( int* Number, int* ServerId, char* Text, char* Second, char* Third );
    bool ReadAnswer1b( unsigned char* Result, int* Error, char* Text, int* Number, int* ServerId );
    bool ReadAnswer0a( unsigned char* Result, int* Error, char* Text, int* Number, int* ServerId );
    bool ReadAnswer3d( int* Number, int* ServerId, char* Text );
    bool ReadAnswer39( int* Number, int* ServerId, int* Second );
    bool ReadAnswer0e( unsigned char* Result, int* Error, int* Number, int* ServerId, int* Second );
    bool ReadAnswer08( unsigned char* Result, int* Error, int* Number, int* ServerId );
    bool ReadAnswer3e( int* Number, int* ServerId, int* Second );
    bool ReadAnswer1f( unsigned char* Result, int* Error, int* Number, int* ServerId );
    bool ReadAnswer1e( unsigned char* Result, int* Error, int* Number );
    bool ReadAnswer20();
    bool ReadAnswer0f( unsigned char* Result, int* Error, int* Number, int* ServerId );
    bool ReadAnswer21( unsigned char* Result, int* Error, int* Number, int* ServerId );
    bool ReadAnswer29( unsigned char* Result, int* Error, int* Number, int* ServerId );
    bool ReadAnswer24( unsigned char* Result, int* Error, int* Number, int* ServerId, char* Text );
    bool ReadAnswer28( unsigned char* Result, int* Error, int* Number, int* ServerId, char* Text );
    bool ReadAnswer3f( int* Number, int* ServerId, char* Text );
    bool ReadAnswer41( int* Number, int* ServerId );
    bool ReadAnswer12( int* ServerId );
    bool ReadAnswer06( int* ServerId );
    bool ReadAnswer2a( unsigned char* Result, int* Error );

    unsigned char unk_00[8];
    LobbyMessage* Message;
    RouterConnection* Router;
    LobbyConnection* Connection;
    clLobbyCB* Callbacks;
    bool bUserCallbacks;
    bool bConnected;
    signed char Flag;
    unsigned char unk_1b;
    unsigned short LocalPort;
};

#endif
