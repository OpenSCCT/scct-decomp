// versus_ubi_client_disconnect_key.cpp -- the ubi.com client gives a player's CD key back
//
// Class and method names are ours.
#include "versus_build.h"
#include "versus_ubi_client.h"

// The CD key library.
int __stdcall UnkFunc_10b357b0(void *Client, void *Game, const FAuthId *AuthId, const ANSICHAR *Name, INT Version);

// FUbiClient::DisconnectCDKey: tells the CD key service once that this player has gone.
BYTE FUbiClient::DisconnectCDKey(const FAuthId *InAuthId)
{
    if (memcmp(InAuthId, &AuthId, sizeof(FAuthId)) == 0) {
        if (DisconnectedPlayers & 1)
            return 0;
        DisconnectedPlayers |= 1;
    } else {
        INT i;
        for (i = 0; i < Players.Num(); i++) {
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
    UnkFunc_10b357b0(CDKeyClient, CDKeyGame, InAuthId, UBI_CD_KEY_GAME_NAME, 9);
    return 1;
}
