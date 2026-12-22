// versus_ubi_client_callbacks.cpp -- the ubi.com library's ladder, storage and lobby callbacks
//
// clLadderQueryCB, clPersistentCB and clLobbyCB implement the callback interfaces with one optional
// function each: a slot passes its arguments on when the function was given. The class names and
// their bases come from the type information; every other name is invented, and a function is known
// by its slot.

void* __stdcall UbiAllocate( unsigned int Size ) throw();
void __stdcall UbiRelease( void* Memory ) throw();

namespace ExtAlloc {
    // OverrideAllocOperators: sends new and delete to the library's allocator.
    class OverrideAllocOperators {
    public:
        static void* __stdcall operator new( unsigned int Size )
        {
            return UbiAllocate( Size );
        }

        static void __stdcall operator delete( void* Memory )
        {
            UbiRelease( Memory );
        }

    protected:
        OverrideAllocOperators()
        {
        }

        ~OverrideAllocOperators()
        {
        }
    };
}

// clExtalloc_Override_Baseclass: gives an object a virtual destructor and the library's allocator.
class clExtalloc_Override_Baseclass : public virtual ExtAlloc::OverrideAllocOperators {
public:
    virtual ~clExtalloc_Override_Baseclass()
    {
    }
};

// clLadderQueryCallbacks: what the ladder service reports.
class clLadderQueryCallbacks {
public:
    virtual void OnLadder00( unsigned char Result, int Error, int First ) = 0;
};

// clLadderQueryCB: the ladder callbacks as functions, each of which may be missing.
class clLadderQueryCB : public clLadderQueryCallbacks,
                 public virtual clExtalloc_Override_Baseclass {
public:
    clLadderQueryCB();
    virtual ~clLadderQueryCB();

    virtual void OnLadder00( unsigned char Result, int Error, int First );

    void ( __stdcall* Ladder00 )( unsigned char, int, int );
};

// clPersistentCallbacks: what the storage service reports.
class clPersistentCallbacks {
public:
    virtual void OnPersistent00( unsigned char Result, int Error ) = 0;
    virtual void OnPersistent01() = 0;
    virtual void OnPersistent02( unsigned char Result, int Error, int First, int Second,
        int Third ) = 0;
    virtual void OnPersistent03( unsigned char Result, int Error, int First ) = 0;
};

// clPersistentCB: the storage callbacks as functions, each of which may be missing.
class clPersistentCB : public clPersistentCallbacks,
                 public virtual clExtalloc_Override_Baseclass {
public:
    clPersistentCB();
    virtual ~clPersistentCB();

    virtual void OnPersistent00( unsigned char Result, int Error );
    virtual void OnPersistent01();
    virtual void OnPersistent02( unsigned char Result, int Error, int First, int Second,
        int Third );
    virtual void OnPersistent03( unsigned char Result, int Error, int First );

    void ( __stdcall* Persistent00 )( unsigned char, int );
    void ( __stdcall* Persistent01 )();
    void ( __stdcall* Persistent03 )( unsigned char, int, int );
    void ( __stdcall* Persistent02 )( unsigned char, int, int, int, int );
};

struct LobbyNumberList;

