// versus_ubi_lobby_answers.cpp -- the lobby answers of the ubi.com library
//
// Each waits for a message type, takes the answer apart and gives its values back. The names are
// invented: a reader is named after the number of its message type.

#include "versus_ubi_lobby_requests.h"

extern "C" char* __cdecl strcpy( char* To, const char* From );

// The empty text the library shares, at 0x374eec. The name is invented.
extern char EmptyText[];

namespace _STL {
    // copy_aux: moves bytes. The tag says that nothing has to be constructed.
    char* __stdcall copy_aux( const char* First, const char* Last, char* Result,
        const true_type& );

    // IsPlainData: the tag that says whether a type may be copied as memory.
    inline true_type IsPlainData( const char* )
    {
        return true_type();
    }

    // copy: copies a range of bytes and gives the end of the copy.
    inline char* copy( const char* First, const char* Last, char* Result )
    {
        return copy_aux( First, Last, Result, IsPlainData( Result ) );
    }
}

namespace _STL {
    template <class T, class A>
    inline vector<T, A>::~vector()
    {
    }
}

// LobbyClient::CheckReply. The original at 0x241e70 is outside this file's run of units: the
// compiler lays out the exception states of a clDataList differently in the first function of a
// file that destroys one. This is that first function.
bool LobbyClient::CheckReply( unsigned short MessageType, unsigned char* Result, int* Error )
{
    clDataList Values;
    unsigned short Kind;
    unsigned short AnsweredType;

    if ( Message == 0 || Message->Type != 0xd1 ) {
        return false;
    }
    if ( !Message->Data->GetNumber( &Kind, 0 ) ) {
        return false;
    }
    if ( !Message->Data->GetList( &Values, 1 ) ) {
        return false;
    }
    *Result = (unsigned char)Kind;
    if ( !Values.GetNumber( &AnsweredType, 0 ) || AnsweredType != MessageType ) {
        return false;
    }
    switch ( *Result ) {
    case 0x26:
        return true;
    case 0x27: {
        clDataList Answer;

        if ( !Values.GetList( &Answer, 1 ) ) {
            return false;
        }
        return Answer.GetNumber( Error, 0 );
    }
    }
    return false;
}

// LobbyClient::EnterRoom
bool LobbyClient::EnterRoom( const clDataList* Data, unsigned short* Kind, char* Name, int* RoomId,
    int* ServerId, int* Field_4, int* Field_5, unsigned short* Field_6, char* Address,
    char* Field_8, char* Field_9, void* Block, int BlockSize, int* Field_b, int* Field_c,
    int* Field_d )
{
    if ( Connection == 0 ) {
        return false;
    }
    if ( !ReadRoom( Data, Kind, Name, RoomId, ServerId, Field_4, Field_5, Field_6, Address,
             Field_8, Field_9, Block, BlockSize, Field_b, Field_c, Field_d ) ) {
        return false;
    }
    Connection->SetRoomServer( *RoomId, *ServerId );
    return true;
}

// LobbyClient::EnterRoom
bool LobbyClient::EnterRoom( const clDataList* Data, unsigned short* Kind, char* Name, int* RoomId,
    int* ServerId, int* Field_4, int* Field_5, unsigned short* Field_6, char* Address,
    char* Field_8, char* Field_9, char* Field_10, char* Field_11, void* Block,
    int BlockSize, int* Field_c, int* Field_d, int* Field_e, int* Field_f, char* Field_12,
    char* Field_13, int* Field_b )
{
    if ( Connection == 0 ) {
        return false;
    }
    if ( !ReadRoom( Data, Kind, Name, RoomId, ServerId, Field_4, Field_5, Field_6, Address,
             Field_8, Field_9, Field_10, Field_11, Block, BlockSize, Field_c, Field_d, Field_e,
             Field_f, Field_12, Field_13, Field_b ) ) {
        return false;
    }
    Connection->SetRoomServer( *RoomId, *ServerId );
    return true;
}

// LobbyClient::ReadAnswer09
bool LobbyClient::ReadAnswer09( unsigned char* Result, int* Number, int* Second )
{
    clDataList Values;
    clDataList Answer;

    if ( Connection == 0 ) {
        return false;
    }
    WaitFor( 9 );
    if ( !Message->Data->GetList( &Values, 1 ) ) {
        return false;
    }
    *Result = 0x27;
    if ( !Values.GetList( &Answer, 1 ) ) {
        return false;
    }
    if ( !Answer.GetNumber( Number, 0 ) ) {
        return false;
    }
    if ( !Answer.GetNumber( Second, 1 ) ) {
        return false;
    }
    return true;
}

