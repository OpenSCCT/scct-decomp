// gameplay_object_methods.cpp -- AEGameplayObject: light, damage, power, sounds and patterns of an object
#include "../../actor/controllers.h"
#include "../../actor/pawns.h"
#include "../../actor/volumes.h"
#include "../../engine/check_sum.h"
#include "../../engine/game_info_class.h"
#include "../../engine/engine.h"
#include "../../level/level.h"
#include "../../object/class.h"
#include "../../materials/material.h"
#include "../../softbody/soft_body_actor.h"
#include "../../sound/audio_subsystem.h"
#include "gameplay_object.h"
#include "../../level/primitive.h"
#include "../ai/ai_manager.h"
#include "../mission/echelon_level_info.h"
#include "../interactions/interact_object.h"
#include "../mission/hollywood_manager.h"
#include "../pawn/echelon_pawn.h"
#include "../player/echelon_player_controller.h"
#include "../../script/script_frame.h"
#include "../../sound/noise.h"
#include "gameplay_coll.h"
#include "gameplay_object_light.h"
#include "inventory_item.h"
#include "power_box.h"
#include "secondary_ammo.h"

// AEGameplayObject::PostLoad: what an object that the player can throw or pick up must not do.
// The C++ block of the script class declares it.
void AEGameplayObject::PostLoad()
{
    AActor::PostLoad();
    if (bPickable && bThrowable) {
        ColFlagPlayer = 0;
        bUseSimpleCol = 1;
    }
}

// AEGameplayObject::GetPerPixelLightList: the lights that light the object per pixel, or 0 when it has none.
// The C++ block of the script class declares it.
ALight **AEGameplayObject::GetPerPixelLightList(bool bForceGetList)
{
    if (!bForceGetList) {
        for (INT i = 0; i < 4; i++)
            if (PerPixelLightsList[i])
                return PerPixelLightsList;
        return 0;
    }
    return PerPixelLightsList;
}

// AEGameplayObject::PostEditChange. The C++ block of the script class declares it.
void AEGameplayObject::PostEditChange()
{
    AActor::PostEditChange();
    if (Physics == PHYS_Havok)
        bUsePhysic = 1;
    RefreshAllParts();
}

// AEGameplayObject::PostEditMove. The C++ block of the script class declares it.
void AEGameplayObject::PostEditMove()
{
    AActor::PostEditMove();
    RefreshAllParts();
}

// AEGameplayObject::HasPower: whether the object has power; its power box decides when it has one.
// The C++ block of the script class declares it.
UBOOL AEGameplayObject::HasPower()
{
    return !PowerBox || PowerBox->HasPower();
}

// AEGameplayObject::GetPointLuminosity: how much light falls on a place.
// The C++ block of the script class declares it.
FLOAT AEGameplayObject::GetPointLuminosity(FVector &Point)
{
    return XLevel->GetPointLuminosity(Point, RelevantLights, RelevantAmbientColor, this);
}

// AEGameplayObject::GetActorLuminosity: how much light falls on the object.
// The C++ block of the script class declares it.
FLOAT AEGameplayObject::GetActorLuminosity(UBOOL bCalculateAllPointsNow)
{
    return XLevel->GetPointLuminosity(Location, RelevantLights, RelevantAmbientColor, this);
}

// AEGameplayObject::GetOpeningFactor: 1 while the object is whole and 0 when it is destroyed.
// The C++ block of the script class declares it.
FLOAT AEGameplayObject::GetOpeningFactor(UBOOL DontCheckOther)
{
    return HitPoints <= 0.0f ? 0.0f : 1.0f;
}

// AEGameplayObject::ShouldBeTraceBy: a character does not hit what it carries.
// The C++ block of the script class declares it.
UPrimitive *AEGameplayObject::ShouldBeTraceBy(AActor *SourceActor, DWORD TraceFlags, UBOOL &bProjHit)
{
    if (SourceActor && SourceActor->bIsNPCPawn && Base == SourceActor)
        return 0;
    return AActor::ShouldBeTraceBy(SourceActor, TraceFlags, bProjHit);
}

