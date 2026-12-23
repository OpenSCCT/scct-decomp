// versus_ubi_proxy_connection.cpp -- the ubi.com library's connection to a proxy

#include <stdio.h>

#include "versus_ubi_proxy_connection.h"

// The types of message this connection sends and reads. The names of the first three come from
// the texts printed when one fails.
enum {
    MESSAGE_SUCCESS = 0x26,
    MESSAGE_FAILURE = 0x27,
    MESSAGE_LOGIN_WAIT_MODULE = 0x4d,
    MESSAGE_JOIN_WAIT_MODULE = 0x5d,
    MESSAGE_LOGIN = 0x66,
    MESSAGE_PROXY = 0xcc
};

// The two ends of a message to the proxy.
enum {
    SENDER = 8,
    RECEIVER = 0xb
};

// clProxyConnection::clProxyConnection
clProxyConnection::clProxyConnection( const char* InAddress, unsigned short InPort,
    clProxyHandler* InHandler, MessageLog* InLog, unsigned short InId )
    : clConnectElem( 0x22, 0x1e, 8, 0xb, 0x69, 0, 0 )
    , Port( InPort )
    , State( Disconnected )
    , Handler( InHandler )
    , NextId( 1 )
    , Log( InLog )
    , Id( InId )
{
    Address = InAddress != 0 ? InAddress : GUbiEmptyText;
}

// clProxyConnection::~clProxyConnection
clProxyConnection::~clProxyConnection()
{
}

// clProxyConnection::Request: keeps a request to be sent; gives the number of the answer.
int clProxyConnection::Request( unsigned short MessageType, clDataList* Values )
{
    int RequestId = NewRequestId();
    clDataList Message;

    Message.Add( (int)MessageType );
    Message.Add( RequestId );
    Message.Add( *Values );
    Pending.push_back( new clProxyMessage( MESSAGE_PROXY, Message ) );
    return RequestId;
}

// clProxyConnection::SendPending: sends what the state of the connection allows.
bool clProxyConnection::SendPending()
{
    clPointerList<clProxyMessage*>::iterator Position = Pending.begin();

    while ( Position != Pending.end() ) {
        if ( State == Disconnected ) {
            return false;
        }
        if ( State != LoggedIn && ( *Position )->Type == MESSAGE_PROXY ) {
            ++Position;
            continue;
        }

        unsigned short Type = ( *Position )->Type;

        if ( !Send( Type, SENDER, RECEIVER, &( *Position )->Data ) ) {
            return false;
        }
        Position = Pending.Erase( Position );
    }
    return true;
}

// clProxyConnection::Login: connects to the proxy and sends it a name and a password.
bool clProxyConnection::Login( const char* User, const char* Password )
{
    char Text[256];

    if ( !Connect( Address.c_str(), Port, 0 ) ) {
        sprintf( Text, "Connection to proxy @ %s:%d failed", Address.c_str(), Port );
        WriteLog( 5, GUbiEmptyText, "PROXY", GUbiEmptyText, Text );
        return false;
    }

    clDataList Message;

    Message.Add( User );
    Message.Add( Password );
    Send( MESSAGE_LOGIN, SENDER, RECEIVER, &Message );
    State = LoggingIn;
    return true;
}

// clProxyConnection::Disconnect
bool clProxyConnection::Disconnect()
{
    UbiDebugPrint( "Disconnecting\n" );
    clConnectElem::Disconnect();
    State = Disconnected;
    return true;
}

// clProxyConnection::Tick: sends and receives for at most a number of milliseconds.
bool clProxyConnection::Tick( unsigned int Limit )
{
    GetElapsedMilliseconds();

    unsigned int Elapsed = 0;

    if ( State == Disconnected ) {
        return false;
    }
    if ( !SendPending() || !Update() ) {
        Disconnect();
        return false;
    }

    clGSMessage* Message = (clGSMessage*)clConnectElem::GetMessage();

    while ( Message != 0 ) {
        WriteMessageLog( 5, GUbiEmptyText, "PROXY", "RCV", Message );

        int RequestId = 0;
        unsigned short MessageType = 0;
        clDataList* Data = Message->Data;
        clDataList* Values = 0;

        switch ( Message->Type ) {
        case MESSAGE_SUCCESS:
            if ( Data->GetBytes( &MessageType, 1, 0 ) && Data->GetList( &Values, 1 ) ) {
                switch ( MessageType ) {
                case MESSAGE_LOGIN:
                    HandleLogin( Message->Type, Values );
                    break;
                case MESSAGE_JOIN_WAIT_MODULE:
                    HandleJoinWaitModule( Message->Type, Values );
                    break;
                case MESSAGE_LOGIN_WAIT_MODULE:
                    HandleLoginWaitModule( Message->Type, Values );
                    break;
                }
            }
            break;
        case MESSAGE_PROXY:
            if ( Data->GetNumber( &MessageType, 0 ) && Data->GetNumber( &RequestId, 1 )
                && Data->TakeList( &Values, 2 ) ) {
                OnMessage( Id, MessageType, RequestId, Values );
            }
            break;
        }
        delete Message;
        Elapsed += GetElapsedMilliseconds();
        if ( Elapsed > Limit ) {
            break;
        }
        Message = (clGSMessage*)clConnectElem::GetMessage();
    }
    return true;
}