// clLobbyCallbacks: what the lobby reports.
class clLobbyCallbacks {
public:
    virtual void OnLobby00( unsigned short Result, int Error ) = 0;
    virtual void OnLobby01( int First ) = 0;
    virtual void OnLobby02() = 0;
    virtual void OnLobby03( unsigned short Result, int Error, int First, int Second,
        int Third ) = 0;
    virtual void OnLobby04( unsigned short Result, int Error, int First, int Second,
        int Third ) = 0;
    virtual void OnLobby05( unsigned short Result, int Error, int First, int Second,
        int Third ) = 0;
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
    virtual void OnLobby10( unsigned short Result, int Error, int First ) = 0;
    virtual void OnLobby11( int First, int Second ) = 0;
    virtual void OnGroup( const char* Name, bool bFlag, int* Rooms, unsigned short Count,
        int ServerId, const char* First, const char* Second, unsigned short unk_a7, char* Block,
        int BlockSize, bool bSingle, unsigned short unk_ab ) = 0;
    virtual void OnMember( const char* Name, int RoomId, int ServerId ) = 0;
    virtual void OnLobby14( unsigned short Result, int Error, int First, int Second ) = 0;
    virtual void OnLobby15( unsigned short Result, int Error, int First, int Second,
        int Third ) = 0;
    virtual void OnLobby16( int First, int Second, int Third, int Fourth, int Fifth ) = 0;
    virtual void OnAnswer2d( unsigned short Result, int First, int Second, int ServerId ) = 0;
    virtual void OnLobby18( int First, int Second, int Third ) = 0;
    virtual void OnLobby19( unsigned short Result, int Error, int First, int Second,
        int Third ) = 0;
    virtual void OnLobby20( unsigned short Result, int Error, int First, int Second,
        int Third ) = 0;
    virtual void OnAnswer2e( unsigned short Result, int First, char* Block, int BlockSize,
        int Second, int ServerId ) = 0;
    virtual void OnLobby22( unsigned short Result, int Error, int First, int Second ) = 0;
    virtual void OnLobby23( int First, int Second, int Third ) = 0;
    virtual void OnLobby24( int First, int Second, int Third ) = 0;
    virtual void OnLobby25( unsigned short Result, int Error, int First, int Second ) = 0;
    virtual void OnLobby26( unsigned short Result, int Error, int First ) = 0;
    virtual void OnLobby27( int First, int Second, int Third, unsigned short Fourth ) = 0;
    virtual void OnLobby28( unsigned short Result, int Error, int First, int Second ) = 0;
    virtual void OnLobby29( unsigned short Result, int Error, int First, int Second ) = 0;
    virtual void OnBlock( int Number, int ServerId, char* Block, int BlockSize, const char* First,
        const char* Second, unsigned short Kind ) = 0;
    virtual void OnMemberFlag( int RoomId, int ServerId, const char* Name, bool bFlag ) = 0;
    virtual void OnLobby32( unsigned short Result, int Error, int First, int Second ) = 0;
    virtual void OnLobby33( unsigned short Result, int Error, int First, int Second,
        int Third ) = 0;
    virtual void OnLobby34( unsigned short Result, int Error, int First, int Second,
        int Third ) = 0;
    virtual void OnMemberName( int RoomId, int ServerId, const char* Name ) = 0;
    virtual void OnLobby36( int First, int Second, int Third ) = 0;
    virtual void OnLobby37( int First, int Second ) = 0;
    virtual void OnLobby38( int First ) = 0;
    virtual void OnLobby39( unsigned short Result, int Error ) = 0;
    virtual void OnNamedBlock( const char* Name, char* Block, int BlockSize ) = 0;
    virtual void OnNameEntry( const char* Name, int First, int Second ) = 0;
    virtual void OnNameNumber( const char* Name, unsigned short Number ) = 0;
    virtual void OnNumberLists( int Number, unsigned char Result, int Error, LobbyNumberList* Lists,
        int Count ) = 0;
};

