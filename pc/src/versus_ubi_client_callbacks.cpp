// versus_ubi_client_callbacks.cpp -- the ubi.com library's ladder, storage and lobby callbacks
//
// clLadderQueryCB, clPersistentCB and clLobbyCB implement the callback interfaces with one optional
// function each: a slot passes its arguments on when the function was given. The class names and
// their bases come from the type information; every other name is invented, and a function is known
// by its slot.

#include "versus_ubi_callbacks.h"

// clLadderQueryCB::clLadderQueryCB: no function is given yet.
clLadderQueryCB::clLadderQueryCB()
{
    AnswerCallback = 0;
}

// clLadderQueryCB::~clLadderQueryCB: nothing of its own to release.
clLadderQueryCB::~clLadderQueryCB()
{
}

// clLadderQueryCB::OnAnswer: slot 0.
void clLadderQueryCB::OnAnswer( unsigned char Result, int Error, int RequestId )
{
    if ( AnswerCallback != 0 ) {
        AnswerCallback( Result, Error, RequestId );
    }
}

// clPersistentCB::clPersistentCB: no function is given yet.
clPersistentCB::clPersistentCB()
{
    ReadyCallback = 0;
    LostCallback = 0;
    StoredCallback = 0;
    ReadCallback = 0;
}

// clPersistentCB::~clPersistentCB: nothing of its own to release.
clPersistentCB::~clPersistentCB()
{
}

// clPersistentCB::OnLost: slot 1.
void clPersistentCB::OnLost()
{
    if ( LostCallback != 0 ) {
        LostCallback();
    }
}

// clPersistentCB::OnRead: slot 2.
void clPersistentCB::OnRead( unsigned char Result, int Error, int RequestId, char* Data,
    int Size )
{
    if ( ReadCallback != 0 ) {
        ReadCallback( Result, Error, RequestId, Data, Size );
    }
}

// clPersistentCB::OnStored: slot 3.
void clPersistentCB::OnStored( unsigned char Result, int Error, int RequestId )
{
    if ( StoredCallback != 0 ) {
        StoredCallback( Result, Error, RequestId );
    }
}

