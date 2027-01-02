// game_flow_steps.cpp -- FGameFlowBase: the steps from the first films over the menus into a map
#include "../core/app_cycles.h"
#include "../core/app_text.h"
#include "../core/platform_windows.h"
#include "../input/interactions.h"
#include "../level/level.h"
#include "../menus/map_list.h"
#include "../render/render_interface.h"
#include "../sound/audio_subsystem.h"
#include "game_flow_screens.h"
#include "game_info_class.h"
#include "map_names.h"
#include "url.h"

// VIEW: part of USCMagmaInteraction, to be joined with menus/magma_interaction.h. The names are invented.
class UMenuInteraction : public UInteraction {
public:
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void ShowMessage(INT Message, INT Option2, INT Option3);    // 37
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void Open(INT Option);                                      // 46
};

// VIEW: part of FRenderInterface, to be joined with render/render_interface.h. The names are invented.
class FScreenRenderInterface : public FRenderInterface {
public:
    virtual void VirtualSlot72() = 0;
    virtual void VirtualSlot73() = 0;
    virtual void VirtualSlot74() = 0;
    virtual void VirtualSlot75() = 0;
    virtual void VirtualSlot76() = 0;
    virtual void VirtualSlot77(INT SizeX, INT SizeY) = 0;
};

// VIEW: part of UAudioSubsystem, to be joined with sound/audio_subsystem.h. Two functions that take the name of a
// group of sounds. The names are invented.
class UGroupAudio : public UObject {
public:
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void LoadGroup(FString Name);                               // 42
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void StartGroup(FString Name);                              // 48
};

// VIEW: part of CMapInfo, to be joined with menus/map_list.h. The names are invented.
class CFilmMapInfo : public CMapInfo {
public:
    FString GetIntroName(INT Option);                                   // 0x1e8740
    FString GetOutroName(INT Option);                                   // 0x1e8760
};

// The names of the films that belong to no map. They lie in the list of the maps. All names are invented.
extern FString GPublisherMovie;             // 0x111fa2e4
extern FString GTitleMovie;                 // 0x111fa2fc
extern FString GTrailerMovie;               // 0x111fa308
extern FString GDeveloperMovie;             // 0x111fa314
extern FString GDemoMovie;                  // 0x111fa320
extern FString GCreditsMovie;               // 0x111fa32c

extern INT GFramesToSkip;                   // 0x111c8b58: how many frames stay hidden, or -1
DOUBLE appCycleSecondsCall();               // 0x1340, the copy of appCycleSeconds that stands on its own
UBOOL IsSessionWaiting();                   // 0x5b8e0, the name is invented

// What the flow does next. The names are invented.
enum {
    STEP_None,
    STEP_Run = 1,
    STEP_Two = 2,
    STEP_First = 3,
    STEP_FirstFilms = 4,
    STEP_StartClock = 5,
    STEP_Trailer = 6,
    STEP_Command = 7,
    STEP_Travel = 8,
    STEP_Loading = 9,
    STEP_Loaded = 10,
    STEP_ApplyKept = 11,
    STEP_TravelSaved = 12,
    STEP_LoadingSaved = 13,
    STEP_LoadedSaved = 14,
    STEP_ShowProgress = 15,
    STEP_Intro = 16,
    STEP_MapWon = 17,
    STEP_Outro = 18,
    STEP_Demo = 20,
    STEP_Credits = 21,
    STEP_Order = 22,
    STEP_Nothing = 23,
    STEP_Started = 25,
    STEP_WaitFrames = 26
};

// FKeptVariables::Read: takes over the values from a saved game. Returns how many it took. The name is invented.
INT FKeptVariables::Read(const INT *Source, INT Size)
{
    const INT *Next = Source;
    for (INT i = 0; i < Values.Num(); i++)
        if ((BYTE *)Next - (BYTE *)Source < Size)
            Values(i).Value = *Next++;
    return (DWORD)((BYTE *)Next - (BYTE *)Source) / sizeof(INT);
}

// FKeptVariables::Write: gives out the values for a saved game. Returns how many it wrote. The name is invented.
INT FKeptVariables::Write(INT *Dest, INT Size)
{
    INT *Next = Dest;
    for (INT i = 0; i < Values.Num(); i++)
        if ((BYTE *)Next - (BYTE *)Dest < Size)
            *Next++ = Values(i).Value;
    return (DWORD)((BYTE *)Next - (BYTE *)Dest) / sizeof(INT);
}

