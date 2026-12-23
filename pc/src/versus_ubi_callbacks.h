// versus_ubi_callbacks.h -- what the ubi.com library reports to the game, service by service
//
// Every cl..Callbacks class is an interface the game can implement; the cl..CB class of the same name
// implements it with one optional function each: a slot passes its arguments on when the function was
// given. The class names and their bases come from the type information; every other name is
// invented, and a function whose meaning is open is known by its slot.

#ifndef VERSUS_UBI_CALLBACKS_H
#define VERSUS_UBI_CALLBACKS_H

#include "versus_cl_extalloc.h"

// clFriendsCallbacks: what the friends service reports.
class clFriendsCallbacks {
public:
    virtual void OnFriends00( unsigned char Result, int Error ) = 0;
    virtual void OnFriends01( unsigned char Result, int Error, const char* Name ) = 0;
    virtual void OnFriends02( unsigned char Result, int Error, const char* Text ) = 0;
    virtual void OnFriends03( int Number, const char* Text ) = 0;
    virtual void OnFriends04( int Number, const char* Text ) = 0;
    virtual void OnFriends05( int First ) = 0;
    virtual void OnFriends06( const char* Text ) = 0;
    virtual void OnFriends07( const char* First, const char* Second, const char* Third ) = 0;
    virtual void OnFriends08( unsigned char Result, int Error, const char* Name ) = 0;
    virtual void OnFriends09( const char* Name, void* Block, unsigned int BlockSize ) = 0;
    virtual void OnFriends10( unsigned char Result, int Error, const char* Name ) = 0;
    virtual void OnFriends11( unsigned char Result, int Error ) = 0;
    virtual void OnFriends12( unsigned char Result, int Error ) = 0;
    virtual void OnFriends13( const char* FirstText, int First, const char* SecondText, int Second,
        int Third, const char* ThirdText ) = 0;
    virtual void OnFriends14( unsigned char Result, int Error, const char* FirstText, int Number,
        const char* SecondText ) = 0;
    virtual void OnFriends15( unsigned char Result, int Error, const char* First,
        const char* Second, const char* Third ) = 0;
};

// clFriendsCB: the friends callbacks as functions, each of which may be missing.
class clFriendsCB : public clFriendsCallbacks, public virtual clExtalloc_Override_Baseclass {
public:
    clFriendsCB();
    virtual ~clFriendsCB();

    virtual void OnFriends00( unsigned char Result, int Error );
    virtual void OnFriends01( unsigned char Result, int Error, const char* Name );
    virtual void OnFriends02( unsigned char Result, int Error, const char* Text );
    virtual void OnFriends03( int Number, const char* Text );
    virtual void OnFriends04( int Number, const char* Text );
    virtual void OnFriends05( int First );
    virtual void OnFriends06( const char* Text );
    virtual void OnFriends07( const char* First, const char* Second, const char* Third );
    virtual void OnFriends08( unsigned char Result, int Error, const char* Name );
    virtual void OnFriends09( const char* Name, void* Block, unsigned int BlockSize );
    virtual void OnFriends10( unsigned char Result, int Error, const char* Name );
    virtual void OnFriends11( unsigned char Result, int Error );
    virtual void OnFriends12( unsigned char Result, int Error );
    virtual void OnFriends13( const char* FirstText, int First, const char* SecondText, int Second,
        int Third, const char* ThirdText );
    virtual void OnFriends14( unsigned char Result, int Error, const char* FirstText, int Number,
        const char* SecondText );
    virtual void OnFriends15( unsigned char Result, int Error, const char* First,
        const char* Second, const char* Third );

