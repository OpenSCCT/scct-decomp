// versus_ubi_client_activation.cpp -- the ubi.com client's requests to the CD key service
//
// Class, structure and method names are ours.
#include "versus_build.h"
#include "versus_ubi_arrays.h"
#include "versus_ubi_client.h"

// What the service needs to activate a key.
struct FCDKeyActivation {
    ANSICHAR Game[0x21];
    ANSICHAR Key[0x18];
};

// What the service needs to let the owner of an activated key play.
struct FCDKeyAuthorization {
    FGlobalId ActivationId;
    ANSICHAR Key[0x18];
};

// The CD key library.
int __stdcall UnkFunc_10b357e0(void *Client, void *Game,
                               const FCDKeyActivation *Request, INT Kind) throw();
int __stdcall UnkFunc_10b357f0(void *Client, void *Game,
                               const FCDKeyAuthorization *Request, INT Kind);

// FUbiClient::ActivateCDKey: takes a new key, or renews the one the client has.
void FUbiClient::ActivateCDKey(FString Key, BYTE bRenew)
{
    if (!CDKeyClient)
        return;
    bRenewing = bRenew;
    INT Kind = 9;
    if (!bRenew) {
        Kind = 6;
        strncpy(CDKey, appToAnsi(*Key, 0), sizeof(CDKey));
    }
    FCDKeyActivation Request;
    strncpy(Request.Key, CDKey, sizeof(Request.Key));
    strncpy(Request.Game, UBI_CD_KEY_GAME_NAME, sizeof(Request.Game));
    UnkFunc_10b357e0(CDKeyClient, &CDKeyServer, &Request, Kind);
}

// FUbiClient::AuthorizeCDKey
BYTE FUbiClient::AuthorizeCDKey(BYTE bServer)
{
    if (!CDKeyClient)
        return 0;
    bAuthorizingServer = bServer;
    INT Kind = 9;
    if (!bServer)
        Kind = 6;
    FCDKeyAuthorization Request;
    strncpy(Request.Key, CDKey, sizeof(Request.Key));
    Request.ActivationId = ActivationId;
    UnkFunc_10b357f0(CDKeyClient, &CDKeyServer, &Request, Kind);
    return 1;
}

// Scaffolding for the link, not part of the unit.
void Driver_Activation(FUbiClient *Client, INT *Values,
                   FString *Texts)
{
    Client[0].ActivateCDKey(Texts[0], Values[0]);
    Client[1].ActivateCDKey(Texts[1], Values[1]);
    Values[2] = Client[0].AuthorizeCDKey(Values[3]);
    Values[2] = Client[1].AuthorizeCDKey(Values[4]);
}
