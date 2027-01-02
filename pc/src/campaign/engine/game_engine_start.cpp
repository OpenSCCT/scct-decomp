// game_engine_start.cpp -- the start of UGameEngine: the first map, the viewports, the players and
// the sound
#include "game_engine_start_views.h"
#include "../core/app_memory.h"
#include "../core/app_text.h"
#include "../magma/interface/magma_manager.h"

// UGameEngine::InitMultiplayerSession: makes the objects that carry the keys of the players. A game
// with two programs has two of them, a recorded one has one. The name was given by the menus that
// call it.
UBOOL UStartEngine::InitMultiplayerSession()
{
    appMemset(GPlayerInputs, 0, sizeof(GPlayerInputs));
    if (!GDeviceCanLoad && bMultiplayer && bOnline && !IsCoopSessionRunning()) {
        bMultiplayer = 0;
        bOnline = 0;
        return 0;
    }
    EndCoopStreams();

    Quazal::PlayerInput *Inputs[2];
    appMemset(Inputs, 0, sizeof(Inputs));
    if (!GDeviceCanLoad && ((bMultiplayer && bOnline) || bRecordReplay)) {
        Inputs[0] = AddPlayerInput();
        if (!Inputs[0]) {
            SetOnlineGame(0);
            bRecordReplay = 0;
            return 0;
        }
    }
    if (!GDeviceCanLoad && bMultiplayer && bOnline) {
        for (INT i = 1; i < 2; i++) {
            Inputs[i] = AddPlayerInput();
            if (!Inputs[i]) {
                SetOnlineGame(0);
                return 0;
            }
        }
        GPlayerInputs[Inputs[0]->Session - 1] = Inputs[0];
        GPlayerInputs[Inputs[1]->Session - 1] = Inputs[1];

        // The player of this program is number 0.
        for (INT j = 0, Number = 1; j < 2; j++) {
            if (((FStartPlayerInput *)Inputs[j])->IsADuplicationMaster())
                Inputs[j]->Player = 0;
            else
                Inputs[j]->Player = Number++;
        }
    } else {
        GPlayerInputs[0] = Inputs[0];
        if (Inputs[0])
            Inputs[0]->Player = 0;
    }
    return 1;
}

// UGameEngine::LocalInitAudio: starts the sound and the video player and tells the sound system the
// map and the volumes of the settings.
void UStartEngine::LocalInitAudio(FURL URL)
{
    InitAudio(Client->Viewports(0));
    VirtualSlot65();
    if (bMultiplayer && bOnline)
        VirtualSlot67(netRole == 1, 15);
    if (Audio) {
        Audio->SetViewport(Client->Viewports(0));
        if (Audio) {
            Audio->StopAllSounds();
            ((UMapAudio *)Audio)->VirtualSlot104(GPCGameOptions->UseOriginalVoices, 1);
            ((UMapAudio *)Audio)->SetMap(GLevel->GetLevelInfo()->SoundMapName);
            ((UMapAudio *)Audio)->SetLevelName(URL.Map);
            ((UMapAudio *)Audio)->SetVolumes(GPCGameOptions->MusicVolume,
                                             GPCGameOptions->AmbientVolume,
                                             GPCGameOptions->SFXVolume);
        }
    }
}

