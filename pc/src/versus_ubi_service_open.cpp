// versus_ubi_service_open.cpp -- the reply that lists the servers of a ubi.com service
//
// The names are invented, see versus_ubi_service_replies.h.

#include "versus_ubi_service_replies.h"

// CCurMessage::CCurMessage: recorded from versus_ubi_connection.cpp and repeated here. The exception
// states of OnMessage01 show that the compiler had seen a constructor like it before.
CCurMessage::CCurMessage( unsigned char InType, const clDataList* InData, int InSource )
{
    Type = InType;
    Data = new clDataList( *InData );
    unk_0c = 0;
    unk_10 = 0;
    unk_14 = 0;
    Source = InSource;
}

// GetAnswer: reads the list the current message carries after its result. An inferred helper: retail
// has only its expanded body, but the point in OnMessage01 where VC6 stops expanding destructors is
// right only with one more inline function here. guess: it was a member of ServiceClient.
inline bool GetAnswer( const ServiceClient* Client, clDataList* Answer )
{
    return Client->Message->Data->GetList( Answer, 1 );
}

// ServiceClient::OnMessage01: reads the servers that offer a service, and opens it.
bool ServiceClient::OnMessage01( unsigned char* Result, int* Error )
{
    clDataList Answer;
    clDataList Values;
    clDataList Servers;
    clDataList Server;
    char Name[0x21];
    char Address[0x81];
    unsigned short Kind;
    unsigned short Group;
    unsigned short Id;
    unsigned short Port;

    TakeMessage( 0x01 );
    if ( !ReadResult( 0x01, Result, Error ) ) {
        return false;
    }
    if ( !GetAnswer( this, &Answer ) ) {
        return false;
    }
    if ( !Answer.GetList( &Values, 1 ) ) {
        return false;
    }
    if ( *Result == ResultFailed ) {
        if ( !Values.GetText( Name, 1 ) ) {
            return false;
        }
        if ( !Values.GetNumber( &Kind, 2 ) ) {
            return false;
        }
        if ( Values.GetNumber( &Group, 3 ) ) {
            Proxy->FailService( Name, Kind, Group );
        }
    } else {
        if ( !Values.GetText( Name, 0 ) ) {
            return false;
        }
        if ( !Values.GetNumber( &Kind, 1 ) ) {
            return false;
        }
        if ( !Values.GetNumber( &Group, 2 ) ) {
            return false;
        }
        if ( !Values.GetList( &Servers, 3 ) ) {
            return false;
        }

        int i = 0;

        while ( Servers.GetList( &Server, i++ ) ) {
            if ( !Server.GetNumber( &Id, 0 ) ) {
                return false;
            }
            if ( !Server.GetText( Address, 1 ) ) {
                return false;
            }
            if ( !Server.GetNumber( &Port, 2 ) ) {
                return false;
            }
            Proxy->AddServer( Id, Address, Port );
            Proxy->AddService( Id, Name, 0, Kind, Group );
        }
        return Proxy->OpenService( Name, Kind, Group );
    }
    return false;
}
