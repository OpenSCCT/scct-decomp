// friends_requests.cpp -- FriendsClient: the requests to the friends service and what it answers
//
// The requests and answers have the names of their messages, which clGSMessage::GetTypeName
// prints. The class itself has no name in the image: it is invented.

#include "friends_client.h"
#include "text_stl.h"
#include "empty_text.h"

#include <string.h>

// ReadBlock: allocates a block and fills it from a piece of a list. The name is invented; the
// image shows it only expanded.
inline bool ReadBlock( const clDataList& List, char** Block, const int* BlockSize,
    unsigned Index )
{
    *Block = (char*)UbiAllocate( *BlockSize );
    return List.GetBytes( *Block, *BlockSize, Index );
}

// FriendsClient::SetCallbacks: the game's callbacks replace the ones the library made.
void FriendsClient::SetCallbacks( clFriendsCB* InCallbacks )
{
    if ( !bUserCallbacks ) {
        delete Callbacks;
    }
    bUserCallbacks = true;
    Callbacks = InCallbacks;
}

// FriendsClient::CopyText
void FriendsClient::CopyText( char* Target, const char* Source )
{
    strcpy( Target, Source );
}

// FriendsClient::ReadResult: reads the result of a reply to a request; a refusal carries an error
// number.
bool FriendsClient::ReadResult( unsigned char Type, unsigned char* Result, int* Error )
{
    unsigned char Echo;

    if ( Message ) {
        *Result = Message->Type;
        if ( *Result == MESSAGE_SUCCESS || *Result == MESSAGE_FAILURE ) {
            if ( Message->Data->GetBytes( &Echo, 1, 0 ) && Echo == Type ) {
                if ( *Result == MESSAGE_FAILURE ) {
                    clDataList Details;

                    if ( !Message->Data->GetList( &Details, 1 ) ) {
                        return false;
                    }
                    if ( !Details.GetBytes( Error, 4, 0 ) ) {
                        return false;
                    }
                }
                return true;
            }
        }
    }
    return false;
}

// FriendsClient::SetConnection: false when the client has a connection already.
bool FriendsClient::SetConnection( CConnection* InConnection, CMsgQueue* InMessages )
{
    if ( Connection != 0 ) {
        return false;
    }
    Connection = InConnection;
    Messages = InMessages;
    return true;
}

// FriendsClient::ClearConnection
bool FriendsClient::ClearConnection()
{
    Connection = 0;
    Messages = 0;
    return true;
}

// FriendsClient::SendDisconnectFriends
bool FriendsClient::SendDisconnectFriends()
{
    if ( !Connection ) {
        return false;
    }

    clDataList Data;

    Connection->Send( MESSAGE_DISCONNECT_FRIENDS, 1, &Data );
    return true;
}

// FriendsClient::SendLoginFriends
bool FriendsClient::SendLoginFriends( int First, int Second )
{
    if ( !Connection ) {
        return false;
    }

    clDataList Data;

    Data.Add( (const char*)&First, 4 );
    Data.Add( (const char*)&Second, 4 );
    Connection->Send( MESSAGE_LOGIN_FRIENDS, 1, &Data );
    return true;
}

// FriendsClient::SendFriendList
bool FriendsClient::SendFriendList()
{
    if ( !Connection ) {
        return false;
    }

    clDataList Data;

    Connection->Send( MESSAGE_FRIEND_LIST, 1, &Data );
    return true;
}

// FriendsClient::SendPagePlayer
bool FriendsClient::SendPagePlayer( const char* Name, const char* Text )
{
    if ( !Connection ) {
        return false;
    }

    clDataList Data;
    clDataList Names;

    Names.Add( Name );
    Data.Add( Names );
    Data.Add( Text );
    Connection->Send( MESSAGE_PAGE_PLAYER, 1, &Data );
    return true;
}

// FriendsClient::SendStatusChange
bool FriendsClient::SendStatusChange( int First, int Second )
{
    if ( !Connection ) {
        return false;
    }

    clDataList Data;

    Data.Add( (const char*)&First, 4 );
    Data.Add( (const char*)&Second, 4 );
    Connection->Send( MESSAGE_STATUS_CHANGE, 1, &Data );
    return true;
}