// clLobbyCB: the lobby callbacks as functions, each of which may be missing.
class clLobbyCB : public clLobbyCallbacks,
                 public virtual clExtalloc_Override_Baseclass {
public:
    clLobbyCB();
    virtual ~clLobbyCB();

    virtual void OnLobby00( unsigned short Result, int Error );
    virtual void OnLobby01( int First );
    virtual void OnLobby02();
    virtual void OnLobby03( unsigned short Result, int Error, int First, int Second, int Third );
    virtual void OnLobby04( unsigned short Result, int Error, int First, int Second, int Third );
    virtual void OnLobby05( unsigned short Result, int Error, int First, int Second, int Third );
    virtual void OnChildRoomEx( unsigned short Kind, const char* Name, int RoomId, int ServerId,
        int unk_a4, int unk_a5, unsigned short unk_a6, const char* Address, const char* unk_a8,
        const char* unk_a9, const char* unk_a10, const char* unk_a11, char* Block, int BlockSize,
        int unk_a14, int unk_a15, int unk_a16, int unk_a17, const char* unk_a18,
        const char* unk_a19, int unk_a20 );
    virtual void OnChildRoom( unsigned short Kind, const char* Name, int RoomId, int ServerId,
        int unk_a4, int unk_a5, unsigned short unk_a6, const char* Address, const char* unk_a8,
        const char* unk_a9, char* Block, int BlockSize, int unk_a12, int unk_a13, int unk_a14 );
    virtual void OnRoomEx( unsigned short Kind, const char* Name, int RoomId, int ServerId,
        int unk_a4, int unk_a5, unsigned short unk_a6, const char* Address, const char* unk_a8,
        const char* unk_a9, const char* unk_a10, const char* unk_a11, char* Block, int BlockSize,
        int unk_a14, int unk_a15, int unk_a16, int unk_a17, const char* unk_a18,
        const char* unk_a19, int unk_a20 );
    virtual void OnRoom( unsigned short Kind, const char* Name, int RoomId, int ServerId,
        int unk_a4, int unk_a5, unsigned short unk_a6, const char* Address, const char* unk_a8,
        const char* unk_a9, char* Block, int BlockSize, int unk_a12, int unk_a13, int unk_a14 );
    virtual void OnLobby10( unsigned short Result, int Error, int First );
    virtual void OnLobby11( int First, int Second );
    virtual void OnGroup( const char* Name, bool bFlag, int* Rooms, unsigned short Count,
        int ServerId, const char* First, const char* Second, unsigned short unk_a7, char* Block,
        int BlockSize, bool bSingle, unsigned short unk_ab );
    virtual void OnMember( const char* Name, int RoomId, int ServerId );
    virtual void OnLobby14( unsigned short Result, int Error, int First, int Second );
    virtual void OnLobby15( unsigned short Result, int Error, int First, int Second, int Third );
    virtual void OnLobby16( int First, int Second, int Third, int Fourth, int Fifth );
    virtual void OnAnswer2d( unsigned short Result, int First, int Second, int ServerId );
    virtual void OnLobby18( int First, int Second, int Third );
    virtual void OnLobby19( unsigned short Result, int Error, int First, int Second, int Third );
    virtual void OnLobby20( unsigned short Result, int Error, int First, int Second, int Third );
    virtual void OnAnswer2e( unsigned short Result, int First, char* Block, int BlockSize,
        int Second, int ServerId );
    virtual void OnLobby22( unsigned short Result, int Error, int First, int Second );
    virtual void OnLobby23( int First, int Second, int Third );
    virtual void OnLobby24( int First, int Second, int Third );
    virtual void OnLobby25( unsigned short Result, int Error, int First, int Second );
    virtual void OnLobby26( unsigned short Result, int Error, int First );
    virtual void OnLobby27( int First, int Second, int Third, unsigned short Fourth );
    virtual void OnLobby28( unsigned short Result, int Error, int First, int Second );
    virtual void OnLobby29( unsigned short Result, int Error, int First, int Second );
    virtual void OnBlock( int Number, int ServerId, char* Block, int BlockSize, const char* First,
        const char* Second, unsigned short Kind );
    virtual void OnMemberFlag( int RoomId, int ServerId, const char* Name, bool bFlag );
    virtual void OnLobby32( unsigned short Result, int Error, int First, int Second );
    virtual void OnLobby33( unsigned short Result, int Error, int First, int Second, int Third );
    virtual void OnLobby34( unsigned short Result, int Error, int First, int Second, int Third );
    virtual void OnMemberName( int RoomId, int ServerId, const char* Name );
    virtual void OnLobby36( int First, int Second, int Third );
    virtual void OnLobby37( int First, int Second );
    virtual void OnLobby38( int First );
    virtual void OnLobby39( unsigned short Result, int Error );
    virtual void OnNamedBlock( const char* Name, char* Block, int BlockSize );
    virtual void OnNameEntry( const char* Name, int First, int Second );
    virtual void OnNameNumber( const char* Name, unsigned short Number );
    virtual void OnNumberLists( int Number, unsigned char Result, int Error, LobbyNumberList* Lists,
        int Count );

    void ( __stdcall* Lobby00 )( unsigned short, int );
    void ( __stdcall* Lobby01 )( int );
    void ( __stdcall* Lobby02 )();
    void ( __stdcall* ChildRoomCallback )( unsigned short, const char*, int, int, int, int,
        unsigned short, const char*, const char*, const char*, char*, int, int, int, int );
    void ( __stdcall* ChildRoomExCallback )( unsigned short, const char*, int, int, int, int,
        unsigned short, const char*, const char*, const char*, const char*, const char*, char*, int,
        int, int, int, int, const char*, const char*, int );
    void ( __stdcall* RoomCallback )( unsigned short, const char*, int, int, int, int,
        unsigned short, const char*, const char*, const char*, char*, int, int, int, int );
    void ( __stdcall* RoomExCallback )( unsigned short, const char*, int, int, int, int,
        unsigned short, const char*, const char*, const char*, const char*, const char*, char*, int,
        int, int, int, int, const char*, const char*, int );
    void ( __stdcall* Lobby10 )( unsigned short, int, int );
    void ( __stdcall* Lobby03 )( unsigned short, int, int, int, int );
    void ( __stdcall* Lobby04 )( unsigned short, int, int, int, int );
    void ( __stdcall* Lobby05 )( unsigned short, int, int, int, int );
    void ( __stdcall* GroupCallback )( const char*, bool, int*, unsigned short, int, const char*,
        const char*, unsigned short, char*, int, bool, unsigned short );
    void ( __stdcall* MemberCallback )( const char*, int, int );
    void ( __stdcall* Lobby11 )( int, int );
    void ( __stdcall* Lobby14 )( unsigned short, int, int, int );
    void ( __stdcall* Lobby16 )( int, int, int, int, int );
    void ( __stdcall* Lobby15 )( unsigned short, int, int, int, int );
    void ( __stdcall* Answer2dCallback )( unsigned short, int, int, int );
    void ( __stdcall* Lobby19 )( unsigned short, int, int, int, int );
    void ( __stdcall* Lobby18 )( int, int, int );
    void ( __stdcall* Lobby20 )( unsigned short, int, int, int, int );
    void ( __stdcall* Answer2eCallback )( unsigned short, int, char*, int, int, int );
    void ( __stdcall* Lobby22 )( unsigned short, int, int, int );
    void ( __stdcall* Lobby23 )( int, int, int );
    void ( __stdcall* Lobby24 )( int, int, int );
    void ( __stdcall* Lobby25 )( unsigned short, int, int, int );
    void ( __stdcall* Lobby26 )( unsigned short, int, int );
    void ( __stdcall* Lobby27 )( int, int, int, unsigned short );
    void ( __stdcall* Lobby28 )( unsigned short, int, int, int );
    void ( __stdcall* Lobby29 )( unsigned short, int, int, int );
    void ( __stdcall* BlockCallback )( int, int, char*, int, const char*, const char*,
        unsigned short );
    void ( __stdcall* MemberFlagCallback )( int, int, const char*, bool );
    void ( __stdcall* Lobby32 )( unsigned short, int, int, int );
    void ( __stdcall* Lobby33 )( unsigned short, int, int, int, int );
    void ( __stdcall* Lobby34 )( unsigned short, int, int, int, int );
    void ( __stdcall* MemberNameCallback )( int, int, const char* );
    void ( __stdcall* Lobby36 )( int, int, int );
    void ( __stdcall* Lobby37 )( int, int );
    void ( __stdcall* Lobby38 )( int );
    void ( __stdcall* Lobby39 )( unsigned short, int );
    void ( __stdcall* NamedBlockCallback )( const char*, char*, int );
    void ( __stdcall* NameEntryCallback )( const char*, int, int );
    void ( __stdcall* NameNumberCallback )( const char*, unsigned short );
    void ( __stdcall* NumberListsCallback )( int, unsigned char, int, LobbyNumberList*, int );
};

