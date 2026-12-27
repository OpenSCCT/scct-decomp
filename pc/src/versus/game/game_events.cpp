// game_events.cpp -- how C++ calls the script events of the game classes
//
// Each function copies its arguments into the parameter block of a script function, looks the
// function up by its name and runs it.
#include "gadgets/gadgets.h"
#include "gadgets/mines.h"
#include "gadgets/weapons.h"
#include "hud/shud.h"
#include "lan/slan_links.h"
#include "mission/sbase_game_info.h"
#include "objects/emitters.h"
#include "objects/game_play_objects.h"
#include "objects/interact_objects.h"
#include "objects/objectives.h"
#include "objects/splaced_actors.h"
#include "pawn/spawns.h"
#include "player/splayer_controller.h"

// ASMineLaser::eventDetectedPawnInLaser
void ASMineLaser::eventDetectedPawnInLaser()
{
    ProcessEvent(FindFunctionChecked(NAME_DetectedPawnInLaser, 0), 0, 0);
}

// ASSmokeEmitter::eventDetectedSPlayerController
void ASSmokeEmitter::eventDetectedSPlayerController(ASPlayerController *Target)
{
    struct FParms {
        ASPlayerController *Target;
    } Parms;
    Parms.Target = Target;
    ProcessEvent(FindFunctionChecked(NAME_DetectedSPlayerController, 0), &Parms, 0);
}

// ASGadStickyCam::eventSpawnCam
void ASGadStickyCam::eventSpawnCam(UClass *CamClass, APawn *P, FVector Loc, FRotator Rot,
    INT NbGasCharge, AActor *HitActor)
{
    struct FParms {
        UClass *CamClass;
        APawn *P;
        FVector Loc;
        FRotator Rot;
        INT NbGasCharge;
        AActor *HitActor;
    } Parms;
    Parms.CamClass = CamClass;
    Parms.P = P;
    Parms.Loc = Loc;
    Parms.Rot = Rot;
    Parms.NbGasCharge = NbGasCharge;
    Parms.HitActor = HitActor;
    ProcessEvent(FindFunctionChecked(NAME_SpawnCam, 0), &Parms, 0);
}

// ASProjMarqueurSpy::eventRemoveActorInList
void ASProjMarqueurSpy::eventRemoveActorInList(ASPAWNDEFENSE *ActorToRemove)
{
    struct FParms {
        ASPAWNDEFENSE *ActorToRemove;
    } Parms;
    Parms.ActorToRemove = ActorToRemove;
    ProcessEvent(FindFunctionChecked(NAME_RemoveActorInList, 0), &Parms, 0);
}

// ASGameInfo::eventBroadcastTeamLocalizedMessage
void ASGameInfo::eventBroadcastTeamLocalizedMessage(BYTE Team, UClass *MessageClass,
    INT Switch, APlayerReplicationInfo *RelatedPRI_1, APlayerReplicationInfo *RelatedPRI_2,
    UObject *OptionalObject)
{
    struct FParms {
        BYTE Team;
        UClass *MessageClass;
        INT Switch;
        APlayerReplicationInfo *RelatedPRI_1;
        APlayerReplicationInfo *RelatedPRI_2;
        UObject *OptionalObject;
    } Parms;
    Parms.Team = Team;
    Parms.MessageClass = MessageClass;
    Parms.Switch = Switch;
    Parms.RelatedPRI_1 = RelatedPRI_1;
    Parms.RelatedPRI_2 = RelatedPRI_2;
    Parms.OptionalObject = OptionalObject;
    ProcessEvent(FindFunctionChecked(NAME_BroadcastTeamLocalizedMessage, 0), &Parms, 0);
}

// ASBasePawn::eventHitBySpyBullet
void ASBasePawn::eventHitBySpyBullet(INT Team)
{
    struct FParms {
        INT Team;
    } Parms;
    Parms.Team = Team;
    ProcessEvent(FindFunctionChecked(NAME_HitBySpyBullet, 0), &Parms, 0);
}

// ASSpyBulletLauncher::eventThrowBullet
void ASSpyBulletLauncher::eventThrowBullet(FVector GrOrigin, FVector GrRotation)
{
    struct FParms {
        FVector GrOrigin;
        FVector GrRotation;
    } Parms;
    Parms.GrOrigin = GrOrigin;
    Parms.GrRotation = GrRotation;
    ProcessEvent(FindFunctionChecked(NAME_ThrowBullet, 0), &Parms, 0);
}