    void ( __stdcall* Friends00 )( unsigned char, int );
    void ( __stdcall* Friends01 )( unsigned char, int, const char* );
    void ( __stdcall* Friends02 )( unsigned char, int, const char* );
    void ( __stdcall* Friends03 )( int, const char* );
    void ( __stdcall* Friends04 )( int, const char* );
    void ( __stdcall* Friends05 )( int );
    void ( __stdcall* Friends06 )( const char* );
    void ( __stdcall* Friends07 )( const char*, const char*, const char* );
    void ( __stdcall* Friends08 )( unsigned char, int, const char* );
    void ( __stdcall* Friends09 )( const char*, void*, unsigned int );
    void ( __stdcall* Friends10 )( unsigned char, int, const char* );
    void ( __stdcall* Friends11 )( unsigned char, int );
    void ( __stdcall* Friends12 )( unsigned char, int );
    void ( __stdcall* Friends13 )( const char*, int, const char*, int, int, const char* );
    void ( __stdcall* Friends14 )( unsigned char, int, const char*, int, const char* );
    void ( __stdcall* Friends15 )( unsigned char, int, const char*, const char*, const char* );
};

// clLoginCallbacks: what the login service reports.
class clLoginCallbacks {
public:
    virtual void OnLogin00( unsigned char Result, int Error, int First, int Second, int Third,
        int Fourth, int Fifth, int Sixth, int Seventh ) = 0;
    virtual void OnLogin01( unsigned char Result, const char* Text, unsigned char Flag,
        int Error ) = 0;
    virtual void OnLogin02( unsigned char Result, int Error ) = 0;
    virtual void OnLogin03( unsigned char Result, int Error ) = 0;
    virtual void OnLogin04( int Number, const char* Text ) = 0;
    virtual void OnLogin05() = 0;
    virtual void OnLogin06( unsigned char Result, int Error ) = 0;
    virtual void OnLogin07( unsigned char Result, int Error ) = 0;
    virtual void OnLogin08( unsigned char Result, const char* First, const char* Second,
        int Error ) = 0;
};

// clLoginCB: the login callbacks as functions, each of which may be missing.
class clLoginCB : public clLoginCallbacks, public virtual clExtalloc_Override_Baseclass {
public:
    clLoginCB();
    virtual ~clLoginCB();

    virtual void OnLogin00( unsigned char Result, int Error, int First, int Second, int Third,
        int Fourth, int Fifth, int Sixth, int Seventh );
    virtual void OnLogin01( unsigned char Result, const char* Text, unsigned char Flag, int Error );
    virtual void OnLogin02( unsigned char Result, int Error );
    virtual void OnLogin03( unsigned char Result, int Error );
    virtual void OnLogin04( int Number, const char* Text );
    virtual void OnLogin05();
    virtual void OnLogin06( unsigned char Result, int Error );
    virtual void OnLogin07( unsigned char Result, int Error );
    virtual void OnLogin08( unsigned char Result, const char* First, const char* Second,
        int Error );

    void ( __stdcall* Login00 )( unsigned char, int, int, int, int, int, int, int, int );
    void ( __stdcall* Login01 )( unsigned char, const char*, unsigned char, int );
    void ( __stdcall* Login02 )( unsigned char, int );
    void ( __stdcall* Login03 )( unsigned char, int );
    void ( __stdcall* Login04 )( int, const char* );
    void ( __stdcall* Login05 )();
    void ( __stdcall* Login06 )( unsigned char, int );
    void ( __stdcall* Login07 )( unsigned char, int );
    void ( __stdcall* Login08 )( unsigned char, const char*, const char*, int );
};

// clLadderQueryCallbacks: what the ladder service reports.
class clLadderQueryCallbacks {
public:
    virtual void OnAnswer( unsigned char Result, int Error, int RequestId ) = 0;
};

// clLadderQueryCB: the ladder callbacks as functions, each of which may be missing.
class clLadderQueryCB : public clLadderQueryCallbacks,
                 public virtual clExtalloc_Override_Baseclass {
public:
    clLadderQueryCB();
    virtual ~clLadderQueryCB();

    virtual void OnAnswer( unsigned char Result, int Error, int RequestId );

    void ( __stdcall* AnswerCallback )( unsigned char, int, int );
};

