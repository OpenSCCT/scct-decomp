// versus_ubi_account_requests.cpp -- account requests to a ubi.com server and their replies

#include "versus_ubi_empty_text.h"
#include "versus_ubi_account_client.h"

extern "C" char* __cdecl strcpy( char* Target, const char* Source );
#pragma intrinsic( strcpy )

// AccountClient::TakeMessage: replaces the held message by the next one of a type
void AccountClient::TakeMessage( unsigned short Type )
{
    if ( Message ) {
        delete Message;
        Message = 0;
    }
    Message = Messages->Take( Type );
}

// AccountClient::CopyText
void AccountClient::CopyText( char* Target, const char* Source )
{
    strcpy( Target, Source );
}

// AccountClient::ReadResult: reads the result of a reply to a request; a refusal carries an
// error number
bool AccountClient::ReadResult( unsigned char Type, unsigned char* Result, int* Error )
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

// AccountClient::SetConnection: false when the client has a connection already.
bool AccountClient::SetConnection( CConnection* InConnection, CMsgQueue* InMessages )
{
    if ( Connection != 0 ) {
        return false;
    }
    Connection = InConnection;
    Messages = InMessages;
    return true;
}

// AccountClient::Open: connects and starts the secure transmission
bool AccountClient::Open( const char* Address, unsigned short Port )
{
    if ( Connection && Connection->Connect( Address, Port, 1, 30, 0, 0 ) ) {
        return Connection->InitializeSecureTransmission();
    }
    return false;
}

// AccountClient::SendRequest66
bool AccountClient::SendRequest66( const char* First, const char* Second, const char* Third,
    bool bFourth )
{
    if ( !Connection ) {
        return false;
    }
    clDataList Data;
    int Fourth = bFourth ? 1 : 0;

    Data.Add( First );
    Data.Add( Second );
    Data.Add( Third );
    Data.Add( (const char*)&Fourth, 1 );
    Connection->SendSecure( 0x66, 1, &Data );
    return true;
}

// AccountClient::SendRequest4d
bool AccountClient::SendRequest4d( const char* Text )
{
    if ( !Connection ) {
        return false;
    }
    clDataList Data;

    Data.Add( Text );
    Connection->Send( 0x4d, 1, &Data );
    return true;
}

// AccountClient::SendRequest5d
bool AccountClient::SendRequest5d()
{
    if ( !Connection ) {
        return false;
    }
    clDataList Data;

    Connection->Send( 0x5d, 1, &Data );
    return true;
}

// AccountClient::SendRequest13
bool AccountClient::SendRequest13( const char* Text )
{
    if ( !Connection ) {
        return false;
    }
    clDataList Data;

    Data.Add( Text );
    Connection->Send( 0x13, 1, &Data );
    return true;
}

// AccountClient::SendRequest62
bool AccountClient::SendRequest62( const char* First, const char* Second, const char* Third,
    const char* Fourth, const char* Fifth )
{
    if ( !Connection ) {
        return false;
    }
    clDataList Data;

    Data.Add( GUbiEmptyText );
    Data.Add( First );
    Data.Add( Second );
    Data.Add( Third );
    Data.Add( Fourth );
    Data.Add( Fifth );
    Connection->SendSecure( 0x62, 1, &Data );
    return true;
}

// AccountClient::SendRequest01
bool AccountClient::SendRequest01( const char* First, const char* Second, const char* Third,
    const char* Fourth, const char* Fifth, const char* Sixth, const char* Seventh )
{
    if ( !Connection ) {
        return false;
    }
    clDataList Data;

    Data.Add( First );
    Data.Add( Second );
    Data.Add( Third );
    Data.Add( Fourth );
    Data.Add( Fifth );
    Data.Add( Sixth );
    Data.Add( Seventh );
    Connection->SendSecure( 1, 1, &Data );
    return true;
}

// AccountClient::SendRequestde
bool AccountClient::SendRequestde( const char* Text )
{
    if ( !Connection ) {
        return false;
    }
    clDataList Data;

    Data.Add( Text );
    Connection->Send( 0xde, 1, &Data );
    return true;
}

// AccountClient::ReadReply13: the answer to SendRequest13, seven texts about an account.
// guess: the first of them is the name that was asked for. The binary value is never used; the
// program constructs and destroys it all the same.
bool AccountClient::ReadReply13( unsigned char* Result, char* First, char* Second, char* Third,
    char* Fourth, char* Fifth, char* Name, char* Last, int* Error )
{
    clDataList Details;
    clDataBin Bytes;   // NOTE: original constructs this and never uses it

    TakeMessage( 0x13 );
    if ( !ReadResult( 0x13, Result, Error ) ) {
        return false;
    }
    if ( *Result == 0x27 ) {
        return true;
    }
    if ( !Message->Data->GetList( &Details, 1 ) ) {
        return false;
    }
    if ( !Details.GetText( Name, 0 ) ) {
        return false;
    }
    if ( !Details.GetText( First, 1 ) ) {
        return false;
    }
    if ( !Details.GetText( Second, 2 ) ) {
        return false;
    }
    if ( !Details.GetText( Third, 3 ) ) {
        return false;
    }
    if ( !Details.GetText( Fourth, 4 ) ) {
        return false;
    }
    if ( !Details.GetText( Fifth, 5 ) ) {
        return false;
    }
    if ( !Details.GetText( Last, 6 ) ) {
        return false;
    }
    return true;
}

// AccountClient::ReadReply5d: a text and a number
bool AccountClient::ReadReply5d( unsigned char* Result, char* Text, int* Number, int* Error )
{
    clDataStr* String;
    clDataList Details;

    TakeMessage( 0x5d );
    if ( !ReadResult( 0x5d, Result, Error ) ) {
        return false;
    }
    if ( *Result == 0x27 ) {
        return true;
    }
    if ( !Message->Data->GetList( &Details, 1 ) ) {
        return false;
    }
    if ( !Details.GetTextData( &String, 0 ) ) {
        return false;
    }
    CopyText( Text, String->c_str() );
    if ( !Details.GetBytes( Number, 4, 1 ) ) {
        return false;
    }
    return true;
}

// AccountClient::ReadMessageb5: a number and a text
bool AccountClient::ReadMessageb5( int* Number, char* Text )
{
    clDataStr* String;

    TakeMessage( 0xb5 );
    if ( !Message ) {
        return false;
    }
    if ( Message->Type != 0xb5 ) {
        return false;
    }
    if ( !Message->Data->GetBytes( Number, 4, 0 ) ) {
        return false;
    }
    if ( !Message->Data->GetTextData( &String, 1 ) ) {
        return false;
    }
    CopyText( Text, String->c_str() );
    return true;
}

// AccountClient::ReadReplyde: two texts
bool AccountClient::ReadReplyde( unsigned char* Result, char* First, char* Second, int* Error )
{
    clDataList Details;

    TakeMessage( 0xde );
    if ( !Message ) {
        return false;
    }
    if ( !ReadResult( 0xde, Result, Error ) ) {
        return false;
    }
    if ( *Result == 0x27 ) {
        return true;
    }
    if ( !Message->Data->GetList( &Details, 1 ) ) {
        return false;
    }
    if ( !Details.GetText( First, 0, 513 ) ) {
        return false;
    }
    if ( !Details.GetText( Second, 1, 513 ) ) {
        return false;
    }
    return true;
}
