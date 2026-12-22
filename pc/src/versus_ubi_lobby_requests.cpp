// versus_ubi_lobby_requests.cpp -- the lobby requests of the ubi.com library
//
// Each builds a list of the request's values and sends it to a lobby server. The names are
// invented: a request is named after the number of its message type.

#include "versus_ubi_lobby_requests.h"

extern "C" unsigned int __cdecl strlen( const char* Text );

// The functions stand in the order of the image: the compiler lays out the exception states of
// a clDataList differently in the first function of a file that destroys one, so the first one
// here is not a unit of its own.
// LobbyClient::SendRequest2c
bool LobbyClient::SendRequest2c( int ServerId, int RoomId )
{
    if ( Connection == 0 ) {
        return false;
    }

    clDataList Data;

    Data.Add( ServerId );
    return Connection->Send( ServerId, RoomId, 0x2c, 2, Data );
}

// LobbyClient::SendRequest46
bool LobbyClient::SendRequest46( int ServerId, int RoomId )
{
    if ( Connection == 0 ) {
        return false;
    }

    clDataList Data;

    Data.Add( ServerId );
    return Connection->Send( ServerId, RoomId, 0x46, 2, Data );
}

// LobbyClient::SendRequest0a
bool LobbyClient::SendRequest0a( int ServerId, int RoomId, const char* First, const char* Second )
{
    if ( Connection != 0 ) {
        clDataList Data;

        Data.Add( ServerId );
        Data.Add( First );
        Data.Add( Second );
        if ( Connection->Send( ServerId, RoomId, 0xa, 2, Data ) ) {
            return true;
        } else {
            return false;
        }
    }
    return false;
}

// FAKEMATCH: the original is some inline call inside SendRequest1f that is not identified. The
// depth to which the compiler expands the constructors there shows one more than the others have.
inline void AddText( clDataList& Data, const char* Text )
{
    Data.Add( Text );
}

// LobbyClient::SendRequest1f: sends the values that are given, with a mask of which they are.
bool LobbyClient::SendRequest1f( int ServerId, int RoomId, signed char Flag4000,
    signed char Flag10, signed char Flag800, int First, int Second, const char* Text,
    const void* Block, int BlockSize, const void* SecondBlock, int SecondBlockSize )
{
    if ( Connection == 0 ) {
        return false;
    }

    clDataList Data;
    int Flags = 0;
    int Mask = 0;

    Data.Add( ServerId );
    if ( Flag4000 >= 0 ) {
        if ( Flag4000 != 0 ) {
            Flags |= 0x4000;
        }
        Mask |= 0x200;
    }
    if ( Flag10 >= 0 ) {
        if ( Flag10 != 0 ) {
            Flags |= 0x10;
        }
        Mask |= 2;
    }
    if ( Flag800 >= 0 ) {
        if ( Flag800 != 0 ) {
            Flags |= 0x800;
        }
        Mask |= 4;
    }
    if ( First >= 0 ) {
        Mask |= 8;
    }
    if ( Second >= 0 ) {
        Mask |= 0x10;
    }
    if ( Text != 0 ) {
        Mask |= 0x20;
    }
    if ( Block != 0 && BlockSize >= 0 ) {
        Mask |= 0x40;
    }
    if ( SecondBlock != 0 && SecondBlockSize >= 0 ) {
        Mask |= 0x400;
    }
    Data.Add( Mask );
    if ( Mask & ( 0x200 | 2 | 4 ) ) {
        Data.Add( Flags );
    }
    if ( Mask & 8 ) {
        Data.Add( First );
    }
    if ( Mask & 0x10 ) {
        Data.Add( Second );
    }
    if ( Mask & 0x20 ) {
        AddText( Data, Text );
    }
    if ( Mask & 0x40 ) {
        clDataBin Bytes;

        Bytes.Set( Block, BlockSize );
        Data.Add( Bytes );
    }
    if ( Mask & 0x400 ) {
        clDataBin Bytes;

        Bytes.Set( SecondBlock, SecondBlockSize );
        Data.Add( Bytes );
    }
    return Connection->Send( ServerId, RoomId, 0x1f, 2, Data );
}

// LobbyClient::SendRequest1e: sends a list the caller made.
bool LobbyClient::SendRequest1e( int ServerId, int RoomId, const clDataList* Data )
{
    if ( Connection == 0 ) {
        return false;
    }
    return Connection->Send( ServerId, RoomId, 0x1e, 2, *Data ) ? true : false;
}

