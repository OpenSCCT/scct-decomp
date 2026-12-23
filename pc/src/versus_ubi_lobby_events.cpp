// versus_ubi_lobby_events.cpp -- the lobby client of the ubi.com library: messages for the game
//
// Each waits for a message type, takes the message apart and calls the callback for it. The names
// are invented, see versus_ubi_lobby_events.h.

#include "versus_ubi_lobby_events.h"

extern "C" void* __cdecl memset( void* Target, int Value, unsigned int Size );
#pragma intrinsic( memset )

namespace _STL {
    // copy: moves bytes and gives back the end of the copy.
    inline char* copy( const char* First, const char* Last, char* Result )
    {
        return (char*)copy_trivial( First, Last, Result );
    }

    // PlainData: the tag that says a type may be copied as memory. The name is invented.
    template <class T>
    struct PlainData {
        static true_type Tag()
        {
            return true_type();
        }
    };

    char* __stdcall uninitialized_copy( char* First, char* Last, char* Result,
        const true_type& );

    inline char* uninitialized_copy( char* First, char* Last, char* Result )
    {
        return uninitialized_copy( First, Last, Result, PlainData<char>::Tag() );
    }
}

// FAKEMATCH: the originals are earlier functions of the lobby client that own clDataLists and
// clDataBins. The compiler keeps more exception states until it has compiled the constructors and
// destructors they call. These empty ones take that place, with enough objects that the calls are
// not expanded. No unit is recorded from them.
void UseDataLists()
{
    clDataList First;
    clDataList Second;
    clDataList Third;
    clDataList Fourth;
    clDataList Fifth;
    clDataList Sixth;
}

void UseDataBins()
{
    clDataBin First;
    clDataBin Second;
}

// LobbyClient::OnMessage32: somebody joined a room, with a block of bytes about him.
bool LobbyClient::OnMessage32()
{
    clDataList Values;
    unsigned short Last = 0;
    clDataBin Bytes;
    unsigned short Type;
    char Name[0x21];
    unsigned char Flag;
    int RoomId;
    char First[0x81];
    char Second[0x81];

    WaitFor( 0x32 );
    if ( Message == 0 ) {
        return false;
    }

    int ServerId = Message->ServerId;

    Message->Data->GetNumber( &Type, 0 );
    Message->Data->GetList( &Values, 1 );
    if ( Type != 0x32 ) {
        return false;
    }
    if ( !Values.GetText( Name, 0 ) ) {
        return false;
    }
    if ( !Values.GetNumber( &Flag, 1 ) ) {
        return false;
    }
    if ( !Values.GetNumber( &RoomId, 2 ) ) {
        return false;
    }
    if ( !Values.GetText( First, 3 ) ) {
        return false;
    }
    if ( !Values.GetText( Second, 4 ) ) {
        return false;
    }
    if ( !Values.GetBinary( &Bytes, 5 ) ) {
        return false;
    }

    char* Block;
    int BlockSize = Bytes.size();

    if ( BlockSize != 0 ) {
        Block = (char*)UbiAllocate( BlockSize + 1 );
        _STL::uninitialized_copy( Bytes.begin(), Bytes.end(), Block );
        Block[BlockSize] = 0;
    } else {
        Block = 0;
    }
    Values.GetNumber( &Last, 6 );
    Callbacks->OnGroup( Name, Flag != 0, &RoomId, 1, ServerId, First, Second, 0xffff, Block,
        BlockSize, true, Last );
    UbiRelease( Block );
    return true;
}

// LobbyClient::OnMessage33: somebody left rooms.
bool LobbyClient::OnMessage33()
{
    int RoomId;
    clDataList Values;
    clDataList Unused;
    char Name[0x21];

    WaitFor( 0x33 );
    if ( Message == 0 ) {
        return false;
    }

    int ServerId = Message->ServerId;

    if ( !Message->Data->GetList( &Values, 1 ) ) {
        return false;
    }
    if ( !Values.GetText( Name, 0, 0x21 ) ) {
        return false;
    }

    int Index = 1;

    while ( Values.GetNumber( &RoomId, Index++ ) ) {
        Callbacks->OnMember( Name, RoomId, ServerId );
    }
    return true;
}

