// versus_game_engine_tick.cpp -- UGameEngine::Tick
#include "versus_game_engine_layout.h"

#define TRAVEL_DELAY 0.75           // seconds between asking for a level and leaving for it
#define JOIN_DELAY 0.25
#define FAILURE_SECONDS 4.f
#define FRAME_RATE_MARGIN 5.f

// Why travelling failed or what the host answered.
enum ETravelNotice {
    TRAVELNOTICE_Joining = 5,
    TRAVELNOTICE_ConnectionFailed = 7,
    TRAVELNOTICE_ClientsMissing = 8
};

enum { NAME_TravelError = 0x1411, NAME_TravelInfo = 0x1412 };

extern "C" __declspec(dllimport) void __stdcall PostQuitMessage(INT ExitCode);

template <class T> inline T Clamp(const T X, const T Min, const T Max)
{
    return X < Min ? Min : X < Max ? X : Max;
}

inline void operator delete(void *Ptr) { GMalloc->Free(Ptr); }

inline INT appStricmp(const TCHAR *A, const TCHAR *B) { return _wcsicmp(A, B); }

// FAKEMATCH: the original is FString::operator!=, RVA 0x15460.
UBOOL __stdcall TextDiffers(const FString &Text, const TCHAR *Other);

extern UBOOL GIsRequestingExit;
extern UBOOL GTravelPending;
extern INT   GUnk_10ccad68;         // cleared while no level is pending
extern __int64 GFrameCounter;       // name inferred

class UFunction;

// What the two sides tell the script about.
class UTravelNotify {
public:
    virtual void VirtualSlot0(); virtual void VirtualSlot1(); virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void ProcessEvent(UFunction *Function, void *Parms, void *Result);  // +0x10

    UFunction *FindFunctionChecked(FName InName, UBOOL bGlobal = 0);

    void eventTravelError(BYTE Reason)
    {
        struct { BYTE Reason; } Parms;
        Parms.Reason = Reason;
        ProcessEvent(FindFunctionChecked((EName)NAME_TravelError), &Parms, 0);
    }
    void eventTravelInfo(BYTE Reason);
};

extern UTravelNotify *GTravelNotifyObject;

struct FTravelRequest {
    BYTE unk_0[0xc0];
};

// Answers the players who ask the host to be let in.
class FTravelListener {
public:
    virtual void VirtualSlot00();

    INT                    unk_4;       // +0x04
    bool                   bLetIn;      // +0x08
    TArray<FTravelRequest> Requests;    // +0x0c

    void Tick();
};

// Contacts a host for a player who wants to travel there.
class FTravelLauncher {
public:
    ~FTravelLauncher();
    bool Tick(FLOAT DeltaTime);
};

extern FTravelListener *GTravelListener;    // 0x10c8bbf0
extern FTravelLauncher *GTravelLauncher;    // 0x10c8bbf4

// The menu controller of a viewport.
class UGUIController : public UObject {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    virtual void VirtualSlot22(); virtual void VirtualSlot23(); virtual void VirtualSlot24();
    virtual void NativeTick(FLOAT DeltaTime);       // +0x64
    virtual void VirtualSlot26();
    virtual void NativePostRender(UCanvas *Canvas); // +0x6c

    BYTE     unk_28[0xe64 - 0x28];
    BITFIELD bDebugMode : 1;                        // +0xe64
    BITFIELD bLaunched : 1;
    BITFIELD bCanHandleRJ45Events : 1;
};

extern UGUIController *GGUIController;

// FAKEMATCH: the original is the template of versus_core_objects.h, which the link leaves alone.
template <> __declspec(noinline) UGUIController *Cast<UGUIController>(UObject *Src)
{
    return Src && Src->IsA(UGUIController::StaticClass()) ? (UGUIController *)Src : 0;
}

// FAKEMATCH: the original is the assignment itself, which the link inlines in this one place.
inline void AssignTravelInfo(FTravelInfo &Info, const FTravelInfo &Other)
{
    Info.Pairs = Other.Pairs;
    Info.HashCount = Other.HashCount;
    Info.Rehash();
}

// A log that keeps its text.
class FStringOutputDevice : public FOutputDevice {
public:
    FStringOutputDevice(const TCHAR *InText);
    void Serialize(const TCHAR *Text, EName Event);

    FString Text;                                   // +0x04
};

void DumpActor(FOutputDevice &Ar, AActor *Actor);

extern UBOOL  GMouseReleased;       // 0x10c74810
extern double GTravelStartTime;     // 0x10c92478: 0 while nobody travels