// clPersistentCallbacks: what the storage service reports.
class clPersistentCallbacks {
public:
    virtual void OnReady( unsigned char Result, int Error ) = 0;
    virtual void OnLost() = 0;
    virtual void OnRead( unsigned char Result, int Error, int RequestId, char* Data, int Size ) = 0;
    virtual void OnStored( unsigned char Result, int Error, int RequestId ) = 0;
};

// clPersistentCB: the storage callbacks as functions, each of which may be missing.
class clPersistentCB : public clPersistentCallbacks,
                 public virtual clExtalloc_Override_Baseclass {
public:
    clPersistentCB();
    virtual ~clPersistentCB();

    virtual void OnReady( unsigned char Result, int Error );
    virtual void OnLost();
    virtual void OnRead( unsigned char Result, int Error, int RequestId, char* Data, int Size );
    virtual void OnStored( unsigned char Result, int Error, int RequestId );

    void ( __stdcall* ReadyCallback )( unsigned char, int );
    void ( __stdcall* LostCallback )();
    void ( __stdcall* StoredCallback )( unsigned char, int, int );
    void ( __stdcall* ReadCallback )( unsigned char, int, int, char*, int );
};

// LobbyNumberList: the numbers a member is given with, in message 0x47.
struct LobbyNumberList {
    char Name[0x21];
    unsigned short Count;
    int* Numbers;
};

