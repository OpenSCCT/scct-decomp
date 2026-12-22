// versus_ubi_service_messages.cpp -- the messages ServiceClient takes from its proxy

#include "versus_ubi_service_messages.h"

// ServiceClient::GetMessage
CCurMessage* ServiceClient::GetMessage()
{
    if ( Proxy != 0 ) {
        return Proxy->TakeMessage();
    }
    return 0;
}

// ServiceClient::OnRouterLost
void ServiceClient::OnRouterLost()
{
    if ( Proxy != 0 ) {
        Proxy->CloseAll();
    }
}

// ServiceClient::OnMessage66
void ServiceClient::OnMessage66()
{
    TakeMessage( 0x66 );
}

// ServiceClient::OnMessage5d
void ServiceClient::OnMessage5d()
{
    TakeMessage( 0x5d );
}
