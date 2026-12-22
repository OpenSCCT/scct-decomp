// versus_ubi_service_messages.h -- how ServiceClient takes the messages of its proxy
//
// Follows versus_ubi_services.h and versus_ubi_clients.h, each of which declares a part of the two
// classes; their units are bound to those files. The names are invented there, except TakeMessage
// and CloseAll of the proxy, which are the names versus_ubi_group_manager.h gives them.

#ifndef VERSUS_UBI_SERVICE_MESSAGES_H
#define VERSUS_UBI_SERVICE_MESSAGES_H

#include "versus_ubi_message_data.h"

class CConnection;
class CCurMessage;

// ServiceProxy: the services behind the router, each found under its name.
class ServiceProxy {
public:
    CCurMessage* TakeMessage();
    void CloseAll();
};

// ServiceClient: the ladders, the persistent data and the remote algorithms.
class ServiceClient : public virtual ExtAlloc::OverrideAllocOperators {
public:
    CCurMessage* GetMessage();
    void OnRouterLost();
    void OnMessage5d();
    void OnMessage66();
    void TakeMessage( int MessageType );

    CConnection* Router;
    ServiceProxy* Proxy;
};

#endif