// ASGadNoiseEmitter::eventSpawnNoiseEmitter
void ASGadNoiseEmitter::eventSpawnNoiseEmitter(UClass *NoiseEmitterClass, APawn *P, FVector Loc,
    FRotator Rot, AActor *HitActor)
{
    struct FParms {
        UClass *NoiseEmitterClass;
        APawn *P;
        FVector Loc;
        FRotator Rot;
        AActor *HitActor;
    } Parms;
    Parms.NoiseEmitterClass = NoiseEmitterClass;
    Parms.P = P;
    Parms.Loc = Loc;
    Parms.Rot = Rot;
    Parms.HitActor = HitActor;
    ProcessEvent(FindFunctionChecked(NAME_SpawnNoiseEmitter, 0), &Parms, 0);
}

// ASBasicGamePlayObject::eventAcceptStickableGPO
UBOOL ASBasicGamePlayObject::eventAcceptStickableGPO()
{
    struct FParms {
        UBOOL ReturnValue;
    } Parms;
    Parms.ReturnValue = 0;
    ProcessEvent(FindFunctionChecked(NAME_AcceptStickableGPO, 0), &Parms, 0);
    return Parms.ReturnValue;
}

// ASGadTazerLauncher::eventDamagePawn
void ASGadTazerLauncher::eventDamagePawn(APawn *Touched, APawn *PawnDef, FVector HitLocation,
    FVector StartTrace, INT PillTag)
{
    struct FParms {
        APawn *Touched;
        APawn *PawnDef;
        FVector HitLocation;
        FVector StartTrace;
        INT PillTag;
    } Parms;
    Parms.Touched = Touched;
    Parms.PawnDef = PawnDef;
    Parms.HitLocation = HitLocation;
    Parms.StartTrace = StartTrace;
    Parms.PillTag = PillTag;
    ProcessEvent(FindFunctionChecked(NAME_DamagePawn, 0), &Parms, 0);
}

// ASGadGrenLauncher::eventThrowGren
void ASGadGrenLauncher::eventThrowGren(INT Force, FVector GrOrigin, FRotator GrRotation,
    UBOOL QuickLaunch)
{
    struct FParms {
        INT Force;
        FVector GrOrigin;
        FRotator GrRotation;
        UBOOL QuickLaunch;
    } Parms;
    Parms.Force = Force;
    Parms.GrOrigin = GrOrigin;
    Parms.GrRotation = GrRotation;
    Parms.QuickLaunch = QuickLaunch;
    ProcessEvent(FindFunctionChecked(NAME_ThrowGren, 0), &Parms, 0);
}

// ASGadMultiMinesLauncher::eventSpawnMine
void ASGadMultiMinesLauncher::eventSpawnMine(UClass *MineClass, APawn *P, FVector Loc, FRotator Rot)
{
    struct FParms {
        UClass *MineClass;
        APawn *P;
        FVector Loc;
        FRotator Rot;
    } Parms;
    Parms.MineClass = MineClass;
    Parms.P = P;
    Parms.Loc = Loc;
    Parms.Rot = Rot;
    ProcessEvent(FindFunctionChecked(NAME_SpawnMine, 0), &Parms, 0);
}

// ASGadget::eventDecCharge
void ASGadget::eventDecCharge(BYTE NbCharge)
{
    struct FParms {
        BYTE NbCharge;
    } Parms;
    Parms.NbCharge = NbCharge;
    ProcessEvent(FindFunctionChecked(NAME_DecCharge, 0), &Parms, 0);
}

// ASGoggle::eventSwitchMode
void ASGoggle::eventSwitchMode(FLOAT i)
{
    struct FParms {
        FLOAT i;
    } Parms;
    Parms.i = i;
    ProcessEvent(FindFunctionChecked(NAME_SwitchMode, 0), &Parms, 0);
}

// ASBasePawn::eventSendZipPToServer
void ASBasePawn::eventSendZipPToServer()
{
    ProcessEvent(FindFunctionChecked(NAME_SendZipPToServer, 0), 0, 0);
}

// ASLANClientLink::eventEventSLANClientLink
void ASLANClientLink::eventEventSLANClientLink(BYTE EventType)
{
    struct FParms {
        BYTE EventType;
    } Parms;
    Parms.EventType = EventType;
    ProcessEvent(FindFunctionChecked(NAME_EventSLANClientLink, 0), &Parms, 0);
}