// LobbyClient::ReadAnswer17
bool LobbyClient::ReadAnswer17( unsigned char* Result, int* Error, char* Text, int* Number,
    int* ServerId )
{
    clDataList Values;
    clDataList Answer;

    WaitFor( 0x17 );
    if ( !CheckReply( 0x17, Result, Error ) ) {
        return false;
    }
    *ServerId = Message->ServerId;
    if ( !Message->Data->GetList( &Values, 1 ) ) {
        return false;
    }
    if ( !Values.GetList( &Answer, 1 ) ) {
        return false;
    }

    int Index = *Result != 0x26;

    if ( !Answer.GetNumber( Number, Index++ ) ) {
        return false;
    }
    if ( !Answer.GetText( Text, Index ) ) {
        strcpy( Text, EmptyText );
    }
    return true;
}

// LobbyClient::ReadAnswer18
bool LobbyClient::ReadAnswer18( unsigned char* Result, int* Error, char* Text, int* Number,
    int* ServerId )
{
    clDataList Values;
    clDataList Answer;

    WaitFor( 0x18 );
    if ( !CheckReply( 0x18, Result, Error ) ) {
        return false;
    }
    *ServerId = Message->ServerId;
    if ( !Message->Data->GetList( &Values, 1 ) ) {
        return false;
    }
    if ( !Values.GetList( &Answer, 1 ) ) {
        return false;
    }

    int Index = *Result != 0x26;

    if ( !Answer.GetNumber( Number, Index++ ) ) {
        return false;
    }
    if ( !Answer.GetText( Text, Index ) ) {
        strcpy( Text, EmptyText );
    }
    return true;
}

// LobbyClient::ReadLeave: an answer that sends the client to a lobby or away from one.
bool LobbyClient::ReadLeave()
{
    WaitFor( 0xd2 );
    if ( Message == 0 ) {
        return false;
    }

    clDataList Values;
    int ServerId;
    int LobbyId;

    Message->Data->GetList( &Values, 1 );
    switch ( Message->Type ) {
    case 0x26:
        if ( !Values.GetNumber( &LobbyId, 0 ) ) {
            return false;
        }
        Connection->RemoveServer( LobbyId );
        SetConnected( true );
        break;
    case 0x27:
        if ( !Values.GetNumber( &ServerId, 0 ) ) {
            return false;
        }
        if ( !Values.GetNumber( &LobbyId, 1 ) ) {
            return false;
        }
        Connection->AddServer( LobbyId, ServerId );
        break;
    }
    return true;
}

// LobbyClient::ReadAnswer03
bool LobbyClient::ReadAnswer03( unsigned char* Result, int* Error )
{
    clDataList Values;
    clDataList Answer;
    char Address[132];
    int Port;
    int LobbyId;

    WaitFor( 3 );
    if ( !CheckReply( 3, Result, Error ) ) {
        return false;
    }
    if ( !Message->Data->GetList( &Values, 1 ) ) {
        return false;
    }
    if ( !Values.GetList( &Answer, 1 ) ) {
        return false;
    }
    if ( *Result == 0x27 ) {
        if ( !Answer.GetNumber( &LobbyId, 1 ) ) {
            return false;
        }
        Connection->AddServer( LobbyId, *Error );
    } else {
        if ( !Answer.GetNumber( &LobbyId, 0 ) ) {
            return false;
        }
        if ( !Answer.GetText( Address, 1 ) ) {
            return false;
        }
        if ( !Answer.GetNumber( &Port, 2 ) ) {
            return false;
        }
        Connection->Connect( LobbyId, Address, Port, Flag, LocalPort );
    }
    return true;
}

// LobbyClient::ReadAnswer37
bool LobbyClient::ReadAnswer37( int* LobbyId, int* ServerId )
{
    if ( Connection == 0 ) {
        return false;
    }

    clDataList Values;

    WaitFor( 0x37 );
    if ( Message == 0 ) {
        return false;
    }
    *ServerId = Message->ServerId;
    if ( !Message->Data->GetList( &Values, 1 ) ) {
        return false;
    }
    if ( !Values.GetNumber( LobbyId, 0 ) ) {
        return false;
    }
    Connection->SetLobbyServer( *LobbyId, Message->ServerId );
    return true;
}

