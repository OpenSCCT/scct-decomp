// load_map.cpp -- UGameEngine::LoadMap
#include "load_map_layout.h"
#include "interactions.h"
#include "../core/core_globals.h"
#include "../core/localize_globals.h"
#include "../service/travel_globals.h"
#include "engine_globals.h"
#include "../core/array_add_zeroed.h"

// Globals of the engine; names inferred from their use.
extern UClass *GSortedClass_c92424;
extern UClass *GSortedClass_c9242c;

// UGameEngine::LoadMap
ULevel *UGameEngine::LoadMap(const FURL &URL, UPendingLevel *Pending, const FTravelInfo *TravelInfo,
                             FString &Error, UBOOL unk_5)
{
    // The body has a scope of its own inside the guard: the unwind section shows it by the slot of
    // the guard.
    FCacheTickGuard CacheGuard;     // NOTE: only its constructor and destructor do something
    {
        INT Result = 0;

        GIsLoadingGameMap = appStricmp(*URL.Map, L"Entry") && appStricmp(*URL.Map, L"Entry.sdc")
            && appStricmp(*URL.Map, L"Entry.sds");
        appSeconds();
        Error = L"";

        INT HubLevel = GLevel ? GLevel->GetLevelInfo()->HubStackLevel : 0;
        if (Audio)
            Audio->CleanUp();

        UPackageMap *PackageMap = 0;
        if (Pending)
            PackageMap = Pending->GetDriver()->ServerConnection->PackageMap;

        // Show the loading screen.
        if (Client && Client->Viewports.Num() && GLevel && !URL.HasOption(L"quiet")) {
            GLevel->GetLevelInfo()->LevelAction = 1;
            GLevel->GetLevelInfo()->Pauser = 0;
            if (Audio)
                Audio->SetViewport(Audio->GetViewport());
            GLevel->GetLevelInfo()->LevelAction = 0;
        }
        if (GLevel)
            NotifyLevelChange();

        // Take the players out of the old level.
        if (Client) {
            for (INT i = 0; i < Client->Viewports.Num(); i++) {
                APlayerController *Actor = Client->Viewports(i)->Actor;
                ULevel *Level = Actor->XLevel;
                Actor->Player = 0;
                Client->Viewports(i)->Actor = 0;
                if (Actor->Pawn)
                    Level->DestroyActor(Actor->Pawn);
                Level->DestroyActor(Actor);
            }
        }

        // Remove the old level.
        if (GLevel) {
            UObject::ResetLoaders(GLevel->GetOuter(), 1, 0);
            if (GLevel->NetDriver) {
                delete GLevel->NetDriver;
                GLevel->NetDriver = 0;
            }
            if (URL.HasOption(L"push")) {
                TCHAR Filename[256];
                GLevel->CleanupDestroyed(1);
                appSprintf(Filename, L"%s\\Game%i.usa", *GSys->SavePath, HubLevel);
                SavePackage(GLevel->GetOuter(), GLevel, 0, Filename, GLog, 0);
            }
            for (INT i = 0; i < GPendingFlushCount; i++)
                unk_44->VirtualSlot24();
            GPendingFlushCount = 0;

            if (GLevel != GEntry
                || (appStricmp(*URL.Map, L"Lobby") && appStricmp(*URL.Map, L"Entry"))) {
                Flush(0);
                if (Client && Client->Viewports.Num() && Client->Viewports(0)
                    && Client->Viewports(0)->RI)
                    Client->Viewports(0)->RI->VirtualSlot42();

                // Mark everything that belongs to the old level alone.
                for (TObjectIterator<AActor> It; It; ++It)
                    It->SetFlags(OBJECT_Discard);
                for (FObjectIterator It2; It2; ++It2) {
                    UObject *Object = *It2;
                    if ((Object->GetFlags() & OBJECT_LevelOnly)
                        && (!Object->IsIn(GEntry->GetOuter())
                            || (Object->GetFlags() & OBJECT_Unreachable)))
                        It2->SetFlags(OBJECT_Discard);
                }
                for (INT j = 0; j < GEntry->Actors.Num(); j++) {
                    AActor *Actor = GEntry->Actors(j);
                    if (Actor && !(GEntry->GetFlags() & OBJECT_Unreachable))
                        Actor->ClearFlags(OBJECT_Discard);
                }
                UPackage *GUIPackage = FindObject<UPackage>(ANY_PACKAGE, NAME_None, NAME_None,
                                                            NAME_GUIContent);
                for (FObjectIterator It3; It3; ++It3) {
                    if (It3->IsIn(GUIPackage))
                        It3->ClearFlags(OBJECT_Discard);
                }
                UObject::CollectGarbage(OBJECT_Native);
                CompactObjectTable();
            }

            TCHAR ConfigName[64];
            appSprintf(ConfigName, L"%s.%s", *LastURL.Map, LocalizeDefaultLanguage);
            GConfig->UnloadFile(ConfigName);
            GArray_cbcdcc.Empty(0);
            DeleteAndClear(GFirstVertexPool);
            GLevel = 0;
        }

        if (Audio)
            Audio->CleanUp();

        // Load the new level.
        GLevel = LoadObject<ULevel>(0, NAME_None, NAME_None, NAME_MyLevel, *URL.Map, 1, 0);
        try {
            UObject::BeginLoad();
            if (Pending) {
                // Open the packages the server names.
                INT i;
                for (i = 0; i < PackageMap->List.Num(); i++) {
                    FPackageInfo &Info = PackageMap->List(i);
                    if (appStrcmp(*Info.URL.Right(3), L"uax") == 0)
                        Info.Linker = UObject::GetPackageLinker(Info.Parent, 0, 0x9a, 0, 0, 0, 0);
                    else if (appStricmp(*Info.URL, L"GUIFont.utx")
                             && appStricmp(*Info.URL, L"GUIFontPC.utx"))
                        Info.Linker = UObject::GetPackageLinker(Info.Parent, 0, 0x9a, 0, &Info.Guid,
                                                                (UBOOL *)&Result, 0);
                    else
                        Info.Linker = UObject::GetPackageLinker(Info.Parent, 0, 0x9a, 0, 0, 0, 0);
                }
                for (i = 0; i < PackageMap->List.Num(); i++) {
                    ULinkerLoad *Linker = PackageMap->List(i).Linker;
                    Linker->Verify();
                }
            }
            UObject::EndLoad();
        } catch (TCHAR *LoadError) {
            UObject::EndLoad();
        }

        // Tell the server which generation of each package we have.
        if (Pending && !Result) {
            if (Pending->unk_144)
                Pending = 0;
            PackageMap->Compute();
            for (INT i = 0; i < PackageMap->List.Num(); i++) {
                FPackageInfo &Info = PackageMap->List(i);
                if (Info.LocalGeneration != Info.RemoteGeneration) {
                    TCHAR GuidText[40];
                    appSprintf(GuidText, L"%08X%08X%08X%08X", Info.Guid.A, Info.Guid.B, Info.Guid.C,
                               Info.Guid.D);
                    Pending->GetDriver()->ServerConnection->Logf(L"HAVE GUID=%s GEN=%i", GuidText,
                                                                 Info.LocalGeneration);
                }
            }
        }

        // Compare the place of four members in the script with their place here.
        {
            for (TFieldIterator<UProperty, CLASS_IsAUProperty> It(FindObject<UClass>(AActor::StaticClass()->GetOuter(),
                                                                 NAME_None, NAME_None, NAME_Actor));
                 It; ++It)
                if (appStricmp(It->GetName(), L"Owner") == 0
                    && It->Offset != MEMBER_OFFSET(AActor, Owner))
                    DebugErrorf(L"Class %s Member %s problem: Script=%i C++=%i", L"Actor", L"Owner",
                                It->Offset, MEMBER_OFFSET(AActor, Owner));
        }
        {
            for (TFieldIterator<UProperty, CLASS_IsAUProperty> It(FindObject<UClass>(AActor::StaticClass()->GetOuter(),
                                                                 NAME_None, NAME_None, NAME_Actor));
                 It; ++It)
                if (appStricmp(It->GetName(), L"TimerCounter") == 0
                    && It->Offset != MEMBER_OFFSET(AActor, TimerCounter))
                    DebugErrorf(L"Class %s Member %s problem: Script=%i C++=%i", L"Actor", L"TimerCounter",
                                It->Offset, MEMBER_OFFSET(AActor, TimerCounter));
        }
        {
            for (TFieldIterator<UProperty, CLASS_IsAUProperty> It(
                     FindObject<UClass>(APlayerController::StaticClass()->GetOuter(), NAME_None,
                                        NAME_None, NAME_PlayerController));
                 It; ++It)
                if (appStricmp(It->GetName(), L"Player") == 0
                    && It->Offset != MEMBER_OFFSET(APlayerController, Player))
                    DebugErrorf(L"Class %s Member %s problem: Script=%i C++=%i", L"PlayerController",
                                L"Player", It->Offset, MEMBER_OFFSET(APlayerController, Player));
        }
        {
            for (TFieldIterator<UProperty, CLASS_IsAUProperty> It(FindObject<UClass>(APawn::StaticClass()->GetOuter(),
                                                                 NAME_None, NAME_None, NAME_Pawn));
                 It; ++It)
                if (appStricmp(It->GetName(), L"Health") == 0
                    && It->Offset != MEMBER_OFFSET(APawn, Health))
                    DebugErrorf(L"Class %s Member %s problem: Script=%i C++=%i", L"Pawn", L"Health",
                                It->Offset, MEMBER_OFFSET(APawn, Health));
        }

        ALevelInfo *Info = GLevel->GetLevelInfo();
        Info->ComputerName = appComputerName();
        Info->HubStackLevel = URL.HasOption(L"load") ? Info->HubStackLevel
            : URL.HasOption(L"push")                 ? HubLevel + 1
            : URL.HasOption(L"pop")                  ? Max(HubLevel - 1, 0)
            : URL.HasOption(L"peer")                 ? HubLevel
                                                     : 0;

        // Take over the connection to the server.
        if (Pending && !Result) {
            GLevel->NetDriver = Pending->NetDriver;
            if (GLevel->NetDriver)
                GLevel->NetDriver->Notify = GLevel;
            GLevel->GetLevelInfo()->NetMode = NM_Client;
        }

        if (!URL.GetOption(L"load", 0))
            GLevel->URL = URL;
        Info->EngineVersion = FString::Printf(L"%i", 2110);
        Info->MinNetVersion = FString::Printf(L"%i", 2000);
        GLevel->Engine = this;
        if (TravelInfo)
            GLevel->TravelInfo = *TravelInfo;

        // Drop what came along with the level file and does not belong to it.
        if (appStricmp(GetLocalizedPackageName(GLevel->GetOuter()->GetFName()), L"Entry")) {
            Flush(0);
            for (TObjectIterator<AActor> It; It; ++It) {
                if (It->IsIn(GLevel->GetOuter()))
                    It->SetFlags(OBJECT_Discard);
            }
            for (INT i = 0; i < GLevel->Actors.Num(); i++) {
                if (GLevel->Actors(i))
                    GLevel->Actors(i)->ClearFlags(OBJECT_Discard);
            }
            UObject::CollectGarbage(OBJECT_Native);
        }

        GLevel->SetActorCollision(1, 0);

        // How many zones a sound or an event crosses from one zone to another.
        {
            QWORD Connectivity[ZONE_LIMIT];
            INT i, j, k;
            for (i = 0; i < ZONE_LIMIT; i++) {
                for (j = 0; j < ZONE_LIMIT; j++) {
                    INT Row = i * ZONE_LIMIT;
                    ULevel *Level = GLevel;
                    Connectivity[i] = i < Level->Model->Zones.Num()
                        ? Level->Model->Zones(i).Connectivity
                        : (QWORD)1 << i;
                    if (i == j)
                        Level->ZoneDist[0][Row + j] = 0;
                    else
                        Level->ZoneDist[0][Row + j] = 255;
                }
            }
            for (i = 1; i < ZONE_LIMIT; i++) {
                QWORD NewConnectivity[ZONE_LIMIT];
                for (j = 0; j < ZONE_LIMIT; j++)
                    for (k = 0; k < ZONE_LIMIT; k++)
                        if (GLevel->ZoneDist[j][k] > i && (Connectivity[j] & ((QWORD)1 << k)))
                            GLevel->ZoneDist[j][k] = i;
                for (j = 0; j < ZONE_LIMIT; j++)
                    NewConnectivity[j] = 0;
                for (j = 0; j < ZONE_LIMIT; j++)
                    for (k = 0; k < ZONE_LIMIT; k++)
                        if (Connectivity[j] & ((QWORD)1 << k))
                            NewConnectivity[j] = Connectivity[k] | NewConnectivity[j];
                for (j = 0; j < ZONE_LIMIT; j++)
                    Connectivity[j] = NewConnectivity[j];
            }
        }

        appSystemTime(Info->Year, Info->Month, Info->DayOfWeek, Info->Day, Info->Hour, Info->Minute,
                      Info->Second, Info->Millisecond);

        // Collect the options of the address for the game.
        TCHAR Options[1024] = L"";
        TCHAR GameClassName[256] = L"";
        FString GameError = L"";
        {
            for (INT i = 0; i < URL.Op.Num(); i++) {
                appStrcat(Options, L"?");
                appStrcat(Options, *URL.Op(i));
                Parse(*URL.Op(i), L"GAME=", GameClassName, 256);
            }
        }

        if (!GLevel->IsClient() && !Info->Game) {
            UClass *GameClass = UObject::StaticLoadClass(AGameInfo::StaticClass(), 0, NAME_SBase,
                                                         NAME_None, NAME_SGameInfo, 0, 1,
                                                         PackageMap);
            Info->Game = (AGameInfo *)GLevel->SpawnActor(GameClass, NAME_None, GMath_Zero,
                                                         FRotator(0, 0, 0), 0, 0, 0, 0, 0);
        }

        if (!Client || URL.HasOption(L"Listen")) {
            if (GPendingLevel) {
                delete GPendingLevel;
                GPendingLevel = 0;
            }
            FString ListenError;
            if (!GLevel->Listen(ListenError))
                Result = -2;
        }

        Info->DetailMode = 2;
        if (Client && Client->Viewports.Num() && Client->Viewports(0)->RenDev) {
            URenderDevice *RenDev = Client->Viewports(0)->RenDev;
            if (RenDev->bSuperHighDetailActors)
                Info->DetailMode = 2;
            else
                Info->DetailMode = RenDev->bHighDetailActors != 0;
        }

        if (GStatGraph)
            GStatGraph->Reset();

        GLevel->iFirstDynamicActor = 0;
        if (!Info->bBegunPlay) {
            INT i;
            GLevel->TimeSeconds = 0;
            GLevel->GetLevelInfo()->TimeSeconds = 0;

            // Drop the floors without a picture and put the others in order of height.
            ALevelInfo *LevelInfo = GLevel->GetLevelInfo();
            INT Last = LevelInfo->MapFloors.Num() - 1;
            while (Last >= 0 && !LevelInfo->MapFloors(Last).FloorMapTexture)
                Last--;
            if (Last == 0 && !LevelInfo->MapFloors(0).FloorMapTexture) {
                LevelInfo->MapFloors.Empty(0);
            } else {
                for (i = 0; i < Last; i++) {
                    if (!LevelInfo->MapFloors(i).FloorMapTexture) {
                        LevelInfo->MapFloors(i) = LevelInfo->MapFloors(Last);
                        Last--;
                    }
                }
                if (LevelInfo->MapFloors.Num() - Last - 1 > 0) {
                    LevelInfo->MapFloors.Remove(Last + 1, LevelInfo->MapFloors.Num() - Last - 1);
                    LevelInfo->MapFloors.Shrink();
                }
                TArray<FSnapCameraFloorStruct> &Floors = LevelInfo->MapFloors;
                for (i = 0; i < Last; i++) {
                    INT Lowest = i;
                    for (INT j = i + 1; j <= Last; j++)
                        if (Floors(Lowest).FloorZ > Floors(j).FloorZ)
                            Lowest = j;
                    FSnapCameraFloorStruct Floor = Floors(Lowest);
                    Floors(Lowest) = Floors(i);
                    Floors(i) = Floor;
                }
            }

            // A client keeps the actors that never travel; the server sends the others.
            if (GLevel->NetDriver && GLevel->NetDriver->ServerConnection) {
                for (i = 0; i < GLevel->Actors.Num(); i++) {
                    AActor *Actor = GLevel->Actors(i);
                    if (Actor) {
                        if (!Actor->bStatic && !Actor->bNoDelete)
                            GLevel->DestroyActor(Actor);
                        else
                            Exchange(Actor->Role, Actor->RemoteRole);
                    }
                }
            }

            for (i = 0; i < GLevel->Actors.Num(); i++) {
                if (GLevel->Actors(i)) {
                    GLevel->Actors(i)->LastRenderTime = 0;
                    GLevel->Actors(i)->Touching.Empty(0);
                }
            }
            for (i = 0; i < GLevel->Actors.Num(); i++)
                if (GLevel->Actors(i))
                    GLevel->Actors(i)->InitExecution();

            Info->bBegunPlay = 1;
            Info->bStartup = 1;
            if (Info->Game) {
                FOptionsText GameOptions(Options);
                Info->Game->eventInitGame(GameOptions, GameError);
            }

            for (i = 0; i < GLevel->Actors.Num(); i++)
                if (GLevel->Actors(i) && !GLevel->Actors(i)->bScriptInitialized)
                    GLevel->Actors(i)->eventPreBeginPlay();
            for (i = 0; i < GLevel->Actors.Num(); i++)
                if (GLevel->Actors(i) && !GLevel->Actors(i)->bScriptInitialized)
                    GLevel->Actors(i)->eventBeginPlay();

            TArray<AVolume *> LevelVolumes;
            for (i = 0; i < GLevel->Actors.Num(); i++) {
                if (GLevel->Actors(i) && !GLevel->Actors(i)->bScriptInitialized)
                    GLevel->Actors(i)->SetZone(1, 1);
                AVolume *Volume = Cast<AVolume>(GLevel->Actors(i));
                if (Volume)
                    LevelVolumes.AddItem(Volume);
            }
            for (i = 0; i < GLevel->Actors.Num(); i++)
                if (GLevel->Actors(i) && !GLevel->Actors(i)->bScriptInitialized)
                    GLevel->Actors(i)->SetVolumes(LevelVolumes);
            for (i = 0; i < GLevel->Actors.Num(); i++) {
                if (GLevel->Actors(i) && !GLevel->Actors(i)->bScriptInitialized) {
                    GLevel->Actors(i)->eventPostBeginPlay();
                    if (GLevel->Actors(i))
                        GLevel->Actors(i)->PostBeginPlay();
                }
            }
            for (i = 0; i < GLevel->Actors.Num(); i++)
                if (GLevel->Actors(i) && !GLevel->Actors(i)->bScriptInitialized)
                    GLevel->Actors(i)->eventPostNetBeginPlay();
            for (i = 0; i < GLevel->Actors.Num(); i++)
                if (GLevel->Actors(i) && !GLevel->Actors(i)->bScriptInitialized)
                    GLevel->Actors(i)->eventSetInitialState();

            // Attach the actors that name another one, and find a floor for those that want one.
            for (i = 0; i < GLevel->Actors.Num(); i++) {
                AActor *Actor = GLevel->Actors(i);
                if (Actor) {
                    if (Actor->AttachTag != NAME_None) {
                        for (INT j = 0; j < GLevel->Actors.Num(); j++) {
                            if (GLevel->Actors(j)
                                && (GLevel->Actors(j)->Tag == Actor->AttachTag
                                    || GLevel->Actors(j)->GetFName() == Actor->AttachTag)) {
                                Actor->SetBase(GLevel->Actors(j), GMath_UnitZ, 0);
                                break;
                            }
                        }
                    } else if (Actor->bCollideWorld && Actor->bShouldBaseAtStartup
                               && (Actor->Physics == PHYS_None
                                   || Actor->Physics == PHYS_Rotating)) {
                        Actor->FindBase();
                    }
                }
            }
            Info->bStartup = 0;
        } else {
            GLevel->TimeSeconds = GLevel->GetLevelInfo()->TimeSeconds;
        }

        // Put the static actors first, those the network cares about behind them.
        {
            TArray<AActor *> Actors;
            INT i;
            Actors.AddItem(GLevel->Actors(0));
            for (i = 1; i < GLevel->Actors.Num(); i++)
                if (GLevel->Actors(i) && GLevel->Actors(i)->bStatic
                    && !GLevel->Actors(i)->bAlwaysRelevant
                    && !(GLevel->Actors(i)->LightType
                         && (GLevel->Actors(i)->bDynamicLight
                             || GLevel->Actors(i)->LightEffect == LIGHT_EFFECT_22)))
                    Actors.AddItem(GLevel->Actors(i));
            GLevel->iFirstNetRelevantActor = Actors.Num();
            for (i = 1; i < GLevel->Actors.Num(); i++)
                if (GLevel->Actors(i) && GLevel->Actors(i)->bStatic
                    && GLevel->Actors(i)->bAlwaysRelevant
                    && !(GLevel->Actors(i)->LightType
                         && (GLevel->Actors(i)->bDynamicLight
                             || GLevel->Actors(i)->LightEffect == LIGHT_EFFECT_22)))
                    Actors.AddItem(GLevel->Actors(i));
            GLevel->iFirstDynamicActor = Actors.Num();
            for (i = 1; i < GLevel->Actors.Num(); i++) {
                if (GLevel->Actors(i)) {
                    if (GLevel->Actors(i)->LightType
                        && (GLevel->Actors(i)->bDynamicLight
                            || GLevel->Actors(i)->LightEffect == LIGHT_EFFECT_22))
                        Actors.AddItem(GLevel->Actors(i));
                    else if (!GLevel->Actors(i)->bStatic)
                        Actors.AddItem(GLevel->Actors(i));
                }
            }

            GLevel->Actors.Empty(0);
            GLevel->Actors.Add(Actors.Num());
            GLevel->EmptyLists();
            GSortedClass_c92424 = Cast<UClass>(
                UObject::StaticFindObject(UClass::StaticClass(), ANY_PACKAGE, NAME_SBase, NAME_None,
                                          NAME_SBasicGamePlayObject, 0));
            GSortedClass_c9242c = Cast<UClass>(UObject::StaticFindObject(
                UClass::StaticClass(), ANY_PACKAGE, NAME_SBase, NAME_None, NAME_SAlarm, 0));
            for (i = 0; i < Actors.Num(); i++) {
                AActor *Actor = Actors(i);
                GLevel->Actors(i) = Actor;
                if (Actor)
                    GLevel->SortActor(Actor);
            }
        }

        // Note which batches of the level have an opaque material.
        {
            for (INT i = 0; i < GLevel->Model->Sections.Num(); i++) {
                FBspSection &Section = GLevel->Model->Sections(i);
                UMaterial *Material = GLevel->Model->Sections(i).Material;
                Section.Material = Material;
                if (Material) {
                    if (Material->IsEchelonLightFriendly())
                        Section.unk_24 |= 0x80000;
                    else
                        Section.unk_24 &= ~0x80000;
                } else {
                    Section.unk_24 |= 0x80000;
                }
            }
        }

        if (Client) {
            INT i;
            for (i = 0; i < Client->Viewports.Num(); i++) {
                UViewport *Viewport = Client->Viewports(i);
                GIsLoadingGameMap = 1;
                if (GLevel == GEntry)
                    ((UGUIController *)Viewport->GUIController)->eventLoadMenuClasses(0);
                else if (GLevel->GetOuter()->GetFName() == NAME_Lobby)
                    ((UGUIController *)Viewport->GUIController)->eventLoadMenuClasses(1);
            }
            ULevel *PlayLevel = GLevel;
            if (GLevel->NetDriver && GLevel->NetDriver->ServerConnection)
                PlayLevel = GEntry;
            SpawnViewportActors(Client, PlayLevel, URL);
            for (i = 0; i < Client->Viewports.Num(); i++) {
                UViewport *Viewport = Client->Viewports(i);
                Viewport->Input->ResetInput();
                if (Viewport->RenDev)
                    Viewport->RenDev->Flush(Viewport);
            }
            if (Audio) {
                Audio->SetMap(URL.Map);
                Audio->SetViewport(Audio->GetViewport());
                Audio->PlayMusic(GLevel->GetLevelInfo()->Song, 0);
            }
        }

        GLevel->SetLevelSetting(Info->DetailMode);
        LastURL = URL;

        if (Result == 1) {
            ULANErrorHandler *Notify = GTravelNotifyObject;
            Notify->eventErrorEventLAN(0);
        } else if (Result == -2) {
            ULANErrorHandler *Notify = GTravelNotifyObject;
            Notify->eventErrorEventLAN(15);
        }

        if (GLevel && GLevel->NetDriver) {
            if (GLevel->NetDriver->ServerConnection)
                GLevel->NetDriver->ConnectionTimeout = 5;
            else if (appStricmp(GLevel->GetOuter()->GetName(), L"Lobby") == 0)
                GLevel->NetDriver->ConnectionTimeout = 10;
            else
                GLevel->NetDriver->ConnectionTimeout = 15;
        }
        if (Audio)
            Audio->Mute();
        unk_94 = 0;
        GTravelStartTime = 0.0;
        if (Client && Client->Viewports.Num())
            Cast<UGUIController>(Client->Viewports(0)->GUIController)->bCanHandleRJ45Events = 1;
        return GLevel;
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_LoadMap(UGameEngine *Engine, const FURL &URL, FTravelInfo *Info, FString &Error)
{
    Engine->UGameEngine::LoadMap(URL, 0, Info, Error, 0);
}
