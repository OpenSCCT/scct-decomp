// gameservice_client_link.cpp -- client functions linked in as context for their callers
//
// This file is never a unit of its own. The linker picks the registers a caller passes from the
// function it calls, so units name this file as ltcg_context for these signatures. The bodies are
// not the original ones: each only reads what the real function is known to read.
#include "gameservice.h"

extern INT GClientLinkSink;

// FAKEMATCH: the original is the constructor at 0x171520, which this only stands for: only its
// signature and what it can throw matter here.
__declspec(noinline) FUbiClient::FUbiClient(UGameServiceSubsystem *InOwner)
    : Pinger(0), MaxPlayers((INT)GMalloc->Malloc(sizeof(INT), L"new"))
{
    Owner = InOwner;
    bQueryingAddresses = 0;
    Services &= 0xe0;
    QueryRoom = 0;
    AddressDriver = 0;
    CurrentLobby = -1;
    Room.RoomId = -1;
    Stats.Friend = -1;
    Stats.FriendRoom.Room = -1;
    Stats.FriendRoom.Group = -1;
    Stats.InviteRoom.Room = -1;
    Stats.InviteRoom.Group = -1;
    Stats.InviteRoom.Lobby = -1;
    Stats.Invite = -1;
    Room.GroupId = -1;
    Room.LobbyId = -1;
    Room.LadderGame = -1;
    LadderTeam = 0;
    LadderGameMode = 0;
    unk_cd0 = 0;
    ConnectStartTime = 0;
    State = UBISTATE_None;
    LoginState = LOGIN_None;
    LogonPurpose = LOGONFOR_Playing;
    GClientLinkSink++;
}

// FRoomPinger::RemoveAllRooms (0x1794a0)
__declspec(noinline) void FRoomPinger::RemoveAllRooms()
{
    Entries.ArrayNum = 0;
}

// FUbiClient::StartAddressService
__declspec(noinline) BYTE FUbiClient::StartAddressService()
{
    if (QueryRoom)
        return 1;
    GMalloc->Free(this);
    return QueryHandles[0];
}

// FUbiClient::RequestMatchInfo
__declspec(noinline) BYTE FUbiClient::RequestMatchInfo(const ANSICHAR *Address, _WORD Port)
{
    LoginState = LoginState != LOGIN_None ? LOGIN_ToServer : LOGIN_ToRouter;
    strncpy(Room.HostAddress.Text, Address, 0x81);
    Room.HostAddress.Port = Port;
    return 1;
}

// FUbiClient::StopAddressService (0x171ed0)
__declspec(noinline) void FUbiClient::StopAddressService()
{
    AddressDriver = 0;
    GMalloc->Free(this);
    Services &= ~CONNECTED_CdKey;
}

// Retail also reaches GMalloc from objects built without link-time code generation, so the linker
// has to assume that a store through a pointer may change it. Its address has the same effect.
FMalloc **GClientLinkMalloc = &GMalloc;
