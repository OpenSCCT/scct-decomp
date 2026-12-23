// ubi_client_reset_queries.cpp -- the ubi.com client forgets its address queries
//
// Class and method names are ours.
#include "../build.h"
#include "../ubi/ubi_arrays.h"
#include "ubi_client.h"
#include "../core/app_memzero.h"

// FUbiClient::ResetAddressQueries
void FUbiClient::ResetAddressQueries()
{
    bQueryingAddresses = 0;
    QueryTime = 0;
    for (INT i = 0; i < 4; i++) {
        QueryHandles[i] = 0xff;
        QueryRetries[i] = 0;
    }
    appMemzero(QueriedAddresses, sizeof(QueriedAddresses));
    NumQueries = 0;
}

// Scaffolding for the link, not part of the unit.
void Driver_ResetQueries(FUbiClient *Client)
{
    Client[0].ResetAddressQueries();
    Client[1].ResetAddressQueries();
}
