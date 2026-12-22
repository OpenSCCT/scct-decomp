// versus_gameservice_tick_link.cpp -- FUbiClient::StopThread (0x172f10), linked in as context
//
// Never a unit of its own. The function is matched in versus_ubi_client_match_info.cpp; this is the
// same body for the class as versus_gameservice.h declares it. Names are invented apart from the
// Windows calls.
#include "versus_gameservice.h"

extern "C" {
__declspec(dllimport) void __stdcall EnterCriticalSection(void *Section);
__declspec(dllimport) void __stdcall LeaveCriticalSection(void *Section);
}

// The thread that asks a host about its match, a base of the client at offset 0x18.
class FMatchInfoThread {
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

// FGameServiceClient::UnkFunc_10a72f10: stops the thread that asks a host about its match and
// gives it three seconds.
__declspec(noinline) void FGameServiceClient::UnkFunc_10a72f10()
{
    EnterCriticalSection(&unk_14d8);
    FMatchInfoThread *Thread = (FMatchInfoThread *)&unk_4[0x14];
    Thread->Stop();
    Thread->Wait(3000);
    Thread->Close();
    unk_3c = 0;
    LeaveCriticalSection(&unk_14d8);
}