// clLadderQueryCB::clLadderQueryCB: no function is given yet.
clLadderQueryCB::clLadderQueryCB()
{
    Ladder00 = 0;
}

// clLadderQueryCB::~clLadderQueryCB: nothing of its own to release.
clLadderQueryCB::~clLadderQueryCB()
{
}

// clLadderQueryCB::OnLadder00: slot 0.
void clLadderQueryCB::OnLadder00( unsigned char Result, int Error, int First )
{
    if ( Ladder00 != 0 ) {
        Ladder00( Result, Error, First );
    }
}

// clPersistentCB::clPersistentCB: no function is given yet.
clPersistentCB::clPersistentCB()
{
    Persistent00 = 0;
    Persistent01 = 0;
    Persistent03 = 0;
    Persistent02 = 0;
}

// clPersistentCB::~clPersistentCB: nothing of its own to release.
clPersistentCB::~clPersistentCB()
{
}

// clPersistentCB::OnPersistent02: slot 2.
void clPersistentCB::OnPersistent02( unsigned char Result, int Error, int First, int Second,
    int Third )
{
    if ( Persistent02 != 0 ) {
        Persistent02( Result, Error, First, Second, Third );
    }
}

// clPersistentCB::OnPersistent03: slot 3.
void clPersistentCB::OnPersistent03( unsigned char Result, int Error, int First )
{
    if ( Persistent03 != 0 ) {
        Persistent03( Result, Error, First );
    }
}