// LobbyClient::SendRequest21
bool LobbyClient::SendRequest21( int ServerId, int RoomId, const void* Block, int BlockSize,
    const char* Text, unsigned short Number )
{
    if ( Connection != 0 ) {
        clDataList Data;
        clDataBin Bytes;

        Bytes.Set( Block, BlockSize );
        Data.Add( ServerId );
        Data.Add( Bytes );
        Data.Add( Number );
        Data.Add( Text );
        if ( Connection->Send( ServerId, RoomId, 0x21, 2, Data ) ) {
            return true;
        } else {
            return false;
        }
    }
    return false;
}

// LobbyClient::SendRequest23
bool LobbyClient::SendRequest23( int ServerId, int RoomId )
{
    if ( Connection != 0 ) {
        clDataList Data;

        Data.Add( ServerId );
        if ( Connection->Send( ServerId, RoomId, 0x23, 2, Data ) ) {
            return true;
        } else {
            return false;
        }
    }
    return false;
}

// LobbyClient::SendRequest22
bool LobbyClient::SendRequest22( int ServerId, int RoomId )
{
    if ( Connection != 0 ) {
        clDataList Data;

        Data.Add( ServerId );
        if ( Connection->Send( ServerId, RoomId, 0x22, 2, Data ) ) {
            return true;
        } else {
            return false;
        }
    }
    return false;
}

// LobbyClient::SendRequest0f
bool LobbyClient::SendRequest0f( int ServerId, int RoomId )
{
    if ( Connection != 0 ) {
        clDataList Data;

        Data.Add( ServerId );
        if ( Connection->Send( ServerId, RoomId, 0xf, 2, Data ) ) {
            return true;
        } else {
            return false;
        }
    }
    return false;
}

// LobbyClient::SendRequest09
bool LobbyClient::SendRequest09( int ServerId, int RoomId, int Number )
{
    if ( Connection == 0 ) {
        return false;
    }

    clDataList Data;

    Data.Add( ServerId );
    Data.Add( Number );
    return Connection->Send( ServerId, RoomId, 0x9, 2, Data );
}

// LobbyClient::SendRequest24
bool LobbyClient::SendRequest24( int ServerId, int RoomId, const char* First, const char* Second )
{
    if ( Connection != 0 ) {
        clDataList Data;

        Data.Add( ServerId );
        Data.Add( First );
        Data.Add( Second );
        if ( Connection->Send( ServerId, RoomId, 0x24, 2, Data ) ) {
            return true;
        } else {
            return false;
        }
    }
    return false;
}

// LobbyClient::SendRequest28
bool LobbyClient::SendRequest28( int ServerId, int RoomId, const char* Text )
{
    if ( Connection != 0 ) {
        clDataList Data;

        Data.Add( ServerId );
        Data.Add( Text );
        if ( Connection->Send( ServerId, RoomId, 0x28, 2, Data ) ) {
            return true;
        } else {
            return false;
        }
    }
    return false;
}

// LobbyClient::SendRequest2a
bool LobbyClient::SendRequest2a( const void* Block, int BlockSize )
{
    if ( Connection != 0 ) {
        clDataList Data;
        clDataBin Bytes;

        Bytes.Set( Block, BlockSize );
        Data.Add( Bytes );
        if ( Connection->SendToServer( 0x2a, 2, Data ) ) {
            return true;
        } else {
            return false;
        }
    }
    return false;
}

// LobbyClient::SendRequest6a: sends one text through the router.
bool LobbyClient::SendRequest6a( const char* Text )
{
    clDataList Values;
    clDataList Request;

    Values.Add( Text );
    Request.Add( 0x6a );
    Request.Add( Values );
    if ( Router->Send( 0xd1, 1, Request ) ) {
        return true;
    } else {
        return false;
    }
}

// LobbyClient::SendRequest6d: the same with another request number, after forgetting the text.
bool LobbyClient::SendRequest6d( const char* Text )
{
    clDataList Values;
    clDataList Request;

    if ( strlen( Text ) != 0 ) {
        ForgetName( Text );
    }
    Values.Add( Text );
    Request.Add( 0x6d );
    Request.Add( Values );
    if ( Router->Send( 0xd1, 1, Request ) ) {
        return true;
    } else {
        return false;
    }
}
