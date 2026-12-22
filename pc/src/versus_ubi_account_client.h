// versus_ubi_account_client.h -- the ubi.com library's client for the user's account
//
// clLoginCB, clExtalloc_Override_Baseclass and CCurMessage are named by the program's type
// information. Every other name is invented.

#ifndef VERSUS_UBI_ACCOUNT_CLIENT_H
#define VERSUS_UBI_ACCOUNT_CLIENT_H

#include "versus_ubi_services.h"

// clLoginCB: the library's own callbacks for the log-on.
class clLoginCallbacks {
public:
    virtual void UnkCallback_00() = 0;
};

class clLoginCB : public clLoginCallbacks, public virtual clExtalloc_Override_Baseclass {
public:
    virtual void UnkCallback_00();
};

// AccountClient: logging on, and the player's account.
class AccountClient : public virtual ExtAlloc::OverrideAllocOperators {
public:
    ~AccountClient();

private:
    CCurMessage* Message;
    CConnection* Connection;
    CMsgQueue* Messages;
    clLoginCB* Callbacks;
    bool bUserCallbacks;
};

#endif