// clLobbyCB::clLobbyCB: no function is given yet. Answer2eCallback is left out.
clLobbyCB::clLobbyCB()
{
    Lobby00 = 0;
    Lobby01 = 0;
    Lobby02 = 0;
    ChildRoomCallback = 0;
    ChildRoomExCallback = 0;
    RoomCallback = 0;
    RoomExCallback = 0;
    Lobby10 = 0;
    Lobby03 = 0;
    Lobby05 = 0;
    Lobby04 = 0;
    GroupCallback = 0;
    MemberCallback = 0;
    Lobby14 = 0;
    Lobby11 = 0;
    Lobby16 = 0;
    Lobby15 = 0;
    Answer2dCallback = 0;
    Lobby19 = 0;
    Lobby18 = 0;
    Lobby20 = 0;
    Lobby22 = 0;
    Lobby23 = 0;
    Lobby24 = 0;
    Lobby25 = 0;
    Lobby26 = 0;
    Lobby27 = 0;
    Lobby28 = 0;
    Lobby29 = 0;
    BlockCallback = 0;
    MemberFlagCallback = 0;
    Lobby32 = 0;
    Lobby33 = 0;
    Lobby34 = 0;
    MemberNameCallback = 0;
    Lobby36 = 0;
    Lobby37 = 0;
    Lobby38 = 0;
    Lobby39 = 0;
    NamedBlockCallback = 0;
    NameEntryCallback = 0;
    NameNumberCallback = 0;
    NumberListsCallback = 0;
}

// clLobbyCB::~clLobbyCB: nothing of its own to release.
clLobbyCB::~clLobbyCB()
{
}

// clLobbyCB::OnLobby00: slot 0.
void clLobbyCB::OnLobby00( unsigned short Result, int Error )
{
    if ( Lobby00 != 0 ) {
        Lobby00( Result, Error );
    }
}

// clLobbyCB::OnLobby03: slot 3.
void clLobbyCB::OnLobby03( unsigned short Result, int Error, int First, int Second, int Third )
{
    if ( Lobby03 != 0 ) {
        Lobby03( Result, Error, First, Second, Third );
    }
}

// clLobbyCB::OnLobby04: slot 4.
void clLobbyCB::OnLobby04( unsigned short Result, int Error, int First, int Second, int Third )
{
    if ( Lobby04 != 0 ) {
        Lobby04( Result, Error, First, Second, Third );
    }
}

// clLobbyCB::OnLobby05: slot 5.
void clLobbyCB::OnLobby05( unsigned short Result, int Error, int First, int Second, int Third )
{
    if ( Lobby05 != 0 ) {
        Lobby05( Result, Error, First, Second, Third );
    }
}

// clLobbyCB::OnChildRoomEx: slot 6.
void clLobbyCB::OnChildRoomEx( unsigned short Kind, const char* Name, int RoomId, int ServerId,
    int unk_a4, int unk_a5, unsigned short unk_a6, const char* Address, const char* unk_a8,
    const char* unk_a9, const char* unk_a10, const char* unk_a11, char* Block, int BlockSize,
    int unk_a14, int unk_a15, int unk_a16, int unk_a17, const char* unk_a18, const char* unk_a19,
    int unk_a20 )
{
    if ( ChildRoomExCallback != 0 ) {
        ChildRoomExCallback( Kind, Name, RoomId, ServerId, unk_a4, unk_a5, unk_a6, Address, unk_a8,
            unk_a9, unk_a10, unk_a11, Block, BlockSize, unk_a14, unk_a15, unk_a16, unk_a17, unk_a18,
            unk_a19, unk_a20 );
    }
}

