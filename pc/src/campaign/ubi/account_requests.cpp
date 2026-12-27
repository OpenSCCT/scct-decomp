// account_requests.cpp -- account requests to a ubi.com server and their replies

#include "empty_text.h"
#include "account_client.h"

// The names are invented, see ubi/account_client.h.

// AccountClient::~AccountClient: deletes the current message and the library's own callbacks.
AccountClient::~AccountClient()
{
    if ( Message != 0 ) {
        delete Message;
    }
    if ( !bUserCallbacks ) {
        delete Callbacks;
    }
}

extern "C" char* __cdecl strcpy( char* Target, const char* Source );
#pragma intrinsic( strcpy )

// AccountClient::TakeMessage: replaces the held message by the next one of a type
void AccountClient::TakeMessage( int Type )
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

// AccountClient::ClearConnection
bool AccountClient::ClearConnection()
{
    Connection = 0;
    Messages = 0;
    return true;
}

// AccountClient::SetCallbacks: the game's callbacks replace the ones the library made.
void AccountClient::SetCallbacks( clLoginCB* InCallbacks )
{
    if ( !bUserCallbacks ) {
        delete Callbacks;
    }
    bUserCallbacks = true;
    Callbacks = InCallbacks;
}

// AccountClient::Open: connects and starts the secure transmission
bool AccountClient::Open( const char* Address, unsigned short Port )
{
    if ( Connection && Connection->Connect( Address, Port, 1, 30, 0, 0 ) ) {
        return Connection->InitializeSecureTransmission();
    }
    return false;
}

// AccountClient::Close
bool AccountClient::Close()
{
    if ( !Connection ) {
        return false;
    }
    return Connection->Close() ? true : false;
}

// AccountClient::SendLogin
bool AccountClient::SendLogin( const char* Name, const char* Password, const char* Version,
    bool bFourth )
{
    if ( !Connection ) {
        return false;
    }
    clDataList Data;
    int Fourth = bFourth ? 1 : 0;

    Data.Add( Name );
    Data.Add( Password );
    Data.Add( Version );
    Data.Add( (const char*)&Fourth, 1 );
    Connection->SendSecure( 0x66, 1, &Data );
    return true;
}

// AccountClient::SendLoginWaitModule
bool AccountClient::SendLoginWaitModule( const char* Name )
{
    if ( !Connection ) {
        return false;
    }
    clDataList Data;

    Data.Add( Name );
    Connection->Send( MESSAGE_LOGIN_WAIT_MODULE, 1, &Data );
    return true;
}

// AccountClient::SendJoinWaitModule
bool AccountClient::SendJoinWaitModule()
{
    if ( !Connection ) {
        return false;
    }
    clDataList Data;

    Connection->Send( MESSAGE_JOIN_WAIT_MODULE, 1, &Data );
    return true;
}

// AccountClient::SendSleep
bool AccountClient::SendSleep()
{
    if ( !Connection ) {
        return false;
    }

    clDataList Data;

    Connection->Send( MESSAGE_SLEEP, 1, &Data );
    return true;
}

// AccountClient::SendWakeUp
bool AccountClient::SendWakeUp()
{
    if ( !Connection ) {
        return false;
    }

    clDataList Data;

    Connection->Send( MESSAGE_WAKE_UP, 1, &Data );
    return true;
}

// AccountClient::SendPlayerInfo
bool AccountClient::SendPlayerInfo( const char* Name )
{
    if ( !Connection ) {
        return false;
    }
    clDataList Data;

    Data.Add( Name );
    Connection->Send( MESSAGE_PLAYER_INFO, 1, &Data );
    return true;
}

// AccountClient::SendModifyUser
bool AccountClient::SendModifyUser( const char* Password, const char* First, const char* Second,
    const char* Third, const char* Fourth )
{
    if ( !Connection ) {
        return false;
    }
    clDataList Data;

    Data.Add( GUbiEmptyText );
    Data.Add( Password );
    Data.Add( First );
    Data.Add( Second );
    Data.Add( Third );
    Data.Add( Fourth );
    Connection->SendSecure( 0x62, 1, &Data );
    return true;
}