// AEGameplayObject::GenerateAINoise: the sound that characters hear when the object hits a surface, louder on hard ones.
// The C++ block of the script class declares it.
void AEGameplayObject::GenerateAINoise(USound *Snd, ESurfaceType Surf)
{
    FVector Direction = GDefaultVector;
    switch (Surf) {
    case SURFACE_Carpet:
    case SURFACE_RoofCanevas:
    case SURFACE_SnowPowder:
    case SURFACE_Grass:
    case SURFACE_Snow:
    case SURFACE_MediumWater:
        if (!IsA(AESecondaryAmmo::StaticClass())) {
            UAudioSubsystem *Audio = XLevel->Engine->Audio;
            if (Audio)
                Audio->Add_dBInfo_ToSound(this, BounceNoiseAttenuation * 10.0f, Snd, 0);
            MakeNoise(GetNoiseRadius(BounceNoiseAttenuation * 10.0f), AI_HEAR_OBJECT, Location,
                      (AActor *)Instigator, Direction, 0, 1);
        }
        break;
    case SURFACE_Human:
        break;
    case SURFACE_Generic:
    case SURFACE_ConcreteHard:
    case SURFACE_ConcreteDirt:
    case SURFACE_WoodHard:
    case SURFACE_WoodBoomy:
    case SURFACE_RoofTile:
    case SURFACE_Scaffolding:
    case SURFACE_WaterPuddle:
    case SURFACE_MetalHard:
    case SURFACE_MetalReverb:
    case SURFACE_MetalSheet:
    case SURFACE_BreakingGlass:
    case SURFACE_Gravel:
    case SURFACE_Sand:
    case SURFACE_FenceMetal:
    case SURFACE_FenceVine:
    case SURFACE_Mud:
    case SURFACE_PlasticSheet:
    case SURFACE_BubbleWrap:
    case SURFACE_None:
    case SURFACE_Plastic:
    case SURFACE_SandBag:
    case SURFACE_Plant:
        if (IsA(AESecondaryAmmo::StaticClass())) {
            UAudioSubsystem *Audio = XLevel->Engine->Audio;
            if (Audio)
                Audio->Add_dBInfo_ToSound(this, BounceNoiseAttenuation * 20.0f, Snd, 0);
            MakeNoise(GetNoiseRadius(BounceNoiseAttenuation * 20.0f), AI_HEAR_OBJECT, Location,
                      (AActor *)Instigator, Direction, 0, 1);
        } else {
            UAudioSubsystem *Audio = XLevel->Engine->Audio;
            if (Audio)
                Audio->Add_dBInfo_ToSound(this, BounceNoiseAttenuation * 60.0f, Snd, 0);
            MakeNoise(GetNoiseRadius(BounceNoiseAttenuation * 60.0f), AI_HEAR_OBJECT, Location,
                      (AActor *)Instigator, Direction, 0, 1);
        }
        break;
    }
}

// AEGameplayObject::CreateColl: spawns the helper actor that gives a part of an object its collision.
// The C++ block of the script class declares it.
AEGameplayColl *AEGameplayObject::CreateColl(UStaticMesh *mesh, AActor *owner, const FName &bone)
{
    if (!mesh)
        return 0;
    ULevel *Level = owner->XLevel;
    AEGameplayColl *Coll = (AEGameplayColl *)Level->SpawnActor(AEGameplayColl::StaticClass(), NAME_None,
                                                               GDefaultVector, FRotator(0, 0, 0));
    Coll->SetOwner(owner);
    Coll->SetStaticMesh(0);
    Coll->SetCollisionPrim(mesh);
    Coll->SetCollisionSize(1.0f, 1.0f, 0);
    Coll->ColFlagProj = 4;
    Coll->ColFlagEEV = 4;
    Coll->bDestroyStickyCam = owner->bDestroyStickyCam;
    owner->AttachToBone(Coll, bone);
    return Coll;
}

