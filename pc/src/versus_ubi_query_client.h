// versus_ubi_query_client.h -- the ubi.com library's client for the player's friends
//
// clFriendsCB, clExtalloc_Override_Baseclass and CCurMessage are named by the program's type
// information. Every other name is invented. A function named after a number handles or sends the
// message with that number.

#ifndef VERSUS_UBI_QUERY_CLIENT_H
#define VERSUS_UBI_QUERY_CLIENT_H

#include "versus_ubi_callbacks.h"
#include "versus_ubi_connection.h"

// QueryClient: the friends of the player and questions about other players.
class QueryClient : public virtual ExtAlloc::OverrideAllocOperators {
public:
    QueryClient()
    {
        Message = 0;
        Connection = 0;
        Callbacks = new clFriendsCB;
        bUserCallbacks = false;
    }

    ~QueryClient();
    bool SetConnection( CConnection* InConnection, CMsgQueue* InMessages );
    bool ClearConnection();
    void SetCallbacks( clFriendsCB* InCallbacks );

    bool SendRequest08( const char* Name, int Flag );
    bool SendRequest4b( const char* First, const char* Second, int Number );
    bool SendRequest4c( const char* Text );
    bool SendRequest4e( int First, int Second );
    int SendRequest4f( const char* Text );
    int SendRequest50( const char* Text );
    int SendRequest54();
    bool SendRequest5b( const char* Text, const void* Block, int BlockSize );
    bool SendRequest5c();

    // ReadReply<number>: reads the reply to a request, ReadMessage<number> a message that comes
    // on its own.
    bool ReadReply08( unsigned char* Result, int* Error, char* First, int* Number, char* Second );
    bool ReadReply4b( unsigned char* Result, int* Error, char* Text );
    bool ReadReply4c( unsigned char* Result, int* Error, char* Text );
    bool ReadReply4e( unsigned char* Result, int* Error );
    bool ReadReply4f( int* Status, char* Text );
    bool ReadReply50( int* Status, char* Text );
    bool ReadReply51( unsigned char* Result, int* Error );
    bool ReadReply54( int* Status );
    bool ReadReply55( char* Text );
    bool ReadReply58( unsigned char* Result, int* Error, char* Text );
    bool ReadReply5b( unsigned char* Result, int* Error, char* Text );
    bool ReadReply85( unsigned char* Result, int* Error );
    bool ReadReply98( unsigned char* Result, int* Error, char* First, char* Second, char* Third );
    bool ReadMessage4a( char* First, int* Number, char* Second, int* SecondNumber,
        int* ThirdNumber, char* Third );
    bool ReadMessage5a( char* Text, char** Block, int* BlockSize );
    bool ReadMessage65( char* First, char* Second, char* Third );

    // OnMessage<number>: hands a message of one type to the callbacks.
    bool OnMessage08();
    bool OnMessage4a();
    bool OnMessage4b();
    bool OnMessage4c();
    bool OnMessage4e();
    bool OnMessage4f();
    bool OnMessage50();
    bool OnMessage51();
    bool OnMessage54();
    bool OnMessage55();
    bool OnMessage58();
    bool OnMessage5a();
    bool OnMessage5b();
    bool OnMessage65();
    bool OnMessage85();
    bool OnMessage98();

private:
    // TakeMessage: replaces the held message by the next one of a type.
    void TakeMessage( unsigned char Type );
    void CopyText( char* Target, const char* Source );
    bool ReadResult( unsigned char Type, unsigned char* Result, int* Error );

    // TakeMessage5a: hands the block over only when the whole message was read.
    bool TakeMessage5a( char* Name, char** Block, int* BlockSize )
    {
        char* NewBlock = 0;

        if ( ReadMessage5a( Name, &NewBlock, BlockSize ) ) {
            *Block = NewBlock;
            return true;
        }
        return false;
    }

    CCurMessage* Message;
    CConnection* Connection;
    CMsgQueue* Messages;
    clFriendsCB* Callbacks;
    bool bUserCallbacks;
};


#endif