// AccountClient::SendNewUserRequest
bool AccountClient::SendNewUserRequest( const char* Version, const char* Name,
    const char* Password, const char* First, const char* Second, const char* Third,
    const char* Fourth )
{
    if ( !Connection ) {
        return false;
    }
    clDataList Data;

    Data.Add( Version );
    Data.Add( Name );
    Data.Add( Password );
    Data.Add( First );
    Data.Add( Second );
    Data.Add( Third );
    Data.Add( Fourth );
    Connection->SendSecure( 1, 1, &Data );
    return true;
}

// AccountClient::SendMessageOfTheDay
bool AccountClient::SendMessageOfTheDay( const char* Language )
{
    if ( !Connection ) {
        return false;
    }
    clDataList Data;

    Data.Add( Language );
    Connection->Send( MESSAGE_OF_THE_DAY, 1, &Data );
    return true;
}

// AccountClient::OnPlayerInfo
bool AccountClient::OnPlayerInfo()
{
    unsigned char Result;
    char First[0x10];
    char Second[0x21];
    char Third[0x21];
    char Fourth[0x41];
    char Fifth[0x81];
    char PlayerName[0xb];
    char Last[0x81];
    int Error;

    if ( ReadPlayerInfo( &Result, First, Second, Third, Fourth, Fifth, PlayerName, Last,
        &Error ) ) {
        Callbacks->OnPlayerInfo( Result, First, Second, Third, Fourth,
            Fifth, PlayerName, Last, Error );
        return true;
    }
    return false;
}

// AccountClient::OnRouterLost: drops the message that is held and tells the callbacks.
bool AccountClient::OnRouterLost()
{
    TakeMessage( -1 );
    Callbacks->OnRouterLost();
    return true;
}