// LobbyClient::ReadAnswer0c
bool LobbyClient::ReadAnswer0c( unsigned char* Result, int* Error, char* Text, int* Number,
    int* Second )
{
    clDataList Values;
    clDataList Answer;

    WaitFor( 0xc );
    if ( Message == 0 ) {
        return false;
    }
    if ( !CheckReply( 0xc, Result, Error ) ) {
        return false;
    }
    if ( !Message->Data->GetList( &Values, 1 ) ) {
        return false;
    }
    if ( !Values.GetList( &Answer, 1 ) ) {
        return false;
    }
    if ( *Result == 0x27 ) {
        if ( !Answer.GetText( Text, 1 ) ) {
            return false;
        }
    } else {
        if ( !Answer.GetNumber( Number, 0 ) ) {
            return false;
        }
        if ( !Answer.GetText( Text, 1 ) ) {
            return false;
        }
        if ( !Answer.GetNumber( Second, 2 ) ) {
            return false;
        }
        Connection->SetRoomServer( *Number, *Second );
    }
    return true;
}

// LobbyClient::ReadAnswer11
bool LobbyClient::ReadAnswer11( unsigned char* Result, int* Error, int* Number, int* ServerId )
{
    clDataList Values;
    clDataList Answer;

    WaitFor( 0x11 );
    if ( Message == 0 ) {
        return false;
    }
    *ServerId = Message->ServerId;
    if ( !CheckReply( 0x11, Result, Error ) ) {
        return false;
    }
    if ( !Message->Data->GetList( &Values, 1 ) ) {
        return false;
    }
    if ( !Values.GetList( &Answer, 1 ) ) {
        return false;
    }

    int Index = *Result != 0x26;

    if ( !Answer.GetNumber( Number, Index ) ) {
        return false;
    }
    return true;
}

// LobbyClient::ReadAnswer3b
bool LobbyClient::ReadAnswer3b( int* Number, int* ServerId, char* Text, char* Second, char* Third )
{
    clDataList Values;

    WaitFor( 0x3b );
    if ( Message == 0 ) {
        return false;
    }
    *ServerId = Message->ServerId;
    if ( !Message->Data->GetList( &Values, 1 ) ) {
        return false;
    }
    if ( !Values.GetNumber( Number, 0 ) ) {
        return false;
    }
    if ( !Values.GetText( Text, 1 ) ) {
        return false;
    }
    Values.GetText( Second, 2 );
    Values.GetText( Third, 3 );
    return true;
}

// LobbyClient::ReadAnswer1b
bool LobbyClient::ReadAnswer1b( unsigned char* Result, int* Error, char* Text, int* Number,
    int* ServerId )
{
    clDataList Values;
    clDataList Answer;

    WaitFor( 0x1b );
    if ( Message == 0 ) {
        return false;
    }
    if ( !CheckReply( 0x1b, Result, Error ) ) {
        return false;
    }
    if ( !Message->Data->GetList( &Values, 1 ) ) {
        return false;
    }
    *ServerId = Message->ServerId;
    if ( !Values.GetList( &Answer, 1 ) ) {
        return false;
    }

    int Index = *Result != 0x26;

    if ( !Answer.GetText( Text, Index ) ) {
        return false;
    }
    if ( !Answer.GetNumber( Number, Index + 1 ) ) {
        return false;
    }
    return true;
}

// LobbyClient::ReadAnswer0a
bool LobbyClient::ReadAnswer0a( unsigned char* Result, int* Error, char* Text, int* Number,
    int* ServerId )
{
    clDataList Values;
    clDataList Answer;

    WaitFor( 0xa );
    if ( Message == 0 ) {
        return false;
    }
    if ( !CheckReply( 0xa, Result, Error ) ) {
        return false;
    }
    if ( !Message->Data->GetList( &Values, 1 ) ) {
        return false;
    }
    *ServerId = Message->ServerId;
    if ( !Values.GetList( &Answer, 1 ) ) {
        return false;
    }

    int Index = *Result != 0x26;

    if ( !Answer.GetNumber( Number, Index ) ) {
        return false;
    }
    if ( !Answer.GetText( Text, Index + 1 ) ) {
        return false;
    }
    return true;
}

