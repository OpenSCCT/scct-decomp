// versus_ubi_proxy_reply_4d.cpp -- CProxyHandler::OnLoginWaitModule: an answer passed on as a message
//
// CProxyHandler is named by the type information of the image. The names of its members are
// invented: this one answers request 0x4d.

#include "versus_ubi_clients.h"

// FAKEMATCH: the original is the constructor of UbiClients, see versus_ubi_clients.cpp. A function
// that makes one of the clients has to come before the first one that makes a clDataList: it
// decides how the compiler numbers the exception states of that one.
AccountClient* MakeAccountClient()
{
    return new AccountClient;
}

// CProxyHandler::OnLoginWaitModule: passes the answer to request 0x4d on.
void CProxyHandler::OnLoginWaitModule( unsigned short ProxyId, unsigned short Result,
    clDataList* Data )
{
    clDataList Request;
    clDataList Reply;
    clDataList Values;   // NOTE: original constructs this and never uses it

    if ( Result != 0x26 && Result != 0x27 ) {
        return;
    }
    Data->Add( (int)ProxyId );
    Request.Add( 0x4d );
    Request.Add( *Data );
    Reply.Add( (int)Result );
    Reply.Add( Request );
    Clients->AddServiceMessage( new CCurMessage( 0xcc, &Reply, 0 ) );
}