// AEGameplayObject::SetPower: tells the scripts of the object that its power goes on or off.
// The C++ block of the script class declares it.
void AEGameplayObject::SetPower(UBOOL bOn, APawn *pawnInstigator)
{
    eventSetPower(bOn);
}

// AEGameplayObject::isStaticEmissive: what a vision mode shows of the object without its state.
// The C++ block of the script class declares it.
BYTE AEGameplayObject::isStaticEmissive()
{
    if (!HasPower())
        return 0;
    DWORD Flags = 0;
    if (ExplosionComponent)
        Flags = 2;
    if (bIgnoreOCP || bEEVActive) {
        if (bElectricObject)
            Flags |= 4;
        switch (eEEVAction) {
        case eEEVActions_Scan:
            Flags |= 1;
            break;
        case eEEVActions_RemoteAccess:
            Flags |= 8;
        case eEEVActions_DistanceHack:
            if (eHackingLevel)
                Flags |= 16;
            break;
        case eEEVActions_LaserDesignation:
            Flags |= 32;
            break;
        }
    }
    return Flags;
}

// AEGameplayObject::getEEVFlags: what the electronically enhanced vision shows of the object.
// The C++ block of the script class declares it.
BYTE AEGameplayObject::getEEVFlags()
{
    if (!HasPower() || !bEEVActive)
        return 0;
    DWORD Flags = 0;
    if (ExplosionComponent)
        Flags = 2;
    if (eventIsOCPActive(0))
        Flags |= 4;
    switch (eEEVAction) {
    case eEEVActions_Scan:
        Flags |= 1;
        break;
    case eEEVActions_RemoteAccess:
        Flags |= 8;
    case eEEVActions_DistanceHack:
        if (eHackingLevel)
            Flags |= 16;
        break;
    case eEEVActions_LaserDesignation:
        Flags |= 32;
        break;
    }
    return Flags;
}

// AEGameplayObject::SendMessage: tells the object that this one stands on or belongs to what happened.
// The C++ block of the script class declares it.
void AEGameplayObject::SendMessage(const eGOMsgEvent &event, AEGameplayObject *sender)
{
    AActor *Receiver = Owner;
    if (!Receiver)
        Receiver = Base;
    if (!sender)
        sender = this;
    if (Receiver && Receiver != this && Receiver->bIsGamePlayObject)
        ((AEGameplayObject *)Receiver)->eventReceiveMessage(sender, event);
}

// AEGameplayObject::execSendMessage: script native. Sends an event to the object that holds this
// one.
void AEGameplayObject::execSendMessage(FFrame &Stack, void *const Result)
{
    P_GET_BYTE(Event);
    P_GET_OBJECT(AEGameplayObject, Sender);
    P_FINISH;

    SendMessage((eGOMsgEvent)Event, Sender);
}

// AEGameplayObject::GetVisualLocation: the middle of the object's box, or its place when it has no shape.
// The C++ block of the script class declares it.
FVector AEGameplayObject::GetVisualLocation()
{
    FVector Center;
    UPrimitive *Primitive = GetPrimitive();
    if (Primitive) {
        FBox Box;
        Box = Primitive->GetCollisionBoundingBox(this);
        Center = Box.GetCenter();
    } else {
        Center = Location;
    }
    return Center;
}

// AEGameplayObject::HavokListenerDeactivation: tells the scripts that the object has come to rest.
// The C++ block of the script class declares it.
void AEGameplayObject::HavokListenerDeactivation()
{
    AActor::HavokListenerDeactivation();
    eventStoppedMoving();
}

// AEGameplayObject::SelectLinked: also selects the actor that the object stands on.
// The C++ block of the script class declares it.
void AEGameplayObject::SelectLinked(TArray<AActor *> &LinkedActors)
{
    AActor::SelectLinked(LinkedActors);
    if (Base)
        LinkedActors.AddUniqueItem(Base);
}