// LobbyClient::ReadAnswer3d
bool LobbyClient::ReadAnswer3d( int* Number, int* ServerId, char* Text )
{
    clDataList Values;

    WaitFor( 0x3d );
    if ( Message == 0 ) {
        return false;
    }
    *ServerId = Message->ServerId;
    if ( !Message->Data->GetList( &Values, 1 ) ) {
        return false;
    }
    if ( !Values.GetNumber( Number, 0 ) ) {
        return false;
    }
    if ( !Values.GetText( Text, 1, 0x81 ) ) {
        return false;
    }
    return true;
}

// LobbyClient::ReadAnswer39
bool LobbyClient::ReadAnswer39( int* Number, int* ServerId, int* Second )
{
    clDataList Values;

    WaitFor( 0x39 );
    if ( Message == 0 ) {
        return false;
    }
    *ServerId = Message->ServerId;
    if ( !Message->Data->GetList( &Values, 1 ) ) {
        return false;
    }
    if ( !Values.GetNumber( Number, 0 ) ) {
        return false;
    }
    if ( !Values.GetNumber( Second, 1 ) ) {
        return false;
    }
    return true;
}

// LobbyClient::ReadAnswer0e
bool LobbyClient::ReadAnswer0e( unsigned char* Result, int* Error, int* Number, int* ServerId,
    int* Second )
{
    clDataList Values;
    clDataList Answer;

    WaitFor( 0xe );
    if ( Message == 0 ) {
        return false;
    }
    *ServerId = Message->ServerId;
    if ( !CheckReply( 0xe, Result, Error ) ) {
        return false;
    }
    if ( !Message->Data->GetList( &Values, 1 ) ) {
        return false;
    }
    if ( !Values.GetList( &Answer, 1 ) ) {
        return false;
    }
    if ( *Result == 0x27 ) {
        if ( !Answer.GetNumber( Number, 1 ) ) {
            return false;
        }
    } else {
        if ( !Answer.GetNumber( Number, 0 ) ) {
            return false;
        }
        if ( !Answer.GetNumber( Second, 1 ) ) {
            return false;
        }
    }
    return true;
}

// LobbyClient::ReadAnswer08
bool LobbyClient::ReadAnswer08( unsigned char* Result, int* Error, int* Number, int* ServerId )
{
    clDataList Values;
    clDataList Answer;

    WaitFor( 8 );
    if ( Message == 0 ) {
        return false;
    }
    *ServerId = Message->ServerId;
    if ( !CheckReply( 8, Result, Error ) ) {
        return false;
    }
    if ( !Message->Data->GetList( &Values, 1 ) ) {
        return false;
    }
    if ( !Values.GetList( &Answer, 1 ) ) {
        return false;
    }

    int Index = *Result != 0x26;

    if ( !Answer.GetNumber( Number, Index ) ) {
        return false;
    }
    return true;
}

// LobbyClient::ReadAnswer3e
bool LobbyClient::ReadAnswer3e( int* Number, int* ServerId, int* Second )
{
    clDataList Values;

    WaitFor( 0x3e );
    if ( Message == 0 ) {
        return false;
    }
    *ServerId = Message->ServerId;
    if ( !Message->Data->GetList( &Values, 1 ) ) {
        return false;
    }
    if ( !Values.GetNumber( Number, 0 ) ) {
        return false;
    }
    if ( !Values.GetNumber( Second, 1 ) ) {
        return false;
    }
    return true;
}

// LobbyClient::ReadAnswer1f
bool LobbyClient::ReadAnswer1f( unsigned char* Result, int* Error, int* Number, int* ServerId )
{
    clDataList Values;
    clDataList Answer;

    WaitFor( 0x1f );
    if ( Message == 0 ) {
        return false;
    }
    *ServerId = Message->ServerId;
    if ( !CheckReply( 0x1f, Result, Error ) ) {
        return false;
    }
    if ( !Message->Data->GetList( &Values, 1 ) ) {
        return false;
    }
    if ( !Values.GetList( &Answer, 1 ) ) {
        return false;
    }

    int Index = *Result != 0x26;

    if ( !Answer.GetNumber( Number, Index ) ) {
        return false;
    }
    return true;
}

