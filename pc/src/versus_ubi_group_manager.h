// versus_ubi_group_manager.h -- the groups a player of the ubi.com library is a member of
//
// None of these classes but clGSMessage is in the program's type information: the other names,
// and all member names, are invented after what the code does with them.

#ifndef VERSUS_UBI_GROUP_MANAGER_H
#define VERSUS_UBI_GROUP_MANAGER_H

#include "versus_ubi_group_data.h"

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

class UbiSocket;

// UbiGroupConnection: the connection to the server of one group.
class UbiGroupConnection : public virtual ExtAlloc::OverrideAllocOperators {
public:
    UbiGroupConnection( const char* Name, unsigned short Port, UbiSocket* Socket, int,
        unsigned short Group );
    virtual ~UbiGroupConnection();
    virtual void UnkFunc_04();
    virtual void Close();

    int Send( unsigned short Type, clDataList* Data );
    bool LogOn( const char* Name, const char* Password );
    void Update( int Milliseconds );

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
    UbiGroupConnection* Connection;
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
    UbiGroupManager( UbiConnection* InConnection, UbiSocket* InSocket, const char* InName,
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
    UbiSocket* Socket;
    UbiGroupMessageList Incoming;
    UbiGroupMessageList Outgoing;
    UbiGroupMap Groups;
    char Name[0x10];
    char Password[0x21];
};

#endif
