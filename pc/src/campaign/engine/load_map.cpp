// load_map.cpp -- UGameEngine::LoadMap, which replaces the running level by another one
#include "load_map_views.h"
#include "../core/app_text.h"
#include "../core/fstring_inline.h"
#include "../core/platform_windows.h"
#include "../math/app_math.h"

// UObject::GetName: the name as text. Retail expands it here.
inline const TCHAR *UObject::GetName() const
{
    return *Name;
}

// UObject::IsIn: whether SomeOuter holds the object, directly or through others
inline UBOOL UObject::IsIn(UObject *SomeOuter) const
{
    for (UObject *It = Outer; It; It = It->Outer)
        if (It == SomeOuter)
            return 1;
    return SomeOuter == 0;
}

// Short forms for the parts of a viewport that the view classes describe. The names are invented.
#define MapPlayers(Client) ((FMapPlayers *)(Client)->Viewports(0)->InputSelector)
#define MenuOf(Viewport) ((UMenuInteraction *)(Viewport)->MenuInteraction)

// UGameEngine::LoadMap
//
// Ends the running level, loads the one that the address names, starts its actors and gives the
// players their places. The name and the arguments are those of Versus; slot 57 of the table of
// UGameEngine.
ULevel *UGameEngine::LoadMap(const FURL &URL, FString &Error)
{
    TCHAR Text[1024];
    appSprintf(Text, L"Entering LoadMap for %s", *RemoveMapExtension(URL.Map));
    Error = L"";
    UnkNoOp();

    UBOOL bFirst = GLevel == 0;
    if (bMultiplayer && bOnline)
        GUnk_11312048 |= 0x2000000;
    if (GGameFlow->bExited)
        GGameFlow->SetEngine(this);
    UBOOL bFlowExited = GGameFlow->bExited;
    if (bFlowExited) {
        ((CLoadedMapList &)GMapList).SetCurrent(*RemoveMapExtension(URL.Map));
        GGameFlow->Tick(8, 0);
    }
    if (!bFirst) {
        if (GLevel && GLevel->unk_39a8) {
            delete GLevel->unk_39a8;
            GLevel->unk_39a8 = 0;
        }
        StopPhysics();
        StartPhysics();
    }

    // Show the loading screen.
    if (Client && Client->Viewports.Num() && GLevel) {
        m_iRandomTip = (INT)(appFrand() * 6.0f) % 6;
        ((UMapEngine *)this)->ShowRandomTip();
        ((UMapEngine *)this)->ShowLoading(1, URL, 1, 0);
        GGameFlow->ShowLoadStage(0);
        GLevel->GetLevelInfo()->LevelAction = LEVACT_Loading;
        GLevel->GetLevelInfo()->Pauser = 0;
        if (Audio)
            Audio->SetViewport(Audio->GetViewport());
        GLevel->GetLevelInfo()->LevelAction = LEVACT_None;
    }
    GGameFlow->ShowLoadStage(1);
    if (GLevel)
        CancelPending();
    ((UMapEngine *)this)->SEC_LoadMap(URL, Error);
    if (Audio) {
        Audio->StopAllSounds();
        Audio->VirtualSlot99();
    }

    // Remove the old level.
    if (GLevel) {
        if (bMultiplayer && GLevel->GetLevelInfo())
            GLevel->GetLevelInfo()->Game->pPlayerList.Empty();
        ResetLoaders(GLevel->GetOuter(), 1, 0);
        GLevel = 0;
    }

    // Read what the physics engine has to know of the level.
    UBOOL UseHavokFile = 0;
    GConfig->GetBool(L"Init", L"UseHavokFile", UseHavokFile);
    if (UseHavokFile && !ParseParam(appCmdLine(), L"NOHAVOKFILE")) {
        TCHAR Filename[4096];
        if (FindMapFile(*URL.Map, 0, Filename)) {
            FString Path(Filename);
            Path = RemoveMapExtension(Path);
            Path += *GetDefaultMapExtension();
            LoadPhysicsFile(*Path);
        }
    }

    // Load the new level.
    GGameFlow->ShowLoadStage(2);
    GLevel = LoadObject<ULevel>(0, L"MyLevel", *URL.Map, 1, 0);
    GGameFlow->ShowLoadStage(3);

    // Looks up four members in the script classes. What was done with them is compiled out of this
    // build: most likely their place was compared with the one in the C++ class.
    {
        for (TFieldIterator<UProperty> It(
                 FindObject<UClass>(AActor::StaticClass()->GetOuter(), L"Actor")); It; ++It)
            if (appStricmp(It->GetName(), L"Owner") == 0) {
            }
    }
    {
        for (TFieldIterator<UProperty> It(
                 FindObject<UClass>(AActor::StaticClass()->GetOuter(), L"Actor")); It; ++It)
            if (appStricmp(It->GetName(), L"TimerCounter") == 0) {
            }
    }
    {
        for (TFieldIterator<UProperty> It(FindObject<UClass>(
                 APlayerController::StaticClass()->GetOuter(), L"PlayerController")); It; ++It)
            if (appStricmp(It->GetName(), L"Player") == 0) {
            }
    }
    {
        for (TFieldIterator<UProperty> It(
                 FindObject<UClass>(APawn::StaticClass()->GetOuter(), L"Pawn")); It; ++It)
            if (appStricmp(It->GetName(), L"Health") == 0) {
            }
    }
    GGameFlow->ShowLoadStage(4);

    ALevelInfo *Info = GLevel->GetLevelInfo();
    Info->ComputerName = appComputerName();
    if (!URL.GetOption(L"load", 0))
        GLevel->URL = URL;
    Info->EngineVersion = FString::Printf(L"%i", 829);
    Info->MinNetVersion = FString::Printf(L"%i", 600);
    GLevel->Engine = this;
    GLevel->unk_cc = LaunchData;

    // Drop what came along with the level file and does not belong to it.
    if (appStricmp(GLevel->GetOuter()->GetName(), L"Entry")) {
        Flush(0);
        if (GIsEditor) {
            for (TObjectIterator<AActor> It; It; ++It)
                if (It->IsIn(GLevel->GetOuter()))
                    It->SetFlags(0x400);
            for (INT i = 0; i < GLevel->Actors.Num(); i++)
                if (GLevel->Actors(i))
                    GLevel->Actors(i)->ClearFlags(0x400);
        }
        ::CollectGarbage(0x4000000, 0);
        GGameFlow->ShowLoadStage(5);
    }

    if (!bRecordReplay && bMultiplayer) {
        GUnk_11223750 = 0;
        GUnk_11223754 = 0;
        bMultiplayer = GLevel->GetLevelInfo()->bMultiplayerMap;
    }
    GLevel->SetActorCollision(1, 0);
    GLevel->VirtualSlot57((INT)Info);

    // Collect the options of the address for the game.
    TCHAR Options[1024] = { 0 };
    TCHAR GameClassName[256] = { 0 };
    FString GameError(L"");
    for (INT i = 0; i < URL.Op.Num(); i++) {
        appStrcat(Options, L"?");
        appStrcat(Options, *URL.Op(i));
        Parse(*URL.Op(i), L"GAME=", GameClassName, ARRAY_COUNT(GameClassName));
    }

    if (!Info->Game) {
        UClass *GameClass;
        if (GameClassName[0])
            GameClass = StaticLoadClass(AGameInfo::StaticClass(), 0, GameClassName, 0, 1, 0);
        else if (!appStricmp(GLevel->GetOuter()->GetName(), L"Entry"))
            GameClass = AGameInfo::StaticClass();
        else
            GameClass = StaticLoadClass(AGameInfo::StaticClass(), 0,
                                        Client ? L"ini:Engine.Engine.DefaultGame"
                                               : L"ini:Engine.Engine.DefaultServerGame",
                                        0, 1, 0);
        Info->Game = (AGameInfo *)GLevel->SpawnActor(GameClass, NAME_None, GDefaultVector,
                                                     FRotator(0, 0, 0));
    }
    GGameFlow->ShowLoadStage(6);
    GLevel->HavokCreateWorld();

    GLevel->iFirstDynamicActor = 0;
    if (!Info->bBegunPlay) {
        GLevel->TimeSeconds = 0;
        GLevel->GetLevelInfo()->TimeSeconds = 0;
        GLevel->GetLevelInfo()->GetDefaultPhysicsVolume()->bNoDelete = 1;

        // The mission, as the address or the cooperative match asks for it.
        const TCHAR *MissionMode = URL.GetOption(L"MISSIONMODE=", 0);
        const TCHAR *MissionDifficulty = URL.GetOption(L"MISSIONDIFF=", 0);
        const TCHAR *FriendlyFire = URL.GetOption(L"FFIRE=", 0);
        if (MissionMode) {
            INT Mode = appAtoi(MissionMode);
            if (Mode > EMISSIONMODE_NONE && Mode < 4)
                GLevel->GetLevelInfo()->m_eMissionMode = Mode;
        }
        if (MissionDifficulty) {
            INT Difficulty = appAtoi(MissionDifficulty);
            if (Difficulty > EMISSIONDIFFICULTY_NONE && Difficulty < 4)
                GLevel->GetLevelInfo()->m_eMissionDifficulty = Difficulty;
        }
        if (FriendlyFire)
            GLevel->GetLevelInfo()->m_bFriendlyFire = appAtoi(FriendlyFire);
        if (bMultiplayer && IsSessionRequested()) {
            FMatchSettings *Settings = GetRequestedSettings();
            if (Settings->Mode > EMISSIONMODE_NONE && Settings->Mode < 4)
                GLevel->GetLevelInfo()->m_eMissionMode = Settings->Mode;
            if (Settings->Difficulty > EMISSIONDIFFICULTY_NONE && Settings->Difficulty < 4)
                GLevel->GetLevelInfo()->m_eMissionDifficulty = Settings->Difficulty;
            GLevel->GetLevelInfo()->m_bFriendlyFire = Settings->FriendlyFire;
        }

        {
            for (INT i = 0; i < GLevel->Actors.Num(); i++) {
                if (GLevel->Actors(i)) {
                    GLevel->Actors(i)->LastRenderTime = 0;
                    // FAKEMATCH: the original is most likely Touching.Empty(). The loop over the
                    // elements in it leaves no code, yet it changes the function elsewhere.
                    GLevel->Actors(i)->Touching.TArrayStorage<AActor *>::Empty(sizeof(AActor *));
                    GLevel->Actors(i)->PhysicsVolume =
                        GLevel->GetLevelInfo()->GetDefaultPhysicsVolume();
                }
            }
        }
        {
            for (INT i = 0; i < GLevel->Actors.Num(); i++)
                if (GLevel->Actors(i))
                    GLevel->Actors(i)->InitExecution();
        }

        Info->bBegunPlay = 1;
        Info->bStartup = 1;
        {
            for (INT i = 0; i < GLevel->Actors.Num(); i++) {
                if (GLevel->Actors(i) && !GLevel->Actors(i)->bScriptInitialized) {
                    GLevel->Actors(i)->eventPreBeginPlay();
                    GLevel->Actors(i)->PreBeginPlay();
                }
            }
        }
        {
            for (INT i = 0; i < GLevel->Actors.Num(); i++)
                if (GLevel->Actors(i) && !GLevel->Actors(i)->bScriptInitialized)
                    GLevel->Actors(i)->eventBeginPlay();
        }

        TArray<AVolume *> LevelVolumes;
        {
            for (INT i = 0; i < GLevel->Actors.Num(); i++) {
                if (GLevel->Actors(i) && !GLevel->Actors(i)->bScriptInitialized)
                    GLevel->Actors(i)->SetZone(1, 1);
                AVolume *Volume = Cast<AVolume>(GLevel->Actors(i));
                if (Volume)
                    LevelVolumes.AddItem(Volume);
            }
        }
        {
            for (INT i = 1; i < GLevel->Actors.Num(); i++)
                if (GLevel->Actors(i) && !GLevel->Actors(i)->bScriptInitialized)
                    GLevel->Actors(i)->SetVolumes(LevelVolumes);
        }
        {
            for (INT i = 0; i < GLevel->Actors.Num(); i++) {
                if (GLevel->Actors(i) && !GLevel->Actors(i)->bScriptInitialized) {
                    GLevel->Actors(i)->eventPostBeginPlay();
                    GLevel->Actors(i)->PostBeginPlay();
                }
            }
        }
        {
            for (INT i = 0; i < GLevel->Actors.Num(); i++)
                if (GLevel->Actors(i) && !GLevel->Actors(i)->bScriptInitialized)
                    GLevel->Actors(i)->eventSetInitialState();
        }

        // Attach the actors that name another one, and find a floor for those that want one.
        {
            for (INT i = 0; i < GLevel->Actors.Num(); i++) {
                if (GLevel->Actors(i)) {
                    if (GLevel->Actors(i)->AttachTag != NAME_None) {
                        for (INT j = 0; j < GLevel->Actors.Num(); j++) {
                            if (GLevel->Actors(j)
                                && GLevel->Actors(j)->Tag == GLevel->Actors(i)->AttachTag) {
                                GLevel->Actors(i)->SetBase(GLevel->Actors(j), FVector(0, 0, 1), 0);
                                break;
                            }
                        }
                    } else if (!GLevel->Actors(i)->Base && GLevel->Actors(i)->bCollides
                               && GLevel->Actors(i)->bIsPawn
                               && (GLevel->Actors(i)->Physics == PHYS_None
                                   || GLevel->Actors(i)->Physics == PHYS_Rotating)) {
                        GLevel->Actors(i)->FindBase();
                    }
                }
            }
        }
        Info->bStartup = 0;
        GGameFlow->ShowLoadStage(7);
    } else {
        GLevel->TimeSeconds = GLevel->GetLevelInfo()->TimeSeconds;
    }

    VirtualSlot62(1);

    // Chain the places where players start.
    INT StartCount = 0;
    {
        for (INT i = 0; i < GLevel->Actors.Num(); i++) {
            APlayerStart *Start = Cast<APlayerStart>(GLevel->Actors(i));
            if (Start) {
                Start->nextPlayerStart = GLevel->GetLevelInfo()->PlayerStartList;
                GLevel->GetLevelInfo()->PlayerStartList = Start;
                StartCount++;
            }
        }
    }
    if (bMultiplayer && netRole == 1)
        GLevel->GetLevelInfo()->Game->bIsHost = 1;
    if (GLevel->GetLevelInfo()->bMultiplayerMap && StartCount < 2) {
        bMultiplayer = 0;
        bOnline = 0;
    }

    if (Client) {
        if (Client->Viewports.Num() && !bFirst) {
            if (!VirtualSlot54() && !GDeviceCanLoad) {
                ForgetSession();
                ((UMapEngine *)this)->SetOnlineGame(
                    StartSession(Client->Viewports(0)->InputSelector->GetPlayerCount(), 60000));
            }
            if (bMultiplayer) {
                GLevel->GetLevelInfo()->GIM = new(GLevel->GetOuter()) UGlobalInteractionManager;
                // FAKEMATCH: the original is most likely pPlayerList.Empty(), as above.
                GLevel->GetLevelInfo()->Game->pPlayerList.TArrayStorage<APlayerController *>::Empty(
                    sizeof(APlayerController *));
                for (INT i = 0; i < 2; i++) {
                    ((UPlayerEngine *)(UEngine *)this)->SpawnPlayer(Client->Viewports(0), GLevel,
                                                                    GPlayerInputs[i]->Player,
                                                                    GPlayerInputs[i]->Session);
                    if (Client->Viewports(0)->Input)
                        Client->Viewports(0)->Input->SetCoopInput(GPlayerInputs[i]);
                }
                if (ParseParam(appCmdLine(), L"DIRECTORMODE")) {
                    if (Client->Viewports(0)->InputSelector->GetController(2))
                        Client->Viewports(0)->InputSelector->GetController(2)->Pawn->bHidden = 1;
                }
                Client->Viewports(0)->InputSelector->SelectPlayer(0);
                for (INT j = 0; j < Client->Viewports(0)->InputSelector->GetPlayerCount(); j++)
                    if (MapPlayers(Client)->GetControllerAt(j))
                        MapPlayers(Client)->GetControllerAt(j)->netWarmUP = GFrameTime + 30;
            } else {
                ((UPlayerEngine *)(UEngine *)this)->SpawnPlayer(Client->Viewports(0), GLevel, 0, 1);
                if (Client->Viewports(0)->Input)
                    Client->Viewports(0)->Input->SetCoopInput(GPlayerInputs[0]);
            }
            GGameFlow->ShowLoadStage(8);

            // Open the menus of the level.
            UBOOL UseMagma = 1;
            GConfig->GetBool(L"Init", L"UseMagma", UseMagma);
            UBOOL MagmaVisible = 1;
            GConfig->GetBool(L"Init", L"MagmaVisible", MagmaVisible);
            if (Client) {
                for (INT i = 0; i < Client->Viewports.Num(); i++)
                    Client->Viewports(i)->VirtualSlot65();
            }
            ((UMapEngine *)this)->OpenMenus(URL, MagmaVisible, 1);
            ((UMapEngine *)this)->ShowRandomTip();
            if (Client) {
                for (INT i = 0; i < Client->Viewports.Num(); i++)
                    if (Client->Viewports(i)->MenuInteraction)
                        MenuOf(Client->Viewports(i))->ShowLoading(1, URL.Map, 0);
            }
            GGameFlow->ShowLoadStage(9);

            TCHAR ModeText[32];
            if (GConfig->GetString(L"Init", L"defaultRMode", ModeText, ARRAY_COUNT(ModeText))) {
                INT Mode = appAtoi(ModeText);
                if (Mode > 0 && Mode < 44) {
                    for (INT i = 0; i < MapPlayers(Client)->GetPlayerCount(); i++)
                        if (MapPlayers(Client)->GetControllerAt(i))
                            MapPlayers(Client)->GetControllerAt(i)->RendMap = Mode;
                }
            }
        }
        for (INT i = 0; !bFirst && i < Client->Viewports.Num(); i++) {
            UViewport *Viewport = Client->Viewports(i);
            Viewport->Input->ResetInput(0);
            if (bMultiplayer) {
                Client->Viewports(0)->InputSelector->SelectPlayer(1);
                Viewport->Input->ResetInput(0);
                Client->Viewports(0)->InputSelector->SelectPlayer(0);
            }
            if (Viewport->RenDev)
                Viewport->RenDev->Flush(Viewport);
        }
    }

    LastURL = URL;
    if (GIsClient) {
        URL.SaveOption(L"DefaultPlayer", L"Name", L"User");
        URL.SaveOption(L"DefaultPlayer", L"Team", L"User");
        URL.SaveOption(L"DefaultPlayer", L"Class", L"User");
        URL.SaveOption(L"DefaultPlayer", L"Skin", L"User");
        URL.SaveOption(L"DefaultPlayer", L"Face", L"User");
        URL.SaveOption(L"DefaultPlayer", L"Voice", L"User");
        URL.SaveOption(L"DefaultPlayer", L"OverrideClass", L"User");
    }
    if (Client->Viewports.Num() && Audio)
        ((UMapAudio *)Audio)->SetVolumes(GPCGameOptions->MusicVolume, GPCGameOptions->AmbientVolume,
                                         GPCGameOptions->SFXVolume);
    GGameFlow->ShowLoadStage(10);
    if (GRenDev) {
        GRenDev->VirtualSlot54();
        GRenDev->VirtualSlot55();
    }
    m_mapChanged = 1;
    if (Audio && Audio->GetViewport()) {
        Audio->SetViewport(Audio->GetViewport());
        ((UMapAudio *)Audio)->SetMap(GLevel->GetLevelInfo()->SoundMapName);
        ((UMapAudio *)Audio)->SetLevelName(URL.Map);
    }
    if (Audio)
        Audio->VirtualSlot74();
    GConfig->GetBool(L"Init", L"UseSkelMeshRecycling", GRemoveUnusedMeshes);
    if (GGameFlow->bExited) {
        GGameFlow->Tick(10, 0);
        if (GGameFlow->State == FLOW_Play) {
            if (Client) {
                for (INT i = 0; i < Client->Viewports.Num(); i++)
                    if (Client->Viewports(i)->MenuInteraction)
                        MenuOf(Client->Viewports(i))->ShowLoading(0, URL.Map, 0);
            }
        }
    }
    appSprintf(Text, L"Exiting LoadMap for %s", *RemoveMapExtension(URL.Map));
    return GLevel;
}