// FriendsClient::SendChangeFriend
bool FriendsClient::SendChangeFriend( const char* Name, const char* Text, int Number )
{
    if ( !Connection ) {
        return false;
    }

    clDataList Data;

    Data.Add( Name );
    Data.Add( Text );
    Data.Add( (const char*)&Number, 4 );
    Connection->Send( MESSAGE_CHANGE_FRIEND, 1, &Data );
    return true;
}

// FriendsClient::SendRequest98
bool FriendsClient::SendRequest98( const char* Name )
{
    if ( !Connection ) {
        return false;
    }

    clDataList Data;

    Data.Add( Name );
    Connection->Send( MESSAGE_REQUEST_98, 1, &Data );
    return true;
}

// FriendsClient::SendSearchPlayer: the kind of search is sent as a digit.
bool FriendsClient::SendSearchPlayer( const char* Name, const char* First, const char* Second,
    const char* Third, const char* Fourth, int SearchKind, const char* Language )
{
    if ( !Connection ) {
        return false;
    }

    clDataList Data;
    char Digit;

    Data.Add( Name );
    Data.Add( First );
    Data.Add( Second );
    Data.Add( Third );
    Data.Add( Fourth );
    switch ( SearchKind ) {
    case 2:
        Digit = '2';
        break;
    case 1:
        Digit = '1';
        break;
    case 0:
        Digit = '0';
        break;
    default:
        Digit = '0';
        break;
    }
    Data.Add( Digit );
    Data.Add( Language );
    Connection->Send( MESSAGE_SEARCH_PLAYER, 1, &Data );
    return true;
}

// FriendsClient::SendAddFriend
bool FriendsClient::SendAddFriend( const char* Name, const char* Text, int Number )
{
    if ( !Connection ) {
        return false;
    }

    clDataList Data;

    Data.Add( Name );
    Data.Add( Text );
    Data.Add( (const char*)&Number, 4 );
    Connection->Send( MESSAGE_ADD_FRIEND, 1, &Data );
    return true;
}

// FriendsClient::SendDelFriend
bool FriendsClient::SendDelFriend( const char* Name )
{
    if ( !Connection ) {
        return false;
    }

    clDataList Data;

    Data.Add( Name );
    Connection->Send( MESSAGE_DEL_FRIEND, 1, &Data );
    return true;
}

// FriendsClient::SendPeerPlayer: sends a text and a block with its size.
bool FriendsClient::SendPeerPlayer( const char* Name, const void* Info, int InfoSize )
{
    if ( !Connection ) {
        return false;
    }

    clDataList Data;
    clDataList Content;

    Data.Add( Name );
    Content.Add( (const char*)&InfoSize, 4 );
    Content.Add( (const char*)Info, InfoSize );
    Data.Add( Content );
    Connection->Send( MESSAGE_PEER_PLAYER, 1, &Data );
    return true;
}

// FriendsClient::ReadLoginFriends
bool FriendsClient::ReadLoginFriends( unsigned char* Result, int* Error )
{
    TakeMessage( MESSAGE_LOGIN_FRIENDS );
    return ReadResult( MESSAGE_LOGIN_FRIENDS, Result, Error ) ? true : false;
}

// FriendsClient::ReadAddFriend
bool FriendsClient::ReadAddFriend( unsigned char* Result, int* Error, char* Text )
{
    clDataStr* String;

    TakeMessage( MESSAGE_ADD_FRIEND );
    if ( !ReadResult( MESSAGE_ADD_FRIEND, Result, Error ) ) {
        return false;
    }
    if ( *Result != MESSAGE_FAILURE ) {
        if ( !Message->Data->GetTextData( &String, 1 ) ) {
            return false;
        }
        CopyText( Text, String->c_str() );
    }
    return true;
}

// FriendsClient::ReadDelFriend
bool FriendsClient::ReadDelFriend( unsigned char* Result, int* Error, char* Name )
{
    clDataStr* String;

    TakeMessage( MESSAGE_DEL_FRIEND );
    if ( !ReadResult( MESSAGE_DEL_FRIEND, Result, Error ) ) {
        return false;
    }
    if ( *Result != MESSAGE_FAILURE ) {
        if ( !Message->Data->GetTextData( &String, 1 ) ) {
            return false;
        }
        CopyText( Name, String->c_str() );
    }
    return true;
}

