// gameservice_create.cpp -- opening a match on the game service

#include "gameservice.h"
#include "../ubi/ubi_globals.h"
#include "ubi_client_addresses.h"

#define STATE_HOSTING 2

extern "C" DWORD __stdcall inet_addr(const ANSICHAR *Text);
BYTE __stdcall GetLocalAddress(ANSICHAR *Address, ANSICHAR *Netmask, INT Kind, INT Index);

// UGameServiceSubsystem::CreateMatch
void UGameServiceSubsystem::CreateMatch(INT Viewport, FString MapName, FString Password,
    INT LobbyIndex)
{
    Client->SetRoomName(appToAnsi(*MapName, 0));
    Client->SetGamePassword(appToAnsi(*Password, 0));
    if (Password.Len())
        Client->MatchInfo.bLocked = 1;
    else
        Client->MatchInfo.bLocked = 0;
    // FAKEMATCH: the original is most likely an inlined setter of the client's state (0x16c66d). A
    // plain store through Client gives other registers.
    FUbiClient *Service = Client;
    Service->State = STATE_HOSTING;
    Client->MatchInfo.HostReliability = Client->GetFinishedPercent();
    _WORD Port = GListenPort;
    for (INT i = 0; i < 3; i++) {
        ANSICHAR Address[0x81];
        ANSICHAR Netmask[0x81];
        if (GetLocalAddress(Address, Netmask, 0, i)) {
            Client->MatchInfo.LocalAddresses[i].Address = inet_addr(Address);
            strcpy(Client->MatchInfo.LocalAddresses[i].Text, Address);
            Client->MatchInfo.LocalAddresses[i].Port = Port;
        }
    }
    if (Client->QueryAddress(-1, LobbyIndex))
        return;
    Client->JoinLobbyToHost(LobbyIndex);
}

// Scaffolding for the link, not part of the unit.
void Driver_CreateMatch(UGameServiceSubsystem *Service, FString *Texts, INT Index)
{
    Service->UGameServiceSubsystem::CreateMatch(Index, Texts[0], Texts[1], Index + 1);
}

// This file is never a unit of its own. The linker picks the registers a caller passes from the
// function it calls, so CreateMatch names this file as ltcg_context. The bodies are those of
// versus_ubi_client_*.cpp.

// The link reads the functions below as context. Other sources record them.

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
            INT Result = UbiAddressStart(&NATServers(i), 8879,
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
        if (UbiAddressRequest(&QueryHandles[Slot + 1], SendAddressPacket, Context, AddressAnswer,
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
        SendLeaveGroup(GetLobbyGroup(), GetLobbyId());
    else if (Lobby != -1)
        SendJoinLobby(Wanted->GroupId, Wanted->LobbyId, "", 0x140);
}

// FUbiClient::JoinLobbyToHost: enters a lobby to open a room in it.
void FUbiClient::JoinLobbyToHost(INT Lobby)
{
    State = UBISTATE_Creating;
    JoinLobby(Lobby);
}