// AccountClient::ReadPlayerInfo: the answer to SendPlayerInfo, seven texts about an account.
// guess: the first of them is the name that was asked for. The binary value is never used; the
// program constructs and destroys it all the same.
bool AccountClient::ReadPlayerInfo( unsigned char* Result, char* First, char* Second, char* Third,
    char* Fourth, char* Fifth, char* PlayerName, char* Last, int* Error )
{
    clDataList Details;
    clDataBin Bytes;   // NOTE: original constructs this and never uses it

    TakeMessage( MESSAGE_PLAYER_INFO );
    if ( !ReadResult( MESSAGE_PLAYER_INFO, Result, Error ) ) {
        return false;
    }
    if ( *Result == MESSAGE_FAILURE ) {
        return true;
    }
    if ( !Message->Data->GetList( &Details, 1 ) ) {
        return false;
    }
    if ( !Details.GetText( PlayerName, 0 ) ) {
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

// AccountClient::ReadJoinWaitModule: a text and a number
bool AccountClient::ReadJoinWaitModule( unsigned char* Result, char* Address, int* Number,
    int* Error )
{
    clDataStr* String;
    clDataList Details;

    TakeMessage( MESSAGE_JOIN_WAIT_MODULE );
    if ( !ReadResult( MESSAGE_JOIN_WAIT_MODULE, Result, Error ) ) {
        return false;
    }
    if ( *Result == MESSAGE_FAILURE ) {
        return true;
    }
    if ( !Message->Data->GetList( &Details, 1 ) ) {
        return false;
    }
    if ( !Details.GetTextData( &String, 0 ) ) {
        return false;
    }
    CopyText( Address, String->c_str() );
    if ( !Details.GetBytes( Number, 4, 1 ) ) {
        return false;
    }
    return true;
}

// AccountClient::ReadLogin
bool AccountClient::ReadLogin( unsigned char* Result, int* Error )
{
    TakeMessage( MESSAGE_LOGIN );
    return ReadResult( MESSAGE_LOGIN, Result, Error ) ? true : false;
}

// AccountClient::ReadLoginWaitModule
bool AccountClient::ReadLoginWaitModule( unsigned char* Result, int* Error )
{
    TakeMessage( MESSAGE_LOGIN_WAIT_MODULE );
    return ReadResult( MESSAGE_LOGIN_WAIT_MODULE, Result, Error ) ? true : false;
}

// AccountClient::ReadSystemPage: a number and a text
bool AccountClient::ReadSystemPage( int* Number, char* Text )
{
    clDataStr* String;

    TakeMessage( MESSAGE_SYSTEM_PAGE );
    if ( !Message ) {
        return false;
    }
    if ( Message->Type != MESSAGE_SYSTEM_PAGE ) {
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

// AccountClient::ReadNewUserRequest
bool AccountClient::ReadNewUserRequest( unsigned char* Result, int* Error )
{
    TakeMessage( MESSAGE_NEW_USER_REQUEST );
    return ReadResult( MESSAGE_NEW_USER_REQUEST, Result, Error ) ? true : false;
}

// AccountClient::ReadModifyUser
bool AccountClient::ReadModifyUser( unsigned char* Result, int* Error )
{
    TakeMessage( MESSAGE_MODIFY_USER );
    return ReadResult( MESSAGE_MODIFY_USER, Result, Error ) ? true : false;
}

// AccountClient::ReadMessageOfTheDay: two texts
bool AccountClient::ReadMessageOfTheDay( unsigned char* Result, char* UbiText, char* GameText,
    int* Error )
{
    clDataList Details;

    TakeMessage( MESSAGE_OF_THE_DAY );
    if ( !Message ) {
        return false;
    }
    if ( !ReadResult( MESSAGE_OF_THE_DAY, Result, Error ) ) {
        return false;
    }
    if ( *Result == MESSAGE_FAILURE ) {
        return true;
    }
    if ( !Message->Data->GetList( &Details, 1 ) ) {
        return false;
    }
    if ( !Details.GetText( UbiText, 0, 513 ) ) {
        return false;
    }
    if ( !Details.GetText( GameText, 1, 513 ) ) {
        return false;
    }
    return true;
}

// AccountClient::OnJoinWaitModule
bool AccountClient::OnJoinWaitModule()
{
    unsigned char Result;
    char Address[0x81];
    int Number;
    int Error;

    if ( ReadJoinWaitModule( &Result, Address, &Number, &Error ) ) {
        Callbacks->OnJoinWaitModule( Result, Address, Number, Error );
        return true;
    }
    return false;
}

// AccountClient::OnLogin
bool AccountClient::OnLogin()
{
    unsigned char Result;
    int Error;

    if ( ReadLogin( &Result, &Error ) ) {
        Callbacks->OnLogin( Result, Error );
        return true;
    }
    return false;
}

// AccountClient::OnLoginWaitModule
bool AccountClient::OnLoginWaitModule()
{
    unsigned char Result;
    int Error;

    if ( ReadLoginWaitModule( &Result, &Error ) ) {
        Callbacks->OnLoginWaitModule( Result, Error );
        return true;
    }
    return false;
}

// AccountClient::OnSystemPage
bool AccountClient::OnSystemPage()
{
    int Number;
    char Text[0x401];

    if ( ReadSystemPage( &Number, Text ) ) {
        Callbacks->OnSystemPage( Number, Text );
        return true;
    }
    return false;
}

// AccountClient::OnNewUserRequest
bool AccountClient::OnNewUserRequest()
{
    unsigned char Result;
    int Error;

    if ( ReadNewUserRequest( &Result, &Error ) ) {
        Callbacks->OnNewUserRequest( Result, Error );
        return true;
    }
    return false;
}

// AccountClient::OnModifyUser
bool AccountClient::OnModifyUser()
{
    unsigned char Result;
    int Error;

    if ( ReadModifyUser( &Result, &Error ) ) {
        Callbacks->OnModifyUser( Result, Error );
        return true;
    }
    return false;
}

// AccountClient::OnMessageOfTheDay
bool AccountClient::OnMessageOfTheDay()
{
    unsigned char Result;
    char UbiText[0x201];
    char GameText[0x201];
    int Error;

    if ( ReadMessageOfTheDay( &Result, UbiText, GameText, &Error ) ) {
        Callbacks->OnMessageOfTheDay( Result, UbiText, GameText, Error );
        return true;
    }
    return false;
}