// LobbyClient::ReadAnswer1e
bool LobbyClient::ReadAnswer1e( unsigned char* Result, int* Error, int* Number )
{
    clDataList Values;
    clDataList Answer;

    WaitFor( 0x1e );
    if ( Message == 0 ) {
        return false;
    }
    if ( !CheckReply( 0x1e, Result, Error ) ) {
        return false;
    }
    if ( !Message->Data->GetList( &Values, 1 ) ) {
        return false;
    }
    if ( !Values.GetList( &Answer, 1 ) ) {
        return false;
    }

    int Index = *Result != 0x26;

    if ( !Answer.GetNumber( Number, Index ) ) {
        return false;
    }
    return true;
}

// LobbyClient::ReadAnswer20: tells the game the address and port of every peer in the answer.
bool LobbyClient::ReadAnswer20()
{
    clDataList Values;
    clDataList Peer;
    char Address[16];
    unsigned short Port = 0;
    int Index = 1;
    int RoomId;

    WaitFor( 0x20 );
    if ( Message == 0 ) {
        return false;
    }

    int ServerId = Message->ServerId;

    if ( !Message->Data->GetList( &Values, 1 ) ) {
        return false;
    }
    if ( !Values.GetNumber( &RoomId, 0 ) ) {
        return false;
    }
    while ( Values.GetList( &Peer, Index ) ) {
        if ( !Peer.GetText( Address, 0 ) ) {
            return false;
        }
        if ( !Peer.GetNumber( &Port, 1 ) ) {
            return false;
        }
        Callbacks->OnPeerAddress( RoomId, ServerId, Address, Port );
        ++Index;
    }
    return true;
}

// LobbyClient::ReadAnswer0f
bool LobbyClient::ReadAnswer0f( unsigned char* Result, int* Error, int* Number, int* ServerId )
{
    clDataList Values;
    clDataList Answer;

    WaitFor( 0xf );
    if ( Message == 0 ) {
        return false;
    }
    *ServerId = Message->ServerId;
    if ( !CheckReply( 0xf, Result, Error ) ) {
        return false;
    }
    if ( !Message->Data->GetList( &Values, 1 ) ) {
        return false;
    }
    if ( !Values.GetList( &Answer, 1 ) ) {
        return false;
    }

    int Index = *Result != 0x26;

    if ( !Answer.GetNumber( Number, Index ) ) {
        return false;
    }
    return true;
}

