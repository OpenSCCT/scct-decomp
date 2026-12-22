// versus_ubi_friends_block_message.cpp -- the friends service's message with a block of bytes
//
// The client has no type information: its name and its members' are invented, and a reader
// carries the number of its message type. The rest of the client is in
// versus_ubi_friends_client.cpp; the class here declares what this message needs.

#include "versus_ubi_connection.h"

// FriendsClient: sends the requests of the friends service and reads its messages.
class FriendsClient {
public:
    bool SendRequest5c();
    bool ReadMessage5a( char* Text, char** Block, int* BlockSize );

private:
    // TakeMessage: replaces the held message by the next one of a type.
    void TakeMessage( unsigned char Type );
    void CopyText( char* Target, const char* Source );

    int unk_00;
    CCurMessage* Message;
    CConnection* Connection;
};

// ReadBlock: allocates a block and fills it from a piece of a list. The name is invented; the
// image shows it only expanded.
inline bool ReadBlock( const clDataList& List, char** Block, const int* BlockSize,
    unsigned Index )
{
    *Block = (char*)UbiAllocate( *BlockSize );
    return List.GetBytes( *Block, *BlockSize, Index );
}

// FriendsClient::SendRequest5c: recorded from versus_ubi_friends_client.cpp. It stands before
// ReadMessage5a in the image too, whose bytes show that the compiler had seen a function with a
// clDataList before it.
bool FriendsClient::SendRequest5c()
{
    if ( !Connection ) {
        return false;
    }

    clDataList Data;

    Connection->Send( 0x5c, 1, &Data );
    return true;
}

// FriendsClient::ReadMessage5a: a text and a block of bytes, which the caller frees.
bool FriendsClient::ReadMessage5a( char* Text, char** Block, int* BlockSize )
{
    clDataList Content;
    clDataStr* String;

    TakeMessage( 0x5a );
    if ( !Message ) {
        return false;
    }
    if ( Message->Type != 0x5a ) {
        return false;
    }
    if ( !Message->Data->GetTextData( &String, 0 ) ) {
        return false;
    }
    CopyText( Text, String->c_str() );
    if ( !Message->Data->GetList( &Content, 1 ) ) {
        return false;
    }
    if ( !Content.GetBytes( BlockSize, 4, 0 ) ) {
        return false;
    }
    if ( !ReadBlock( Content, Block, BlockSize, 1 ) ) {
        return false;
    }
    return true;
}
