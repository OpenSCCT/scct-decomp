// versus_ubi_client_confirm_link.cpp -- what the room callbacks call, linked in as context
//
// The bodies follow the units versus-ubi-client-confirm-players and those of
// versus_gameservice_socket.cpp. Never a unit of its own.
#include "versus_build.h"
#include "versus_ubi_arrays.h"
#include "versus_ubi_client.h"

#define ROOM_ConfirmPlayers 0x1000
#define PLAYER_Waiting 0x10

// FUbiClient::ConfirmPlayers
void FUbiClient::ConfirmPlayers()
{
    if (State == 4 && Room.Flags & ROOM_ConfirmPlayers) {
        INT i;
        INT Waiting = 0;
        for (i = 0; i < Players.Num(); i++)
            Waiting |= Players(i).Flags & PLAYER_Waiting;
        if (!Waiting) {
            for (i = Requests.Num() - 1; i >= 0; i--)
                if (Requests(i).Type == UBIREQ_CreateRoomAnswer)
                    break;
            if (i >= 0) {
                UnkFunc_10b3cb30(Room.GroupId, GetLobbyId());
                Requests.Remove(i);
            }
        }
    }
}

int __cdecl UnkFunc_10bb9e20(int Port, int B, int C);

FUbiClient *GSocketClient;

// UnkFunc_10a70880: opens the socket for a client.
void UnkFunc_10a70880(FUbiClient *Client)
{
    GSocketClient = Client;
    UnkFunc_10bb9e20(8888, 1, 0);
}

// Scaffolding for the link.
void Driver_ConfirmLink(FUbiClient *Client)
{
    Client[0].ConfirmPlayers();
    Client[1].ConfirmPlayers();
    UnkFunc_10a70880(Client);
    UnkFunc_10a70880(Client + 1);
}
