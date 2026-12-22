// versus_gameservice_address_link.cpp -- the client's address queries as link context
//
// This file is never a unit of its own. The linker picks the registers a caller passes from the
// function it calls, so CreateMatch names this file as ltcg_context. The bodies follow the units
// of versus_ubi_client_*.cpp.
#include "versus_gameservice.h"

extern _WORD GListenPort;                        // 0x10c91282

// Code outside link-time code generation may store the port, as the socket code in retail does.
_WORD *GListenPortLinkAddress = &GListenPort;

extern "C" long __cdecl time(long *Result);

// The members from 0x6a0 on: the running address queries.
struct FServiceQueries {
    INT  Time;
    BYTE Handles[4];
    INT *Room;
    BYTE unk_c[0x58];
    INT  Count;
    BYTE unk_68[0x18];
    INT  Slots[4];
};

// One server of the list at 0x158c. versus_gameservice.h has no type for that list yet; it is
// NATServers in versus_ubi_client.h, which describes the same client.
struct FListedServer {
    ANSICHAR Address[0x81];
    _WORD Port;                    // 0x82
};

// The call that enters a lobby, a member of the client that versus_gameservice.h does not declare.
class FLobbyCalls {
public:
    INT UnkFunc_10b3cae0(INT GroupId, INT LobbyId, const ANSICHAR *Password, INT Flags);
};

int __stdcall UnkFunc_10b6a6a0(FListedServer *Server, INT Port, const ANSICHAR *Name,
                               const ANSICHAR *Game, const ANSICHAR *Version, INT Timeout);
int __stdcall UnkFunc_10b6a810(BYTE *Handle, void *Send, INT *SendContext, void *Answer,
                               INT *AnswerContext);
void SendServicePacket();
void AnswerServiceAddress();

// FGameServiceClient::UnkFunc_10a71df0
BYTE FGameServiceClient::UnkFunc_10a71df0()
{
    if (Connected & 1) {
        unk_624 = 1;
        return 1;
    }
    if (!unk_624) {
        TArray<FListedServer> *Servers = (TArray<FListedServer> *)&unk_158c;
        INT Count = Servers->Num();
        for (INT i = 0; i < Count; i++) {
            INT Result = UnkFunc_10b6a6a0(&(*Servers)(i), 8879,
                appToAnsi(*Owner->Accounts(Owner->CurrentAccount).Name, 0), "SPLINTERCELL3PCADVERS",
                "1.0", 120);
            if (Result >= 0 || (Result & 0x8000ffff) == 0x80005000) {
                Connected |= 1;
                unk_624 = 1;
                return 1;
            }
        }
    }
    return 0;
}

// FGameServiceClient::QueryAddress (0x1721c0)
BYTE FGameServiceClient::QueryAddress(INT Slot, INT Lobby)
{
    FServiceQueries *Queries = (FServiceQueries *)unk_6a0;
    unk_838 = Lobby;
    if (UnkFunc_10a71df0()) {
        unk_624 = 1;
        if (unk_157c == 2)
            Queries->Room = 0;
        else
            Queries->Room = &unk_83c;
        INT *Context = 0;
        for (INT i = 0; i < 4; i++) {
            if (Queries->Slots[i] == Slot) {
                Context = &Queries->Slots[i];
                break;
            }
        }
        if (UnkFunc_10b6a810(&Queries->Handles[Slot + 1], SendServicePacket, Context,
                             AnswerServiceAddress, Context) >= 0) {
            Queries->Time = time(0);
            Queries->Count++;
            return 1;
        }
    }
    return 0;
}

// FGameServiceClient::JoinLobby (0x1727f0)
void FGameServiceClient::JoinLobby(INT Lobby)
{
    FGameServiceLobby *Wanted = &(*Lobbies)(Lobby);
    unk_838 = Lobby;
    if (unk_834 != -1) {
        CurrentLobby = unk_834;
        unk_834 = -1;
    }
    if (CurrentLobby != -1)
        UnkFunc_10b3cb00(GetLobbyGroup(), GetLobbyId());
    else if (Lobby != -1)
        ((FLobbyCalls *)this)->UnkFunc_10b3cae0(Wanted->unk_4, Wanted->unk_8, "", 0x140);
}

// FGameServiceClient::JoinLobbyToHost (0x1727e0)
void FGameServiceClient::JoinLobbyToHost(INT Lobby)
{
    unk_157c = 2;
    JoinLobby(Lobby);
}
