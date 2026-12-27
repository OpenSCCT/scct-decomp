// service_proxy.h -- the servers behind the ubi.com router and the services on them
//
// clProxyConnection, clProxyHandler and the containers are in the program's type information. The
// other names, and all member names, are invented after what the code does.

#ifndef CAMPAIGN_UBI_SERVICE_PROXY_H
#define CAMPAIGN_UBI_SERVICE_PROXY_H

#include "../lib/stlport/stlport_tree.h"
#include "connection.h"
#include "proxy_connection.h"

// ServiceMember: a service that runs on a server. guess: Kind and Group are its kind and its
// group; every search for a service compares them with the name.
struct ServiceMember {
    ServiceMember( const char* InName, unsigned short InKind, unsigned short InGroup )
    {
        strncpy( Name, InName, 0x20 );
        Name[0x20] = 0;
        Kind = InKind;
        Group = InGroup;
        bReady = false;
    }

    char Name[0x21];
    unsigned short unk_22;
    unsigned short Kind;
    unsigned short Group;
    bool bReady;
};

typedef ExtAlloc::map<unsigned short, ServiceMember, _STL::less<unsigned short> > ServiceMemberMap;

// ServiceServer: a server with its services. State is 0 when it is not connected, 1 when it was
// asked for and 2 when it is connected.
struct ServiceServer {
    char Address[0x81];
    unsigned short Port;
    unsigned char State;
    clProxyConnection* Connection;
    ServiceMemberMap Members;
    unsigned short OwnMember;
};

typedef ExtAlloc::map<unsigned short, ServiceServer, _STL::less<unsigned short> > ServiceServerMap;

// ServiceMessage: a message that waits to be sent to a server, or to be taken by the game.
struct ServiceMessage {
    static void* __stdcall operator new( size_t Size )
    {
        return UbiAllocate( Size );
    }

    static void __stdcall operator delete( void* Memory )
    {
        UbiRelease( Memory );
    }

    unsigned short Server;
    unsigned short Type;
    clDataList* Data;
};

typedef ExtAlloc::list<ServiceMessage*> ServiceMessageList;

// ServiceProxy: every server the router gave, with the messages that go in and out. Kind service is
// found by its name and the two numbers of ServiceMember.
class ServiceProxy : public virtual ExtAlloc::OverrideAllocOperators {
public:
    enum { QueueOutgoing = 1, QueueIncoming = 2 };

    ServiceProxy( CConnection* InRouter, clProxyHandler* InHandler, const char* InName,
        const char* InVersion );
    ~ServiceProxy();
    void SetReady( unsigned short Server );
    bool IsReady();
    unsigned short FindServerOf( const char* Name, unsigned short Kind, unsigned short Group );
    unsigned short FindActiveServerOf( const char* Name, unsigned short Kind,
        unsigned short Group );
    unsigned short FindService( unsigned short Server, const char* Name, unsigned short Kind,
        unsigned short Group );
    bool GetServiceName( unsigned short Server, char* Name );
    bool AddServer( unsigned short Server, const char* Address, unsigned short Port );
    bool RemoveServer( unsigned short Server );
    bool RemoveAllServers();
    bool AddService( unsigned short Server, const char* Name, int, unsigned short Kind,
        unsigned short Group );
    bool IsConnected( const char* Name, unsigned short Kind, unsigned short Group );
    bool SetServiceReady( unsigned short Server, unsigned short Member );
    bool RemoveService( unsigned short Server, unsigned short Member, bool bNotify );
    bool RemoveAllServices( unsigned short Server, bool bNotify );
    int Send( const char* Name, unsigned short Kind, unsigned short Group, unsigned short Type,
        clDataList* Data );
    bool Receive( const char* Name, unsigned short Kind, unsigned short Group, int Milliseconds );
    bool OpenService( const char* Name, unsigned short Kind, unsigned short Group );
    bool OpenServer( unsigned short Server );
    bool FailServer( unsigned short Id, int Error );
    void OnServerResult( unsigned short Server, unsigned short Result, int Error );
    bool FailService( const char* Name, unsigned short Kind, unsigned short Group );
    bool RemoveService( unsigned short Server, const char* Name, unsigned short Kind,
        unsigned short Group, bool bNotify );
    bool FailRequests( const char* Name, unsigned short Kind, unsigned short Group, int Error );
    void ClearOutgoing();
    void ClearIncoming();
    void Queue( int Flags, unsigned short Server, unsigned short Type, const clDataList& Data );
    bool SendQueued( unsigned short Server );
    void DropIncoming( unsigned short Server );
    CCurMessage* TakeMessage();
    void CloseService( const char* Name, unsigned short Kind, unsigned short Group );
    void Close( unsigned short Server );
    void CloseAll();
    bool HasServer( unsigned short Server );
    int Request( unsigned short Server, unsigned short Type, clDataList* Data );
    bool RequestFromAll( unsigned short Type, clDataList* Data );
    void Clear();

    // Send and Receive for a service whose two numbers are zero.
    int Send( const char* Name, unsigned short Type, clDataList* Data )
    {
        return Send( Name, 0, 0, Type, Data );
    }

    bool Receive( const char* Name, int Milliseconds )
    {
        return Receive( Name, 0, 0, Milliseconds );
    }

    unsigned short LastMember;
    CConnection* Router;
    clProxyHandler* Handler;
    ServiceMessageList Incoming;
    ServiceMessageList Outgoing;
    ServiceServerMap Servers;
    char Name[0x10];
    char Version[0x21];
};

#endif