// LobbyClient::OnMessage45
bool LobbyClient::OnMessage45()
{
    clDataList* Values;
    char Name[0x10];
    unsigned short Number;

    WaitFor( 0x45 );
    if ( Message == 0 ) {
        return false;
    }
    if ( !Message->Data->GetList( &Values, 1 ) ) {
        return false;
    }
    if ( !Values->GetText( Name, 0, 0x10 ) ) {
        return false;
    }
    if ( !Values->GetNumber( &Number, 1 ) ) {
        return false;
    }
    Callbacks->OnNameNumber( Name, Number );
    return true;
}

// LobbyClient::OnMessage2e
bool LobbyClient::OnMessage2e()
{
    char* Block = 0;
    int BlockSize = 0;
    unsigned short Result;
    clDataList* Values;
    clDataList* Answer;
    clDataBin* Bytes;
    int First;
    int Second;

    WaitFor( 0x2e );
    if ( Message == 0 ) {
        return false;
    }
    if ( !Message->Data->GetNumber( &Result, 0 ) ) {
        return false;
    }
    if ( !Message->Data->GetList( &Values, 1 ) ) {
        return false;
    }
    if ( !Values->GetList( &Answer, 1 ) ) {
        return false;
    }
    switch ( Result ) {
    case MESSAGE_SUCCESS:
        First = 0;
        if ( !Answer->GetNumber( &Second, 0 ) ) {
            return false;
        }
        if ( !Answer->GetBinary( &Bytes, 1 ) ) {
            return false;
        }
        BlockSize = Bytes->ByteSize();
        Block = (char*)UbiAllocate( BlockSize + 1 );
        _STL::copy( Bytes->begin(), Bytes->end(), Block );
        Block[BlockSize] = 0;
        break;
    case MESSAGE_FAILURE:
        if ( !Answer->GetNumber( &First, 0 ) ) {
            return false;
        }
        if ( !Answer->GetNumber( &Second, 1 ) ) {
            return false;
        }
        break;
    default:
        return false;
    }
    Callbacks->OnAnswer2e( Result, First, Block, BlockSize, Second, Message->ServerId );
    UbiRelease( Block );
    return true;
}

// LobbyClient::OnMessage97: the flags of the members of a room.
bool LobbyClient::OnMessage97()
{
    int RoomId;
    clDataList Values;
    clDataList Item;
    unsigned short Type;
    char Name[0x21];
    unsigned char Flag;

    WaitFor( 0x97 );
    if ( Message == 0 ) {
        return false;
    }
    Message->Data->GetNumber( &Type, 0 );
    Message->Data->GetList( &Values, 1 );
    if ( Type != 0x97 ) {
        return false;
    }

    int ServerId = Message->ServerId;

    if ( !Values.GetNumber( &RoomId, 0 ) ) {
        return false;
    }

    int Index = 1;
    bool bFound = Values.GetList( &Item, Index++ );

    while ( bFound ) {
        if ( !Item.GetText( Name, 0 ) ) {
            return false;
        }
        if ( !Item.GetNumber( &Flag, 1 ) ) {
            return false;
        }

        bool bFlag = Flag != 0;

        Callbacks->OnMemberFlag( RoomId, ServerId, Name, bFlag );
        bFound = Values.GetList( &Item, Index++ );
    }
    return true;
}

// LobbyClient::OnMessage40: the names of the members of a room.
bool LobbyClient::OnMessage40()
{
    int RoomId;
    clDataList Values;
    unsigned short Type;
    char Name[0x10];

    memset( Name, 0, sizeof( Name ) );
    WaitFor( 0x40 );
    if ( Message == 0 ) {
        return false;
    }
    Message->Data->GetNumber( &Type, 0 );
    Message->Data->GetList( &Values, 1 );
    if ( Type != 0x40 ) {
        return false;
    }

    int ServerId = Message->ServerId;

    if ( !Values.GetNumber( &RoomId, 0 ) ) {
        return false;
    }

    int Index = 1;
    bool bFound = Values.GetText( Name, Index++ );

    while ( bFound ) {
        Callbacks->OnMemberName( RoomId, ServerId, Name );
        bFound = Values.GetText( Name, Index++ );
    }
    return true;
}