// AEGameplayObject::SetActorLightInformation: keeps the lights and the ambient colour that light the object.
// The C++ block of the script class declares it.
void AEGameplayObject::SetActorLightInformation(TArray<AActor *> &ActorLights, FColor &AmbientColor)
{
    RelevantAmbientColor = AmbientColor;
    RelevantLights.ArrayNum = 0;
    for (INT i = 0; i < ActorLights.Num(); i++)
        RelevantLights.AddItem(ActorLights(i));
}

// AEGameplayObject::EEVed: a player used the electronically enhanced vision on the object.
// The C++ block of the script class declares it.
void AEGameplayObject::EEVed(const eEEVActions &action, APlayerController *epc)
{
    AEchelonLevelInfo *Info = (AEchelonLevelInfo *)epc->Level;
    switch (action) {
    case eEEVActions_Scan:
        SendPattern(GOEV_EEVScan, epc->Pawn);
        break;
    case eEEVActions_DistanceHack:
        Info->GetHackingInstance((AEPlayerController *)epc, this, 1);
        break;
    case eEEVActions_LaserDesignation:
        SendPattern(GOEV_EEVLaserDesignation, epc->Pawn);
        eEEVAction = eEEVActions_None;
        break;
    }
}

// AEGameplayObject::PostBeginPlay: gives the object its first state and reports it to the managers of the level.
// The C++ block of the script class declares it.
void AEGameplayObject::PostBeginPlay()
{
    AActor::PostBeginPlay();
    InitialHitPoints = HitPoints;
    if (bDynamicAvoidance)
        Level->NavObstacles.AddItem(this);
    bIsProjectile |= bThrowable;
    if (Physics == PHYS_Havok)
        bUsePhysic = 1;
    RefreshAllParts();
    AEAIManager *Manager = ((AEchelonLevelInfo *)Level)->LevelAIManager;
    if (Manager && Manager->HollywoodManager &&
        (bAddToHollywoodManager ||
         (bDamageable && bUseCollision && !bHidden && !IsA(AEInventoryItem::StaticClass()) &&
          !IsA(AEGameplayObjectLight::StaticClass()))))
        ((AEchelonLevelInfo *)Level)->LevelAIManager->HollywoodManager->SubscribeProp(this);
    SEC_GO_PBP();
}

// AEGameplayObject::Hacked: a player's hack of the object went wrong or right. A failed one hurts the player or
// starts the alarm of the zone. The C++ block of the script class declares it.
void AEGameplayObject::Hacked(const eGOMsgEvent &event, AEPlayerController *hacker)
{
    switch (event) {
    case GOEV_HackFailed:
        if (Level->bMultiplayerMap) {
            INT Damage = hacker->EPawn->Health > 100 ? 100 : Max(0, hacker->EPawn->Health - 1);
            hacker->EPawn->eventTakeDamage(Damage, hacker->EPawn, hacker->EPawn->Location, FVector(1, 0, 0),
                                           FVector(0, 0, 0), 2, 0);
        }
        if (AIZone) {
            Interaction->SetInteractLocation(hacker->EPawn);
            FVector AlarmLocation(hacker->EPawn->m_locationEnd.X, hacker->EPawn->m_locationEnd.Y, Location.Z);
            AIZone->StartAlarm(0, 0, AlarmLocation, 0, (AActor *)hacker->EPawn);
        }
        break;
    case GOEV_HackSuccess:
        eHackingLevel = HDIFF_None;
        if (!bNoReactionToDeviceBeingHacked)
            AddChangedActor(AI_CHANGED_DEVICE_HACKED);
        break;
    }
    SendPattern(event, hacker->EPawn);
}

