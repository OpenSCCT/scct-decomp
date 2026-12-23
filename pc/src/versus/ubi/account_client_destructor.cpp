// account_client_destructor.cpp -- the end of the ubi.com library's client for the user's account
//
// The names are invented, see ubi/account_client.h.

#include "account_client.h"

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
