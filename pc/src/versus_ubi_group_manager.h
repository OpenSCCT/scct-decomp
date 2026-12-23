// versus_ubi_group_manager.h -- the groups a player of the ubi.com library is a member of
//
// clGSMessage, clProxyConnection, clProxyHandler and the containers are in the program's type
// information. The other names, and all member names, are invented after what the code does.

#ifndef VERSUS_UBI_GROUP_MANAGER_H
#define VERSUS_UBI_GROUP_MANAGER_H

#include "versus_stlport_tree.h"
#include "versus_ubi_message_data.h"

// clGSMessage: a message, its type and its data.
struct clGSMessage : public virtual ExtAlloc::OverrideAllocOperators {
    clGSMessage( unsigned char InType, clDataList* InData, int );

    unsigned char Type;
    clDataList* Data;
    unsigned char unk_0c[0x10];
};

class UbiConnection {
public:
    bool Send( unsigned char Type, unsigned char Priority, clDataList* Data );
};

class clProxyHandler;
class MessageLog;

// clProxyConnection: the connection to one group. Only what the group manager uses is declared;
// versus_ubi_proxy_connection.h has the whole class.
class clProxyConnection : public virtual ExtAlloc::OverrideAllocOperators {
public:
    clProxyConnection( const char* Address, unsigned short Port, clProxyHandler* Handler,
        MessageLog* Log, unsigned short Id );
    virtual ~clProxyConnection();
    virtual bool Connect( const char* Address, unsigned short Port, int LocalPort );
    virtual bool Disconnect();

    int Request( unsigned short MessageType, clDataList* Values );
    bool Login( const char* User, const char* Password );
    bool Tick( unsigned int Limit );

    unsigned char unk_08[0x74];
    int bConnected;
    unsigned char unk_80[0x1c];
};

// UbiGroupMember: a member of a group. guess: unk_24 and unk_26 are ports; every search for a
// member compares them with the name.
struct UbiGroupMember {
    char Name[0x21];
    unsigned short unk_22;
    unsigned short unk_24;
    unsigned short unk_26;
    bool bReady;
};

typedef ExtAlloc::map<unsigned short, UbiGroupMember, _STL::less<unsigned short> > UbiMemberMap;

// UbiGroup: a group. State is 0 when it is not connected, 1 while it connects, 2 afterwards.
struct UbiGroup {
    char Name[0x81];
    unsigned short Port;
    unsigned char State;
    clProxyConnection* Connection;
    UbiMemberMap Members;
    unsigned short OwnMember;
};

typedef ExtAlloc::map<unsigned short, UbiGroup, _STL::less<unsigned short> > UbiGroupMap;

// UbiGroupMessage: a message that waits to be sent to a group, or to be taken by the game.
struct UbiGroupMessage {
    static void* __stdcall operator new( size_t Size )
    {
        return UbiAllocate( Size );
    }

    static void __stdcall operator delete( void* Memory )
    {
        UbiRelease( Memory );
    }

    unsigned short Group;
    unsigned short Type;
    clDataList* Data;
};

typedef ExtAlloc::list<UbiGroupMessage*> UbiGroupMessageList;

// UbiGroupManager: every group the player is in, with the messages that go in and out. A member
// is found by its name and the two numbers of UbiGroupMember.
//
// guess: a group is one server behind the library's router and its members are the services that
// run on it. The clients in versus_ubi_router_services.h see this class as ServiceProxy.
class UbiGroupManager : public virtual ExtAlloc::OverrideAllocOperators {
public:
    UbiGroupManager( UbiConnection* InConnection, clProxyHandler* InHandler, const char* InName,
        const char* InPassword );
    ~UbiGroupManager();
    void OnConnected( unsigned short Group );
    bool IsConnected();
    unsigned short FindGroupOf( const char* Name, unsigned short A, unsigned short B );
    unsigned short FindActiveGroupOf( const char* Name, unsigned short A, unsigned short B );
    unsigned short FindMember( unsigned short Group, const char* Name, unsigned short A,
        unsigned short B );
    bool GetOwnName( unsigned short Group, char* Name );
    bool AddGroup( unsigned short Group, const char* Name, unsigned short Port );
    bool RemoveGroup( unsigned short Group );
    bool RemoveAllGroups();
    bool AddMember( unsigned short Group, const char* Name, int, unsigned short A,
        unsigned short B );
    bool IsMemberReady( const char* Name, unsigned short A, unsigned short B );
    bool SetMemberReady( unsigned short Group, unsigned short Member );
    bool RemoveMember( unsigned short Group, unsigned short Member, bool bNotify );
    bool RemoveAllMembers( unsigned short Group, bool bNotify );
    int Send( const char* Name, unsigned short A, unsigned short B, unsigned short Type,
        clDataList* Data );
    bool Update( const char* Name, unsigned short A, unsigned short B, int Milliseconds );
    bool Join( const char* Name, unsigned short A, unsigned short B );
    bool LogOn( unsigned short Group );
    bool QueueJoinRefused( const char* Name, unsigned short A, unsigned short B );
    void ClearOutgoing();
    void ClearIncoming();
    void Queue( int Flags, unsigned short Group, unsigned short Type, const clDataList& Data );
    bool SendQueued( unsigned short Group );
    void DropIncoming( unsigned short Group );
    clGSMessage* TakeMessage();
    void Leave( const char* Name, unsigned short A, unsigned short B );
    void Close( unsigned short Group );
    void CloseAll();
    void Clear();

    unsigned short LastMember;
    UbiConnection* Connection;
    clProxyHandler* Handler;
    UbiGroupMessageList Incoming;
    UbiGroupMessageList Outgoing;
    UbiGroupMap Groups;
    char Name[0x10];
    char Password[0x21];
};

#endif
