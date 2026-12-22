// versus_ubi_proxy_reply_5d.cpp -- CProxyHandler::OnReply5d: an answer passed on as a message
//
// CProxyHandler is named by the type information of the image. The names of its members are
// invented: this one answers request 0x5d.

#include "versus_ubi_clients.h"

// FAKEMATCH: the original is the constructor of UbiClients, see versus_ubi_clients.cpp. A function
// that makes one of the clients has to come before the first one that makes a clDataList: it
// decides how the compiler numbers the exception states of that one.
AccountClient* MakeAccountClient()
{
    return new AccountClient;
}

// CProxyHandler::OnReply5d: passes the answer to request 0x5d on.
void CProxyHandler::OnReply5d( unsigned short RequestType, unsigned short Result,
    clDataList* Data )
{
    clDataList Request;
    clDataList Reply;
    clDataList Values;

    if ( Result != 0x26 && Result != 0x27 ) {
        return;
    }
    Data->Add( (int)RequestType );
    Request.Add( 0x5d );
    Request.Add( *Data );
    Reply.Add( (int)Result );
    Reply.Add( Request );
    Clients->AddServiceMessage( new CCurMessage( 0xcc, &Reply, 0 ) );
}