// AEGameplayObject::EEVAborted: the player looked away. An interaction that this player began ends with it.
// The C++ block of the script class declares it.
void AEGameplayObject::EEVAborted(APlayerController *epc)
{
    SendPattern(GOEV_EEVInterrupted, epc->Pawn);
    if (epc->Interaction && ((AEPlayerController *)epc)->HighResHacking &&
        ((AEPlayerController *)epc)->HighResHacking == epc->Interaction->Owner)
        epc->Interaction->PostInteract(epc);
}

// AEGameplayObject::SetMalfunctionning: makes the object break down for a while, or work again.
// The C++ block of the script class declares it.
void AEGameplayObject::SetMalfunctionning(UBOOL bOn)
{
    bEEVActive = !bOn;
    if (bOn) {
        bIgnoreStasis = 1;
        SendPattern(GOEV_Malfunction);
        FVector Direction(0, 0, 0);
        UAudioSubsystem *Audio = XLevel->Engine->Audio;
        if (Audio) {
            MakeNoise(GetNoiseRadius(Audio->GetdBValueFromIntensity(MalfunctionMaskingIntensity)),
                      AI_HEAR_DISFUNCTION, Location, this, Direction, 0, 1);
            if (!DontStopAmbientWhenMalfunc)
                XLevel->Engine->Audio->VirtualSlot37(this, 0, 1, 0.25f, 0);
        }
        if (!DontStopAmbientWhenMalfunc) {
            PlayActorSound(AmbientStopSound, 0, 0.0f, 0, 0.0f, 0.0f);
            BackupAmbient = AmbientPlaySound;
            AmbientPlaySound = 0;
            bOff = 0;
        }
        if (PlayMalfuncSounds.Num() && StopMalfuncSounds.Num())
            IsMasking = 1;
        if (!Level->bMultiplayerMap && Owner && IsA(AEGameplayObjectLight::StaticClass())) {
            TArray<AActor *> LinkedActors;
            LinkedChangedActor(LinkedActors, 1);
            if (LinkedActors.Num() > 1)
                AddChangedActor(AI_CHANGED_MALFUNCTIONING);
            else
                AddChangedActor(AI_CHANGED_LIGHT_SWITCHED);
        } else {
            AddChangedActor(AI_CHANGED_MALFUNCTIONING);
        }
    } else {
        bIgnoreStasis = 0;
        if (!DontStopAmbientWhenMalfunc) {
            AmbientPlaySound = BackupAmbient;
            IsMasking = 0;
            bInAmbientRange = 0;
        }
        for (INT i = 0; i < StopMalfuncSounds.Num(); i++)
            PlayActorSound(StopMalfuncSounds(i), 0, 0.0f, 0, 0.0f, 0.0f);
        if (ChangeType == AI_CHANGED_MALFUNCTIONING) {
            ((AEchelonLevelInfo *)Level)->RemoveFromAllUsersAcknowledgeList(this);
            RemoveChangedActor(0);
        }
    }
}

// AEGameplayObject::IsMainCharacter: whether a character is one that a player controls.
// The C++ block of the script class declares it.
UBOOL AEGameplayObject::IsMainCharacter(AEPawn *pawn)
{
    for (INT i = 0; i < Level->Game->pPlayerList.Num(); i++)
        if (pawn == (AEPawn *)Level->Game->pPlayerList(i)->Pawn)
            return 1;
    return 0;
}

// AEGameplayObject::getClosestPlayer: the player whose character stands nearest to a place.
// The C++ block of the script class declares it.
AEPlayerController *AEGameplayObject::getClosestPlayer(const FVector &location)
{
    APlayerController *Closest = 0;
    FLOAT ClosestDistance = 0;
    for (INT i = 0; i < Level->Game->pPlayerList.Num(); i++) {
        if (!Closest) {
            Closest = Level->Game->pPlayerList(i);
            ClosestDistance = (location - Closest->Pawn->Location).Size();
        } else {
            FLOAT Distance = (location - Closest->Pawn->Location).Size();
            if (ClosestDistance > Distance) {
                ClosestDistance = Distance;
                Closest = Level->Game->pPlayerList(i);
            }
        }
    }
    return (AEPlayerController *)Closest;
}

