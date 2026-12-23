// ubi_client_lobby_ended.cpp -- a lobby event that the client passes on to its base
#include "../build.h"
#include "../ubi/ubi_arrays.h"
#include "ubi_client.h"

// 0x176ae0: FUbiClient::LobbyServiceLost
void FUbiClient::LobbyServiceLost()
{
    CloseRouter();
}
