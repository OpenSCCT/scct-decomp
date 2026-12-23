// ubi_client_lifetime.cpp -- the constructor and the destructor of the ubi.com client
//
// Class, method and member names are ours, except those of the Windows calls.
#include "../build.h"
#include "../ubi/ubi_arrays.h"
#include "ubi_client.h"
#include "../core/config_cache.h"
#include "../ubi/ubi_globals.h"
#include "../core/memory_operators.h"
#include "gameservice_subsystem.h"

extern "C" void *__cdecl memset(void *Dest, int Value, unsigned int Count);
#pragma intrinsic(memset)

// FArray::Empty
inline void FArray::Empty(INT ElementSize, INT Slack)
{
    ArrayNum = 0;
    if (Slack) {
        if (ArrayMax != Slack) {
            ArrayMax = Slack;
            if (!Data)
                Data = GMalloc->Malloc(ElementSize * Slack, L"FArray::Empty");
            else
                Data = GMalloc->Realloc(Data, ElementSize * Slack, L"FArray");
        }
    } else if (Data) {
        GMalloc->Free(Data);
        Data = 0;
        ArrayMax = 0;
    }
}

// The CD key library: makes a client on a port, and takes the functions it calls.
#define CD_KEY_PORT 8878
#define NUM_CD_KEY_PORTS 10
void *__stdcall UnkFunc_10b35750(INT Port);
void __stdcall UnkFunc_10b35780(INT A);
void __stdcall UnkFunc_10b35800(void *Client, void (__cdecl *Callback)());
void __stdcall UnkFunc_10b35810(void *Client, void (__cdecl *Callback)());
void __stdcall UnkFunc_10b35820(void *Client, void (__cdecl *Callback)());
void __stdcall UnkFunc_10b35830(void *Client, void (__cdecl *Callback)());
void __cdecl UnkFunc_10a7a3a0();
void __cdecl UnkFunc_10a7a4f0();
void __cdecl UnkFunc_10a7a5e0();
void __cdecl UnkFunc_10a7a750();

void UnkFunc_10a708a0();

// The one client, for the callbacks.

// FRoomPinger::RemoveAllRooms
void FRoomPinger::RemoveAllRooms()
{
    Entries.ArrayNum = 0;
}

// FUbiStats::FUbiStats
FUbiStats::FUbiStats()
{
}

// FUbiStats::~FUbiStats
FUbiStats::~FUbiStats()
{
}

// FUbiClient::FUbiClient
FUbiClient::FUbiClient(UGameServiceSubsystem *InOwner)
    : bThreadRunning(0), MaxPlayers(4), MaxVisitors(0), bMessageOfTheDayReceived(0),
        bAuthIdPending(0), bJoinMatchAfterLobby(0),
      bRoomLeft(0), Owner(InOwner), bQueryingAddresses(0), bAddressService(0), bLobbyService(0),
      bFriendService(0), bLadderService(0), bAlgorithmService(0), QueryTime(0), QueryRoom(0),
          NumQueries(0),
      AddressDriver(0), bRenewing(0), bAuthorizingServer(0), DisconnectedPlayers(0),
          bRefillLobbies(0),
      bInRoom(0), CurrentLobby(-1), PreviousLobby(-1), WantedLobby(-1),
      Pinger((FRoomDirectory *)InOwner),
      PingerState(0), unk_cd0(0), ConnectStartTime(0), LoginState(0), LogonPurpose(0)
{
    INT i;
    INT Port;

    GUbiClient = this;
    for (i = 0; i < 4; i++) {
        QuerySlots[i] = i - 1;
        QueryRetries[i] = 0;
    }
    Stats.FriendRoom.Room = -1;
    Stats.FriendRoom.Group = -1;
    Stats.FriendRoom.Lobby = -1;
    Stats.InviteRoom.Room = -1;
    Stats.InviteRoom.Group = -1;
    Stats.InviteRoom.Lobby = -1;
    State = UBISTATE_None;
    memset(&MatchInfo, 0, sizeof(MatchInfo));
    MatchInfo.bPunkBuster = 0;
    MatchInfo.bDedicated = 0;
    MatchInfo.HostAddress.Address = 0;
    MatchInfo.HostAddress.Port = 0xffff;
    MatchInfo.HostAddress.Text[0] = 0;
    for (i = 0; i < 4; i++)
        QueryHandles[i] = 0xff;
    for (i = 0; i < 3; i++) {
        QueriedAddresses[i].Address = MatchInfo.HostAddress.Address = 0;
        QueriedAddresses[i].Port = MatchInfo.HostAddress.Port = 0xffff;
        QueriedAddresses[i].Text[0] = MatchInfo.HostAddress.Text[0] = 0;
    }
    Lobbies = &LobbiesA;
    NextLobbies = &LobbiesB;
    bListChanged[UBILIST_Lobbies] = 0;
    bListChanged[UBILIST_Rooms] = 0;
    ClearLobbies();
    Lobbies->Empty(10);
    RecentPlayers.Empty(256);
    Friends.Empty(10);
    BannedNames.Empty(20);
    Routers.Empty(10);
    NATServers.Empty(10);
    Players.Empty(4);
    memset(UbiMOTD, 0, sizeof(UbiMOTD));
    memset(GameMOTD, 0, sizeof(GameMOTD));
    memset(&AuthId, 0, sizeof(AuthId) + sizeof(OwnAddresses));
    memset(&Room, 0, sizeof(Room));
    memset(ServerPassword, 0, sizeof(ServerPassword));
    memset(GamePassword, 0, sizeof(GamePassword));
    memset(SavedPassword, 0, sizeof(SavedPassword));
    memset(&JoinAddress, 0, sizeof(JoinAddress));
    memset(CDKey, 0, sizeof(CDKey));
    memset(&ActivationId, 0, sizeof(ActivationId));
    memset(&GlobalId, 0, sizeof(GlobalId));
    CreatedRoomId = 0;
    CreatedLobbyId = -1;
    if (!GConfig->GetInt(L"URL", 0, L"CDKeyPort", Port, 0))
        Port = CD_KEY_PORT;
    for (i = 0; i < NUM_CD_KEY_PORTS; i++) {
        CDKeyClient = UnkFunc_10b35750(Port + i);
        if (CDKeyClient) {
            UnkFunc_10b35800(CDKeyClient, &UnkFunc_10a7a3a0);
            UnkFunc_10b35810(CDKeyClient, &UnkFunc_10a7a4f0);
            UnkFunc_10b35820(CDKeyClient, &UnkFunc_10a7a5e0);
            UnkFunc_10b35830(CDKeyClient, &UnkFunc_10a7a750);
            break;
        }
    }
    memset(Standings, 0xff, sizeof(Standings));
    memset(LadderSizes, 0xff, sizeof(LadderSizes));
    // BUG: there is one standing. The other two times land in UbiMOTD.
    Standings[0].UpdateTime = 0;
    Standings[1].UpdateTime = 0;
    Standings[2].UpdateTime = 0;
}

// FUbiClient::~FUbiClient
FUbiClient::~FUbiClient()
{
    UnkFunc_10a708a0();
    UnkFunc_10b35780(0);
    Reset();
}

// Scaffolding for the link, not part of the unit.
FUbiClient *Driver_New(UGameServiceSubsystem *Owner)
{
    return new FUbiClient(Owner);
}
void Driver_Delete(FUbiClient *Client)
{
    delete Client;
}