// AEGameplayObject::SendPattern: starts the patterns that wait for what happened to the object.
// The C++ block of the script class declares it.
void AEGameplayObject::SendPattern(const eGOMsgEvent &event, APawn *instigator)
{
    for (INT i = 0; i < PatternEvents.Num();) {
        FstPatternEvent &Pattern = PatternEvents(i);
        if (Pattern.EventType == event) {
            switch (Pattern.InstigatorType) {
            case ITYPE_Pawn:
                if (!instigator)
                    return;
                break;
            case ITYPE_NPC:
                if (!instigator || !instigator->bIsNPCPawn)
                    return;
                break;
            case ITYPE_Player:
                if (!instigator || !instigator->bIsPlayerPawn)
                    return;
                break;
            }
            AEchelonLevelInfo *Info = (AEchelonLevelInfo *)Level;
            Info->sendPatternEvent(Pattern.PatternID, Pattern.PatternLabel, instigator ? instigator->Controller : 0);
            if (Pattern.SendJustOnce) {
                PatternEvents.Remove(i);
            } else {
                i++;
            }
        } else {
            i++;
        }
    }
}

// AEGameplayObject::GetSurfaceInfo: the surface behind a hit, one metre along its normal and back.
// The C++ block of the script class declares it.
ESurfaceType AEGameplayObject::GetSurfaceInfo(FVector HitNormal)
{
    FCheckResult Hit(1.0f);
    XLevel->SingleLineCheck(Hit, this, Location - HitNormal * 100.0f, Location + HitNormal * 100.0f, 0x20080,
                            FVector(0, 0, 0));
    if (Hit.Material && Hit.Primitive)
        return (ESurfaceType)Hit.Material->SurfaceType;
    if (Hit.Actor && (Hit.Actor->bIsVolume || Hit.Actor->bIsCollisionMesh))
        return (ESurfaceType)Hit.Actor->SurfaceType;
    return (ESurfaceType)0;
}

// AEGameplayObject::NotifyBump: overrides the virtual function in slot 64. A thing that falls hurts pawns and
// objects by its speed and its mass. A pawn that runs into a thing on a soft body moves the soft body.
void AEGameplayObject::NotifyBump(AActor *Other, INT Pill)
{
    if (Base && Base->bIsSoftBody && Other->bIsPawn)
        ((AESoftBodyActor *)Base)->VirtualSlot167(this, Other->Velocity / Mass
            + (Location - Other->Location).SafeNormal() * 100.0f);
    if (Physics != PHYS_Falling)
        return AActor::NotifyBump(Other, Pill);
    if (Velocity.Size() < 20.0f)
        return;
    APawn *Thrower = 0;
    if (Owner && Owner->bIsPawn)
        Thrower = (APawn *)Owner;
    else if (Owner && Owner->IsA(AController::StaticClass()))
        Thrower = ((AController *)Owner)->Pawn;
    if (Other->bIsPawn && bIsProjectile) {
        if (Mass >= 40.0f)
            Other->eventTakeDamage(10, Thrower, Location, Velocity, Velocity, 5, Pill);
        if (bIsProjectile)
            bNoCollidePawn = 1;
    } else if (Other->bIsGamePlayObject && Mass >= 40.0f || Other->bIsSoftBody) {
        FLOAT UsualMass = ((AActor *)&AEGameplayObject::StaticClass()->Defaults(0))->Mass;
        FLOAT Damage = Mass / UsualMass * Min(Velocity.Size(), 100.0f);
        FVector Push = Velocity;
        if (Other->bUsePhysic && Other->HavokData)
            Push /= 10.0f;
        Other->eventTakeDamage(Damage, Thrower, Location, Velocity, Push, 5, Pill);
    }
    AActor::NotifyBump(Other, Pill);
}
