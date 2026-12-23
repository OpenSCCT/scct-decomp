// versus_ubi_lobby_room.cpp -- the ubi.com lobby client hands the description of a room to the game

#include "versus_ubi_lobby_client.h"

extern "C" void* __cdecl memset( void* To, int Value, unsigned int Size );

// LobbyClient::ReadLeft: the kind of the room in message 0x36. The unit is recorded from
// versus_ubi_lobby_client.cpp; it stands here because the compiler lays out the exception states
// of a clDataList differently in the first function of a file that destroys one.
unsigned short LobbyClient::ReadLeft()
{
    clDataList Values;
    unsigned short MessageType;
    unsigned short Kind;

    Message->Data->GetNumber( &MessageType, 0 );
    Message->Data->GetList( &Values, 1 );
    if ( Message == 0 ) {
        return 0;
    }
    if ( MessageType != 0x36 ) {
        return 0;
    }
    Values.GetNumber( &Kind, 0 );
    return Kind;
}

// LobbyClient::OnMessage36: hands the description of a room to the game.
bool LobbyClient::OnMessage36()
{
    clDataList Values;
    char* Block = 0;
    int Extra = 0;
    unsigned short MessageType;
    unsigned short Kind;
    char Name[33];
    int RoomId;
    int ServerId;
    int Field_4;
    int Field_5;
    unsigned short Field_6;
    char Address[16];
    char Field_8[130];
    char Field_9[99];
    int Field_b;
    int Field_c;
    char Field_10[33];
    char Field_11[33];
    int Number_c;
    int Number_d;
    int Number_e;
    int Number_f;
    char Field_12[129];
    char Field_13[129];

    WaitFor( 0x36 );
    Message->Data->GetNumber( &MessageType, 0 );
    Message->Data->GetList( &Values, 1 );
    if ( Message == 0 ) {
        return false;
    }
    if ( MessageType != 0x36 ) {
        return false;
    }

    int BlockSize = GetBlockSize( &Values );

    if ( BlockSize != 0 ) {
        Block = (char*)UbiAllocate( BlockSize + 1 );
        memset( Block, 0, BlockSize + 1 );
    }
    if ( ReadLeft() == 0 ) {
        if ( EnterRoom( &Values, &Kind, Name, &RoomId, &ServerId, &Field_4, &Field_5, &Field_6,
                 Address, Field_8, Field_9, Block, BlockSize, &Field_b, &Field_c, &Extra ) ) {
            Callbacks->OnChildRoom( Kind, Name, RoomId, ServerId, Field_4, Field_5, Field_6,
                Address, Field_8, Field_9, Block, BlockSize, Field_b, Field_c, Extra );
        }
    } else {
        if ( EnterRoom( &Values, &Kind, Name, &RoomId, &ServerId, &Field_4, &Field_5, &Field_6,
                 Address, Field_8, Field_9, Field_10, Field_11, Block, BlockSize, &Number_c,
                 &Number_d, &Number_e, &Number_f, Field_12, Field_13, &Extra )
            && HasName( Field_9 ) ) {
            Callbacks->OnChildRoomEx( Kind, Name, RoomId, ServerId, Field_4, Field_5, Field_6,
                Address, Field_8, Field_9, Field_10, Field_11, Block, BlockSize, Number_c,
                Number_d, Number_e, Number_f, Field_12, Field_13, Extra );
        }
    }
    if ( Block != 0 ) {
        UbiRelease( Block );
    }
    return true;
}
