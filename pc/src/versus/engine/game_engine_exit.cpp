// game_engine_exit.cpp -- UGameEngine::Exit, UGameEngine::Destroy, UGameEngine::SetProgress and more
//
// Reflected vtable UGameEngine@3041e8 slots 25, 9, 41, 26.
// Earlier notes cite UE2.
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../core/unknown.h"
#include "../core/name.h"
#include "../core/debug_log.h"
#include "../math/core_math.h"
#include "../object/object.h"
#include "../core/containers.h"
#include "../core/string_compare.h"
#include "url.h"
#include "../net/channels.h"
#include "../net/net_driver.h"

/* Object at UGameEngine 0x130 (GLevel); its field 0xec is an owned object. */
class ULevel : public UObject
{
public:
    virtual void Virtual22();
    virtual void Virtual23();
    virtual void Virtual24();
    virtual void Exit();
    virtual void HandleDisconnect();
    virtual void Virtual27();
    virtual void Virtual28();
    virtual void Virtual29();
    virtual void Virtual30();
    virtual void Virtual31();
    virtual void Virtual32();
    virtual void Virtual33();
    virtual void Virtual34();
    virtual void Virtual35();
    virtual void Virtual36();
    virtual void Virtual37();
    BYTE unk_28[0xec - 0x28];
    UNetDriver *NetDriver;
};

// The queue of travel requests, freed in Destroy.
struct FTravelRequestArray
{
    ~FTravelRequestArray();
};
class FTravelQueue
{
public:
    virtual void Virtual00();
    __declspec(noinline) ~FTravelQueue();
    void operator delete(void *P) { GMalloc->Free(P); }
    INT unk_4, unk_8;
    FTravelRequestArray unk_c;
};
extern FTravelQueue *GTravelLauncher;

extern "C" __declspec(dllimport) int __cdecl _wcsicmp(const TCHAR *, const TCHAR *);
inline INT appStricmp(const TCHAR *A, const TCHAR *B) { return _wcsicmp(A, B); }

class UFunction;

// Actor->0x52c (HUD in UE2 terms); event thunk.
class AHUD : public UObject
{
public:
    virtual void Virtual22();
    virtual void Virtual23();
    virtual void Virtual24();
    virtual void Exit();
    virtual void HandleDisconnect();
    virtual void Virtual27();
    virtual void Virtual28();
    virtual void Virtual29();
    virtual void Virtual30();
    virtual void Virtual31();
    virtual void Virtual32();
    virtual void Virtual33();
    virtual void Virtual34();
    virtual void Virtual35();
    virtual void Virtual36();
    virtual void Virtual37();
UFunction *FindFunctionChecked(FName Name, INT Global = 0);
    __declspec(noinline) void eventShowUpgradeMenu()
    {
        ProcessEvent(FindFunctionChecked(NAME_ShowUpgradeMenu), 0);
    }
};

// Viewport->Actor (player controller); event thunk.
class APlayerController : public UObject
{
public:
    virtual void Virtual22();
    virtual void Virtual23();
    virtual void Virtual24();
    virtual void Exit();
    virtual void HandleDisconnect();
    virtual void Virtual27();
    virtual void Virtual28();
    virtual void Virtual29();
    virtual void Virtual30();
    virtual void Virtual31();
    virtual void Virtual32();
    virtual void Virtual33();
    virtual void Virtual34();
    virtual void Virtual35();
    virtual void Virtual36();
    virtual void Virtual37();
UFunction *FindFunctionChecked(FName Name, INT Global = 0);
    __declspec(noinline) void eventSetProgressMessage(INT Index, const FString &Text, FColor Color)
    {
        struct { INT Index; FString Text; FColor Color; } Parms;
        Parms.Index = Index;
        Parms.Text = Text;
        Parms.Color = Color;
        ProcessEvent(FindFunctionChecked(NAME_SetProgressMessage), &Parms);
    }
    void eventSetProgressTime(FLOAT Duration)
    {
        struct { FLOAT Duration; } Parms;
        Parms.Duration = Duration;
        ProcessEvent(FindFunctionChecked(NAME_SetProgressTime), &Parms);
    }
    BYTE unk_28[0x52c - 0x28];
    AHUD *myHUD;
};

class UViewport : public UObject
{
public:
    virtual void Virtual22();
    virtual void Virtual23();
    virtual void Virtual24();
    virtual void Exit();
    virtual void HandleDisconnect();
    virtual void Virtual27();
    virtual void Virtual28();
    virtual void Virtual29();
    virtual void Virtual30();
    virtual void Virtual31();
    virtual void Virtual32();
    virtual void Virtual33();
    virtual void Virtual34();
    virtual void Virtual35();
    virtual void Virtual36();
    virtual void Virtual37();
    BYTE unk_28[0x2c - 0x28];
INT unk_2c;
    APlayerController *Actor; /* 0x30 */
};
class UClient : public UObject
{
public:
    virtual void Virtual22();
    virtual void Virtual23();
    virtual void Virtual24();
    virtual void Exit();
    virtual void HandleDisconnect();
    virtual void Virtual27();
    virtual void Virtual28();
    virtual void Virtual29();
    virtual void Virtual30();
    virtual void Virtual31();
    virtual void Virtual32();
    virtual void Virtual33();
    virtual void Virtual34();
    virtual void Virtual35();
    virtual void Virtual36();
    virtual void Virtual37();
    BYTE unk_28[0x2c - 0x28];
UViewport **Viewports; /* TArray<UViewport*> Viewports at 0x2c */
    INT NumViewports;
};
class UEngine : public UObject
{
public:
    virtual void Virtual22();
    virtual void Virtual23();
    virtual void Virtual24();
    virtual void Exit();
    virtual void HandleDisconnect();
    virtual void Virtual27();
    virtual void Virtual28();
    virtual void Virtual29();
    virtual void Virtual30();
    virtual void Virtual31();
    virtual void Virtual32();
    virtual void Virtual33();
    virtual void Virtual34();
    virtual void Virtual35();
    virtual void Virtual36();
    virtual void Virtual37();
virtual void SetClientTravel(UViewport *Viewport, const TCHAR *NextURL, UBOOL bItems, INT TravelType); /* slot 38 */
    virtual void Virtual39();
    virtual void Virtual40();
    virtual void SetProgress(const TCHAR *First, const TCHAR *Second, FLOAT Duration); /* slot 41, name invented */
    virtual void Virtual42();
    virtual void Virtual43();
    virtual void Virtual44();
    virtual void Virtual45();
    virtual void Virtual46();
    virtual void Virtual47();
    virtual UBOOL Browse(FURL URL, const void *TravelInfo, FString &Error); /* slot 48 */
    virtual void Virtual49();
    virtual void Virtual50();
    virtual void CancelPending(); /* slot 51 */
    virtual void Destroy();
    BYTE unk_28[0x2c - 0x28];
    INT UnknownEngine2C;    /* 0x2c */
};

