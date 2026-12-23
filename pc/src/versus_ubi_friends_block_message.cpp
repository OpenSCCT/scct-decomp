// versus_ubi_friends_block_message.cpp -- the friends service's message with a block of bytes
//
// The rest of the client is in versus_ubi_friends_client.cpp.

#include "versus_ubi_query_client.h"

// ReadBlock: allocates a block and fills it from a piece of a list. The name is invented; the
// image shows it only expanded.
inline bool ReadBlock( const clDataList& List, char** Block, const int* BlockSize,
    unsigned Index )
{
    *Block = (char*)UbiAllocate( *BlockSize );
    return List.GetBytes( *Block, *BlockSize, Index );
}

// QueryClient::SendRequest5c: recorded from versus_ubi_friends_client.cpp. It stands before
// ReadMessage5a in the image too, whose bytes show that the compiler had seen a function with a
// clDataList before it.
bool QueryClient::SendRequest5c()
{
    if ( !Connection ) {
        return false;
    }

    clDataList Data;

    Connection->Send( 0x5c, 1, &Data );
    return true;
}

// QueryClient::ReadMessage5a: a text and a block of bytes, which the caller frees.
bool QueryClient::ReadMessage5a( char* Text, char** Block, int* BlockSize )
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
