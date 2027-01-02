// engine_init.cpp -- UEngine::Init: the names of the script events, the memory and the objects that
// every engine has
#include "engine.h"
#include "editor_globals.h"
#include "engine_init_views.h"
#include "event_names.h"
#include "global_temp_objects.h"
#include "url.h"
#include "../core/compiled_out_check.h"
#include "../core/mem_cache.h"
#include "../core/memory_allocator.h"
#include "../level/level_actors.h"
#include "../level/primitive.h"
#include "../math/core_math.h"
#include "../object/object_iterator.h"

// UObject::GetName: the name as text. Retail expands it here.
inline const TCHAR *UObject::GetName() const
{
    return *Name;
}

// UGlobalTempObjects::UGlobalTempObjects: the same body as in global_temp_objects.cpp; retail
// expands it here.
inline UGlobalTempObjects::UGlobalTempObjects()
{
    AddToRoot();
}

// UEngine::Init
//
// Makes the event names, sets up the memory stack and the cache, and makes the objects that the
// engine keeps for good. Slot 25 of the table; UGameEngine::Init calls it first.
void UEngine::Init()
{
    GEngine = this;
    ENGINE_AIHearSound = FName(L"AIHearSound", FNAME_Intrinsic);
    ENGINE_AISetPlayerAsEnemy = FName(L"AISetPlayerAsEnemy", FNAME_Intrinsic);
    ENGINE_Accept = FName(L"Accept", FNAME_Intrinsic);
    ENGINE_ActorEntered = FName(L"ActorEntered", FNAME_Intrinsic);
    ENGINE_ActorEnteredVolume = FName(L"ActorEnteredVolume", FNAME_Intrinsic);
    ENGINE_ActorGotoState = FName(L"ActorGotoState", FNAME_Intrinsic);
    ENGINE_ActorIsInState = FName(L"ActorIsInState", FNAME_Intrinsic);
    ENGINE_ActorLeaving = FName(L"ActorLeaving", FNAME_Intrinsic);
    ENGINE_ActorLeavingVolume = FName(L"ActorLeavingVolume", FNAME_Intrinsic);
    ENGINE_AddInteraction = FName(L"AddInteraction", FNAME_Intrinsic);
    ENGINE_AdjustPawnPosition = FName(L"AdjustPawnPosition", FNAME_Intrinsic);
    ENGINE_AdjustTarget = FName(L"AdjustTarget", FNAME_Intrinsic);
    ENGINE_AnimEnd = FName(L"AnimEnd", FNAME_Intrinsic);
    ENGINE_Attach = FName(L"Attach", FNAME_Intrinsic);
    ENGINE_AttachedMoved = FName(L"AttachedMoved", FNAME_Intrinsic);
    ENGINE_BaseChange = FName(L"BaseChange", FNAME_Intrinsic);
    ENGINE_BeginEvent = FName(L"BeginEvent", FNAME_Intrinsic);
    ENGINE_BeginPlay = FName(L"BeginPlay", FNAME_Intrinsic);
    ENGINE_Bump = FName(L"Bump", FNAME_Intrinsic);
    ENGINE_CallEndEvent = FName(L"CallEndEvent", FNAME_Intrinsic);
    ENGINE_CanAddInteract = FName(L"CanAddInteract", FNAME_Intrinsic);
    ENGINE_CanInteract = FName(L"CanInteract", FNAME_Intrinsic);
    ENGINE_CanLoadGame = FName(L"CanLoadGame", FNAME_Intrinsic);
    ENGINE_CanPerformCloseInteraction = FName(L"CanPerformCloseInteraction", FNAME_Intrinsic);
    ENGINE_CanSaveGame = FName(L"CanSaveGame", FNAME_Intrinsic);
    ENGINE_CanUseOpenDoorType = FName(L"CanUseOpenDoorType", FNAME_Intrinsic);
    ENGINE_ClientTravel = FName(L"ClientTravel", FNAME_Intrinsic);
    ENGINE_CollidedBy = FName(L"CollidedBy", FNAME_Intrinsic);
    ENGINE_ConvertKeyToLocalization = FName(L"ConvertKeyToLocalization", FNAME_Intrinsic);
    ENGINE_Destroyed = FName(L"Destroyed", FNAME_Intrinsic);
    ENGINE_Detach = FName(L"Detach", FNAME_Intrinsic);
    ENGINE_EncroachedBy = FName(L"EncroachedBy", FNAME_Intrinsic);
    ENGINE_EncroachingOn = FName(L"EncroachingOn", FNAME_Intrinsic);
    ENGINE_EndCrouch = FName(L"EndCrouch", FNAME_Intrinsic);
    ENGINE_EndEvent = FName(L"EndEvent", FNAME_Intrinsic);
    ENGINE_EndMissionCoop = FName(L"EndMissionCoop", FNAME_Intrinsic);
    ENGINE_EndedRotation = FName(L"EndedRotation", FNAME_Intrinsic);
    ENGINE_EnemyNotVisible = FName(L"EnemyNotVisible", FNAME_Intrinsic);
    ENGINE_EnterViewSharing = FName(L"EnterViewSharing", FNAME_Intrinsic);
    ENGINE_ExitViewSharing = FName(L"ExitViewSharing", FNAME_Intrinsic);
    ENGINE_FailedCoopTimedInteraction = FName(L"FailedCoopTimedInteraction", FNAME_Intrinsic);
    ENGINE_Falling = FName(L"Falling", FNAME_Intrinsic);
    ENGINE_FellOutOfWorld = FName(L"FellOutOfWorld", FNAME_Intrinsic);
    ENGINE_Force2DIK = FName(L"Force2DIK", FNAME_Intrinsic);
    ENGINE_GainedChild = FName(L"GainedChild", FNAME_Intrinsic);
    ENGINE_GameFlowSetPause = FName(L"GameFlowSetPause", FNAME_Intrinsic);
    ENGINE_GetBasePos = FName(L"GetBasePos", FNAME_Intrinsic);
    ENGINE_GetDescription = FName(L"GetDescription", FNAME_Intrinsic);
    ENGINE_GetGameVariableValueStrings = FName(L"GetGameVariableValueStrings", FNAME_Intrinsic);
    ENGINE_GetHealthPCT = FName(L"GetHealthPCT", FNAME_Intrinsic);
    ENGINE_GetLevelVariableValueStrings = FName(L"GetLevelVariableValueStrings", FNAME_Intrinsic);
    ENGINE_GetNext = FName(L"GetNext", FNAME_Intrinsic);
    ENGINE_GetTargetPosition = FName(L"GetTargetPosition", FNAME_Intrinsic);
    ENGINE_GetTurnSpeed = FName(L"GetTurnSpeed", FNAME_Intrinsic);
    ENGINE_GotoStateSafe = FName(L"GotoStateSafe", FNAME_Intrinsic);
    ENGINE_HearNoise = FName(L"HearNoise", FNAME_Intrinsic);
    ENGINE_HitFakeBackDrop = FName(L"HitFakeBackDrop", FNAME_Intrinsic);
    ENGINE_HitWall = FName(L"HitWall", FNAME_Intrinsic);
    ENGINE_InitInputSystem = FName(L"InitInputSystem", FNAME_Intrinsic);
    ENGINE_InitInteract = FName(L"InitInteract", FNAME_Intrinsic);
    ENGINE_Initialized = FName(L"Initialized", FNAME_Intrinsic);
    ENGINE_IsAvailable = FName(L"IsAvailable", FNAME_Intrinsic);
    ENGINE_IsGamePaused = FName(L"IsGamePaused", FNAME_Intrinsic);
    ENGINE_KeyEvent = FName(L"KeyEvent", FNAME_Intrinsic);
    ENGINE_KeyFrameReached = FName(L"KeyFrameReached", FNAME_Intrinsic);
    ENGINE_Landed = FName(L"Landed", FNAME_Intrinsic);
    ENGINE_LockOwner = FName(L"LockOwner", FNAME_Intrinsic);
    ENGINE_Login = FName(L"Login", FNAME_Intrinsic);
    ENGINE_LongFall = FName(L"LongFall", FNAME_Intrinsic);
    ENGINE_LostChild = FName(L"LostChild", FNAME_Intrinsic);
    ENGINE_MayFall = FName(L"MayFall", FNAME_Intrinsic);
    ENGINE_MayReload = FName(L"MayReload", FNAME_Intrinsic);
    ENGINE_MoveToDestinationFailed = FName(L"MoveToDestinationFailed", FNAME_Intrinsic);
    ENGINE_MoveToDestinationSucceeded = FName(L"MoveToDestinationSucceeded", FNAME_Intrinsic);
    ENGINE_NoMoreFloor = FName(L"NoMoreFloor", FNAME_Intrinsic);
    ENGINE_NotifyBump = FName(L"NotifyBump", FNAME_Intrinsic);
    ENGINE_NotifyFiring = FName(L"NotifyFiring", FNAME_Intrinsic);
    ENGINE_NotifyHitMover = FName(L"NotifyHitMover", FNAME_Intrinsic);
    ENGINE_NotifyHitWall = FName(L"NotifyHitWall", FNAME_Intrinsic);
    ENGINE_NotifyLanded = FName(L"NotifyLanded", FNAME_Intrinsic);
    ENGINE_NotifyOutOfAmmo = FName(L"NotifyOutOfAmmo", FNAME_Intrinsic);
    ENGINE_NotifyPhysicsVolumeChange = FName(L"NotifyPhysicsVolumeChange", FNAME_Intrinsic);
    ENGINE_NotifyReloading = FName(L"NotifyReloading", FNAME_Intrinsic);
    ENGINE_NotifyTouchWall = FName(L"NotifyTouchWall", FNAME_Intrinsic);
    ENGINE_PauseGame = FName(L"PauseGame", FNAME_Intrinsic);
    ENGINE_PawnEnteredVolume = FName(L"PawnEnteredVolume", FNAME_Intrinsic);
    ENGINE_PawnLeavingVolume = FName(L"PawnLeavingVolume", FNAME_Intrinsic);
    ENGINE_PhysicsVolumeChange = FName(L"PhysicsVolumeChange", FNAME_Intrinsic);
    ENGINE_PlayOneShot = FName(L"PlayOneShot", FNAME_Intrinsic);
    ENGINE_PlayWeatherAmbiance = FName(L"PlayWeatherAmbiance", FNAME_Intrinsic);
    ENGINE_PlayerCalcView = FName(L"PlayerCalcView", FNAME_Intrinsic);
    ENGINE_PlayerGiven = FName(L"PlayerGiven", FNAME_Intrinsic);
    ENGINE_PlayerInput = FName(L"PlayerInput", FNAME_Intrinsic);
    ENGINE_PlayerTick = FName(L"PlayerTick", FNAME_Intrinsic);
    ENGINE_PostBeginPlay = FName(L"PostBeginPlay", FNAME_Intrinsic);
    ENGINE_PostRender = FName(L"PostRender", FNAME_Intrinsic);
    ENGINE_PreBeginPlay = FName(L"PreBeginPlay", FNAME_Intrinsic);
    ENGINE_Process_KeyEvent = FName(L"Process_KeyEvent", FNAME_Intrinsic);
    ENGINE_Process_KeyType = FName(L"Process_KeyType", FNAME_Intrinsic);
    ENGINE_Process_Message = FName(L"Process_Message", FNAME_Intrinsic);
    ENGINE_Process_PostRender = FName(L"Process_PostRender", FNAME_Intrinsic);
    ENGINE_Process_PreRender = FName(L"Process_PreRender", FNAME_Intrinsic);
    ENGINE_Process_Tick = FName(L"Process_Tick", FNAME_Intrinsic);
    ENGINE_RemoveInteraction = FName(L"RemoveInteraction", FNAME_Intrinsic);
    ENGINE_Reset = FName(L"Reset", FNAME_Intrinsic);
    ENGINE_RumbleShake = FName(L"RumbleShake", FNAME_Intrinsic);
    ENGINE_RumbleVibrate = FName(L"RumbleVibrate", FNAME_Intrinsic);
    ENGINE_SeePlayer = FName(L"SeePlayer", FNAME_Intrinsic);
    ENGINE_SetDefaults = FName(L"SetDefaults", FNAME_Intrinsic);
    ENGINE_SetDistanceFog = FName(L"SetDistanceFog", FNAME_Intrinsic);
    ENGINE_SetFocusTo = FName(L"SetFocusTo", FNAME_Intrinsic);
    ENGINE_SetHandIK = FName(L"SetHandIK", FNAME_Intrinsic);
    ENGINE_SetHumanIK = FName(L"SetHumanIK", FNAME_Intrinsic);
    ENGINE_SetInitialState = FName(L"SetInitialState", FNAME_Intrinsic);
    ENGINE_SetPause = FName(L"SetPause", FNAME_Intrinsic);
    ENGINE_Setup = FName(L"Setup", FNAME_Intrinsic);
    ENGINE_SpecialCost = FName(L"SpecialCost", FNAME_Intrinsic);
    ENGINE_StartCrouch = FName(L"StartCrouch", FNAME_Intrinsic);
    ENGINE_StepDampingChanged = FName(L"StepDampingChanged", FNAME_Intrinsic);
    ENGINE_StepDampingFadeOut = FName(L"StepDampingFadeOut", FNAME_Intrinsic);
    ENGINE_SuggestMovePreparation = FName(L"SuggestMovePreparation", FNAME_Intrinsic);
    ENGINE_TakeDamage = FName(L"TakeDamage", FNAME_Intrinsic);
    ENGINE_Tick = FName(L"Tick", FNAME_Intrinsic);
    ENGINE_Timer = FName(L"Timer", FNAME_Intrinsic);
    ENGINE_Touch = FName(L"Touch", FNAME_Intrinsic);
    ENGINE_Trigger = FName(L"Trigger", FNAME_Intrinsic);
    ENGINE_TriggerEvent = FName(L"TriggerEvent", FNAME_Intrinsic);
    ENGINE_UnTouch = FName(L"UnTouch", FNAME_Intrinsic);
    ENGINE_UnTrigger = FName(L"UnTrigger", FNAME_Intrinsic);
    ENGINE_Update = FName(L"Update", FNAME_Intrinsic);
    ENGINE_VisibilityTableLookup = FName(L"VisibilityTableLookup", FNAME_Intrinsic);
    ENGINE_WorldSpaceOverlays = FName(L"WorldSpaceOverlays", FNAME_Intrinsic);
    ENGINE_ZoneChange = FName(L"ZoneChange", FNAME_Intrinsic);
    FURL::StaticInit();
    InitFilterTables();
    ((FEngineMemory &)GEngineMem).Initialize(65536);
    VirtualSlot55();

    GCacheAddress = &GCache;
    GCache.Init(Clamp(GIsClient ? CacheSizeMegs : 1, 1, 1024) << 20, 4096, 0, 0);
    Cylinder = new(GetTransientPackage()) UPrimitive;
    Stats = (INT)new(L"FStats") FEngineStats;
    AddToRoot();
    GGlobalTempObjects = new(GetTransientPackage()) UGlobalTempObjects;

    // Load the classes that have no file behind them yet.
    if (!GUnk_11232798) {
        check(GObjObjects.Num());
        for (TObjectIterator<UClass> It; It; ++It)
            if (!It->GetLinker())
                LoadObject<UClass>(It->GetOuter(), It->GetName(), 0, 0x2002, 0);
    }
    if (!GPCGameOptions)
        GPCGameOptions = new(GetTransientPackage()) UEPCGameOptions;
}