// UGameEngine::Init: starts the parts of the game, opens the map that the command line names, makes
// the viewports and gives every player an actor and an input. Slot 25 of the table of UGameEngine.
void UGameEngine::Init()
{
    UEngine::Init();
    m_bGameWasAlreadyPaused = 0;
    m_bEnginePause = 0;
    ((CStartMapList &)GMapList).Init();
    CreateMagmaManager();
    GetMagmaManager()->SetEngine(this);
    GLevel = 0;
    appCleanFileCache();
    m_bNetworkConnected = Client && Client->VirtualSlot48();

    // Open the map of the command line, or else the one of the settings.
    FString Error;
    FURL DefaultURL;
    TCHAR Text[4096] = { 0 };
    {
        const TCHAR *CmdLine = appCmdLine();
        if (!ParseToken(CmdLine, Text, 4096, 0)
            || (appStricmp(Text, L"SERVER") == 0 && !ParseToken(CmdLine, Text, 4096, 0))
            || Text[0] == '-')
            appStrcpy(Text, *FURL::DefaultLocalMap);
    }
    FURL URL(&DefaultURL, Text, TRAVEL_Partial);
    if (!Browse(URL, Error) && appStricmp(*Error, L"") == 0
        && appStricmp(Text, *FURL::DefaultLocalMap) != 0)
        Browse(FURL(&DefaultURL, *FURL::DefaultLocalMap, TRAVEL_Partial), Error);

    if (Client) {
        UClass *MasterClass = StaticLoadClass(UStartMaster::StaticClass(), 0,
                                              L"engine.InteractionMaster", 0, 1, 0);
        Client->InteractionMaster = ConstructObject<UInteractionMaster>(MasterClass);
        Client->InteractionMaster->SetFlags(RF_Marked);
        Client->InteractionMaster->Client = Client;
        ((UStartMaster *)Client->InteractionMaster)->Init();
        AddInputProperties();

        UViewport *Viewport = Client->NewViewport(NAME_None);
        if (bMultiplayer && !GLevel->GetLevelInfo()->bMultiplayerMap) {
            bMultiplayer = 0;
            bOnline = 0;
        }
        if (!(bMultiplayer && bOnline))
            ((UStartEngine *)this)->InitMultiplayerSession();
        if (bMultiplayer)
            GLevel->GetLevelInfo()->GIM = new(GLevel->GetOuter()) UGlobalInteractionManager;
        if (bMultiplayer && bOnline) {
            // Two players, each at a program of their own
            for (INT i = 0; i < 2; i++) {
                ((UPlayerEngine *)this)->SpawnPlayer(
                    Viewport, GLevel, GPlayerInputs[i] ? GPlayerInputs[i]->Player : i,
                    GPlayerInputs[i] ? GPlayerInputs[i]->Session : i + 1);
                Viewport->Input->Init(Viewport, GPlayerInputs[i]);
            }
            for (INT i = 0; i < Viewport->InputSelector->GetPlayerCount(); i++)
                if (((FMapPlayers *)Viewport->InputSelector)->GetControllerAt(i))
                    ((FMapPlayers *)Viewport->InputSelector)->GetControllerAt(i)->netWarmUP =
                        GFrameTime + 30;
            if (ParseParam(appCmdLine(), L"DIRECTORMODE")
                && Viewport->InputSelector->GetController(2))
                Viewport->InputSelector->GetController(2)->Pawn->bHidden = 1;
        } else {
            ((UPlayerEngine *)this)->SpawnPlayer(Viewport, GLevel, 0, 1);
            if (bMultiplayer) {
                // Two players at one screen: the second one has a viewport too.
                Viewport->unk_100 = 1;
                UViewport *Second = Client->NewViewport(NAME_None);
                ((UPlayerEngine *)this)->SpawnPlayer(Second, GLevel, 0, 2);
                Second->InputSelector->SelectPlayer(0);
                Second->Input->Init(Second, 0);
                Second->Console = 0;
            }
            if (bRecordReplay && GLevel->GetLevelInfo()->Cinematics.Num()) {
                ((UPlayerEngine *)this)->SpawnPlayer(Viewport, GLevel, 1, 2);
                ((FStartPlayers *)Viewport->InputSelector)->MarkPlayer(1, 0);
            }
            Viewport->InputSelector->SelectPlayer(0);
            Viewport->Input->Init(Viewport, GPlayerInputs[0]);
            if (Viewport->InputSelector->GetInputAt(1))
                Viewport->InputSelector->GetInputAt(1)->Init(Viewport, 0);
        }
        Viewport->InputSelector->SelectPlayer(0);

        TCHAR ModeText[32];
        if (GConfig->GetString(L"Init", L"defaultRMode", ModeText, 32)) {
            INT Mode = appAtoi(ModeText);
            if (Mode > 0 && Mode < 44) {
                for (INT i = 0; i < Viewport->InputSelector->GetPlayerCount(); i++)
                    if (((FMapPlayers *)Viewport->InputSelector)->GetControllerAt(i))
                        ((FMapPlayers *)Viewport->InputSelector)->GetControllerAt(i)->RendMap =
                            Mode;
            }
        }

        INT OpenX = -1;
        INT OpenY = -1;
        if (bMultiplayer && bOnline) {
            if (netRole == 1) {
                OpenX = OpenY = 0;
            } else {
                OpenX = Client->WindowedViewportX - 20;
                OpenY = Client->WindowedViewportY;
            }
        }
        Viewport->OpenWindow(0, 0, -1, -1, OpenX, OpenY);

        if (bMultiplayer && !bOnline) {
            // Each player has one half of the screen.
            UViewport *First = Client->Viewports(0);
            UViewport *Second = Client->Viewports(1);
            Second->RenDev = First->RenDev;
            INT SizeX = Client->WindowedViewportX / 2;
            INT SizeY = Client->WindowedViewportY;
            Second->unk_94 = SizeX;
            First->RenDev->SetRes(First, SizeX, SizeY, First->IsFullscreen(), 0);
            Second->RenDev->SetRes(Second, SizeX, SizeY, Second->IsFullscreen(), 0);
        }
        for (INT i = 0; i < Viewport->InputSelector->GetPlayerCount(); i++)
            if (Viewport->InputSelector->GetInputAt(i))
                Viewport->InputSelector->GetInputAt(i)->OpenRecording(this);
    }

    GGameFlow->SetEngine(this);
    if (!ParseParam(appCmdLine(), L"NOINTRO") && !ParseParam(appCmdLine(), L"RECORDTIMEDEMO")
        && !ParseParam(appCmdLine(), L"PLAYTIMEDEMO"))
        m_bGameStart = 1;
    UBOOL bMagmaVisible = 1;
    UBOOL bUseMagma = 1;
    GConfig->GetBool(L"Init", L"UseMagma", bUseMagma);
    GConfig->GetBool(L"Init", L"MagmaVisible", bMagmaVisible);
    if (bUseMagma && !ParseParam(appCmdLine(), L"NOMAGMA"))
        ((UMapEngine *)this)->OpenMenus(URL, bMagmaVisible, 1);
    ((UStartEngine *)this)->LocalInitAudio(URL);
    Client->Viewports(0)->RenDev->VirtualSlot29();
}
