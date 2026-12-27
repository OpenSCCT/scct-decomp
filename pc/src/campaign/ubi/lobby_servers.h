// lobby_servers.h -- the ubi.com library's connections to the servers of its lobbies
//
// CLobbySrvConnectionList and its bases are named by the type information of the image. The names
// of the members are invented.

#ifndef CAMPAIGN_UBI_LOBBY_SERVERS_H
#define CAMPAIGN_UBI_LOBBY_SERVERS_H

#include "server_stl.h"

#include "address_map.h"
#include "connection.h"

// PendingMessage: a message that waits for its server, or for the game to read it.
struct PendingMessage {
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

typedef ExtAlloc::list<PendingMessage*> PendingMessages;

// CLobbySrvConnectionList: the lobby servers by their number, with the rooms that use each one.
class CLobbySrvConnectionList : public CConnectionList {
public:
    // The state of a server, in LobbyServerAddress::State.
    enum { ServerUnknown = 0, ServerAsked = 1, ServerClosing = 2 };

    // Where a message waits.
    enum { WaitsForServer = 1, WaitsForGame = 2 };

    CLobbySrvConnectionList( CConnection* InRouter );
    virtual ~CLobbySrvConnectionList();

    bool AddRoom( int RoomId, int ServerId );
    bool RemoveRoom( int RoomId, int ServerId );
    bool Tick();
    void FailMessages( int ServerId, int Error );
    bool CloseWhenEmpty( int ServerId );
    void SendWaiting( int ServerId );
    bool Connect( int ServerId, const char* InAddress, unsigned short InPort, char Flag,
        unsigned short LocalPort );
    bool AskAddress( int ServerId );
    bool Disconnect( int ServerId );
    void DisconnectAll();
    void Clear();
    void ClearSent();
    void ClearReceived();
    bool HasServer( int ServerId );
    CCurMessage* GetMessage();
    bool RemoveServer( int ServerId );
    bool RemoveAllServers();
    bool IsClosing( int ServerId );
    void RemoveReceived( int ServerId );
    void RemoveReceived( int ServerId, int RoomId );
    bool Send( int RoomId, int ServerId, int Type, int Priority, clDataList Data );
    void AddMessage( int Where, int RoomId, int ServerId, unsigned char Type,
        unsigned char Priority, clDataList Data );
    bool SendTo( int ServerId, int Type, int Priority, clDataList Data );
    bool SendToAllServers( int Type, int Priority, clDataList Data );
    bool AddServer( int ServerId, const char* InAddress, unsigned short InPort );
    bool SetAddress( int ServerId, const char* InAddress, unsigned short InPort );

    PendingMessages Sent;
    PendingMessages Received;
    UbiAddressMap Addresses;
    char UserName[0x10];
    char LocalAddress[0x81];
    char LocalNetmask[0x81];
    CConnection* Router;
    int EmptyTime;
    bool bClosing;
};

#endif