// clLobbyCallbacks: what the lobby reports.
class clLobbyCallbacks {
public:
    virtual void OnLobby00( unsigned char Result, int Error ) = 0;
    virtual void OnLobbyServerLeft( int ServerId ) = 0;
    virtual void OnDisconnected() = 0;
    virtual void OnLobby03( unsigned char Result, int Error, const char* Text, int First,
        int Second ) = 0;
    virtual void OnLobby04( unsigned char Result, int Error, int First, int Second,
        int Third ) = 0;
    virtual void OnLobby05( unsigned char Result, int Error, int First, int Second,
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
    virtual void OnLobby10( unsigned char Result, int Error, int First ) = 0;
    virtual void OnLobby11( int First, int Second ) = 0;
    virtual void OnGroup( const char* Name, bool bFlag, int* Rooms, unsigned short Count,
        int ServerId, const char* First, const char* Second, unsigned short unk_a7, char* Block,
        int BlockSize, bool bSingle, unsigned short unk_ab ) = 0;
    virtual void OnMember( const char* Name, int RoomId, int ServerId ) = 0;
    virtual void OnLobby14( unsigned char Result, int Error, int First, int Second ) = 0;
    virtual void OnLobby15( unsigned char Result, int Error, const char* Text, int First,
        int Second ) = 0;
    virtual void OnLobby16( int First, int Second, int Third, int Fourth, int Fifth ) = 0;
    virtual void OnAnswer2d( unsigned short Result, int First, int Second, int ServerId ) = 0;
    virtual void OnLobby18( int First, int Second, const char* Text ) = 0;
    virtual void OnLobby19( unsigned char Result, int Error, const char* Text, int First,
        int Second ) = 0;
    virtual void OnLobby20( unsigned char Result, int Error, int First, int Second,
        int Third ) = 0;
    virtual void OnAnswer2e( unsigned short Result, int First, char* Block, int BlockSize,
        int Second, int ServerId ) = 0;
    virtual void OnLobby22( unsigned char Result, int Error, int First, int Second ) = 0;
    virtual void OnLobby23( int First, int Second, int Third ) = 0;
    virtual void OnLobby24( int First, int Second, int Third ) = 0;
    virtual void OnLobby25( unsigned char Result, int Error, int First, int Second ) = 0;
    virtual void OnLobby26( unsigned char Result, int Error, int First ) = 0;
    virtual void OnPeerAddress( int RoomId, int ServerId, const char* Address,
        unsigned short Port ) = 0;
    virtual void OnLobby28( unsigned char Result, int Error, int First, int Second ) = 0;
    virtual void OnLobby29( unsigned char Result, int Error, int First, int Second ) = 0;
    virtual void OnBlock( int Number, int ServerId, char* Block, int BlockSize, const char* First,
        const char* Second, unsigned short Kind ) = 0;
    virtual void OnMemberFlag( int RoomId, int ServerId, const char* Name, bool bFlag ) = 0;
    virtual void OnLobby32( unsigned char Result, int Error, int First, int Second ) = 0;
    virtual void OnLobby33( unsigned char Result, int Error, int First, int Second,
        const char* Text ) = 0;
    virtual void OnLobby34( unsigned char Result, int Error, int First, int Second,
        const char* Text ) = 0;
    virtual void OnMemberName( int RoomId, int ServerId, const char* Name ) = 0;
    virtual void OnLobby36( int First, int Second, int Third ) = 0;
    virtual void OnLobby37( int First, int Second ) = 0;
    virtual void OnLobby38( int First ) = 0;
    virtual void OnLobby39( unsigned char Result, int Error ) = 0;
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

    virtual void OnLobby00( unsigned char Result, int Error );
    virtual void OnLobbyServerLeft( int ServerId );
    virtual void OnDisconnected();
    virtual void OnLobby03( unsigned char Result, int Error, const char* Text, int First,
        int Second );
    virtual void OnLobby04( unsigned char Result, int Error, int First, int Second, int Third );
    virtual void OnLobby05( unsigned char Result, int Error, int First, int Second, int Third );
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
    virtual void OnLobby10( unsigned char Result, int Error, int First );
    virtual void OnLobby11( int First, int Second );
    virtual void OnGroup( const char* Name, bool bFlag, int* Rooms, unsigned short Count,
        int ServerId, const char* First, const char* Second, unsigned short unk_a7, char* Block,
        int BlockSize, bool bSingle, unsigned short unk_ab );
    virtual void OnMember( const char* Name, int RoomId, int ServerId );
    virtual void OnLobby14( unsigned char Result, int Error, int First, int Second );
    virtual void OnLobby15( unsigned char Result, int Error, const char* Text, int First,
        int Second );
    virtual void OnLobby16( int First, int Second, int Third, int Fourth, int Fifth );
    virtual void OnAnswer2d( unsigned short Result, int First, int Second, int ServerId );
    virtual void OnLobby18( int First, int Second, const char* Text );
    virtual void OnLobby19( unsigned char Result, int Error, const char* Text, int First,
        int Second );
    virtual void OnLobby20( unsigned char Result, int Error, int First, int Second, int Third );
    virtual void OnAnswer2e( unsigned short Result, int First, char* Block, int BlockSize,
        int Second, int ServerId );
    virtual void OnLobby22( unsigned char Result, int Error, int First, int Second );
    virtual void OnLobby23( int First, int Second, int Third );
    virtual void OnLobby24( int First, int Second, int Third );
    virtual void OnLobby25( unsigned char Result, int Error, int First, int Second );
    virtual void OnLobby26( unsigned char Result, int Error, int First );
    virtual void OnPeerAddress( int RoomId, int ServerId, const char* Address,
        unsigned short Port );
    virtual void OnLobby28( unsigned char Result, int Error, int First, int Second );
    virtual void OnLobby29( unsigned char Result, int Error, int First, int Second );
    virtual void OnBlock( int Number, int ServerId, char* Block, int BlockSize, const char* First,
        const char* Second, unsigned short Kind );
    virtual void OnMemberFlag( int RoomId, int ServerId, const char* Name, bool bFlag );
    virtual void OnLobby32( unsigned char Result, int Error, int First, int Second );
    virtual void OnLobby33( unsigned char Result, int Error, int First, int Second,
        const char* Text );
    virtual void OnLobby34( unsigned char Result, int Error, int First, int Second,
        const char* Text );
    virtual void OnMemberName( int RoomId, int ServerId, const char* Name );
    virtual void OnLobby36( int First, int Second, int Third );
    virtual void OnLobby37( int First, int Second );
    virtual void OnLobby38( int First );
    virtual void OnLobby39( unsigned char Result, int Error );
    virtual void OnNamedBlock( const char* Name, char* Block, int BlockSize );
    virtual void OnNameEntry( const char* Name, int First, int Second );
    virtual void OnNameNumber( const char* Name, unsigned short Number );
    virtual void OnNumberLists( int Number, unsigned char Result, int Error, LobbyNumberList* Lists,
        int Count );

    void ( __stdcall* Lobby00 )( unsigned char, int );
    void ( __stdcall* ServerLeftCallback )( int );
    void ( __stdcall* DisconnectedCallback )();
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
    void ( __stdcall* Lobby10 )( unsigned char, int, int );
    void ( __stdcall* Lobby03 )( unsigned char, int, const char*, int, int );
    void ( __stdcall* Lobby04 )( unsigned char, int, int, int, int );
    void ( __stdcall* Lobby05 )( unsigned char, int, int, int, int );
    void ( __stdcall* GroupCallback )( const char*, bool, int*, unsigned short, int, const char*,
        const char*, unsigned short, char*, int, bool, unsigned short );
    void ( __stdcall* MemberCallback )( const char*, int, int );
    void ( __stdcall* Lobby11 )( int, int );
    void ( __stdcall* Lobby14 )( unsigned char, int, int, int );
    void ( __stdcall* Lobby16 )( int, int, int, int, int );
    void ( __stdcall* Lobby15 )( unsigned char, int, const char*, int, int );
    void ( __stdcall* Answer2dCallback )( unsigned short, int, int, int );
    void ( __stdcall* Lobby19 )( unsigned char, int, const char*, int, int );
    void ( __stdcall* Lobby18 )( int, int, const char* );
    void ( __stdcall* Lobby20 )( unsigned char, int, int, int, int );
    void ( __stdcall* Answer2eCallback )( unsigned short, int, char*, int, int, int );
    void ( __stdcall* Lobby22 )( unsigned char, int, int, int );
    void ( __stdcall* Lobby23 )( int, int, int );
    void ( __stdcall* Lobby24 )( int, int, int );
    void ( __stdcall* Lobby25 )( unsigned char, int, int, int );
    void ( __stdcall* Lobby26 )( unsigned char, int, int );
    void ( __stdcall* PeerAddressCallback )( int, int, const char*, unsigned short );
    void ( __stdcall* Lobby28 )( unsigned char, int, int, int );
    void ( __stdcall* Lobby29 )( unsigned char, int, int, int );
    void ( __stdcall* BlockCallback )( int, int, char*, int, const char*, const char*,
        unsigned short );
    void ( __stdcall* MemberFlagCallback )( int, int, const char*, bool );
    void ( __stdcall* Lobby32 )( unsigned char, int, int, int );
    void ( __stdcall* Lobby33 )( unsigned char, int, int, int, const char* );
    void ( __stdcall* Lobby34 )( unsigned char, int, int, int, const char* );
    void ( __stdcall* MemberNameCallback )( int, int, const char* );
    void ( __stdcall* Lobby36 )( int, int, int );
    void ( __stdcall* Lobby37 )( int, int );
    void ( __stdcall* Lobby38 )( int );
    void ( __stdcall* Lobby39 )( unsigned char, int );
    void ( __stdcall* NamedBlockCallback )( const char*, char*, int );
    void ( __stdcall* NameEntryCallback )( const char*, int, int );
    void ( __stdcall* NameNumberCallback )( const char*, unsigned short );
    void ( __stdcall* NumberListsCallback )( int, unsigned char, int, LobbyNumberList*, int );
};

#endif
