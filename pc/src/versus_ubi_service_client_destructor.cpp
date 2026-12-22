// versus_ubi_service_client_destructor.cpp -- the end of the ubi.com library's services client

#include "versus_ubi_service_client.h"

// ServiceClient::~ServiceClient: deletes the proxy, the current message, the library's own
// callbacks and the ladder request; the two maps delete what they own.
ServiceClient::~ServiceClient()
{
    if ( Proxy != 0 ) {
        delete Proxy;
        Proxy = 0;
    }
    if ( Message != 0 ) {
        delete Message;
        Message = 0;
    }
    if ( !bUserPersistentCallbacks ) {
        delete PersistentCallbacks;
        PersistentCallbacks = 0;
    }
    if ( !bUserLadderCallbacks ) {
        delete LadderCallbacks;
        LadderCallbacks = 0;
    }
    delete Request;
    Results.RemoveAll();
    Waiting.RemoveAll();
}