// LobbyClient::OnMessage42
bool LobbyClient::OnMessage42()
{
    clDataBin Bytes;
    clDataList Values;
    char Name[0x10];

    WaitFor( 0x42 );
    if ( Message == 0 ) {
        return false;
    }
    if ( !Message->Data->GetList( &Values, 1 ) ) {
        return false;
    }
    if ( !Values.GetText( Name, 0 ) ) {
        return false;
    }
    if ( !Values.GetBinary( &Bytes, 1 ) ) {
        return false;
    }

    char* Block = 0;
    int BlockSize = Bytes.size();

    if ( BlockSize != 0 ) {
        Block = (char*)UbiAllocate( BlockSize + 1 );
        memset( Block, 0, BlockSize + 1 );
        if ( !Values.GetBytes( Block, BlockSize, 1 ) ) {
            return false;
        }
    }
    Callbacks->OnNamedBlock( Name, Block, BlockSize );
    if ( Block != 0 ) {
        UbiRelease( Block );
    }
    return true;
}

// LobbyClient::OnMessage6a: pairs of numbers under a name; a pair of zeros ends them.
bool LobbyClient::OnMessage6a()
{
    int Second;
    clDataList Values;
    clDataList Item;
    char Name[0x10];
    int First;

    WaitFor( 0x6a );
    if ( Message == 0 ) {
        return false;
    }
    if ( !Message->Data->GetList( &Values, 1 ) ) {
        return false;
    }
    if ( !Values.GetText( Name, 0 ) ) {
        return false;
    }

    int Index = 1;

    while ( Values.GetList( &Item, Index++ ) ) {
        Item.GetNumber( &First, 0 );
        Item.GetNumber( &Second, 1 );
        Callbacks->OnNameEntry( Name, Second, First );
    }
    Callbacks->OnNameEntry( Name, 0, 0 );
    return true;
}

// LobbyClient::OnMessage47: lists of numbers, each under a name, or the error of the request.
bool LobbyClient::OnMessage47()
{
    clDataList Values;
    clDataList Answer;
    unsigned char Result = MESSAGE_FAILURE;
    int Number = 0;
    int Error;
    unsigned Count;
    LobbyNumberList* Lists = 0;

    WaitFor( 0x47 );
    if ( Message == 0 || !Message->Data->GetList( &Values, 1 ) || !Values.GetNumber( &Number, 0 )
        || !Values.GetNumber( &Result, 1 ) || !Values.GetList( &Answer, 2 ) ) {
        return false;
    }
    Error = 0;
    if ( Result == MESSAGE_SUCCESS ) {
        Count = Answer.Count();
        if ( Count == 0 ) {
            Result = MESSAGE_FAILURE;
            Error = 0x41;
        } else {
            Lists = (LobbyNumberList*)UbiAllocate( Count * sizeof( LobbyNumberList ) );
            for ( unsigned i = 0; i != Count; i++ ) {
                clDataList Item;
                clDataList Numbers;
                LobbyNumberList* List = &Lists[i];

                if ( !Answer.GetList( &Item, i ) || !Item.GetText( List->Name, 0, 0x21 )
                    || !Item.GetList( &Numbers, 1 ) ) {
                    UbiRelease( Lists );
                    Lists = 0;
                    Count = 0;
                    Result = MESSAGE_FAILURE;
                    Error = 0x41;
                    break;
                } else {
                    List->Count = Numbers.Count();
                    List->Numbers = (int*)UbiAllocate( List->Count * sizeof( int ) );
                    for ( int k = 0; k != List->Count; k++ ) {
                        Numbers.GetNumber( &List->Numbers[k], k );
                    }
                }
            }
        }
        Callbacks->OnNumberLists( Number, Result, Error, Lists, Count );
        if ( Lists != 0 ) {
            for ( unsigned i = 0; i != Count; i++ ) {
                UbiRelease( Lists[i].Numbers );
            }
            UbiRelease( Lists );
        }
    } else {
        Answer.GetNumber( &Error, 0 );
        Callbacks->OnNumberLists( Number, Result, Error, 0, 0 );
    }
    return true;
}