// ASMinePiegeSpy::eventDetectedPawn
void ASMinePiegeSpy::eventDetectedPawn(ASBasePawn *HitActor)
{
    struct FParms {
        ASBasePawn *HitActor;
    } Parms;
    Parms.HitActor = HitActor;
    ProcessEvent(FindFunctionChecked(NAME_DetectedPawn, 0), &Parms, 0);
}

// ASWeaponAttaque::eventEventServerSound
void ASWeaponAttaque::eventEventServerSound(USound *MySound, BYTE Slot, INT Radius)
{
    struct FParms {
        USound *MySound;
        BYTE Slot;
        INT Radius;
    } Parms;
    Parms.MySound = MySound;
    Parms.Slot = Slot;
    Parms.Radius = Radius;
    ProcessEvent(FindFunctionChecked(NAME_EventServerSound, 0), &Parms, 0);
}

// ASFlag::eventCheckDropZone
UBOOL ASFlag::eventCheckDropZone(AActor *A)
{
    struct FParms {
        AActor *A;
        UBOOL ReturnValue;
    } Parms;
    Parms.A = A;
    Parms.ReturnValue = 0;
    ProcessEvent(FindFunctionChecked(NAME_CheckDropZone, 0), &Parms, 0);
    return Parms.ReturnValue;
}

// ASMateInteraction::eventReplicateMate
void ASMateInteraction::eventReplicateMate(ASBasePawn *TheMate)
{
    struct FParms {
        ASBasePawn *TheMate;
    } Parms;
    Parms.TheMate = TheMate;
    ProcessEvent(FindFunctionChecked(NAME_ReplicateMate, 0), &Parms, 0);
}

// ASBasicGamePlayObject::eventRemoveFromHud
void ASBasicGamePlayObject::eventRemoveFromHud()
{
    ProcessEvent(FindFunctionChecked(NAME_RemoveFromHud, 0), 0, 0);
}

// ASBasicGamePlayObject::eventAddOnHud
void ASBasicGamePlayObject::eventAddOnHud()
{
    ProcessEvent(FindFunctionChecked(NAME_AddOnHud, 0), 0, 0);
}

// ASInteractObject::eventChangePresenceDetected
void ASInteractObject::eventChangePresenceDetected(UBOOL _b)
{
    struct FParms {
        UBOOL _b;
    } Parms;
    Parms._b = _b;
    ProcessEvent(FindFunctionChecked(NAME_ChangePresenceDetected, 0), &Parms, 0);
}

// ASObjective::eventNotifyTaken
void ASObjective::eventNotifyTaken(AController *Scorer, ASObjectiveTrigger *Trigger)
{
    struct FParms {
        AController *Scorer;
        ASObjectiveTrigger *Trigger;
    } Parms;
    Parms.Scorer = Scorer;
    Parms.Trigger = Trigger;
    ProcessEvent(FindFunctionChecked(NAME_NotifyTaken, 0), &Parms, 0);
}

// ASMission::eventDoBroadcastLocalizedMessage
void ASMission::eventDoBroadcastLocalizedMessage(INT i)
{
    struct FParms {
        INT i;
    } Parms;
    Parms.i = i;
    ProcessEvent(FindFunctionChecked(NAME_DoBroadcastLocalizedMessage, 0), &Parms, 0);
}

// ASBasePawn::eventSetDesiredGlassValue
void ASBasePawn::eventSetDesiredGlassValue(BYTE DesiredValue, FLOAT Duration)
{
    struct FParms {
        BYTE DesiredValue;
        FLOAT Duration;
    } Parms;
    Parms.DesiredValue = DesiredValue;
    Parms.Duration = Duration;
    ProcessEvent(FindFunctionChecked(NAME_SetDesiredGlassValue, 0), &Parms, 0);
}

// ASHud::eventStopHudShutDown
void ASHud::eventStopHudShutDown()
{
    ProcessEvent(FindFunctionChecked(NAME_StopHudShutDown, 0), 0, 0);
}

