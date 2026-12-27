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
#include "../net/channels.h"
#include "../net/net_driver.h"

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
class ULANErrorHandler : public UObject {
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

class ULevel : public UObject, public FNetworkNotify {
public:
    BYTE        unk_2c[0xc0];
    UNetDriver *NetDriver;          // +0xec
};

class APlayerController : public ULANErrorHandler {
public:
    BYTE    unk_28[0x17c];
    ULevel *XLevel;                 // +0x1a4

    void eventPreClientTravel()
    {
        ProcessEvent(FindFunctionChecked((EName)NAME_PreClientTravel), 0, 0);
    }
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
