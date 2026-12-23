// versus_ubi_persistent_client.h -- the client of the ubi.com service that stores data
//
// clPersistentCB and the data classes carry their original names (type information). The other
// names are invented.

#ifndef VERSUS_UBI_PERSISTENT_CLIENT_H
#define VERSUS_UBI_PERSISTENT_CLIENT_H

#include "versus_ubi_router_services.h"

// PersistentClient: reads and stores the persistent data of a player.
class PersistentClient : public ServiceClient {
public:
    enum { MessageRead = 0x401, MessageStored = 0x402 };

    bool ReadSize( int* Size );
    bool ReadStored( unsigned char* Result, int* Error, int* RequestId );
    bool ReadData( unsigned char* Result, int* Error, int* RequestId, char* Data, int* Size );
    bool HandleRead();
    bool SetCallbacks( clPersistentCB* InCallbacks );

    clPersistentCB* Callbacks;
    bool bUserCallbacks;
};

#endif