// FriendsClient::ReadPager: three texts.
bool FriendsClient::ReadPager( char* FirstText, char* SecondText, char* ThirdText )
{
    TakeMessage( MESSAGE_PAGER );
    if ( !Message ) {
        return false;
    }
    if ( Message->Type != MESSAGE_PAGER ) {
        return false;
    }

    clDataStr* FirstString;
    clDataStr* SecondString;
    clDataStr* ThirdString;

    if ( !Message->Data->GetTextData( &FirstString, 0 ) ) {
        return false;
    }
    CopyText( FirstText, FirstString->c_str() );
    if ( !Message->Data->GetTextData( &SecondString, 1 ) ) {
        return false;
    }
    CopyText( SecondText, SecondString->c_str() );
    if ( !Message->Data->GetTextData( &ThirdString, 2 ) ) {
        return false;
    }
    CopyText( ThirdText, ThirdString->c_str() );
    return true;
}

// FriendsClient::ReadPagePlayer: a refusal repeats the text in its details.
bool FriendsClient::ReadPagePlayer( unsigned char* Result, int* Error, char* Text )
{
    clDataList Details;
    clDataStr* String;

    TakeMessage( MESSAGE_PAGE_PLAYER );
    if ( !ReadResult( MESSAGE_PAGE_PLAYER, Result, Error ) ) {
        return false;
    }
    if ( *Result == MESSAGE_SUCCESS ) {
        if ( !Message->Data->GetTextData( &String, 1 ) ) {
            return false;
        }
        CopyText( Text, String->c_str() );
        return true;
    }
    if ( !Message->Data->GetList( &Details, 1 ) ) {
        return false;
    }
    if ( !Details.GetTextData( &String, 1 ) ) {
        return false;
    }
    CopyText( Text, String->c_str() );
    return true;
}