// clLobbyCB::OnChildRoom: slot 7.
void clLobbyCB::OnChildRoom( unsigned short Kind, const char* Name, int RoomId, int ServerId,
    int unk_a4, int unk_a5, unsigned short unk_a6, const char* Address, const char* unk_a8,
    const char* unk_a9, char* Block, int BlockSize, int unk_a12, int unk_a13, int unk_a14 )
{
    if ( ChildRoomCallback != 0 ) {
        ChildRoomCallback( Kind, Name, RoomId, ServerId, unk_a4, unk_a5, unk_a6, Address, unk_a8,
            unk_a9, Block, BlockSize, unk_a12, unk_a13, unk_a14 );
    }
}

// clLobbyCB::OnRoomEx: slot 8.
void clLobbyCB::OnRoomEx( unsigned short Kind, const char* Name, int RoomId, int ServerId,
    int unk_a4, int unk_a5, unsigned short unk_a6, const char* Address, const char* unk_a8,
    const char* unk_a9, const char* unk_a10, const char* unk_a11, char* Block, int BlockSize,
    int unk_a14, int unk_a15, int unk_a16, int unk_a17, const char* unk_a18, const char* unk_a19,
    int unk_a20 )
{
    if ( RoomExCallback != 0 ) {
        RoomExCallback( Kind, Name, RoomId, ServerId, unk_a4, unk_a5, unk_a6, Address, unk_a8,
            unk_a9, unk_a10, unk_a11, Block, BlockSize, unk_a14, unk_a15, unk_a16, unk_a17, unk_a18,
            unk_a19, unk_a20 );
    }
}

// clLobbyCB::OnRoom: slot 9.
void clLobbyCB::OnRoom( unsigned short Kind, const char* Name, int RoomId, int ServerId, int unk_a4,
    int unk_a5, unsigned short unk_a6, const char* Address, const char* unk_a8, const char* unk_a9,
    char* Block, int BlockSize, int unk_a12, int unk_a13, int unk_a14 )
{
    if ( RoomCallback != 0 ) {
        RoomCallback( Kind, Name, RoomId, ServerId, unk_a4, unk_a5, unk_a6, Address, unk_a8, unk_a9,
            Block, BlockSize, unk_a12, unk_a13, unk_a14 );
    }
}

// clLobbyCB::OnLobby10: slot 10.
void clLobbyCB::OnLobby10( unsigned short Result, int Error, int First )
{
    if ( Lobby10 != 0 ) {
        Lobby10( Result, Error, First );
    }
}

// clLobbyCB::OnGroup: slot 12.
void clLobbyCB::OnGroup( const char* Name, bool bFlag, int* Rooms, unsigned short Count,
    int ServerId, const char* First, const char* Second, unsigned short unk_a7, char* Block,
    int BlockSize, bool bSingle, unsigned short unk_ab )
{
    if ( GroupCallback != 0 ) {
        GroupCallback( Name, bFlag, Rooms, Count, ServerId, First, Second, unk_a7, Block, BlockSize,
            bSingle, unk_ab );
    }
}

// clLobbyCB::OnLobby14: slot 14.
void clLobbyCB::OnLobby14( unsigned short Result, int Error, int First, int Second )
{
    if ( Lobby14 != 0 ) {
        Lobby14( Result, Error, First, Second );
    }
}

// clLobbyCB::OnLobby15: slot 15.
void clLobbyCB::OnLobby15( unsigned short Result, int Error, int First, int Second, int Third )
{
    if ( Lobby15 != 0 ) {
        Lobby15( Result, Error, First, Second, Third );
    }
}

// clLobbyCB::OnAnswer2d: slot 17.
void clLobbyCB::OnAnswer2d( unsigned short Result, int First, int Second, int ServerId )
{
    if ( Answer2dCallback != 0 ) {
        Answer2dCallback( Result, First, Second, ServerId );
    }
}

// clLobbyCB::OnLobby19: slot 19.
void clLobbyCB::OnLobby19( unsigned short Result, int Error, int First, int Second, int Third )
{
    if ( Lobby19 != 0 ) {
        Lobby19( Result, Error, First, Second, Third );
    }
}

// clLobbyCB::OnLobby20: slot 20.
void clLobbyCB::OnLobby20( unsigned short Result, int Error, int First, int Second, int Third )
{
    if ( Lobby20 != 0 ) {
        Lobby20( Result, Error, First, Second, Third );
    }
}

