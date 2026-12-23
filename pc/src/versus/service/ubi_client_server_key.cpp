// ubi_client_server_key.cpp -- the ubi.com client has the key of a server authorized
//
// Class, method and member names are ours.
#include "../build.h"
#include "../ubi/ubi_arrays.h"
#include "ubi_client.h"

// FUbiClient::AuthorizeServerCDKey
void FUbiClient::AuthorizeServerCDKey()
{
    UnkFunc_10a78ca0(0);
    bAuthIdPending = 1;
    AuthorizeCDKey(0);
}

// FUbiClient::UnkFunc_10a78ca0
void FUbiClient::UnkFunc_10a78ca0(BYTE bSet)
{
    unk_4b6 = bSet;
}

// Scaffolding for the link, not part of the unit.
void Driver_ServerKey(FUbiClient *Client, const BYTE *Values)
{
    Client[0].AuthorizeServerCDKey();
    Client[1].AuthorizeServerCDKey();
    Client[2].UnkFunc_10a78ca0(Values[0]);
}
