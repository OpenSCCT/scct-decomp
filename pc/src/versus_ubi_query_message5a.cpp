// versus_ubi_query_message5a.cpp -- the ubi.com query client passes on a message with a data block

#include "versus_ubi_query_client.h"

// QueryClient::OnMessage5a: reports the message's block and releases it.
bool QueryClient::OnMessage5a()
{
    char Name[16];
    char* Block;
    int BlockSize;

    if ( TakeMessage5a( Name, &Block, &BlockSize ) ) {
        Callbacks->OnFriends09( Name, Block, BlockSize );
        UbiRelease( Block );
        return true;
    }
    return false;
}
