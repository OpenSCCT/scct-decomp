// versus_ubi_client_disconnect_cd_key.cpp -- the ubi.com client gives a player's CD key back
//
// Class and method names are ours.
#include "versus_build.h"
#include "versus_ubi_arrays.h"
#include "versus_ubi_client.h"

// The CD key library.
int __stdcall UbiCdKeyValidate(void *Client, void *Game, const FAuthId *AuthId,
                               const ANSICHAR *Name, INT Version);

// FUbiClient::DisconnectCDKey: tells the CD key service once that this player has gone.
BYTE FUbiClient::DisconnectCDKey(const FAuthId *InAuthId)
{
    if (memcmp(InAuthId, &AuthId, sizeof(FAuthId)) == 0) {
        if (DisconnectedPlayers & 1)
            return 0;
        DisconnectedPlayers |= 1;
    } else {
        INT i;
        INT Count = Players.Num();
        for (i = 0; i < Count; i++) {
            if (memcmp(InAuthId, &Players(i).AuthId, sizeof(FAuthId)) == 0) {
                if (DisconnectedPlayers & (1 << i))
                    return 0;
                DisconnectedPlayers |= 1 << i;
                break;
            }
        }
        if (i == Players.Num())
            return 0;
    }
    UbiCdKeyValidate(CDKeyClient, &CDKeyServer, InAuthId, UBI_CD_KEY_GAME_NAME, 9);
    return 1;
}

// Scaffolding for the link, not part of the unit.
void Driver_DisconnectCDKey(FUbiClient *Client, const FAuthId *AuthIds, BYTE *Results)
{
    Results[0] = Client[0].DisconnectCDKey(&AuthIds[0]);
    Results[1] = Client[1].DisconnectCDKey(&AuthIds[1]);
}