// clLobbyCB::OnAnswer2e: slot 21.
void clLobbyCB::OnAnswer2e( unsigned short Result, int First, char* Block, int BlockSize,
    int Second, int ServerId )
{
    if ( Answer2eCallback != 0 ) {
        Answer2eCallback( Result, First, Block, BlockSize, Second, ServerId );
    }
}

// clLobbyCB::OnLobby22: slot 22.
void clLobbyCB::OnLobby22( unsigned short Result, int Error, int First, int Second )
{
    if ( Lobby22 != 0 ) {
        Lobby22( Result, Error, First, Second );
    }
}

// clLobbyCB::OnLobby25: slot 25.
void clLobbyCB::OnLobby25( unsigned short Result, int Error, int First, int Second )
{
    if ( Lobby25 != 0 ) {
        Lobby25( Result, Error, First, Second );
    }
}

// clLobbyCB::OnLobby26: slot 26.
void clLobbyCB::OnLobby26( unsigned short Result, int Error, int First )
{
    if ( Lobby26 != 0 ) {
        Lobby26( Result, Error, First );
    }
}

// clLobbyCB::OnLobby27: slot 27.
void clLobbyCB::OnLobby27( int First, int Second, int Third, unsigned short Fourth )
{
    if ( Lobby27 != 0 ) {
        Lobby27( First, Second, Third, Fourth );
    }
}

// clLobbyCB::OnLobby28: slot 28.
void clLobbyCB::OnLobby28( unsigned short Result, int Error, int First, int Second )
{
    if ( Lobby28 != 0 ) {
        Lobby28( Result, Error, First, Second );
    }
}

// clLobbyCB::OnLobby29: slot 29.
void clLobbyCB::OnLobby29( unsigned short Result, int Error, int First, int Second )
{
    if ( Lobby29 != 0 ) {
        Lobby29( Result, Error, First, Second );
    }
}

// clLobbyCB::OnBlock: slot 30.
void clLobbyCB::OnBlock( int Number, int ServerId, char* Block, int BlockSize, const char* First,
    const char* Second, unsigned short Kind )
{
    if ( BlockCallback != 0 ) {
        BlockCallback( Number, ServerId, Block, BlockSize, First, Second, Kind );
    }
}

// clLobbyCB::OnMemberFlag: slot 31.
void clLobbyCB::OnMemberFlag( int RoomId, int ServerId, const char* Name, bool bFlag )
{
    if ( MemberFlagCallback != 0 ) {
        MemberFlagCallback( RoomId, ServerId, Name, bFlag );
    }
}

// clLobbyCB::OnLobby32: slot 32.
void clLobbyCB::OnLobby32( unsigned short Result, int Error, int First, int Second )
{
    if ( Lobby32 != 0 ) {
        Lobby32( Result, Error, First, Second );
    }
}

// clLobbyCB::OnLobby33: slot 33.
void clLobbyCB::OnLobby33( unsigned short Result, int Error, int First, int Second, int Third )
{
    if ( Lobby33 != 0 ) {
        Lobby33( Result, Error, First, Second, Third );
    }
}

// clLobbyCB::OnLobby34: slot 34.
void clLobbyCB::OnLobby34( unsigned short Result, int Error, int First, int Second, int Third )
{
    if ( Lobby34 != 0 ) {
        Lobby34( Result, Error, First, Second, Third );
    }
}

// clLobbyCB::OnLobby39: slot 39.
void clLobbyCB::OnLobby39( unsigned short Result, int Error )
{
    if ( Lobby39 != 0 ) {
        Lobby39( Result, Error );
    }
}

// clLobbyCB::OnNameNumber: slot 42.
void clLobbyCB::OnNameNumber( const char* Name, unsigned short Number )
{
    if ( NameNumberCallback != 0 ) {
        NameNumberCallback( Name, Number );
    }
}

// clLobbyCB::OnNumberLists: slot 43.
void clLobbyCB::OnNumberLists( int Number, unsigned char Result, int Error, LobbyNumberList* Lists,
    int Count )
{
    if ( NumberListsCallback != 0 ) {
        NumberListsCallback( Number, Result, Error, Lists, Count );
    }
}