// clLobbyCB::clLobbyCB: no function is given yet. Answer2eCallback is left out.
clLobbyCB::clLobbyCB()
{
    Lobby00 = 0;
    ServerLeftCallback = 0;
    DisconnectedCallback = 0;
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
    PeerAddressCallback = 0;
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
void clLobbyCB::OnLobby00( unsigned char Result, int Error )
{
    if ( Lobby00 != 0 ) {
        Lobby00( Result, Error );
    }
}

// clLobbyCB::OnLobby03: slot 3.
void clLobbyCB::OnLobby03( unsigned char Result, int Error, const char* Text, int First,
    int Second )
{
    if ( Lobby03 != 0 ) {
        Lobby03( Result, Error, Text, First, Second );
    }
}

// clLobbyCB::OnLobby04: slot 4.
void clLobbyCB::OnLobby04( unsigned char Result, int Error, int First, int Second, int Third )
{
    if ( Lobby04 != 0 ) {
        Lobby04( Result, Error, First, Second, Third );
    }
}

// clLobbyCB::OnLobby05: slot 5.
void clLobbyCB::OnLobby05( unsigned char Result, int Error, int First, int Second, int Third )
{
    if ( Lobby05 != 0 ) {
        Lobby05( Result, Error, First, Second, Third );
    }
}

// clLobbyCB::OnLobbyServerLeft: slot 1.
void clLobbyCB::OnLobbyServerLeft( int ServerId )
{
    if ( ServerLeftCallback != 0 ) {
        ServerLeftCallback( ServerId );
    }
}

// clLobbyCB::OnDisconnected: slot 2.
void clLobbyCB::OnDisconnected()
{
    if ( DisconnectedCallback != 0 ) {
        DisconnectedCallback();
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
void clLobbyCB::OnLobby10( unsigned char Result, int Error, int First )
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

// clLobbyCB::OnMember: slot 13.
void clLobbyCB::OnMember( const char* Name, int RoomId, int ServerId )
{
    if ( MemberCallback != 0 ) {
        MemberCallback( Name, RoomId, ServerId );
    }
}

// clLobbyCB::OnLobby11: slot 11.
void clLobbyCB::OnLobby11( int First, int Second )
{
    if ( Lobby11 != 0 ) {
        Lobby11( First, Second );
    }
}

// clLobbyCB::OnLobby14: slot 14.
void clLobbyCB::OnLobby14( unsigned char Result, int Error, int First, int Second )
{
    if ( Lobby14 != 0 ) {
        Lobby14( Result, Error, First, Second );
    }
}

// clLobbyCB::OnLobby16: slot 16.
void clLobbyCB::OnLobby16( int First, int Second, int Third, int Fourth, int Fifth )
{
    if ( Lobby16 != 0 ) {
        Lobby16( First, Second, Third, Fourth, Fifth );
    }
}

// clLobbyCB::OnLobby15: slot 15.
void clLobbyCB::OnLobby15( unsigned char Result, int Error, const char* Text, int First,
    int Second )
{
    if ( Lobby15 != 0 ) {
        Lobby15( Result, Error, Text, First, Second );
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
void clLobbyCB::OnLobby19( unsigned char Result, int Error, const char* Text, int First,
    int Second )
{
    if ( Lobby19 != 0 ) {
        Lobby19( Result, Error, Text, First, Second );
    }
}

// clLobbyCB::OnLobby18: slot 18.
void clLobbyCB::OnLobby18( int First, int Second, const char* Text )
{
    if ( Lobby18 != 0 ) {
        Lobby18( First, Second, Text );
    }
}

// clLobbyCB::OnLobby20: slot 20.
void clLobbyCB::OnLobby20( unsigned char Result, int Error, int First, int Second, int Third )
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
void clLobbyCB::OnLobby22( unsigned char Result, int Error, int First, int Second )
{
    if ( Lobby22 != 0 ) {
        Lobby22( Result, Error, First, Second );
    }
}

// clLobbyCB::OnLobby23: slot 23.
void clLobbyCB::OnLobby23( int First, int Second, int Third )
{
    if ( Lobby23 != 0 ) {
        Lobby23( First, Second, Third );
    }
}

// clLobbyCB::OnLobby24: slot 24.
void clLobbyCB::OnLobby24( int First, int Second, int Third )
{
    if ( Lobby24 != 0 ) {
        Lobby24( First, Second, Third );
    }
}

// clLobbyCB::OnLobby25: slot 25.
void clLobbyCB::OnLobby25( unsigned char Result, int Error, int First, int Second )
{
    if ( Lobby25 != 0 ) {
        Lobby25( Result, Error, First, Second );
    }
}

// clLobbyCB::OnLobby26: slot 26.
void clLobbyCB::OnLobby26( unsigned char Result, int Error, int First )
{
    if ( Lobby26 != 0 ) {
        Lobby26( Result, Error, First );
    }
}

// clLobbyCB::OnPeerAddress: slot 27.
void clLobbyCB::OnPeerAddress( int RoomId, int ServerId, const char* Address,
        unsigned short Port )
{
    if ( PeerAddressCallback != 0 ) {
        PeerAddressCallback( RoomId, ServerId, Address, Port );
    }
}

// clLobbyCB::OnLobby28: slot 28.
void clLobbyCB::OnLobby28( unsigned char Result, int Error, int First, int Second )
{
    if ( Lobby28 != 0 ) {
        Lobby28( Result, Error, First, Second );
    }
}

// clLobbyCB::OnLobby29: slot 29.
void clLobbyCB::OnLobby29( unsigned char Result, int Error, int First, int Second )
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
void clLobbyCB::OnLobby32( unsigned char Result, int Error, int First, int Second )
{
    if ( Lobby32 != 0 ) {
        Lobby32( Result, Error, First, Second );
    }
}

// clLobbyCB::OnLobby33: slot 33.
void clLobbyCB::OnLobby33( unsigned char Result, int Error, int First, int Second,
    const char* Text )
{
    if ( Lobby33 != 0 ) {
        Lobby33( Result, Error, First, Second, Text );
    }
}

// clLobbyCB::OnLobby34: slot 34.
void clLobbyCB::OnLobby34( unsigned char Result, int Error, int First, int Second,
    const char* Text )
{
    if ( Lobby34 != 0 ) {
        Lobby34( Result, Error, First, Second, Text );
    }
}

// clLobbyCB::OnMemberName: slot 35.
void clLobbyCB::OnMemberName( int RoomId, int ServerId, const char* Name )
{
    if ( MemberNameCallback != 0 ) {
        MemberNameCallback( RoomId, ServerId, Name );
    }
}

// clLobbyCB::OnLobby36: slot 36.
void clLobbyCB::OnLobby36( int First, int Second, int Third )
{
    if ( Lobby36 != 0 ) {
        Lobby36( First, Second, Third );
    }
}

// clLobbyCB::OnLobby37: slot 37.
void clLobbyCB::OnLobby37( int First, int Second )
{
    if ( Lobby37 != 0 ) {
        Lobby37( First, Second );
    }
}

// clLobbyCB::OnLobby38: slot 38.
void clLobbyCB::OnLobby38( int First )
{
    if ( Lobby38 != 0 ) {
        Lobby38( First );
    }
}

// clLobbyCB::OnLobby39: slot 39.
void clLobbyCB::OnLobby39( unsigned char Result, int Error )
{
    if ( Lobby39 != 0 ) {
        Lobby39( Result, Error );
    }
}

// clLobbyCB::OnNamedBlock: slot 40.
void clLobbyCB::OnNamedBlock( const char* Name, char* Block, int BlockSize )
{
    if ( NamedBlockCallback != 0 ) {
        NamedBlockCallback( Name, Block, BlockSize );
    }
}

// clLobbyCB::OnNameEntry: slot 41.
void clLobbyCB::OnNameEntry( const char* Name, int First, int Second )
{
    if ( NameEntryCallback != 0 ) {
        NameEntryCallback( Name, First, Second );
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
