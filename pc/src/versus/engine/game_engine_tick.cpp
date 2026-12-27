// game_engine_tick.cpp -- UGameEngine::Tick

#include "game_engine_layout.h"
#include "interactions.h"
#include "../core/core_globals.h"
#include "../core/timing.h"
#include "../service/travel_globals.h"
#include "../input/input_globals.h"
#include "../service/travel_classes.h"
#include "../gui/gui_core.h"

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

extern "C" __declspec(dllimport) void __stdcall PostQuitMessage(INT ExitCode);

template <class T> inline T Clamp(const T X, const T Min, const T Max)
{
    return X < Min ? Min : X < Max ? X : Max;
}

inline void operator delete(void *Ptr) { GMalloc->Free(Ptr); }

inline INT appStricmp(const TCHAR *A, const TCHAR *B) { return _wcsicmp(A, B); }

// FAKEMATCH: the original is FString::operator!=, RVA 0x15460.
UBOOL __stdcall TextDiffers(const FString &Text, const TCHAR *Other);

extern INT   GUnk_10ccad68;         // cleared while no level is pending

class UFunction;

// What the two sides tell the script about.
class ULANErrorHandler {
public:
    virtual void VirtualSlot0(); virtual void AddRef(); virtual void Release();
    virtual void VirtualSlot3();
    virtual void ProcessEvent(UFunction *Function, void *Parms, void *Result);  // +0x10

    UFunction *FindFunctionChecked(FName InName, UBOOL bGlobal = 0);

    void eventTravelError(BYTE Reason)
    {
        struct { BYTE Reason; } Parms;
        Parms.Reason = Reason;
        ProcessEvent(FindFunctionChecked((EName)NAME_ErrorEventLAN), &Parms, 0);
    }
    void eventTravelInfo(BYTE Reason);
};

// FAKEMATCH: the original is the assignment itself, which the link inlines in this one place.
inline void AssignTravelInfo(FTravelInfo &Info, const FTravelInfo &Other)
{
    Info.Pairs = Other.Pairs;
    Info.HashCount = Other.HashCount;
    Info.Rehash();
}

#include "../core/string_output_device.h"