// FriendsClient::ReadPeerMsg: a text and a block of bytes, which the caller frees.
bool FriendsClient::ReadPeerMsg( char* Text, char** Block, int* BlockSize )
{
    clDataList Content;
    clDataStr* String;

    TakeMessage( MESSAGE_PEER_MSG );
    if ( !Message ) {
        return false;
    }
    if ( Message->Type != MESSAGE_PEER_MSG ) {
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

// FriendsClient::ReadPeerPlayer: a refusal repeats the text in its details.
bool FriendsClient::ReadPeerPlayer( unsigned char* Result, int* Error, char* Text )
{
    clDataList Details;
    clDataStr* String;

    TakeMessage( MESSAGE_PEER_PLAYER );
    if ( !ReadResult( MESSAGE_PEER_PLAYER, Result, Error ) ) {
        return false;
    }
    if ( *Result == MESSAGE_SUCCESS ) {
        if ( !Message->Data->GetTextData( &String, 1 ) ) {
            return false;
        }
        CopyText( Text, String->c_str() );
        return true;
    }
    if ( !Message->Data->GetList( &Details, 1 ) ) {
        return false;
    }
    if ( !Details.GetTextData( &String, 1 ) ) {
        return false;
    }
    CopyText( Text, String->c_str() );
    return true;
}

// FriendsClient::ReadChangeFriend
bool FriendsClient::ReadChangeFriend( unsigned char* Result, int* Error )
{
    TakeMessage( MESSAGE_CHANGE_FRIEND );
    return ReadResult( MESSAGE_CHANGE_FRIEND, Result, Error ) ? true : false;
}

// FriendsClient::ReadStatusChange
bool FriendsClient::ReadStatusChange( unsigned char* Result, int* Error )
{
    TakeMessage( MESSAGE_STATUS_CHANGE );
    return ReadResult( MESSAGE_STATUS_CHANGE, Result, Error ) ? true : false;
}

// FriendsClient::ReadUpdateFriend: three texts and three numbers; the last text may be missing.
bool FriendsClient::ReadUpdateFriend( char* Name, int* Status, char* SecondText, int* Second,
    int* Third, char* Game )
{
    TakeMessage( MESSAGE_UPDATE_FRIEND );
    if ( !Message ) {
        return false;
    }
    if ( Message->Type != MESSAGE_UPDATE_FRIEND ) {
        return false;
    }

    clDataStr* FirstString;
    clDataStr* SecondString;

    if ( !Message->Data->GetTextData( &FirstString, 0 ) ) {
        return false;
    }
    CopyText( Name, FirstString->c_str() );
    if ( !Message->Data->GetBytes( Status, 4, 1 ) ) {
        return false;
    }
    if ( !Message->Data->GetTextData( &SecondString, 2 ) ) {
        return false;
    }
    CopyText( SecondText, SecondString->c_str() );
    if ( !Message->Data->GetBytes( Second, 4, 3 ) ) {
        return false;
    }
    if ( !Message->Data->GetBytes( Third, 4, 4 ) ) {
        return false;
    }
    if ( !Message->Data->GetText( Game, 5 ) ) {
        strncpy( Game, GUbiEmptyText, 0x84 );
        if ( Game[0x83] != 0 ) {
            Game[0x83] = 0;
        }
    }
    return true;
}

// FriendsClient::ReadSearchPlayer: two texts and a number; the second text may be missing.
bool FriendsClient::ReadSearchPlayer( unsigned char* Result, int* Error, char* Name, int* Number,
    char* SecondText )
{
    TakeMessage( MESSAGE_SEARCH_PLAYER );
    if ( !ReadResult( MESSAGE_SEARCH_PLAYER, Result, Error ) ) {
        return false;
    }
    if ( *Result == MESSAGE_SUCCESS ) {
        clDataList Details;

        if ( !Message->Data->GetList( &Details, 1 ) ) {
            return false;
        }
        if ( !Details.GetText( Name, 0 ) ) {
            return false;
        }
        if ( !Details.GetBytes( Number, 4, 1 ) ) {
            return false;
        }
        if ( !Details.GetText( SecondText, 2 ) ) {
            strcpy( SecondText, GUbiEmptyText );
        }
    }
    return true;
}

// The rest of the client is in ubi/friends_client_read_reply58.cpp.

// FriendsClient::ReadReply98: a reply with three texts. No request of this client has its type
bool FriendsClient::ReadReply98( unsigned char* Result, int* Error, char* FirstText,
    char* SecondText, char* ThirdText )
{
    TakeMessage( 0x98 );
    if ( !ReadResult( 0x98, Result, Error ) ) {
        return false;
    }
    if ( *Result == MESSAGE_SUCCESS ) {
        clDataList Details;

        if ( !Message->Data->GetList( &Details, 1 ) ) {
            return false;
        }
        if ( !Details.GetText( FirstText, 0 ) ) {
            return false;
        }
        if ( !Details.GetText( SecondText, 1 ) ) {
            return false;
        }
        if ( !Details.GetText( ThirdText, 2 ) ) {
            return false;
        }
    }
    return true;
}

// FriendsClient::OnLoginFriends
bool FriendsClient::OnLoginFriends()
{
    unsigned char Result;
    int Error;

    if ( ReadLoginFriends( &Result, &Error ) ) {
        Callbacks->OnLoginFriends( Result, Error );
        return true;
    }
    return false;
}

// FriendsClient::OnAddFriend
bool FriendsClient::OnAddFriend()
{
    unsigned char Result;
    int Error;
    char Text[0x10];

    if ( ReadAddFriend( &Result, &Error, Text ) ) {
        Callbacks->OnAddFriend( Result, Error, Text );
        return true;
    }
    return false;
}

// FriendsClient::OnDelFriend
bool FriendsClient::OnDelFriend()
{
    unsigned char Result;
    int Error;
    char Name[0x10];

    if ( ReadDelFriend( &Result, &Error, Name ) ) {
        Callbacks->OnDelFriend( Result, Error, Name );
        return true;
    }
    return false;
}

// FriendsClient::OnPager. The compiler puts the smallest buffer first: the third one holds 13 to
// 15 characters, not 16.
bool FriendsClient::OnPager()
{
    char FirstText[0x10];
    char SecondText[0x401];
    char ThirdText[0xd];

    if ( ReadPager( FirstText, SecondText, ThirdText ) ) {
        Callbacks->OnPager( FirstText, SecondText, ThirdText );
        return true;
    }
    return false;
}

// FriendsClient::OnPagePlayer
bool FriendsClient::OnPagePlayer()
{
    unsigned char Result;
    int Error;
    char Text[0x10];

    if ( ReadPagePlayer( &Result, &Error, Text ) ) {
        Callbacks->OnPagePlayer( Result, Error, Text );
        return true;
    }
    return false;
}

// FriendsClient::OnPeerMsg: reports the message's block and releases it.
bool FriendsClient::OnPeerMsg()
{
    char Name[16];
    char* Info;
    int InfoSize;

    if ( TakeMessage5a( Name, &Info, &InfoSize ) ) {
        Callbacks->OnPeerMsg( Name, Info, InfoSize );
        UbiRelease( Info );
        return true;
    }
    return false;
}

// FriendsClient::OnPeerPlayer
bool FriendsClient::OnPeerPlayer()
{
    unsigned char Result;
    int Error;
    char Text[0x10];

    if ( ReadPeerPlayer( &Result, &Error, Text ) ) {
        Callbacks->OnPeerPlayer( Result, Error, Text );
        return true;
    }
    return false;
}

// FriendsClient::OnChangeFriend
bool FriendsClient::OnChangeFriend()
{
    unsigned char Result;
    int Error;

    if ( ReadChangeFriend( &Result, &Error ) ) {
        Callbacks->OnChangeFriend( Result, Error );
        return true;
    }
    return false;
}

// FriendsClient::OnStatusChange
bool FriendsClient::OnStatusChange()
{
    unsigned char Result;
    int Error;

    if ( ReadStatusChange( &Result, &Error ) ) {
        Callbacks->OnStatusChange( Result, Error );
        return true;
    }
    return false;
}

// FriendsClient::OnUpdateFriend
bool FriendsClient::OnUpdateFriend()
{
    char Name[0x10];
    int Status;
    char SecondText[0x21];
    int Second;
    int Third;
    char Game[0x81];

    if ( ReadUpdateFriend( Name, &Status, SecondText, &Second, &Third, Game ) ) {
        Callbacks->OnUpdateFriend( Name, Status, SecondText, Second, Third, Game );
        return true;
    }
    return false;
}

// FriendsClient::OnSearchPlayer
bool FriendsClient::OnSearchPlayer()
{
    unsigned char Result;
    int Error;
    char Name[0x10];
    int Number;
    char SecondText[0x81];

    if ( ReadSearchPlayer( &Result, &Error, Name, &Number, SecondText ) ) {
        Callbacks->OnSearchPlayer( Result, Error, Name, Number, SecondText );
        return true;
    }
    return false;
}

// FriendsClient::OnMessage98
bool FriendsClient::OnMessage98()
{
    unsigned char Result;
    int Error;
    char FirstText[0x10];
    char SecondText[0x21];
    char ThirdText[0x400];

    if ( ReadReply98( &Result, &Error, FirstText, SecondText, ThirdText ) ) {
        Callbacks->OnMessage98( Result, Error, FirstText, SecondText, ThirdText );
        return true;
    }
    return false;
}

// FriendsClient::SendAddIgnoreFriend
int FriendsClient::SendAddIgnoreFriend( const char* Name )
{
    if ( !Connection ) {
        return 0x82256000;
    }
    if ( Name && strcmp( GUbiEmptyText, Name ) != 0 ) {
        clDataList Data;

        Data.Add( Name );
        Connection->Send( MESSAGE_ADD_IGNORE_FRIEND, 1, &Data );
        return 0x2250000;
    }
    return 0x82256223;
}

// FriendsClient::SendDelIgnoreFriend
int FriendsClient::SendDelIgnoreFriend( const char* Name )
{
    if ( !Connection ) {
        return 0x82256000;
    }
    if ( Name && strcmp( GUbiEmptyText, Name ) != 0 ) {
        clDataList Data;

        Data.Add( Name );
        Connection->Send( MESSAGE_DEL_IGNORE_FRIEND, 1, &Data );
        return 0x2250000;
    }
    return 0x82256223;
}

// FriendsClient::SendIgnoreList
int FriendsClient::SendIgnoreList()
{
    if ( !Connection ) {
        return 0x82256000;
    }
    clDataList Data;

    Connection->Send( MESSAGE_IGNORE_LIST, 1, &Data );
    return 0x2250000;
}

// FriendsClient::ReadAddIgnoreFriend: a refusal carries the text one list deeper
bool FriendsClient::ReadAddIgnoreFriend( int* Status, char* Name )
{
    unsigned char Result;
    int Code;
    clDataList Outer;
    clDataList Inner;

    TakeMessage( MESSAGE_ADD_IGNORE_FRIEND );
    if ( !ReadResult( MESSAGE_ADD_IGNORE_FRIEND, &Result, &Code ) ) {
        return false;
    }
    if ( !Message->Data->GetList( &Outer, 1 ) ) {
        return false;
    }
    if ( Result == MESSAGE_FAILURE ) {
        if ( !Outer.GetList( &Inner, 1 ) ) {
            return false;
        }
        if ( !Inner.GetText( Name, 0, 16 ) ) {
            return false;
        }
        switch ( Code ) {
        case 13:
            *Status = 0x82256221;
            break;
        case 14:
            *Status = 0x8225621a;
            break;
        default:
            *Status = 0x82254005;
            break;
        }
    } else {
        if ( !Outer.GetText( Name, 0, 16 ) ) {
            return false;
        }
        *Status = 0x2250000;
    }
    return true;
}

// FriendsClient::ReadDelIgnoreFriend: a refusal carries the text one list deeper
bool FriendsClient::ReadDelIgnoreFriend( int* Status, char* Name )
{
    unsigned char Result;
    int Code;
    clDataList Outer;
    clDataList Inner;

    TakeMessage( MESSAGE_DEL_IGNORE_FRIEND );
    if ( !ReadResult( MESSAGE_DEL_IGNORE_FRIEND, &Result, &Code ) ) {
        return false;
    }
    if ( !Message->Data->GetList( &Outer, 1 ) ) {
        return false;
    }
    if ( Result == MESSAGE_FAILURE ) {
        if ( !Outer.GetList( &Inner, 1 ) ) {
            return false;
        }
        if ( !Inner.GetText( Name, 0, 16 ) ) {
            return false;
        }
        *Status = Code == 13 ? 0x82256221 : 0x82254005;
    } else {
        if ( !Outer.GetText( Name, 0, 16 ) ) {
            return false;
        }
        *Status = 0x2250000;
    }
    return true;
}

// FriendsClient::ReadIgnoreList
bool FriendsClient::ReadIgnoreList( int* Status )
{
    unsigned char Result;
    int Code;

    TakeMessage( MESSAGE_IGNORE_LIST );
    if ( !ReadResult( MESSAGE_IGNORE_LIST, &Result, &Code ) ) {
        return false;
    }
    if ( Result == MESSAGE_FAILURE ) {
        *Status = Code == 13 ? 0x82256221 : 0x82254005;
    } else {
        *Status = 0x2250000;
    }
    return true;
}

// FriendsClient::ReadIgnoreFriend: a text of at most 16 characters
bool FriendsClient::ReadIgnoreFriend( char* Name )
{
    TakeMessage( MESSAGE_IGNORE_FRIEND );
    if ( !Message ) {
        return false;
    }
    if ( Message->Type != MESSAGE_IGNORE_FRIEND ) {
        return false;
    }
    return Message->Data->GetText( Name, 0, 16 ) ? true : false;
}

// FriendsClient::OnAddIgnoreFriend
bool FriendsClient::OnAddIgnoreFriend()
{
    int Status;
    char Name[0x10];

    if ( ReadAddIgnoreFriend( &Status, Name ) ) {
        Callbacks->OnAddIgnoreFriend( Status, Name );
        return true;
    }
    return false;
}

// FriendsClient::OnDelIgnoreFriend
bool FriendsClient::OnDelIgnoreFriend()
{
    int Status;
    char Name[0x10];

    if ( ReadDelIgnoreFriend( &Status, Name ) ) {
        Callbacks->OnDelIgnoreFriend( Status, Name );
        return true;
    }
    return false;
}

// FriendsClient::OnIgnoreList
bool FriendsClient::OnIgnoreList()
{
    int Status;

    if ( ReadIgnoreList( &Status ) ) {
        Callbacks->OnIgnoreList( Status );
        return true;
    }
    return false;
}

// FriendsClient::OnIgnoreFriend
bool FriendsClient::OnIgnoreFriend()
{
    char Name[0x10];

    if ( ReadIgnoreFriend( Name ) ) {
        Callbacks->OnIgnoreFriend( Name );
        return true;
    }
    return false;
}
