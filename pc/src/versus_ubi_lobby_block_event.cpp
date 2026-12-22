// versus_ubi_lobby_block_event.cpp -- the lobby client of the ubi.com library: message 0x38
//
// The two readers come first, as in the original: the compiler has seen them when it reaches
// OnMessage38, and then keeps the block size in a register across the calls. Their own units are
// recorded from versus_ubi_lobby_client.cpp and versus_ubi_lobby_answers.cpp.

#include "versus_ubi_lobby_block_event.h"

extern "C" void* __cdecl memset( void* Target, int Value, unsigned int Size );
#pragma intrinsic( memset )

namespace _STL {
    // copy: moves bytes and gives back the end of the copy.
    inline char* copy( const char* First, const char* Last, char* Result )
    {
        return (char*)copy_trivial( First, Last, Result );
    }
}

// LobbyClient::ReadBlockSize: the size of the block of message 0x38.
bool LobbyClient::ReadBlockSize( int* Size )
{
    clDataBin Block;
    clDataList Values;

    WaitFor( 0x38 );
    if ( Message == 0 ) {
        return false;
    }
    if ( !Message->Data->GetList( &Values, 1 ) ) {
        return false;
    }
    if ( !Values.GetBinary( &Block, 1 ) ) {
        return false;
    }
    *Size = Block.size();
    return true;
}

// LobbyClient::ReadBinary: reads a number, a block of bytes, a short and two texts out of the
// current message. The size is not limited to what the block holds.
bool LobbyClient::ReadBinary( int* Number, int* ServerId, char* Buffer, const int* Size,
    char* Text, char* Second, unsigned short* Kind )
{
    clDataBin Block;
    clDataList Values;
    clDataList Answer;

    if ( Message == 0 ) {
        return false;
    }
    if ( !Message->Data->GetList( &Values, 1 ) ) {
        return false;
    }
    if ( !Values.GetNumber( Number, 0 ) ) {
        return false;
    }
    if ( !Values.GetBinary( &Block, 1 ) ) {
        return false;
    }
    *ServerId = Message->ServerId;
    if ( *Size != 0 ) {
        _STL::copy( Block.begin(), Block.begin() + *Size, Buffer );
    }
    if ( !Values.GetNumber( Kind, 2 ) ) {
        return false;
    }
    if ( !Values.GetText( Text, 3 ) ) {
        return false;
    }
    if ( !Values.GetText( Second, 4 ) ) {
        return false;
    }
    return true;
}

// NewBlock: a block of zeros with room for a terminator.
inline char* NewBlock( int Size )
{
    char* Block = (char*)UbiAllocate( Size + 1 );

    memset( Block, 0, Size + 1 );
    return Block;
}

// LobbyClient::OnMessage38: a block of bytes with two texts.
bool LobbyClient::OnMessage38()
{
    int Size;
    char* Block = 0;
    unsigned short Kind = 0;
    int Number;
    int ServerId;
    char First[0x81];
    char Second[0x81];

    if ( !ReadBlockSize( &Size ) ) {
        return false;
    }
    if ( Size != 0 ) {
        Block = NewBlock( Size );
    }
    if ( ReadBinary( &Number, &ServerId, Block, &Size, First, Second, &Kind ) ) {
        Callbacks->OnBlock( Number, ServerId, Block, Size, First, Second, Kind );
        if ( Block != 0 ) {
            UbiRelease( Block );
        }
        return true;
    }
    if ( Block != 0 ) {
        UbiRelease( Block );
    }
    return false;
}
