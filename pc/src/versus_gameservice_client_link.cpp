// versus_gameservice_client_link.cpp -- client functions linked in as context for their callers
//
// This file is never a unit of its own. The linker picks the registers a caller passes from the
// function it calls, so units name this file as ltcg_context for these signatures. The bodies are
// not the original ones: each only reads what the real function is known to read.
#include "versus_gameservice.h"

extern INT GClientLinkSink;

// FAKEMATCH: the original is the constructor at 0x171520, which this only stands for: only its signature and what it can throw matter here.
__declspec(noinline) FGameServiceClient::FGameServiceClient(UGameServiceSubsystem *InOwner)
    : unk_88((INT)GMalloc->Malloc(sizeof(INT), L"new"))
{
    Owner = InOwner;
    unk_624 = 0;
    Connected &= 0xe0;
    unk_6a8 = 0;
    unk_730 = 0;
    CurrentLobby = -1;
    unk_83c = -1;
    unk_4c0 = -1;
    unk_4c4 = -1;
    unk_4c8 = -1;
    unk_4f0 = -1;
    unk_4f4 = -1;
    unk_4f8 = -1;
    unk_4fc = -1;
    unk_500 = -1;
    unk_840 = -1;
    unk_844 = -1;
    unk_85c = -1;
    LadderTeam = 0;
    LadderGameMode = 0;
    unk_cd0 = 0;
    unk_1578 = 0;
    unk_157c = 0;
    unk_1598 = 0;
    unk_159c = 0;
    GClientLinkSink++;
}

// FRoomPinger::RemoveAllRooms (0x1794a0)
__declspec(noinline) void FRoomPinger::RemoveAllRooms()
{
    Entries.ArrayNum = 0;
}

// FGameServiceClient::UnkFunc_10a71df0
__declspec(noinline) BYTE FGameServiceClient::UnkFunc_10a71df0()
{
    if (unk_6a8)
        return 1;
    GMalloc->Free(this);
    return unk_6a4;
}

// FGameServiceClient::UnkFunc_10a730c0
__declspec(noinline) void FGameServiceClient::UnkFunc_10a730c0(const ANSICHAR *Address, _WORD Port)
{
    unk_1598 = unk_1598 != 0 ? 3 : 1;
    strncpy(ServerAddress, Address, 0x81);
    ServerPort = Port;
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
