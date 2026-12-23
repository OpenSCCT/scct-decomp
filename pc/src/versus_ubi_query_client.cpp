// versus_ubi_query_client.cpp -- the ubi.com query client's requests and replies

#include "versus_ubi_empty_text.h"
#include "versus_ubi_service_clients.h"

extern "C" int __cdecl strcmp( const char* First, const char* Second );
#pragma intrinsic( strcmp )

// UbiQueryClient::ReadResult: reads the result of a reply to a request; a refusal carries an
// error number
bool UbiQueryClient::ReadResult( unsigned char Type, unsigned char* Result, int* Error )
{
    unsigned char Echo;

    if ( Message ) {
        *Result = Message->Type;
        if ( *Result == 0x26 || *Result == 0x27 ) {
            if ( Message->Data->GetBytes( &Echo, 1, 0 ) && Echo == Type ) {
                if ( *Result == 0x27 ) {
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

// UbiQueryClient::ReadReply98: a reply with three texts. No request of this client has its type
bool UbiQueryClient::ReadReply98( unsigned char* Result, int* Error, char* First, char* Second,
    char* Third )
{
    TakeMessage( 0x98 );
    if ( !ReadResult( 0x98, Result, Error ) ) {
        return false;
    }
    if ( *Result == 0x26 ) {
        clDataList Details;

        if ( !Message->Data->GetList( &Details, 1 ) ) {
            return false;
        }
        if ( !Details.GetText( First, 0 ) ) {
            return false;
        }
        if ( !Details.GetText( Second, 1 ) ) {
            return false;
        }
        if ( !Details.GetText( Third, 2 ) ) {
            return false;
        }
    }
    return true;
}

// UbiQueryClient::SendRequest4f
int UbiQueryClient::SendRequest4f( const char* Text )
{
    if ( !Connection ) {
        return 0x82256000;
    }
    if ( Text && strcmp( GUbiEmptyText, Text ) != 0 ) {
        clDataList Data;

        Data.Add( Text );
        Connection->Send( 0x4f, 1, &Data );
        return 0x2250000;
    }
    return 0x82256223;
}

// UbiQueryClient::SendRequest50
int UbiQueryClient::SendRequest50( const char* Text )
{
    if ( !Connection ) {
        return 0x82256000;
    }
    if ( Text && strcmp( GUbiEmptyText, Text ) != 0 ) {
        clDataList Data;

        Data.Add( Text );
        Connection->Send( 0x50, 1, &Data );
        return 0x2250000;
    }
    return 0x82256223;
}

// UbiQueryClient::SendRequest54
int UbiQueryClient::SendRequest54()
{
    if ( !Connection ) {
        return 0x82256000;
    }
    clDataList Data;

    Connection->Send( 0x54, 1, &Data );
    return 0x2250000;
}

// UbiQueryClient::ReadReply4f: a refusal carries the text one list deeper
bool UbiQueryClient::ReadReply4f( int* Status, char* Text )
{
    unsigned char Result;
    int Code;
    clDataList Outer;
    clDataList Inner;

    TakeMessage( 0x4f );
    if ( !ReadResult( 0x4f, &Result, &Code ) ) {
        return false;
    }
    if ( !Message->Data->GetList( &Outer, 1 ) ) {
        return false;
    }
    if ( Result == 0x27 ) {
        if ( !Outer.GetList( &Inner, 1 ) ) {
            return false;
        }
        if ( !Inner.GetText( Text, 0, 16 ) ) {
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
        if ( !Outer.GetText( Text, 0, 16 ) ) {
            return false;
        }
        *Status = 0x2250000;
    }
    return true;
}

// UbiQueryClient::ReadReply50: a refusal carries the text one list deeper
bool UbiQueryClient::ReadReply50( int* Status, char* Text )
{
    unsigned char Result;
    int Code;
    clDataList Outer;
    clDataList Inner;

    TakeMessage( 0x50 );
    if ( !ReadResult( 0x50, &Result, &Code ) ) {
        return false;
    }
    if ( !Message->Data->GetList( &Outer, 1 ) ) {
        return false;
    }
    if ( Result == 0x27 ) {
        if ( !Outer.GetList( &Inner, 1 ) ) {
            return false;
        }
        if ( !Inner.GetText( Text, 0, 16 ) ) {
            return false;
        }
        *Status = Code == 13 ? 0x82256221 : 0x82254005;
    } else {
        if ( !Outer.GetText( Text, 0, 16 ) ) {
            return false;
        }
        *Status = 0x2250000;
    }
    return true;
}

// UbiQueryClient::ReadReply54
bool UbiQueryClient::ReadReply54( int* Status )
{
    unsigned char Result;
    int Code;

    TakeMessage( 0x54 );
    if ( !ReadResult( 0x54, &Result, &Code ) ) {
        return false;
    }
    if ( Result == 0x27 ) {
        *Status = Code == 13 ? 0x82256221 : 0x82254005;
    } else {
        *Status = 0x2250000;
    }
    return true;
}

// UbiQueryClient::ReadReply55: a text of at most 16 characters
bool UbiQueryClient::ReadReply55( char* Text )
{
    TakeMessage( 0x55 );
    if ( !Message ) {
        return false;
    }
    if ( Message->Type != 0x55 ) {
        return false;
    }
    return Message->Data->GetText( Text, 0, 16 ) ? true : false;
}
