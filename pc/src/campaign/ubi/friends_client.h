// friends_client.h -- the ubi.com library's client for the player's friends
//
// clFriendsCB, clExtalloc_Override_Baseclass and CCurMessage are named by the program's type
// information. The requests and messages have the names that
// clGSMessage::GetTypeName prints; every other name is invented.

#ifndef CAMPAIGN_UBI_FRIENDS_CLIENT_H
#define CAMPAIGN_UBI_FRIENDS_CLIENT_H

#include "ubi_callbacks.h"
#include "connection.h"

// FriendsClient: the friends of the player and questions about other players.
class FriendsClient : public virtual ExtAlloc::OverrideAllocOperators {
public:
    FriendsClient()
    {
        Message = 0;
        Connection = 0;
        Callbacks = new clFriendsCB;
        bUserCallbacks = false;
    }

    ~FriendsClient();
    bool SetConnection( CConnection* InConnection, CMsgQueue* InMessages );
    bool ClearConnection();
    void SetCallbacks( clFriendsCB* InCallbacks );

    bool SendAddFriend( const char* Name, const char* Text, int Number );
    bool SendDelFriend( const char* Name );
    bool SendLoginFriends( int First, int Second );
    int SendAddIgnoreFriend( const char* Name );
    int SendDelIgnoreFriend( const char* Name );
    int SendIgnoreList();
    bool SendPeerPlayer( const char* Name, const void* Info, int InfoSize );
    bool SendDisconnectFriends();
    bool SendFriendList();
    bool SendPagePlayer( const char* Name, const char* Text );
    bool SendStatusChange( int First, int Second );
    bool SendChangeFriend( const char* Name, const char* Text, int Number );
    bool SendRequest98( const char* Name );
    bool SendSearchPlayer( const char* Name, const char* First, const char* Second,
        const char* Third, const char* Fourth, int SearchKind, const char* Language );

    // ReadReply<number>: reads the reply to a request, ReadMessage<number> a message that comes
    // on its own.
    bool ReadSearchPlayer( unsigned char* Result, int* Error, char* Name, int* Number,
        char* SecondText );
    bool ReadAddFriend( unsigned char* Result, int* Error, char* Text );
    bool ReadDelFriend( unsigned char* Result, int* Error, char* Name );
    bool ReadLoginFriends( unsigned char* Result, int* Error );
    bool ReadAddIgnoreFriend( int* Status, char* Name );
    bool ReadDelIgnoreFriend( int* Status, char* Name );
    bool ReadStatusChange( unsigned char* Result, int* Error );
    bool ReadIgnoreList( int* Status );
    bool ReadIgnoreFriend( char* Name );
    bool ReadPagePlayer( unsigned char* Result, int* Error, char* Text );
    bool ReadPeerPlayer( unsigned char* Result, int* Error, char* Text );
    bool ReadChangeFriend( unsigned char* Result, int* Error );
    bool ReadReply98( unsigned char* Result, int* Error, char* FirstText, char* SecondText,
        char* ThirdText );
    bool ReadUpdateFriend( char* Name, int* Status, char* SecondText, int* Second, int* Third,
        char* Game );
    bool ReadPeerMsg( char* Text, char** Block, int* BlockSize );
    bool ReadPager( char* FirstText, char* SecondText, char* ThirdText );

    // OnMessage<number>: hands a message of one type to the callbacks.
    bool OnSearchPlayer();
    bool OnUpdateFriend();
    bool OnAddFriend();
    bool OnDelFriend();
    bool OnLoginFriends();
    bool OnAddIgnoreFriend();
    bool OnDelIgnoreFriend();
    bool OnStatusChange();
    bool OnIgnoreList();
    bool OnIgnoreFriend();
    bool OnPagePlayer();
    bool OnPeerMsg();
    bool OnPeerPlayer();
    bool OnPager();
    bool OnChangeFriend();
    bool OnMessage98();

    // The game's own functions, one by one.
    bool SetLoginFriendsCallback( clFriendsCB::LoginFriendsProc Callback );
    bool SetAddFriendCallback( clFriendsCB::AddFriendProc Callback );
    bool SetDelFriendCallback( clFriendsCB::DelFriendProc Callback );
    bool SetPagerCallback( clFriendsCB::PagerProc Callback );
    bool SetPagePlayerCallback( clFriendsCB::PagePlayerProc Callback );
    bool SetPeerMsgCallback( clFriendsCB::PeerMsgProc Callback );
    bool SetPeerPlayerCallback( clFriendsCB::PeerPlayerProc Callback );
    bool SetChangeFriendCallback( clFriendsCB::ChangeFriendProc Callback );
    bool SetStatusChangeCallback( clFriendsCB::StatusChangeProc Callback );
    bool SetUpdateFriendCallback( clFriendsCB::UpdateFriendProc Callback );
    bool SetSearchPlayerCallback( clFriendsCB::SearchPlayerProc Callback );
    bool SetMessage98Callback( clFriendsCB::Message98Proc Callback );
    void SetAddIgnoreFriendCallback( clFriendsCB::AddIgnoreFriendProc Callback );
    void SetDelIgnoreFriendCallback( clFriendsCB::DelIgnoreFriendProc Callback );
    void SetIgnoreListCallback( clFriendsCB::IgnoreListProc Callback );
    void SetIgnoreFriendCallback( clFriendsCB::IgnoreFriendProc Callback );

private:
    // TakeMessage: replaces the held message by the next one of a type.
    void TakeMessage( unsigned char Type );
    void CopyText( char* Target, const char* Source );
    bool ReadResult( unsigned char Type, unsigned char* Result, int* Error );

    // TakeMessage5a: hands the block over only when the whole message was read.
    bool TakeMessage5a( char* Name, char** Block, int* BlockSize )
    {
        char* NewBlock = 0;

        if ( ReadPeerMsg( Name, &NewBlock, BlockSize ) ) {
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