// FGameFlowBase::Tick: takes over a new step and an address, and does what the present step asks for. The name is
// invented.
void FGameFlowBase::Tick(INT NewState, const TCHAR *NewURL)
{
    if (NewState)
        State = NewState;
    if (NewURL)
        URL = NewURL;
    if (State == STEP_First || State == STEP_Run || State == STEP_Two || State == STEP_None) {
        if ((State == STEP_First || State == STEP_Run) && Engine && Engine->m_bGameStart) {
            Engine->m_bGameStart = 0;
            State = STEP_FirstFilms;
        } else
            return;
    }

    CFilmMapInfo *Map = (CFilmMapInfo *)GMapList.GetCurrent();
    if (State == STEP_Command)
        Viewport->Exec(*URL, *GLog);

    if (State == STEP_FirstFilms) {
        PlayVideo(*GPublisherMovie, 0, 1, 0, 1, 1);
        PlayVideo(*GDeveloperMovie, 0, 1, 0, 1, 1);
        PlayVideo(*GTitleMovie, 1, 1, 0, 1, 1);
        if (Engine->Audio) {
            ((UGroupAudio *)Engine->Audio)->LoadGroup(FString(L"menu"));
            ((UGroupAudio *)Engine->Audio)->StartGroup(FString(L"menu"));
            if (GetViewport())
                ((UMenuInteraction *)GetViewport()->MenuInteraction)->Open(0);
        }
        State = STEP_Run;
        return;
    }

    if (State == STEP_WaitFrames) {
        if (FramesLeft == 1) {
            Engine->SetPresentPending(1);
            State = STEP_ShowProgress;
        }
        Engine->FramePresentPending = 0;
        FramesLeft--;
    }

    if (State == STEP_StartClock) {
        State = STEP_Run;
        SetClock(appCycleSecondsCall());
        return;
    } else if (State == STEP_Trailer) {
        bIntroPlayed = 1;
        PlayVideo(*GTrailerMovie, 1, 1, 0, 0, 1);
        Viewport->Exec(*URL, *GLog);
        State = STEP_Run;
        return;
    } else if (State == STEP_Travel) {
        ParseURL(*URL);
        VirtualSlot12();
        State = STEP_Loading;
        BlockPlayer(1);
    }

    if (State == STEP_Loaded) {
        if (!bMenuMap) {
            VirtualSlot13();
            if (!Engine->IsOnlineGame() && !Map->bCoop) {
                BlockPlayer(0);
                State = bFromSave ? STEP_LoadingSaved : STEP_ApplyKept;
            } else {
                if (GetViewport()) {
                    AFlowController *Player = (AFlowController *)GetViewport()->Actor;
                    if (Player)
                        Player->StopRenderWorld(0);
                }
                State = STEP_Run;
                if (IsSessionWaiting()) {
                    if (Engine->Client && Engine->Client->Viewports(0) && Engine->Client->Viewports(0)->MenuInteraction)
                        ((UMenuInteraction *)Engine->Client->Viewports(0)->MenuInteraction)->ShowMessage(0x1c, 0, 0);
                }
            }
        } else {
            State = STEP_Run;
            bMenuMap = 0;
        }
    }

    if (State == STEP_TravelSaved) {
        ParseURL(*URL);
        State = STEP_LoadingSaved;
    }
    if (State == STEP_LoadedSaved)
        State = bFromSave ? STEP_ApplyKept : STEP_Run;

    if (State == STEP_ApplyKept) {
        BlockPlayer(1);
        FramesLeft = 2;
        State = STEP_WaitFrames;
        Kept.SetOwner(Engine->GLevel && Engine->GLevel->Actors(0) ? ((ALevelInfo *)Engine->GLevel->Actors(0))->Game : 0);
        Kept.ReadSaved();
        if (bClearKept)
            Kept.Clear(Map->Id);
        Kept.Apply(-1);
    }

    if (State == STEP_ShowProgress) {
        if (FramesLeft == 0) {
            Engine->FramePresentPending = 0;
            Engine->PaintProgress(0);
            Engine->DrawProgressBar(1.f, 1);
            FramesLeft--;
        } else {
            UViewport *Window = GetViewport();
            if (Window && Window->RI)
                ((FScreenRenderInterface *)Window->RI)->VirtualSlot77(Window->SizeX, Window->SizeY);
        }
    }

    if (State == STEP_Started) {
        State = bFromSave ? STEP_Run : STEP_Intro;
        bFromSave = 0;
    }
    if (State == STEP_Intro) {
        if (!bIntroPlayed) {
            unk_ec = 0;
            PlayFullVideo(*Map->GetIntroName(1), 1, 0, 0);
            if (Map && Map->bHidden)
                GFramesToSkip = 4;
        } else
            bIntroPlayed = 0;
        State = STEP_Run;
    }

    if (State == STEP_MapWon)
        State = STEP_Outro;
    if (State == STEP_Outro) {
        if (PlayVideo(*Map->GetOutroName(1), 1, 1, 0, 0, 1) != 0)
            ((AFlowController *)Viewport->Actor)->StopRenderWorld(1);
        State = STEP_Run;
    }

    if (State == STEP_Order) {
        ShowPicture(L"..\\Data\\Videos\\PreOrder.tga", 0, 0, 0);
        appSleep(3.f);
        State = STEP_Run;
    }
    if (State == STEP_Nothing)
        State = STEP_Run;

    if (State == STEP_Demo) {
        PlayVideo(*GDemoMovie, 0, 1, 0, 0, 1);
        State = STEP_Credits;
    }
    if (State == STEP_Credits) {
        PlayVideo(*GCreditsMovie, 1, 0, 0, 1, 0);
        State = STEP_Run;
    }
}

extern const TCHAR *GSaveGameOption;        // 0x111b2034: "SAVEGAME="

// FGameFlowBase::ParseURL: finds out whether an address leads to the map of the menus, and whether it belongs to a
// saved game. The name is invented.
void FGameFlowBase::ParseURL(const TCHAR *Text)
{
    Reset(0);
    if (Text) {
        FString MapName;
        Parse(Text, L"MAPNAME=", MapName);
        FURL Address(0, *MapName, TRAVEL_Absolute);
        UBOOL bSaved = 0;
        if (appStricmp(*RemoveMapExtension(FURL::DefaultLocalMap), *RemoveMapExtension(Address.Map)) == 0
            || appStricmp(Text, L"") == 0)
            bMenuMap = 1;
        else
            bMenuMap = 0;
        if (ParseUBOOL(Text, GSaveGameOption, bSaved)) {
            bFromSave = 1;
            bClearKept = 0;
        }
    }
}
