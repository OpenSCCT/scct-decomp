// versus_ubi_query_message5a.cpp -- the ubi.com query client passes on a message with a data block
//
// The class has no type information: its name, its members' and the callback's are invented. A
// function carries the number of its message type. versus_ubi_clients.h has the class as its owner
// sees it, without the reader.

#include "versus_ubi_allocation.h"

// clFriendsCallbacks: what the service reports; a function is known by its slot.
class clFriendsCallbacks {
public:
    virtual void OnFriends00() = 0;
    virtual void OnFriends01() = 0;
    virtual void OnFriends02() = 0;
    virtual void OnFriends03() = 0;
    virtual void OnFriends04() = 0;
    virtual void OnFriends05() = 0;
    virtual void OnFriends06() = 0;
    virtual void OnFriends07() = 0;
    virtual void OnFriends08() = 0;
    virtual void OnFriends09( char* Name, void* Block, unsigned int BlockSize ) = 0;
};

// QueryClient: questions about other players and the messages that answer them.
class QueryClient {
public:
    bool OnMessage5a();

private:
    // ReadMessage5a: the message's sender and its data block, which the reader allocates.
    bool ReadMessage5a( char* Name, void** Block, unsigned int* BlockSize );

    // TakeMessage5a: hands the block over only when the whole message was read.
    bool TakeMessage5a( char* Name, void** Block, unsigned int* BlockSize )
    {
        void* NewBlock = 0;

        if ( ReadMessage5a( Name, &NewBlock, BlockSize ) ) {
            *Block = NewBlock;
            return true;
        }
        return false;
    }

    int unk_00;
    void* Message;
    void* Connection;
    void* Messages;
    clFriendsCallbacks* Callbacks;
};

// QueryClient::OnMessage5a: reports the message's block and releases it.
bool QueryClient::OnMessage5a()
{
    char Name[16];
    void* Block;
    unsigned int BlockSize;

    if ( TakeMessage5a( Name, &Block, &BlockSize ) ) {
        Callbacks->OnFriends09( Name, Block, BlockSize );
        UbiRelease( Block );
        return true;
    }
    return false;
}