// UGameEngine::Tick: one frame of the game. Ticks the levels, then carries out travel that the
// server or this machine's player asked for, then drives a level that is still being joined.
void UGameEngine::Tick(FLOAT DeltaSeconds)
{
    if (Client && Client->Viewports.Num() == 0) {
        PostQuitMessage(0);
        GIsRequestingExit = 1;
        return;
    }

    if (Client && Client->Viewports.Num() == 1 && GLevel &&
        !Client->Viewports(0)->IsFullscreen()) {
        UBOOL bRelease = GLevel->IsPaused() || Client->Viewports(0)->bShowMouse;
        if (bRelease && !GMouseReleased)
            Client->Viewports(0)->SetMouseCapture(0, 0, 0);
        else if (!bRelease && GMouseReleased)
            Client->Viewports(0)->SetMouseCapture(1, 1, 1);
        GMouseReleased = bRelease;
    } else
        GMouseReleased = 0;

    GCache.Tick();
    unk_9c = 0;

    if (GLevel) {
        if (Client) {
            GLevel->GetLevelInfo()->bDropDetail =
                DeltaSeconds > 1.f / Clamp(Client->MinDesiredFrameRate, 1.f, 100.f);
            GLevel->GetLevelInfo()->bAggressiveLOD =
                DeltaSeconds > 1.f / Clamp(Client->MinDesiredFrameRate - FRAME_RATE_MARGIN,
                                           1.f, 100.f);
        }
        GLevel->Tick(LEVELTICK_All, DeltaSeconds);
    }
    if (Client && Client->Viewports.Num() && Client->Viewports(0)->Actor->XLevel != GLevel)
        Client->Viewports(0)->Actor->XLevel->Tick(LEVELTICK_All, DeltaSeconds);

    if (Client && Client->InteractionMaster)
        Client->InteractionMaster->MasterProcessTick(DeltaSeconds);
    if (GTravelListener)
        GTravelListener->Tick();

    // The server travels.
    if (GLevel && appStricmp(*GLevel->GetLevelInfo()->NextURL, L"") != 0) {
        if (GTravelStartTime == 0.0) {
            if (Audio)
                Audio->unk_114();
            GTravelStartTime = appSeconds();
            if (Client && Client->Viewports.Num())
                Cast<UGUIController>(Client->Viewports(0)->Controller)->bCanHandleRJ45Events = 0;
        }
        if (appSeconds() - GTravelStartTime > TRAVEL_DELAY &&
            (GLevel->GetLevelInfo()->waitedClients == GTravelListener->Requests.Num() ||
             (GLevel->GetLevelInfo()->NextSwitchCountdown -= DeltaSeconds) <= 0.f)) {
            GTravelStartTime = 0.0;
            if (Client && Client->Viewports.Num())
                Cast<UGUIController>(Client->Viewports(0)->Controller)->bCanHandleRJ45Events = 1;
            if (GLevel->GetLevelInfo()->waitedClients != GTravelListener->Requests.Num()) {
                INT Missing =
                    GLevel->GetLevelInfo()->waitedClients - GTravelListener->Requests.Num();
                for (INT i = 0; i < Missing; i++)
                    GTravelNotifyObject->eventTravelError(TRAVELNOTICE_ClientsMissing);
            }

            FTravelInfo TravelInfo;
            if (appStricmp(*GLevel->GetLevelInfo()->NextURL, L"?RESTART") == 0) {
                AssignTravelInfo(TravelInfo, GLevel->TravelInfo);
            } else if (GLevel->GetLevelInfo()->bNextItems) {
                TravelInfo = GLevel->TravelInfo;
                for (INT i = 0; i < GLevel->Actors.Num(); i++) {
                    APlayerController *Player = Cast<APlayerController>(GLevel->Actors(i));
                    if (Player && Player->Player && Player->Pawn) {
                        FStringOutputDevice PlayerTravelInfo(L"");
                        DumpActor(PlayerTravelInfo, Player->Pawn);
                        TravelInfo.Set(*Player->PlayerReplicationInfo->PlayerName,
                                       *PlayerTravelInfo.Text);
                        if (Cast<UViewport>(Player->Player)) {
                            FString &TravelURL = Cast<UViewport>(Player->Player)->TravelURL;
                            TravelURL = L"";
                        }
                    }
                }
            }
            FString Error;
            GTravelPending = 1;
            Browse(FURL(&LastURL, *GLevel->GetLevelInfo()->NextURL, TRAVEL_Relative),
                   &TravelInfo, Error);
            if (GLevel)
                GLevel->GetLevelInfo()->NextURL = L"";
            return;
        } else {
            GGUIController->NativeTick(DeltaSeconds);
            if (Client && Client->Viewports.Num() && Client->Viewports(0)->Canvas)
                GGUIController->NativePostRender(Client->Viewports(0)->Canvas);
            if (!(GLevel->GetLevelInfo()->waitedClients == GTravelListener->Requests.Num() ||
                  (GLevel->GetLevelInfo()->NextSwitchCountdown -= DeltaSeconds) <= 0.f))
                GTravelStartTime = appSeconds();
        }
    }

    if (GTravelLauncher) {
        GGUIController->NativeTick(DeltaSeconds);
        if (Client && Client->Viewports.Num() && Client->Viewports(0)->Canvas)
            GGUIController->NativePostRender(Client->Viewports(0)->Canvas);
        if (GTravelLauncher->Tick(DeltaSeconds)) {
            delete GTravelLauncher;
            GTravelLauncher = 0;
        }
    }

    // The player of this machine travels.
    if (Client && Client->Viewports.Num() && Client->Viewports(0)->TravelURL.Len()) {
        if (GTravelStartTime == 0.0) {
            if (Audio)
                Audio->unk_114();
            GTravelStartTime = appSeconds();
            Cast<UGUIController>(Client->Viewports(0)->Controller)->bCanHandleRJ45Events = 0;
        }
        if (appSeconds() - GTravelStartTime > TRAVEL_DELAY) {
            GTravelStartTime = 0.0;
            Cast<UGUIController>(Client->Viewports(0)->Controller)->bCanHandleRJ45Events = 1;

            UViewport *Viewport = Client->Viewports(0);
            FTravelInfo TravelInfo;
            if (appStricmp(*Viewport->TravelURL, L"?RESTART") == 0) {
                TravelInfo = GLevel->TravelInfo;
            } else if (Viewport->bTravelItems) {
                FStringOutputDevice PlayerTravelInfo(L"");
                DumpActor(PlayerTravelInfo, Viewport->Actor->Pawn);
                TravelInfo.Set(*Viewport->Actor->PlayerReplicationInfo->PlayerName,
                               *PlayerTravelInfo.Text);
            }
            FString Error;
            Browse(FURL(&LastURL, *Viewport->TravelURL, Viewport->TravelType),
                   &TravelInfo, Error);
            Viewport->TravelURL = L"";
            return;
        }
    }

    // A level is being joined.
    if (GPendingLevel) {
        // FAKEMATCH: the original reads the pointer through a reference here, probably an inline
        // helper's parameter; which helper is not known.
        UPendingLevel *&Pending = GPendingLevel;
        Pending->Tick(DeltaSeconds);
        if (GLevel && GLevel->NetDriver && GLevel->NetDriver->ServerConnection) {
            APlayerController *Player = Client->Viewports(0)->Actor;
            if (Player->GameReplicationInfo->ServerOnly) {
                GLevel->NetDriver->InitialConnectTimeout = 45.f;
                GLevel->NetDriver->ConnectionTimeout = 45.f;
            } else
                GLevel->NetDriver->ConnectionTimeout = 30.f;
        }

        if (appStricmp(*GPendingLevel->Error, L"") != 0) {
            GTravelNotifyObject->eventTravelError(TRAVELNOTICE_ConnectionFailed);
            SetProgress(L"Connection Failed", *GPendingLevel->Error, FAILURE_SECONDS);
            delete GPendingLevel;
            GPendingLevel = 0;
            return;
        } else if (GPendingLevel->bSuccess && !GPendingLevel->unk_140) {
            if (GTravelStartTime == 0.0) {
                GTravelStartTime = appSeconds();
                GTravelNotifyObject->eventTravelInfo(TRAVELNOTICE_Joining);
            }
            if (appSeconds() - GTravelStartTime > JOIN_DELAY) {
                Cast<UGUIController>(Client->Viewports(0)->Controller)->bCanHandleRJ45Events = 1;
                GUnk_10ccad68 = 0;
                GTravelStartTime = 0.0;

                FString Error;
                LoadMap(GPendingLevel->URL, GPendingLevel, 0, Error, 0);
                if (TextDiffers(Error, L"")) {
                    SetProgress(L"Connection Failed", *Error, FAILURE_SECONDS);
                } else if (!GPendingLevel->unk_144) {
                    GLevel->GetLevelInfo()->LevelAction = LEVACT_Connecting;
                    GEntry->GetLevelInfo()->LevelAction = LEVACT_Connecting;
                    if (Client)
                        Client->Tick();
                    GPendingLevel->SendJoin();
                    GPendingLevel->NetDriver = 0;
                }
                delete GPendingLevel;
                GPendingLevel = 0;
            } else
                return;
        } else
            Cast<UGUIController>(Client->Viewports(0)->Controller)->bCanHandleRJ45Events = 0;
    } else
        GUnk_10ccad68 = 0;

    if (Client)
        Client->Tick();
    if (unk_40)
        unk_40->Tick(DeltaSeconds);
    if (unk_3c)
        unk_3c->Tick(DeltaSeconds);
    GFrameCounter++;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_Tick(UGameEngine *Engine, FLOAT DeltaSeconds)
{
    Escape(&GTravelListener);
    Escape(&GTravelNotifyObject);
    Engine->UGameEngine::Tick(DeltaSeconds);
}
