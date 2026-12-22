// versus_ubi_service_proxy.h -- the servers behind the ubi.com router, on STLport's containers
//
// clGSMessage, clProxyConnection, clData, clDataList and the containers are in the program's type
// information. ServiceProxy and every member name are invented.
//
// guess: ServiceProxy is the class versus_ubi_group_manager.h calls UbiGroupManager; its callers
// know it under this name, and a group is one server. Only what ServiceProxy::FailServer needs is
// declared. Here a tree iterator is made from a node of its own type, as STLport 4.5 has it.

#ifndef VERSUS_UBI_SERVICE_PROXY_H
#define VERSUS_UBI_SERVICE_PROXY_H

#include "versus_stlport_containers.h"

// clData: the base of every piece of data.
class clData : public virtual ExtAlloc::OverrideAllocOperators {
public:
    enum Type {
        List = 3
    };

    clData( Type InType )
        : DataType( InType )
    {
    }

    virtual ~clData()
    {
    }

    virtual void Format( clDataText& Output, unsigned Indent ) const = 0;
    virtual void FormatAll( clDataText& Output, unsigned Indent ) const = 0;
    virtual void AppendText( clDataText& Output ) const = 0;
    virtual void Print() const = 0;
    virtual unsigned ByteSize() const = 0;

private:
    Type DataType;
};

// clDataList: a list of data; what every message is.
class clDataList : public clData, public clPointerList<clData*> {
public:
    clDataList()
        : clData( List )
    {
    }

    virtual ~clDataList()
    {
    }

    virtual void Format( clDataText& Output, unsigned Indent ) const;
    virtual void FormatAll( clDataText& Output, unsigned Indent ) const;
    virtual void AppendText( clDataText& Output ) const;
    virtual void Print() const;
    virtual unsigned ByteSize() const;
    virtual unsigned Count() const;

    // Add: puts a number, written as text, or a copy of a list at the end.
    void Add( const int& Value );
    void Add( const clDataList& Value );

    // The number at an index: false when there is none or it is of another type.
    bool GetNumber( int* Value, unsigned Index ) const;
};

class CConnection;
class clProxyHandler;
class clProxyConnection;

// ServiceMember: a service that runs on a server.
struct ServiceMember {
    char Name[0x21];
    unsigned short unk_22;
    unsigned short unk_24;
    unsigned short unk_26;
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

// ServiceMessage: a message that waits to be sent to a server, or to be taken by the game. The
// library's allocator holds it.
struct ServiceMessage {
    unsigned short Server;
    unsigned short Type;
    clDataList* Data;
};

typedef ExtAlloc::list<ServiceMessage*> ServiceMessageList;

// ServiceProxy: every server the router gave, with the messages that go in and out.
class ServiceProxy : public virtual ExtAlloc::OverrideAllocOperators {
public:
    enum { MessageService = 0xcc };
    enum { ResultFailed = 0x27 };
    enum { QueueIncoming = 2 };

    ServiceProxy( CConnection* InRouter, clProxyHandler* InHandler, const char* InName,
        const char* InPassword );
    bool FailServer( unsigned short Id, int Error );
    void Queue( int Flags, unsigned short Server, unsigned short Type, const clDataList& Data );
    void DropIncoming( unsigned short Server );

    unsigned short LastMember;
    CConnection* Router;
    clProxyHandler* Handler;
    ServiceMessageList Incoming;
    ServiceMessageList Outgoing;
    ServiceServerMap Servers;
    char Name[0x10];
    char Password[0x21];
};

#endif