class UGameEngine : public UEngine
{
public:
    virtual void Exit();
    virtual void Destroy();
    virtual void HandleDisconnect();
    virtual void SetProgress(const TCHAR *First, const TCHAR *Second, FLOAT Duration);

    UClient *Client;        /* 0x30 */
    UObject *Subsystem34;   /* 0x34 */
    UObject *Subsystem38;   /* 0x38 */
    UObject *Subsystem3C;   /* 0x3c */
    UObject *Subsystem40;   /* 0x40 */
    char unk_44[0x130 - 0x44];
    ULevel *GLevel;         /* 0x130 */
    ULevel *GEntry;         /* 0x134 */
    ULevel *GPendingLevel;  /* 0x138 */
    FURL LastURL;           /* 0x13c */
};

void UGameEngine::Exit()
{
    if (Subsystem34) { delete Subsystem34; Subsystem34 = 0; }
    if (GLevel->NetDriver) { delete GLevel->NetDriver; GLevel->NetDriver = 0; }
    if (Subsystem38) { delete Subsystem38; Subsystem38 = 0; }
    if (Subsystem40) { delete Subsystem40; Subsystem40 = 0; }
    if (Subsystem3C) { delete Subsystem3C; Subsystem3C = 0; }
}

void UGameEngine::Destroy()
{
    if (GTravelLauncher)
    {
        delete GTravelLauncher;
        GTravelLauncher = 0;
    }
    if (GPendingLevel)
        CancelPending();
    GLevel = 0;
    UEngine::Destroy();
}

void UGameEngine::SetProgress(const TCHAR *First, const TCHAR *Second, FLOAT Duration)
{
    if (Client && Client->NumViewports)
    {
        APlayerController *Actor = Client->Viewports[0]->Actor;
        if (Duration == -1.f && Actor->myHUD)
            Actor->myHUD->eventShowUpgradeMenu();
        {
            FString Text(First);
            Actor->eventSetProgressMessage(0, Text, FColor(255, 255, 255, 255));
        }
        {
            FString Text(Second);
            Actor->eventSetProgressMessage(1, Text, FColor(255, 255, 255, 255));
        }
        Actor->eventSetProgressTime(Duration);
    }
}

/* Literals in writable .data (retail keeps a second copy of each). */

void UGameEngine::HandleDisconnect()
{
    FString Error;
    if (Client && Client->NumViewports)
    {
        if (GLevel && GLevel->NetDriver && GLevel->NetDriver->ServerConnection && GLevel->NetDriver->ServerConnection->Channels[0])
        {
            GLevel->NetDriver->ServerConnection->Channels[0]->Close();
            GLevel->NetDriver->ServerConnection->FlushNet();
        }
        if (GPendingLevel && GPendingLevel->NetDriver && GPendingLevel->NetDriver->ServerConnection && GPendingLevel->NetDriver->ServerConnection->Channels[0])
        {
            GPendingLevel->NetDriver->ServerConnection->Channels[0]->Close();
            GPendingLevel->NetDriver->ServerConnection->FlushNet();
        }
        SetClientTravel(Client->Viewports[0], L"?failed", 0, TRAVEL_Absolute);
    }
    else
    {
        if (!Browse(FURL(&LastURL, L"?failed", TRAVEL_Absolute), 0, Error) && Error != L"")
            DebugLogf(L"Disconnect failed: %s", *Error);
    }
}

// Stand-in body.
extern const TCHAR *URLDefaultProtocol, *URLDefaultHost, *URLDefaultMap, *URLDefaultPortal;
extern INT URLDefaultPort;
void ParseURL(FURL *URL, FURL *Base, const TCHAR *TextURL, INT Type, TCHAR *Buffer);
FURL::FURL(FURL *Base, const TCHAR *TextURL, ETravelType Type)
:   Protocol(URLDefaultProtocol), Host(URLDefaultHost), Port(URLDefaultPort),
    Map(URLDefaultMap), Portal(URLDefaultPortal), Valid(1)
{
    TCHAR Buffer[1024];
    ParseURL(this, Base, TextURL, Type, Buffer);
}

FTravelQueue::~FTravelQueue()
{
}

/* Scaffolding for the link, not part of the unit: constructing an engine
   emits the vtable, which keeps the virtuals out of line. */
void Escape(void *);
inline void *operator new(unsigned int, void *Mem) { return Mem; }
void Driver_e83f0(void *Mem) { Escape(&GMalloc); Escape(&GTravelLauncher); Escape(new (Mem) UGameEngine); }
