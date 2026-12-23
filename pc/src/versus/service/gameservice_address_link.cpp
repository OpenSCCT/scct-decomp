// gameservice_address_link.cpp -- the client's address queries as link context
//
// This file is never a unit of its own. The linker picks the registers a caller passes from the
// function it calls, so CreateMatch names this file as ltcg_context. The bodies are those of
// versus_ubi_client_*.cpp.
#include "gameservice.h"
#include "ubi_client_addresses.h"

// Code outside link-time code generation may store the port, as the socket code in retail does.
_WORD *GListenPortLinkAddress = &GListenPort;

// FUbiClient::StartAddressService: tries the listed servers until one takes the client.
BYTE FUbiClient::StartAddressService()
{
    if (Services & 1) {
        bQueryingAddresses = 1;
        return 1;
    }
    if (!bQueryingAddresses) {
        INT Count = NATServers.Num();
        for (INT i = 0; i < Count; i++) {
            INT Result = UnkFunc_10b6a6a0(&NATServers(i), 8879,
                appToAnsi(*Owner->Accounts(Owner->CurrentAccount).Name, 0), UBI_GAME_NAME, "1.0",
                    120);
            if (Result >= 0 || (Result & 0x8000ffff) == 0x80005000) {
                Services |= 1;
                bQueryingAddresses = 1;
                return 1;
            }
        }
    }
    return 0;
}

// FUbiClient::QueryAddress: asks for the address of one of the game's sockets.
BYTE FUbiClient::QueryAddress(INT Slot, INT Lobby)
{
    WantedLobby = Lobby;
    if (StartAddressService()) {
        bQueryingAddresses = 1;
        if (State == UBISTATE_Creating)
            QueryRoom = 0;
        else
            QueryRoom = &Room;
        INT *Context = 0;
        for (INT i = 0; i < 4; i++) {
            if (QuerySlots[i] == Slot) {
                Context = &QuerySlots[i];
                break;
            }
        }
        if (UnkFunc_10b6a810(&QueryHandles[Slot + 1], SendAddressPacket, Context, AddressAnswer,
            Context) >= 0) {
            QueryTime = time(0);
            NumQueries++;
            return 1;
        }
    }
    return 0;
}

// FUbiClient::JoinLobby: leaves the lobby the player is in; asks for the wanted one when in none.
void FUbiClient::JoinLobby(INT Lobby)
{
    FUbiLobby *Wanted = &(*Lobbies)(Lobby);
    WantedLobby = Lobby;
    if (PreviousLobby != -1) {
        CurrentLobby = PreviousLobby;
        PreviousLobby = -1;
    }
    if (CurrentLobby != -1)
        UnkFunc_10b3cb00(GetLobbyGroup(), GetLobbyId());
    else if (Lobby != -1)
        UnkFunc_10b3cae0(Wanted->GroupId, Wanted->LobbyId, "", 0x140);
}

// FUbiClient::JoinLobbyToHost: enters a lobby to open a room in it.
void FUbiClient::JoinLobbyToHost(INT Lobby)
{
    State = UBISTATE_Creating;
    JoinLobby(Lobby);
}