// Scaffolding for the link, not part of the units: this caller stands for those of the program,
// so that the link gives each event its register convention.
INT CallGameEvents(UObject *Object, INT Event, ASPlayerController *SPlayerController1,
    UClass *Class1, APawn *Pawn1, APawn *Pawn2, FVector Vector1, FVector Vector2,
    FRotator Rotator1, INT Int1, AActor *Actor1, ASPAWNDEFENSE *SPAWNDEFENSE1, BYTE Byte1,
    APlayerReplicationInfo *PlayerReplicationInfo1,
    APlayerReplicationInfo *PlayerReplicationInfo2, UObject *Object1, UBOOL bFlag1,
    FLOAT Float1, ASBasePawn *SBasePawn1, USound *Sound1, AController *Controller1,
    ASObjectiveTrigger *SObjectiveTrigger1)
{
    switch (Event) {
    case 0:
        static_cast<ASMineLaser *>(Object)->eventDetectedPawnInLaser();
        break;
    case 1:
        static_cast<ASSmokeEmitter *>(
            Object)->eventDetectedSPlayerController(SPlayerController1);
        break;
    case 2:
        static_cast<ASGadStickyCam *>(Object)->eventSpawnCam(Class1, Pawn1, Vector1, Rotator1,
            Int1, Actor1);
        break;
    case 3:
        static_cast<ASProjMarqueurSpy *>(Object)->eventRemoveActorInList(SPAWNDEFENSE1);
        break;
    case 4:
        static_cast<ASGameInfo *>(Object)->eventBroadcastTeamLocalizedMessage(Byte1,
            Class1, Int1, PlayerReplicationInfo1, PlayerReplicationInfo2, Object1);
        break;
    case 5:
        static_cast<ASBasePawn *>(Object)->eventHitBySpyBullet(Int1);
        break;
    case 6:
        static_cast<ASSpyBulletLauncher *>(Object)->eventThrowBullet(Vector1, Vector2);
        break;
    case 7:
        static_cast<ASGadNoiseEmitter *>(Object)->eventSpawnNoiseEmitter(Class1, Pawn1, Vector1,
            Rotator1, Actor1);
        break;
    case 8:
        return static_cast<ASBasicGamePlayObject *>(Object)->eventAcceptStickableGPO();
    case 9:
        static_cast<ASGadTazerLauncher *>(Object)->eventDamagePawn(Pawn1, Pawn2, Vector1, Vector2,
            Int1);
        break;
    case 10:
        static_cast<ASGadGrenLauncher *>(Object)->eventThrowGren(Int1, Vector1, Rotator1, bFlag1);
        break;
    case 11:
        static_cast<ASGadMultiMinesLauncher *>(Object)->eventSpawnMine(Class1, Pawn1, Vector1, Rotator1);
        break;
    case 12:
        static_cast<ASGadget *>(Object)->eventDecCharge(Byte1);
        break;
    case 13:
        static_cast<ASGoggle *>(Object)->eventSwitchMode(Float1);
        break;
    case 14:
        static_cast<ASBasePawn *>(Object)->eventSendZipPToServer();
        break;
    case 15:
        static_cast<ASLANClientLink *>(Object)->eventEventSLANClientLink(Byte1);
        break;
    case 16:
        static_cast<ASMinePiegeSpy *>(Object)->eventDetectedPawn(SBasePawn1);
        break;
    case 17:
        static_cast<ASWeaponAttaque *>(Object)->eventEventServerSound(Sound1, Byte1, Int1);
        break;
    case 18:
        return static_cast<ASFlag *>(Object)->eventCheckDropZone(Actor1);
    case 19:
        static_cast<ASMateInteraction *>(Object)->eventReplicateMate(SBasePawn1);
        break;
    case 20:
        static_cast<ASBasicGamePlayObject *>(Object)->eventRemoveFromHud();
        break;
    case 21:
        static_cast<ASBasicGamePlayObject *>(Object)->eventAddOnHud();
        break;
    case 22:
        static_cast<ASInteractObject *>(Object)->eventChangePresenceDetected(bFlag1);
        break;
    case 23:
        static_cast<ASObjective *>(Object)->eventNotifyTaken(Controller1,
            SObjectiveTrigger1);
        break;
    case 24:
        static_cast<ASMission *>(Object)->eventDoBroadcastLocalizedMessage(Int1);
        break;
    case 25:
        static_cast<ASBasePawn *>(Object)->eventSetDesiredGlassValue(Byte1, Float1);
        break;
    case 26:
        static_cast<ASHud *>(Object)->eventStopHudShutDown();
        break;
    }
    return 0;
}
