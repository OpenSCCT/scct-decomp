// versus_ubi_friends_client.h -- the friends service of the ubi.com library
//
// clFriendsCallbacks, clFriendsCB and CMsgQueue are named by the type information. The client
// itself has none: its name and its members' are invented, and a request or a reader carries the
// number of its message type.

#ifndef VERSUS_UBI_FRIENDS_CLIENT_H
#define VERSUS_UBI_FRIENDS_CLIENT_H

#include "versus_ubi_connection.h"

// clExtalloc_Override_Baseclass: gives an object a virtual destructor and the library's allocator.
class clExtalloc_Override_Baseclass : public virtual ExtAlloc::OverrideAllocOperators {
public:
    virtual ~clExtalloc_Override_Baseclass();
};

// clFriendsCallbacks: what the friends service reports; the slots are not declared.
class clFriendsCallbacks {
public:
    virtual void OnFriends00( unsigned char Result, int Error ) = 0;
};

// clFriendsCB: the callbacks the library falls back on, which it owns.
class clFriendsCB : public clFriendsCallbacks, public virtual clExtalloc_Override_Baseclass {
};

// FriendsClient: sends the requests of the friends service and reads its messages.
class FriendsClient {
public:
    void SetCallbacks( clFriendsCB* InCallbacks );

    bool SendRequest5c();
    bool SendRequest4e( int First, int Second );
    bool SendRequest4b( const char* First, const char* Second, int Number );
    bool SendRequest4c( const char* Text );
    bool SendRequest5b( const char* Text, const void* Block, int BlockSize );

    bool ReadReply4b( unsigned char* Result, int* Error, char* Text );
    bool ReadReply4c( unsigned char* Result, int* Error, char* Text );
    bool ReadMessage65( char* First, char* Second, char* Third );
    bool ReadReply58( unsigned char* Result, int* Error, char* Text );
    bool ReadMessage5a( char* Text, char** Block, int* BlockSize );
    bool ReadReply5b( unsigned char* Result, int* Error, char* Text );
    bool ReadMessage4a( char* First, int* Number, char* Second, int* SecondNumber,
        int* ThirdNumber, char* Third );
    bool ReadReply08( unsigned char* Result, int* Error, char* First, int* Number, char* Second );

private:
    // TakeMessage: replaces the held message by the next one of a type.
    void TakeMessage( unsigned char Type );
    void CopyText( char* Target, const char* Source );
    bool ReadResult( unsigned char Type, unsigned char* Result, int* Error );

    int unk_00;
    CCurMessage* Message;
    CConnection* Connection;
    CMsgQueue* Messages;
    clFriendsCB* Callbacks;
    bool bUserCallbacks;
};

#endif