// LobbyClient::ReadAnswer21
bool LobbyClient::ReadAnswer21( unsigned char* Result, int* Error, int* Number, int* ServerId )
{
    clDataList Values;
    clDataList Answer;

    WaitFor( 0x21 );
    if ( Message == 0 ) {
        return false;
    }
    *ServerId = Message->ServerId;
    if ( !CheckReply( 0x21, Result, Error ) ) {
        return false;
    }
    if ( !Message->Data->GetList( &Values, 1 ) ) {
        return false;
    }
    if ( !Values.GetList( &Answer, 1 ) ) {
        return false;
    }

    int Index = *Result != 0x26;

    if ( !Answer.GetNumber( Number, Index ) ) {
        return false;
    }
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

// LobbyClient::ReadAnswer29
bool LobbyClient::ReadAnswer29( unsigned char* Result, int* Error, int* Number, int* ServerId )
{
    clDataList Values;
    clDataList Answer;

    WaitFor( 0x29 );
    if ( Message == 0 ) {
        return false;
    }
    *ServerId = Message->ServerId;
    if ( !CheckReply( 0x29, Result, Error ) ) {
        return false;
    }
    if ( !Message->Data->GetList( &Values, 1 ) ) {
        return false;
    }
    if ( !Values.GetList( &Answer, 1 ) ) {
        return false;
    }

    int Index = *Result != 0x26;

    if ( !Answer.GetNumber( Number, Index ) ) {
        return false;
    }
    return true;
}

// LobbyClient::ReadAnswer24
bool LobbyClient::ReadAnswer24( unsigned char* Result, int* Error, int* Number, int* ServerId,
    char* Text )
{
    clDataList Values;
    clDataList Answer;

    WaitFor( 0x24 );
    if ( Message == 0 ) {
        return false;
    }
    *ServerId = Message->ServerId;
    if ( !CheckReply( 0x24, Result, Error ) ) {
        return false;
    }
    if ( !Message->Data->GetList( &Values, 1 ) ) {
        return false;
    }
    if ( !Values.GetList( &Answer, 1 ) ) {
        return false;
    }

    int Index = *Result != 0x26;

    if ( !Answer.GetNumber( Number, Index++ ) ) {
        return false;
    }
    if ( !Answer.GetText( Text, Index ) ) {
        return false;
    }
    return true;
}

// LobbyClient::ReadAnswer28
bool LobbyClient::ReadAnswer28( unsigned char* Result, int* Error, int* Number, int* ServerId,
    char* Text )
{
    clDataList Values;
    clDataList Answer;

    WaitFor( 0x28 );
    if ( Message == 0 ) {
        return false;
    }
    *ServerId = Message->ServerId;
    if ( !CheckReply( 0x28, Result, Error ) ) {
        return false;
    }
    if ( !Message->Data->GetList( &Values, 1 ) ) {
        return false;
    }
    if ( !Values.GetList( &Answer, 1 ) ) {
        return false;
    }

    int Index = *Result != 0x26;

    if ( !Answer.GetNumber( Number, Index++ ) ) {
        return false;
    }
    if ( !Answer.GetText( Text, Index ) ) {
        return false;
    }
    return true;
}

// LobbyClient::ReadAnswer3f
bool LobbyClient::ReadAnswer3f( int* Number, int* ServerId, char* Text )
{
    clDataList Values;

    WaitFor( 0x3f );
    if ( Message == 0 ) {
        return false;
    }
    *ServerId = Message->ServerId;
    if ( !Message->Data->GetList( &Values, 1 ) ) {
        return false;
    }
    if ( !Values.GetNumber( Number, 0 ) ) {
        return false;
    }
    if ( !Values.GetText( Text, 1, 0x81 ) ) {
        return false;
    }
    return true;
}

// LobbyClient::ReadAnswer41
bool LobbyClient::ReadAnswer41( int* Number, int* ServerId )
{
    clDataList Values;

    WaitFor( 0x41 );
    if ( Message == 0 ) {
        return false;
    }
    *ServerId = Message->ServerId;
    if ( !Message->Data->GetList( &Values, 1 ) ) {
        return false;
    }
    if ( !Values.GetNumber( Number, 0 ) ) {
        return false;
    }
    return true;
}

// LobbyClient::ReadAnswer12
bool LobbyClient::ReadAnswer12( int* ServerId )
{
    WaitFor( 0x12 );
    if ( Message == 0 ) {
        return false;
    }
    *ServerId = Message->ServerId;
    return true;
}

// LobbyClient::ReadAnswer06
bool LobbyClient::ReadAnswer06( int* ServerId )
{
    WaitFor( 6 );
    if ( Message == 0 ) {
        return false;
    }
    *ServerId = Message->ServerId;
    return true;
}

// LobbyClient::ReadAnswer2a
bool LobbyClient::ReadAnswer2a( unsigned char* Result, int* Error )
{
    WaitFor( 0x2a );
    if ( Message == 0 ) {
        return false;
    }
    if ( !CheckReply( 0x2a, Result, Error ) ) {
        return false;
    }
    return true;
}

// LobbyClient::SetCallbacks: the game's callbacks replace the ones the library made.
bool LobbyClient::SetCallbacks( clLobbyCB* InCallbacks )
{
    if ( !bUserCallbacks ) {
        delete Callbacks;
    }
    bUserCallbacks = true;
    Callbacks = InCallbacks;
    return true;
}

// LobbyClient::CheckIdle: tells the game when the last lobby server is gone.
bool LobbyClient::CheckIdle()
{
    if ( Connection != 0 && Connection->Servers.size() == 0 && Connection->unk_b0 == 0 ) {
        Callbacks->OnDisconnected();
        SetConnected( false );
    }
    return true;
}

// LobbyClient::HandleAnswer12
bool LobbyClient::HandleAnswer12()
{
    int ServerId;

    if ( ReadAnswer12( &ServerId ) && bConnected ) {
        Callbacks->OnLobbyServerLeft( ServerId );
    }
    return true;
}

// LobbyClient::HandleDisconnect
bool LobbyClient::HandleDisconnect()
{
    if ( !bConnected ) {
        return false;
    }
    WaitFor( -3 );
    CheckIdle();
    return true;
}
