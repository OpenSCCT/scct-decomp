// travel.h -- travelling to another machine: the traveller's side and the host's side
//
// The launcher contacts a host and waits for it to let the player in. The listener collects what
// players ask of the host and answers them. Member offsets come from the retail code between
// 0x184060 and 0x185390. Names without a comment to the contrary are ours.
#ifndef VERSUS_ENGINE_TRAVEL_H
#define VERSUS_ENGINE_TRAVEL_H

#include "../core/array_free.h"
#include "../core/array_destroy_plain.h"
#include "../core/array_remove_plain.h"
#include "../core/array_empty_all_plain.h"
#include "../script/core_natives.h"
#include "../core/memory_allocator.h"
#include "../object/known_match.h"
#include "../service/travel_globals.h"
#include "../core/name.h"
#include "../ubi/ubi_globals.h"
#include "../service/travel_classes.h"

double __cdecl appSeconds();

extern "C" __declspec(dllimport) TCHAR *__cdecl wcsncpy(TCHAR *Dest, const TCHAR *Src,
                                                        unsigned int Count);

inline void appStrncpy(TCHAR *Dest, const TCHAR *Src, INT MaxLen)
{
    wcsncpy(Dest, Src, MaxLen);
    Dest[MaxLen - 1] = 0;
}

// Why travelling failed or what the host answered.
enum ETravelNotice {
    TRAVELNOTICE_Refused = 0,
    TRAVELNOTICE_Added = 2,
    TRAVELNOTICE_NoneLeft = 3,
    TRAVELNOTICE_Changed = 4,
    TRAVELNOTICE_HostInfo = 6,
    TRAVELNOTICE_TimedOut = 7,
    TRAVELNOTICE_RequestExpired = 9,
    TRAVELNOTICE_Blacklisted = 13
};

// What the two sides tell the script about.
class UTravelNotify : public UObject {
public:
    UFunction *FindFunctionChecked(FName InName, UBOOL bGlobal = 0);

    void eventTravelError(BYTE Reason)
    {
        struct { BYTE Reason; } Parms;
        Parms.Reason = Reason;
        ProcessEvent(FindFunctionChecked((EName)NAME_ErrorEventLAN), &Parms, 0);
    }
    void eventTravelInfo(BYTE Reason)
    {
        struct { BYTE Reason; } Parms;
        Parms.Reason = Reason;
        ProcessEvent(FindFunctionChecked((EName)NAME_InfoEventLAN), &Parms, 0);
    }
};

class UTravelChannel {
public:
    virtual void VirtualSlot00(); virtual void VirtualSlot01(); virtual void VirtualSlot02();
    virtual void VirtualSlot03(); virtual void VirtualSlot04(); virtual void VirtualSlot05();
    virtual void VirtualSlot06(); virtual void VirtualSlot07(); virtual void VirtualSlot08();
    virtual void VirtualSlot09(); virtual void VirtualSlot10(); virtual void VirtualSlot11();
    virtual void VirtualSlot12(); virtual void VirtualSlot13(); virtual void VirtualSlot14();
    virtual void VirtualSlot15(); virtual void VirtualSlot16(); virtual void VirtualSlot17();
    virtual void VirtualSlot18(); virtual void VirtualSlot19(); virtual void VirtualSlot20();
    virtual void VirtualSlot21(); virtual void VirtualSlot22(); virtual void VirtualSlot23();
    virtual void Close();           // +0x60
};

// Engine.NetConnection, as far as travelling uses it.
class UNetConnection {
public:
    virtual void VirtualSlot00(); virtual void AddRef(); virtual void Release();
    virtual ~UNetConnection();      // +0x0c
    virtual void ProcessEvent(); virtual void ProcessDelegate(); virtual void ProcessState();
    virtual void ProcessRemoteFunction(); virtual void PostLoad();
    virtual void Destroy();         // +0x24
    virtual void Serialize(); virtual void VirtualSlot11(); virtual void GotoState();
    virtual void GotoLabel(); virtual void InitExecution(); virtual void ShutdownAfterError();
    virtual void PostEditChange(); virtual void CallFunction(); virtual void ScriptConsoleExec();
    virtual void Register(); virtual void LanguageChange(); virtual void NetDirty();
    virtual void ReadInput(); virtual void VirtualSlot23();
    virtual FString LowLevelGetRemoteAddress();     // +0x60
    virtual void LowLevelSend(); virtual void InitOut(); virtual void SendAck();
    virtual void FlushNet();        // +0x70
    virtual void Tick();            // +0x74

    BYTE            unk_4[0x24];
    void           *OutVtable;      // +0x28: the connection is also an output device
    BYTE            unk_2c[0x50];
    FString         Host;           // +0x7c
    INT             Port;           // +0x88
    BYTE            unk_8c[0xe64];
    UTravelChannel *Channel;        // +0xef0

    FOutputDevice &Out() { return *(FOutputDevice *)&OutVtable; }
};

// Engine.NetDriver, as far as travelling uses it.
class UNetDriver {
public:
    virtual void VirtualSlot00(); virtual void AddRef(); virtual void Release();
    virtual ~UNetDriver();          // +0x0c
    virtual void ProcessEvent(); virtual void ProcessDelegate(); virtual void ProcessState();
    virtual void ProcessRemoteFunction(); virtual void PostLoad(); virtual void Destroy();
    virtual void Serialize(); virtual void VirtualSlot11(); virtual void GotoState();
    virtual void GotoLabel(); virtual void InitExecution(); virtual void ShutdownAfterError();
    virtual void PostEditChange(); virtual void CallFunction(); virtual void ScriptConsoleExec();
    virtual void Register(); virtual void LanguageChange(); virtual void NetDirty();
    virtual void VirtualSlot22(); virtual void LowLevelDestroy(); virtual void LowLevelGetNetworkNumber();
    virtual UBOOL InitConnect(FNetworkNotify *InNotify, class FURL &URL, FString &Error);  // +0x64
    virtual void InitListen(); virtual void TickFlush();
    virtual void TickDispatch(FLOAT DeltaTime);     // +0x70

    BYTE                     unk_4[0x28];
    TArray<UNetConnection *> ClientConnections;     // +0x2c
    UNetConnection          *ServerConnection;      // +0x38
    FNetworkNotify          *Notify;                // +0x3c
};

class ULevel : public UObject, public FNetworkNotify {
public:
    BYTE        unk_2c[0xc0];
    UNetDriver *NetDriver;          // +0xec
};

class APlayerController : public UTravelNotify {
public:
    BYTE    unk_28[0x17c];
    ULevel *XLevel;                 // +0x1a4

    void eventPreClientTravel()
    {
        ProcessEvent(FindFunctionChecked((EName)NAME_PreClientTravel), 0, 0);
    }
};

class UPlayer : public UObject {
public:
    BYTE               unk_28[0x8];
    APlayerController *Actor;       // +0x30
};

class UEngine : public UObject {
public:
    virtual void Tick(); virtual void Init(); virtual void BrowseInitialMap();
    virtual void Exit(); virtual void VirtualSlot26(); virtual void Flush();
    virtual void UpdateGamma(); virtual void RestoreGamma(); virtual void Key();
    virtual void InputEvent(); virtual void Draw(); virtual void MouseDelta();
    virtual void VirtualSlot34(); virtual void VirtualSlot35(); virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void SetClientTravel(UPlayer *Player, const TCHAR *NextURL, UBOOL bItems,
                                 ETravelType TravelType);   // +0x98
};

#endif // VERSUS_TRAVEL_H
