// versus_ubi_lobby_connection.h -- the ubi.com library's connections to its lobby servers

#ifndef VERSUS_UBI_LOBBY_CONNECTION_H
#define VERSUS_UBI_LOBBY_CONNECTION_H

#include "versus_ubi_connection.h"

#include "versus_ubi_address_map.h"

// The values of UbiAddress::unk_84 the functions write or compare. The names are invented.
enum LobbyServerState {
    SERVER_CLOSED = 0,
    SERVER_CONFIRMED = 2
};

// The lists AddMessage puts a message into. The names are invented.
enum {
    LIST_WAITING = 1,
    LIST_RECEIVED = 2
};

// A message for or from a server, kept in one of the two lists. The names are invented.
struct ServerMessage {
    static void* __stdcall operator new( size_t Size )
    {
        return UbiAllocate( Size );
    }

    static void __stdcall operator delete( void* Memory )
    {
        UbiRelease( Memory );
    }

    int RoomId;
    int ServerId;
    int Type;
    unsigned char Priority;
    clDataList* Data;
};

typedef ExtAlloc::list<ServerMessage*> ServerMessageList;

// LobbyConnection: the lobby client's connections to the lobby servers, with the address and the
// rooms of each. The name is invented, as are those of its members.
class LobbyConnection : public CConnectionList {
public:
    virtual ~LobbyConnection();

    bool SetRoomServer( int RoomId, int ServerId );
    bool SetLobbyServer( int RoomId, int ServerId );
    bool RemoveServer( int ServerId );
    void SendWaiting( int ServerId );
    bool CloseServer( int ServerId );
    bool ConfirmServer( int ServerId );
    void RemoveWaiting();
    void RemoveReceived();
    bool HasServer( int ServerId );
    bool IsConfirmed( int ServerId );
    void RemoveReceived( int ServerId );
    void RemoveReceived( int ServerId, int RoomId );
    void AddMessage( int Lists, int RoomId, int ServerId, unsigned char Type,
        unsigned char Priority, clDataList Data );
    bool SendToServer( int MessageType, int Priority, clDataList Data );
    bool AddServerAddress( int ServerId, const char* Name, unsigned short Port );

    ServerMessageList Waiting;
    ServerMessageList Received;
    UbiAddressMap Servers;
    char unk_bc[0x112];
    unsigned char unk_1ce[6];
    int unk_1d4;
    bool bServerConfirmed;
};

#endif
