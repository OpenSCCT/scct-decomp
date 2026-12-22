// versus_gameservice_start_link.cpp -- the client's constructor linked in as context for OnlineStart
//
// This file is never a unit of its own. The linker picks the registers a caller passes from the
// function it calls, so the unit names this file as ltcg_context for these signatures. The bodies
// are not the original ones: each only reads what the real function is known to read.
#include "versus_gameservice.h"

extern FMalloc **GClientLinkMalloc;

// FGameServiceClient::FGameServiceClient (0x171520)
__declspec(noinline) FGameServiceClient::FGameServiceClient(UGameServiceSubsystem *InOwner)
{
    Owner = InOwner;
    unk_624 = 0;
    Connected &= 0xe0;
    CurrentLobby = -1;
    Friends.Empty(10);
    GMalloc->Free(GClientLinkMalloc);
}

// FRoomPinger::RemoveAllRooms (0x1794a0)
__declspec(noinline) void FRoomPinger::RemoveAllRooms()
{
    Entries.ArrayNum = 0;
}

// FGameServiceClient::CloseCdKey (0x171ed0)
__declspec(noinline) void FGameServiceClient::CloseCdKey()
{
    unk_730 = 0;
    GMalloc->Free(this);
    Connected &= ~CONNECTED_CdKey;
}

// Retail also reaches GMalloc from objects built without link-time code generation, so the linker
// has to assume that a store through a pointer may change it. Its address has the same effect.
FMalloc **GClientLinkMalloc = &GMalloc;
