// versus_ubi_lobby_servers.h -- the ubi.com library's connections to the servers of its lobbies
//
// CLobbySrvConnectionList and its bases are named by the type information of the image. The names
// of the members are invented. The connection classes are those of versus_ubi_connection.h; here
// a message's type and its priority are bytes, as the calls of this file pass them.

#ifndef VERSUS_UBI_LOBBY_SERVERS_H
#define VERSUS_UBI_LOBBY_SERVERS_H

#include "versus_ubi_server_stl.h"

#include "versus_ubi_address_map.h"
#include "versus_ubi_message_data.h"

// The types of message a queue looks into: a lobby message carries another type in its data, a
// success or a failure the type of the request it answers.
enum {
    MESSAGE_SUCCESS = 0x26,
    MESSAGE_FAILURE = 0x27,
    MESSAGE_LOBBY = 0xcc,
    MESSAGE_LOBBY_SERVER = 0xd1
};

// The library's empty string.
extern char unk_10c74eec[];

class clConnectElem;

// CCurMessage: a received message, its type and its data.
class CCurMessage : public virtual ExtAlloc::OverrideAllocOperators {
public:
    CCurMessage( unsigned char InType, const clDataList* InData, int InServerId );
    CCurMessage( const CCurMessage& Other );
    ~CCurMessage();

    unsigned char Type;
    clDataList* Data;
    int unk_0c;
    int unk_10;
    int unk_14;
    int ServerId;
};

// CConnection: a connection to one server.
class CConnection : public virtual ExtAlloc::OverrideAllocOperators {
public:
    CConnection();
    ~CConnection();

    bool Connect( const char* InAddress, unsigned short InPort, int unk_a2, int unk_a3, int InId,
        int InKind );
    bool Update();
    bool Send( unsigned char Type, unsigned char Priority, const clDataList* Data );
    bool SendSecure( unsigned char Type, unsigned char Priority, const clDataList* Data );
    CCurMessage* GetMessage();

    int GetId() const
    {
        return Id;
    }

    clConnectElem* Element;
    int Id;
    int Kind;
    char Address[0x84];
    int Port;
};

// CConnectionList: the connections to several servers, in the order of their numbers.
class CConnectionList : public clPointerList<CConnection*> {
public:
    CConnectionList();
    virtual ~CConnectionList();

    bool AddConnection( const char* InAddress, unsigned short InPort, int unk_a2, int unk_a3,
        int Id, int Kind );
    bool RemoveConnection( int Id );
    int Update();
    bool Send( int Id, unsigned char Type, unsigned char Priority, const clDataList* Data );
    bool SendToAll( unsigned char Type, unsigned char Priority, const clDataList* Data );
    CCurMessage* GetMessage();
    CConnection* FindConnection( int Id );

protected:
    clPointerList<CCurMessage*> Messages;
    char Address[0x81];
};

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
    // The state of a server, in its address's unk_84.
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
    bool SendToAllServers( int Type, int Priority, clDataList Data );
    bool AddServer( int ServerId, const char* InAddress, unsigned short InPort );
    bool SetAddress( int ServerId, const char* InAddress, unsigned short InPort );

    PendingMessages Sent;
    PendingMessages Received;
    UbiAddressMap Addresses;
    char UserName[0x10];
    char unk_cc[0x81];
    char unk_14d[0x81];
    CConnection* Router;
    int EmptyTime;
    bool bClosing;
};

#endif
