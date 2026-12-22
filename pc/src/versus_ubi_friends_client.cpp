// versus_ubi_friends_client.cpp -- requests to the ubi.com friends service and its messages

#include <string.h>

#include "versus_ubi_friends_client.h"

// FriendsClient::SetCallbacks: the game's callbacks replace the ones the library made.
void FriendsClient::SetCallbacks( clFriendsCB* InCallbacks )
{
    if ( !bUserCallbacks ) {
        delete Callbacks;
    }
    bUserCallbacks = true;
    Callbacks = InCallbacks;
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

// FriendsClient::SendRequest5c
bool FriendsClient::SendRequest5c()
{
    if ( !Connection ) {
        return false;
    }

    clDataList Data;

    Connection->Send( 0x5c, 1, &Data );
    return true;
}

// FriendsClient::SendRequest4e
bool FriendsClient::SendRequest4e( int First, int Second )
{
    if ( !Connection ) {
        return false;
    }

    clDataList Data;

    Data.Add( (const char*)&First, 4 );
    Data.Add( (const char*)&Second, 4 );
    Connection->Send( 0x4e, 1, &Data );
    return true;
}

// FriendsClient::SendRequest4b
bool FriendsClient::SendRequest4b( const char* First, const char* Second, int Number )
{
    if ( !Connection ) {
        return false;
    }

    clDataList Data;

    Data.Add( First );
    Data.Add( Second );
    Data.Add( (const char*)&Number, 4 );
    Connection->Send( 0x4b, 1, &Data );
    return true;
}

// FriendsClient::SendRequest4c
bool FriendsClient::SendRequest4c( const char* Text )
{
    if ( !Connection ) {
        return false;
    }

    clDataList Data;

    Data.Add( Text );
    Connection->Send( 0x4c, 1, &Data );
    return true;
}

// FriendsClient::SendRequest5b: sends a text and a block with its size.
bool FriendsClient::SendRequest5b( const char* Text, const void* Block, int BlockSize )
{
    if ( !Connection ) {
        return false;
    }

    clDataList Data;
    clDataList Content;

    Data.Add( Text );
    Content.Add( (const char*)&BlockSize, 4 );
    Content.Add( (const char*)Block, BlockSize );
    Data.Add( Content );
    Connection->Send( 0x5b, 1, &Data );
    return true;
}

// FriendsClient::ReadReply4b
bool FriendsClient::ReadReply4b( unsigned char* Result, int* Error, char* Text )
{
    clDataStr* String;

    TakeMessage( 0x4b );
    if ( !ReadResult( 0x4b, Result, Error ) ) {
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

// FriendsClient::ReadReply4c
bool FriendsClient::ReadReply4c( unsigned char* Result, int* Error, char* Text )
{
    clDataStr* String;

    TakeMessage( 0x4c );
    if ( !ReadResult( 0x4c, Result, Error ) ) {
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

// FriendsClient::ReadMessage65: three texts.
bool FriendsClient::ReadMessage65( char* First, char* Second, char* Third )
{
    TakeMessage( 0x65 );
    if ( !Message ) {
        return false;
    }
    if ( Message->Type != 0x65 ) {
        return false;
    }

    clDataStr* FirstString;
    clDataStr* SecondString;
    clDataStr* ThirdString;

    if ( !Message->Data->GetTextData( &FirstString, 0 ) ) {
        return false;
    }
    CopyText( First, FirstString->c_str() );
    if ( !Message->Data->GetTextData( &SecondString, 1 ) ) {
        return false;
    }
    CopyText( Second, SecondString->c_str() );
    if ( !Message->Data->GetTextData( &ThirdString, 2 ) ) {
        return false;
    }
    CopyText( Third, ThirdString->c_str() );
    return true;
}

// FriendsClient::ReadReply58: a refusal repeats the text in its details.
bool FriendsClient::ReadReply58( unsigned char* Result, int* Error, char* Text )
{
    clDataList Details;
    clDataStr* String;

    TakeMessage( 0x58 );
    if ( !ReadResult( 0x58, Result, Error ) ) {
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

// FriendsClient::ReadMessage5a: a text and a block, which the caller frees.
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
    *Block = (char*)UbiAllocate( *BlockSize );
    if ( !Content.GetBytes( *Block, *BlockSize, 1 ) ) {
        return false;
    }
    return true;
}

// FriendsClient::ReadReply5b: a refusal repeats the text in its details.
bool FriendsClient::ReadReply5b( unsigned char* Result, int* Error, char* Text )
{
    clDataList Details;
    clDataStr* String;

    TakeMessage( 0x5b );
    if ( !ReadResult( 0x5b, Result, Error ) ) {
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

// FriendsClient::ReadMessage4a: three texts and three numbers; the last text may be missing.
bool FriendsClient::ReadMessage4a( char* First, int* Number, char* Second, int* SecondNumber,
    int* ThirdNumber, char* Third )
{
    TakeMessage( 0x4a );
    if ( !Message ) {
        return false;
    }
    if ( Message->Type != 0x4a ) {
        return false;
    }

    clDataStr* FirstString;
    clDataStr* SecondString;

    if ( !Message->Data->GetTextData( &FirstString, 0 ) ) {
        return false;
    }
    CopyText( First, FirstString->c_str() );
    if ( !Message->Data->GetBytes( Number, 4, 1 ) ) {
        return false;
    }
    if ( !Message->Data->GetTextData( &SecondString, 2 ) ) {
        return false;
    }
    CopyText( Second, SecondString->c_str() );
    if ( !Message->Data->GetBytes( SecondNumber, 4, 3 ) ) {
        return false;
    }
    if ( !Message->Data->GetBytes( ThirdNumber, 4, 4 ) ) {
        return false;
    }
    if ( !Message->Data->GetText( Third, 5 ) ) {
        strncpy( Third, unk_10c74eec, 0x84 );
        if ( Third[0x83] != 0 ) {
            Third[0x83] = 0;
        }
    }
    return true;
}

// FriendsClient::ReadReply08: two texts and a number; the second text may be missing.
bool FriendsClient::ReadReply08( unsigned char* Result, int* Error, char* First, int* Number,
    char* Second )
{
    TakeMessage( 8 );
    if ( !ReadResult( 8, Result, Error ) ) {
        return false;
    }
    if ( *Result == MESSAGE_SUCCESS ) {
        clDataList Details;

        if ( !Message->Data->GetList( &Details, 1 ) ) {
            return false;
        }
        if ( !Details.GetText( First, 0 ) ) {
            return false;
        }
        if ( !Details.GetBytes( Number, 4, 1 ) ) {
            return false;
        }
        if ( !Details.GetText( Second, 2 ) ) {
            UbiCopyText( Second, unk_10c74eec );
        }
    }
    return true;
}
