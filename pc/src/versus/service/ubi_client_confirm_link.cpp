// ubi_client_confirm_link.cpp -- what the room callbacks call, linked in as context
//
// The bodies follow the units versus-ubi-client-confirm-players and those of
// service/gameservice_socket.cpp. Never a unit of its own.
#include "../build.h"
#include "../ubi/ubi_arrays.h"
#include "ubi_client.h"

#define ROOM_ConfirmPlayers 0x1000
#define PLAYER_Waiting 0x10

// FUbiClient::ConfirmPlayers
void FUbiClient::ConfirmPlayers()
{
    if (State == UBISTATE_Hosting && Room.Flags & ROOM_ConfirmPlayers) {
        INT i;
        INT Waiting = 0;
        for (i = 0; i < Players.Num(); i++)
            Waiting |= Players(i).Flags & PLAYER_Waiting;
        if (!Waiting) {
            for (i = Requests.Num() - 1; i >= 0; i--)
                if (Requests(i).Type == UBIREQ_CreateRoomAnswer)
                    break;
            if (i >= 0) {
                SendPlayersReady(Room.RoomId, GetLobbyId());
                Requests.Remove(i);
            }
        }
    }
}

int __cdecl AseStart(int Port, int B, int C);

FUbiClient *GReportedClient;

// StartServerReport: opens the socket for a client.
void StartServerReport(FUbiClient *Client)
{
    GReportedClient = Client;
    AseStart(8888, 1, 0);
}

// Scaffolding for the link.
void Driver_ConfirmLink(FUbiClient *Client)
{
    Client[0].ConfirmPlayers();
    Client[1].ConfirmPlayers();
    StartServerReport(Client);
    StartServerReport(Client + 1);
}