void DumpActor(FOutputDevice &Ar, AActor *Actor);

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
        UBOOL bRelease = GLevel->IsPaused() || Client->Viewports(0)->bShowWindowsMouse;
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
                Audio->FadeOut();
            GTravelStartTime = appSeconds();
            if (Client && Client->Viewports.Num())
                Cast<UGUIController>(Client->Viewports(0)->GUIController)->bCanHandleRJ45Events = 0;
        }
        if (appSeconds() - GTravelStartTime > TRAVEL_DELAY &&
            (GLevel->GetLevelInfo()->waitedClients == GTravelListener->Requests.Num() ||
             (GLevel->GetLevelInfo()->NextSwitchCountdown -= DeltaSeconds) <= 0.f)) {
            GTravelStartTime = 0.0;
            if (Client && Client->Viewports.Num())
                Cast<UGUIController>(Client->Viewports(0)->GUIController)->bCanHandleRJ45Events = 1;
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
                                       *PlayerTravelInfo);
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
            GMagmaInteraction->NativeTick(DeltaSeconds);
            if (Client && Client->Viewports.Num() && Client->Viewports(0)->Canvas)
                GMagmaInteraction->NativePostRender(Client->Viewports(0)->Canvas);
            if (!(GLevel->GetLevelInfo()->waitedClients == GTravelListener->Requests.Num() ||
                  (GLevel->GetLevelInfo()->NextSwitchCountdown -= DeltaSeconds) <= 0.f))
                GTravelStartTime = appSeconds();
        }
    }

    if (GTravelLauncher) {
        GMagmaInteraction->NativeTick(DeltaSeconds);
        if (Client && Client->Viewports.Num() && Client->Viewports(0)->Canvas)
            GMagmaInteraction->NativePostRender(Client->Viewports(0)->Canvas);
        if (GTravelLauncher->Tick(DeltaSeconds)) {
            delete GTravelLauncher;
            GTravelLauncher = 0;
        }
    }

    // The player of this machine travels.
    if (Client && Client->Viewports.Num() && Client->Viewports(0)->TravelURL.Len()) {
        if (GTravelStartTime == 0.0) {
            if (Audio)
                Audio->FadeOut();
            GTravelStartTime = appSeconds();
            Cast<UGUIController>(Client->Viewports(0)->GUIController)->bCanHandleRJ45Events = 0;
        }
        if (appSeconds() - GTravelStartTime > TRAVEL_DELAY) {
            GTravelStartTime = 0.0;
            Cast<UGUIController>(Client->Viewports(0)->GUIController)->bCanHandleRJ45Events = 1;

            UViewport *Viewport = Client->Viewports(0);
            FTravelInfo TravelInfo;
            if (appStricmp(*Viewport->TravelURL, L"?RESTART") == 0) {
                TravelInfo = GLevel->TravelInfo;
            } else if (Viewport->bTravelItems) {
                FStringOutputDevice PlayerTravelInfo(L"");
                DumpActor(PlayerTravelInfo, Viewport->Actor->Pawn);
                TravelInfo.Set(*Viewport->Actor->PlayerReplicationInfo->PlayerName,
                               *PlayerTravelInfo);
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
                Cast<UGUIController>(Client->Viewports(0)->GUIController)->bCanHandleRJ45Events = 1;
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
            Cast<UGUIController>(Client->Viewports(0)->GUIController)->bCanHandleRJ45Events = 0;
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
    Escape(new FStringOutputDevice[2]);  // an array of them keeps the usual convention of the destructor
    Engine->UGameEngine::Tick(DeltaSeconds);
}

// The bodies of the units under the names the game engine calls them by. Never a unit of its own.

// The link reads the functions below as context. Other sources record them.

UBOOL FURL::HasOption(const TCHAR *Test) const
{
    for (INT i = 0; i < Op.Num(); i++) {
        if (_wcsicmp(*Op(i), Test) == 0)
            return 1;
    }
    return 0;
}

const TCHAR *FURL::GetOption(const TCHAR *Match, const TCHAR *Default) const
{
    for (INT i = 0; i < Op.Num(); i++) {
        if (_wcsnicmp(*Op(i), Match, (INT)wcslen(Match)) == 0)
            return *Op(i) + (INT)wcslen(Match);
    }
    return Default;
}

// The functions the assignment calls.
template <> __declspec(noinline) void TArray<FString>::Empty(INT Slack)
{
    for (INT i = 0; i < ArrayNum; i++)
        (&(*this)(i))->~FString();
    FArray::Empty(sizeof(FString), Slack);
}

template <> __declspec(noinline)
TArray<FString> &TArray<FString>::operator=(const TArray &Other)
{
    if (this != &Other) {
        Empty(Other.ArrayNum);
        for (INT i = 0; i < Other.ArrayNum; i++) {
            INT Index = FArray::Add(1, sizeof(FString));
            new (&(*this)(Index)) FString(Other(i));
        }
    }
    return *this;
}

// The function of the unit.
template <> __declspec(noinline) TArray<FString>::TArray(const TArray &Other)
{
    ArrayNum = ArrayMax = Other.ArrayNum;
    if (ArrayMax)
        Data = GMalloc->Malloc(ArrayMax * sizeof(FString), L"FArray");
    ArrayNum = 0;
    for (INT i = 0; i < Other.ArrayNum; i++) {
        INT Index = FArray::Add(1, sizeof(FString));
        new (&(*this)(Index)) FString(Other(i));
    }
}

extern FString FURL_DefaultProtocol;

UBOOL FURL::IsInternal() const
{
    return _wcsicmp(*Protocol, *FURL_DefaultProtocol) == 0;
}

UBOOL FURL::IsLocalInternal() const
{
    return IsInternal() && Host.Len() == 0;
}

// FAKEMATCH: stands for retail's constructor at RVA 0x133560, which parses the text.
FURL::FURL(FURL *Base, const TCHAR *TextURL, ETravelType Type)
    : Protocol(L"unreal"), Host(L""), Port(Type), Map(TextURL), Portal(L""), Valid(1)
{
    try {
        if (Base) {
            Protocol = Base->Protocol;
            Host = Base->Host;
        }
    } catch (...) {
        Valid = 0;
    }
}

FURL::~FURL()
{
}

extern "C" __declspec(dllimport) void *__stdcall ShellExecuteW(void *Window, const TCHAR *Verb,
    const TCHAR *File, const TCHAR *Parms, const TCHAR *Directory, INT Show);

// appLaunchURL: the function of the unit, without its branch for ANSI systems.
void appLaunchURL(const TCHAR *URL, const TCHAR *Parms, FString *Error)
{
    INT Code = (INT)ShellExecuteW(0, L"open", URL, Parms ? Parms : L"", L"", 1);
    if (Error)
        *Error = Code <= 32 ? L"failed" : L"";
}

// Scaffolding for the link, not part of the units.
void Driver_URL(const TCHAR *Text, INT *Values)
{
    FURL A(0, Text, TRAVEL_Absolute);
    FURL B(&A, Text + 1, TRAVEL_Partial);
    FURL C(B);
    A = C;
    Values[0] = A.Valid;
    Values[1] = B.Valid;
}