// clProxyConnection::HandleLogin: the proxy's answer to a login; asks for the wait module next.
void clProxyConnection::HandleLogin( unsigned short Result, clDataList* Values )
{
    int Error = 0;

    if ( Result == MESSAGE_FAILURE ) {
        char Text[256];

        Values->GetNumber( &Error, 0 );
        sprintf( Text, "GSFAIL when receiving LOGIN (%d)", Error );
        WriteLog( 5, GUbiEmptyText, "PROXY", GUbiEmptyText, Text );
        UbiDebugPrint( "GSFAIL when receiving LOGIN (%d)\n", Error );
        Disconnect();
        OnLogin( Id, MESSAGE_FAILURE, Values );
    } else {
        OnLogin( Id, Result, Values );

        clDataList Message;

        Send( MESSAGE_JOIN_WAIT_MODULE, SENDER, RECEIVER, &Message );
    }
}

// clProxyConnection::HandleJoinWaitModule: connects to the module the proxy named.
void clProxyConnection::HandleJoinWaitModule( unsigned short Result, clDataList* Values )
{
    int Error = 0;
    char Text[256];

    if ( Result == MESSAGE_FAILURE ) {
        Values->GetNumber( &Error, 0 );
        sprintf( Text, "GSFAIL when receiving JOINWAITMODULE (%d)", Error );
        WriteLog( 5, GUbiEmptyText, "PROXY", GUbiEmptyText, Text );
        UbiDebugPrint( "GSFAIL when receiving JOINWAITMODULE (%d)\n", Error );
        Disconnect();
        OnJoinWaitModule( Id, MESSAGE_FAILURE, Values );
    } else {
        char Name[16];
        char ModuleAddress[129];

        OnJoinWaitModule( Id, Result, Values );

        unsigned short ModulePort = 0;

        Disconnect();
        if ( Values->GetText( Name, 0 ) && Values->GetText( ModuleAddress, 1 )
            && Values->GetNumber( &ModulePort, 2 ) ) {
            if ( !Connect( ModuleAddress, ModulePort, 0 ) ) {
                sprintf( Text, "Connection to proxy wait @ %s:%d failed", ModuleAddress,
                    ModulePort );
                WriteLog( 5, GUbiEmptyText, "PROXY", GUbiEmptyText, Text );
                State = Disconnected;
            } else {
                State = LoggingIn;
                sprintf( Text, "Connected to wait module... Logging in..." );
                WriteLog( 5, GUbiEmptyText, "PROXY", GUbiEmptyText, Text );

                clDataList Message;

                Message.Add( Name );
                Send( MESSAGE_LOGIN_WAIT_MODULE, SENDER, RECEIVER, &Message );
            }
        }
    }
}

// clProxyConnection::HandleLoginWaitModule: the module's answer to a login.
void clProxyConnection::HandleLoginWaitModule( unsigned short Result, clDataList* Values )
{
    int Error = 0;

    if ( Result == MESSAGE_FAILURE ) {
        Values->GetNumber( &Error, 0 );
        UbiDebugPrint( "GSFAIL when receiving LOGINWAITMODULE (%d)\n", Error );
        Disconnect();
        OnLoginWaitModule( Id, MESSAGE_FAILURE, Values );
    } else {
        OnLoginWaitModule( Id, Result, Values );
        UbiDebugPrint( "Logged in to proxy system\n" );
        State = LoggedIn;
    }
}

// clProxyConnection::WriteLog
void clProxyConnection::WriteLog( int Level, const char* Module, const char* DefaultModule,
    const char* Source, const char* Text )
{
    if ( Log != 0 ) {
        Log->Write( Level, Module, DefaultModule, Source, Text );
    }
}

// clProxyConnection::WriteMessageLog
void clProxyConnection::WriteMessageLog( int Level, const char* Module,
    const char* DefaultModule, const char* Source, clGSMessage* Message )
{
    if ( Log != 0 ) {
        Log->WriteMessage( Level, Module, DefaultModule, Source, Message );
    }
}

// clProxyConnection::OnLogin
void clProxyConnection::OnLogin( unsigned short ProxyId, unsigned short Result,
    clDataList* Values )
{
    if ( Handler != 0 ) {
        Handler->OnLogin( ProxyId, Result, Values );
    }
}

// clProxyConnection::OnJoinWaitModule
void clProxyConnection::OnJoinWaitModule( unsigned short ProxyId, unsigned short Result,
    clDataList* Values )
{
    if ( Handler != 0 ) {
        Handler->OnJoinWaitModule( ProxyId, Result, Values );
    }
}

// clProxyConnection::OnLoginWaitModule
void clProxyConnection::OnLoginWaitModule( unsigned short ProxyId, unsigned short Result,
    clDataList* Values )
{
    if ( Handler != 0 ) {
        Handler->OnLoginWaitModule( ProxyId, Result, Values );
    }
}

// clProxyConnection::OnMessage: passes a message on and deletes its values.
void clProxyConnection::OnMessage( unsigned short ProxyId, unsigned short MessageType,
    int RequestId, clDataList* Values )
{
    if ( Handler != 0 ) {
        Handler->OnMessage( ProxyId, MessageType, RequestId, Values );
        delete Values;
    }
}
