// versus_gameservice_tick_link.cpp -- client functions linked in as context for Tick
//
// This file is never a unit of its own. The bodies follow the retail ones closely enough to give
// their callers the same register conventions. The matched ones are in versus_ubi_client_tick.cpp.
#include "versus_gameservice.h"

extern "C" {
__declspec(dllimport) void __stdcall EnterCriticalSection(void *Section);
__declspec(dllimport) void __stdcall LeaveCriticalSection(void *Section);
}

// The client's connection thread, at offset 0x18.
class FConnectionThread {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void Stop();
    virtual void Wait(INT Milliseconds);
    virtual void Close();
};

void TickLibrary(FGameServiceClient *Client, INT Milliseconds, INT Limit);
void TickLobbies(FGameServiceClient *Client, INT Milliseconds, INT Limit);
void TickRequests(FGameServiceClient *Client);

// FGameServiceClient::UnkFunc_10a72f10: ends the connection thread.
__declspec(noinline) void FGameServiceClient::UnkFunc_10a72f10()
{
    EnterCriticalSection(&unk_14d8);
    FConnectionThread *Thread = (FConnectionThread *)&unk_4[0x14];
    Thread->Stop();
    Thread->Wait(3000);
    Thread->Close();
    unk_3c = 0;
    LeaveCriticalSection(&unk_14d8);
}

// FGameServiceClient::Tick
void FGameServiceClient::Tick()
{
    TickLibrary(this, 500, 800);
    if (unk_3d[0]) {
        unk_3d[0] = 0;
        Owner->NotifyOnLineEvent(0x66);
    }
    if (unk_3d[1]) {
        unk_3d[1] = 0;
        Owner->NotifyOnLineEvent(0x67);
    }
    if (unk_1598 == 5) {
        if (Connected & 4)
            TickLobbies(this, 500, 800);
        TickRequests(this);
        if (Owner->IsResultsTimeOver())
            Owner->SendResults(1);
    }
}
