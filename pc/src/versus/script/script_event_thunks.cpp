// script_event_thunks.cpp -- how C++ calls the events of the script classes
//
// Each function copies its arguments into the parameter block of a script function, looks the
// function up by its name and runs it. Names and types of the parameters are those of the script
// packages. guess: the owning class, taken from the script class that declares an event of that
// name. The classes keep placeholder names until each function moves to the file of its class.
#include "../build.h"
#include "../core/name.h"
#include "../object/object.h"
#include "../actor/actor_types.h"
#include "../ipdrv/ip_addr.h"

class AController;
class APawn;
class APlayerController;
class APlayerReplicationInfo;
class ASBasePawn;
class ASObjectiveTrigger;
class ASPAWNDEFENSE;
class ASPlayerController;
class UClass;
class UGUIComponent;
class UObject;
class UScriptedTexture;
class USound;

// SBase.SPlayerController.BigServerMoveStruct, known here by its size only.
struct UnkType_10ab2ad0_Parameter {
    BYTE unk_0[0x6c];
};

// Engine.Actor
class UnkType_109e7030 : public UObject {
public:
    void eventRenderTexture(UScriptedTexture *Tex);
};

// Engine.Controller
class UnkType_10a312e0 : public UObject {
public:
    void eventMonitoredPawnAlert();
};

// Engine.LineOfSightTrigger
class UnkType_10a31350 : public UObject {
public:
    void eventPlayerSeesMe(APlayerController *P);
};

// GUI.GUIScrollBarBase
class UnkType_10a63a80 : public UObject {
public:
    void eventAlignThumb();
};

// GUI.GUIController
class UnkType_10a64430 : public UObject {
public:
    void eventMoveFocused(UGUIComponent *Ctrl, INT bmLeft, INT bmTop, INT bmWidth, INT bmHeight,
        FLOAT ClipX, FLOAT ClipY);
};

// IpDrv.InternetLink
class UnkType_10a81830 : public UObject {
public:
    void eventResolved(FIpAddr Addr);
};

// IpDrv.TcpLink
class UnkType_10a82180 : public UObject {
public:
    void eventClosed();
};

// IpDrv.TcpLink
class UnkType_10a821a0 : public UObject {
public:
    void eventAccepted();
};

// Engine.Actor
class UnkType_10a86140 : public UObject {
public:
    void eventTakeDamage(INT Damage, APawn *EventInstigator, FVector HitLocation,
        FVector Momentum, BYTE DamageType, INT PillTag);
};

// Engine.Controller
class UnkType_10a861c0 : public UObject {
public:
    void eventPawnTakeDamage(INT Damage, APawn *instigatedBy, FVector HitLocation,
        FVector Momentum, BYTE DamageType, INT PillTag, INT PercentDamageRefillable);
};

// SBase.SPlayerController
class UnkType_10a86240 : public UObject {
public:
    UBOOL eventbIsDamageVolumeSensitive();
};

// Engine.Actor
class UnkType_10a864c0 : public UObject {
public:
    void eventUntriggerEvent(FName EventName, AActor *Other, APawn *EventInstigator);
};

// Engine.Actor
class UnkType_10a86500 : public UObject {
public:
    void eventTriggerEvent(FName EventName, AActor *Other, APawn *EventInstigator);
};

// SBase.SPlayerController
class UnkType_10a86540 : public UObject {
public:
    void eventClientShake(INT strenght, INT speed, INT FadeOut, UBOOL bTilt, UBOOL bShake,
        UBOOL bRumble);
};

// SBase.SMineLaser
class UnkType_10a94770 : public UObject {
public:
    void eventDetectedPawnInLaser();
};

// SBase.SSmokeEmitter
class UnkType_10a9a210 : public UObject {
public:
    void eventDetectedSPlayerController(ASPlayerController *Target);
};

// SBase.SGadStickyCam
class UnkType_10aa2bc0 : public UObject {
public:
    void eventSpawnCam(UClass *CamClass, APawn *P, FVector Loc, FRotator Rot, INT NbGasCharge,
        AActor *HitActor);
};

// SBase.SProjMarqueurSpy
class UnkType_10aa2c40 : public UObject {
public:
    void eventRemoveActorInList(ASPAWNDEFENSE *ActorToRemove);
};

// SBase.SGameInfo
class UnkType_10aa2c70 : public UObject {
public:
    void eventBroadcastTeamLocalizedMessage(BYTE Team, UClass *MessageClass, INT Switch,
        APlayerReplicationInfo *RelatedPRI_1, APlayerReplicationInfo *RelatedPRI_2,
        UObject *OptionalObject);
};

// SBase.SBasePawn
class UnkType_10aa2cc0 : public UObject {
public:
    void eventHitBySpyBullet(INT Team);
};

// SBase.SSpyBulletLauncher
class UnkType_10aa2cf0 : public UObject {
public:
    void eventThrowBullet(FVector GrOrigin, FVector GrRotation);
};

// SBase.SGadNoiseEmitter
class UnkType_10aa2d50 : public UObject {
public:
    void eventSpawnNoiseEmitter(UClass *NoiseEmitterClass, APawn *P, FVector Loc, FRotator Rot,
        AActor *HitActor);
};

// SBase.SBasicGamePlayObject
class UnkType_10aa2dc0 : public UObject {
public:
    UBOOL eventAcceptStickableGPO();
};

// SBase.SGadTazerLauncher
class UnkType_10aa2df0 : public UObject {
public:
    void eventDamagePawn(APawn *Touched, APawn *PawnDef, FVector HitLocation,
        FVector StartTrace, INT PillTag);
};

// SBase.SGadGrenLauncher
class UnkType_10aa2e60 : public UObject {
public:
    void eventThrowGren(INT Force, FVector GrOrigin, FRotator GrRotation, UBOOL QuickLaunch);
};

// SBase.SPlayerController
class UnkType_10aa2ed0 : public UObject {
public:
    void eventAddMessageOnHud(INT Message);
};

// SBase.SGadMultiMinesLauncher
class UnkType_10aa2f90 : public UObject {
public:
    void eventSpawnMine(UClass *MineClass, APawn *P, FVector Loc, FRotator Rot);
};

// SBase.SGadget
class UnkType_10aa3000 : public UObject {
public:
    void eventDecCharge(BYTE NbCharge);
};

// SBase.SPlayerController
class UnkType_10aa3410 : public UObject {
public:
    void eventGoInSmoke(FLOAT _fTimeCough, FLOAT _fTimeStandUp, FLOAT _fTimeMoveHud,
        FLOAT _brouillagevue);
};

// SBase.SPlayerController
class UnkType_10ab26f0 : public UObject {
public:
    void eventPlayerAreReady(ASPlayerController *Other);
};

// SBase.SPlayerController
class UnkType_10ab2720 : public UObject {
public:
    void eventtravelFinished(INT key1, INT key2);
};

// SBase.SGoggle
class UnkType_10ab27d0 : public UObject {
public:
    void eventSwitchMode(FLOAT i);
};

// Engine.Actor
class UnkType_10ab2800 : public UObject {
public:
    void eventChangeState(FName nomdustate, FName nomduLabel, UBOOL bDontSaveCurrentState);
};

// SBase.SBasePawn
class UnkType_10ab2840 : public UObject {
public:
    void eventSendZipPToServer();
};

// SBase.SPlayerController
class UnkType_10ab2860 : public UObject {
public:
    void eventScriptMyServerMoveWithPCRot(FLOAT TimeStamp, FVector ClientLoc, INT View,
        BYTE DiversInfos, UBOOL bSendOldMove, BYTE OldTimeDelta, INT OldAccel);
};

// SBase.SPlayerController
class UnkType_10ab28e0 : public UObject {
public:
    void eventScriptMyServerMove(FLOAT TimeStamp, FVector InAccel, FVector ClientLoc, INT View,
        BYTE DiversInfos, UBOOL bSendOldMove, BYTE OldTimeDelta, INT OldAccel);
};

// SBase.SPlayerController
class UnkType_10ab2970 : public UObject {
public:
    void eventScriptMyShortServerMove(FLOAT TimeStamp, FVector ClientLoc, INT View,
        BYTE DiversInfos, UBOOL bSendOldMove, BYTE OldTimeDelta, INT OldAccel);
};

// SBase.SPlayerController
class UnkType_10ab2ad0 : public UObject {
public:
    void eventScriptUnreliableReplicateBigServerMove(UnkType_10ab2ad0_Parameter BSMToResend);
};

// SBase.SPlayerController
class UnkType_10ab2b10 : public UObject {
public:
    void eventScriptMyClientAdjustPosition(FLOAT TimeStamp, FLOAT ClientLocX, FLOAT ClientLocY,
        FLOAT ClientLocZ, FLOAT ClientVelX, FLOAT ClientVelY, FLOAT ClientVelZ,
        AActor *ClientBase);
};

// SBase.SPlayerController
class UnkType_10ab2b80 : public UObject {
public:
    void eventScriptMyShortClientAdjustPosition(FLOAT TimeStamp, FLOAT ClientLocX,
        FLOAT ClientLocY, FLOAT ClientLocZ, AActor *ClientBase);
};

// SBase.SPlayerController
class UnkType_10ab2be0 : public UObject {
public:
    void eventReinitPawnBecauseOfDivergences();
};

// SBase.SPlayerController
class UnkType_10ab2c00 : public UObject {
public:
    void eventHandOverHand();
};

// SBase.SPlayerController
class UnkType_10ab2c20 : public UObject {
public:
    void eventFeetLedge();
};

// SBase.SPlayerController
class UnkType_10ab2c40 : public UObject {
public:
    void eventTopLadder();
};

// SBase.SPlayerController
class UnkType_10ab2c60 : public UObject {
public:
    void eventTopPipe(UBOOL bLeft);
};

// SBase.SPlayerController
class UnkType_10ab2c90 : public UObject {
public:
    void eventNarrowLadder();
};

// SBase.SPlayerController
class UnkType_10ab2cb0 : public UObject {
public:
    void eventPipe(FVector locationEnd, FRotator orientationEnd);
};

// SBase.SPlayerController
class UnkType_10ab2d10 : public UObject {
public:
    void eventZipLine(FVector locationEnd, FRotator orientationEnd);
};

// SBase.SPlayerController
class UnkType_10ab2d70 : public UObject {
public:
    void eventFenceTop(FVector locationEnd, FRotator orientationEnd);
};

// SBase.SPlayerController
class UnkType_10ab2dd0 : public UObject {
public:
    void eventLedge();
};

// SBase.SPlayerController
class UnkType_10ab2df0 : public UObject {
public:
    void eventWaistLedge(UBOOL bCanGoNoCrouch);
};

// SBase.SPlayerController
class UnkType_10ab2e20 : public UObject {
public:
    void eventAutoFeetLedge();
};

// SBase.SLANClientLink
class UnkType_10ab4370 : public UObject {
public:
    void eventEventSLANClientLink(BYTE EventType);
};

// SBase.SMinePiegeSpy
class UnkType_10ab5820 : public UObject {
public:
    void eventDetectedPawn(ASBasePawn *HitActor);
};

// SBase.SWeaponAttaque
class UnkType_10ab8390 : public UObject {
public:
    void eventEventServerSound(USound *MySound, BYTE Slot, INT Radius);
};

// SBase.SFlag
class UnkType_10ab97b0 : public UObject {
public:
    UBOOL eventCheckDropZone(AActor *A);
};

// SBase.SMateInteraction
class UnkType_10ab9a70 : public UObject {
public:
    void eventReplicateMate(ASBasePawn *TheMate);
};

// SBase.SBasicGamePlayObject
class UnkType_10abd980 : public UObject {
public:
    void eventRemoveFromHud();
};

// SBase.SBasicGamePlayObject
class UnkType_10abd9a0 : public UObject {
public:
    void eventAddOnHud();
};

// SBase.SInteractObject
class UnkType_10abd9c0 : public UObject {
public:
    void eventChangePresenceDetected(UBOOL _b);
};

// SBase.SObjective
class UnkType_10ac03b0 : public UObject {
public:
    void eventNotifyTaken(AController *Scorer, ASObjectiveTrigger *Trigger);
};

// SBase.SMission
class UnkType_10ac03e0 : public UObject {
public:
    void eventDoBroadcastLocalizedMessage(INT i);
};

// SBase.SPlayerController
class UnkType_10ae7380 : public UObject {
public:
    void eventSendPawnActions(ASBasePawn *WhichPawn, INT Val0, INT Val1,
        FLOAT fRepTimeOfLastActionChange, BYTE ZoneConfigForClient, AActor *Target,
        AActor *AttackedBy, INT iSpecialYaw);
};

// SBase.SPlayerController
class UnkType_10ae73e0 : public UObject {
public:
    void eventSendPawnPosition(ASBasePawn *WhichPawn, FCompressedPosition CompPosition);
};

// SBase.SPlayerController
class UnkType_10ae7430 : public UObject {
public:
    void eventSendPawnPositionAndActions(ASBasePawn *WhichPawn,
        FCompressedPosition CompPosition, INT Val0, INT Val1, FLOAT fRepTimeOfLastActionChange,
        BYTE ZoneConfigForClient, AActor *Target, AActor *AttackedBy, INT iSpecialYaw);
};

// SBase.SPlayerController
class UnkType_10ae74b0 : public UObject {
public:
    void eventReliableSendPawnPositionAndActions(ASBasePawn *WhichPawn,
        FCompressedPosition CompPosition, INT Val0, INT Val1, FLOAT fRepTimeOfLastActionChange,
        BYTE ZoneConfigForClient, AActor *Target, AActor *AttackedBy, INT iSpecialYaw);
};

// SBase.SPlayerController
class UnkType_10ae76c0 : public UObject {
public:
    void eventChangeLedge(INT iType, FVector P1, FVector P2);
};

// SBase.SPlayerController
class UnkType_10ae7720 : public UObject {
public:
    UBOOL eventMyNotifyLanded(FVector HitNormal, FLOAT fTimeLeft, AActor *LandedOn);
};

// Engine.SImpactManager
class UnkType_10ae9590 : public UObject {
public:
    void eventAddImpact(UClass *Type, FVector Loc, FRotator Rot);
};

// SBase.SBasePawn
class UnkType_10af60b0 : public UObject {
public:
    void eventSetDesiredGlassValue(BYTE DesiredValue, FLOAT Duration);
};

// SBase.SHud
class UnkType_10afb540 : public UObject {
public:
    void eventStopHudShutDown();
};

// Engine.PlayerController
class UnkType_10b0b070 : public UObject {
public:
    void eventServerChangeVoiceChatter(APlayerController *Player, UBOOL Add);
};

// AActor::eventRenderTexture
void UnkType_109e7030::eventRenderTexture(UScriptedTexture *Tex)
{
    struct FParms {
        UScriptedTexture *Tex;
    } Parms;
    Parms.Tex = Tex;
    ProcessEvent(FindFunctionChecked(NAME_RenderTexture, 0), &Parms, 0);
}

// AController::eventMonitoredPawnAlert
void UnkType_10a312e0::eventMonitoredPawnAlert()
{
    ProcessEvent(FindFunctionChecked(NAME_MonitoredPawnAlert, 0), 0, 0);
}

// ALineOfSightTrigger::eventPlayerSeesMe
void UnkType_10a31350::eventPlayerSeesMe(APlayerController *P)
{
    struct FParms {
        APlayerController *P;
    } Parms;
    Parms.P = P;
    ProcessEvent(FindFunctionChecked(NAME_PlayerSeesMe, 0), &Parms, 0);
}

// UGUIScrollBarBase::eventAlignThumb
void UnkType_10a63a80::eventAlignThumb()
{
    ProcessEvent(FindFunctionChecked(NAME_AlignThumb, 0), 0, 0);
}

// UGUIController::eventMoveFocused
void UnkType_10a64430::eventMoveFocused(UGUIComponent *Ctrl, INT bmLeft, INT bmTop, INT bmWidth,
    INT bmHeight, FLOAT ClipX, FLOAT ClipY)
{
    struct FParms {
        UGUIComponent *Ctrl;
        INT bmLeft;
        INT bmTop;
        INT bmWidth;
        INT bmHeight;
        FLOAT ClipX;
        FLOAT ClipY;
    } Parms;
    Parms.Ctrl = Ctrl;
    Parms.bmLeft = bmLeft;
    Parms.bmTop = bmTop;
    Parms.bmWidth = bmWidth;
    Parms.bmHeight = bmHeight;
    Parms.ClipX = ClipX;
    Parms.ClipY = ClipY;
    ProcessEvent(FindFunctionChecked(NAME_MoveFocused, 0), &Parms, 0);
}

// AInternetLink::eventResolved
void UnkType_10a81830::eventResolved(FIpAddr Addr)
{
    struct FParms {
        FIpAddr Addr;
    } Parms;
    Parms.Addr = Addr;
    ProcessEvent(FindFunctionChecked(NAME_Resolved, 0), &Parms, 0);
}

// ATcpLink::eventClosed
void UnkType_10a82180::eventClosed()
{
    ProcessEvent(FindFunctionChecked(NAME_Closed, 0), 0, 0);
}

// ATcpLink::eventAccepted
void UnkType_10a821a0::eventAccepted()
{
    ProcessEvent(FindFunctionChecked(NAME_Accepted, 0), 0, 0);
}

// AActor::eventTakeDamage
void UnkType_10a86140::eventTakeDamage(INT Damage, APawn *EventInstigator, FVector HitLocation,
    FVector Momentum, BYTE DamageType, INT PillTag)
{
    struct FParms {
        INT Damage;
        APawn *EventInstigator;
        FVector HitLocation;
        FVector Momentum;
        BYTE DamageType;
        INT PillTag;
    } Parms;
    Parms.Damage = Damage;
    Parms.EventInstigator = EventInstigator;
    Parms.HitLocation = HitLocation;
    Parms.Momentum = Momentum;
    Parms.DamageType = DamageType;
    Parms.PillTag = PillTag;
    ProcessEvent(FindFunctionChecked(NAME_TakeDamage, 0), &Parms, 0);
}

// AController::eventPawnTakeDamage
void UnkType_10a861c0::eventPawnTakeDamage(INT Damage, APawn *instigatedBy, FVector HitLocation,
    FVector Momentum, BYTE DamageType, INT PillTag, INT PercentDamageRefillable)
{
    struct FParms {
        INT Damage;
        APawn *instigatedBy;
        FVector HitLocation;
        FVector Momentum;
        BYTE DamageType;
        INT PillTag;
        INT PercentDamageRefillable;
    } Parms;
    Parms.Damage = Damage;
    Parms.instigatedBy = instigatedBy;
    Parms.HitLocation = HitLocation;
    Parms.Momentum = Momentum;
    Parms.DamageType = DamageType;
    Parms.PillTag = PillTag;
    Parms.PercentDamageRefillable = PercentDamageRefillable;
    ProcessEvent(FindFunctionChecked(NAME_PawnTakeDamage, 0), &Parms, 0);
}

// ASPlayerController::eventbIsDamageVolumeSensitive
UBOOL UnkType_10a86240::eventbIsDamageVolumeSensitive()
{
    struct FParms {
        UBOOL ReturnValue;
    } Parms;
    Parms.ReturnValue = 0;
    ProcessEvent(FindFunctionChecked(NAME_bIsDamageVolumeSensitive, 0), &Parms, 0);
    return Parms.ReturnValue;
}

// AActor::eventUntriggerEvent
void UnkType_10a864c0::eventUntriggerEvent(FName EventName, AActor *Other, APawn *EventInstigator)
{
    struct FParms {
        FName EventName;
        AActor *Other;
        APawn *EventInstigator;
    } Parms;
    Parms.EventName = EventName;
    Parms.Other = Other;
    Parms.EventInstigator = EventInstigator;
    ProcessEvent(FindFunctionChecked(NAME_UntriggerEvent, 0), &Parms, 0);
}

// AActor::eventTriggerEvent
void UnkType_10a86500::eventTriggerEvent(FName EventName, AActor *Other, APawn *EventInstigator)
{
    struct FParms {
        FName EventName;
        AActor *Other;
        APawn *EventInstigator;
    } Parms;
    Parms.EventName = EventName;
    Parms.Other = Other;
    Parms.EventInstigator = EventInstigator;
    ProcessEvent(FindFunctionChecked(NAME_TriggerEvent, 0), &Parms, 0);
}

// ASPlayerController::eventClientShake
void UnkType_10a86540::eventClientShake(INT strenght, INT speed, INT FadeOut, UBOOL bTilt,
    UBOOL bShake, UBOOL bRumble)
{
    struct FParms {
        INT strenght;
        INT speed;
        INT FadeOut;
        UBOOL bTilt;
        UBOOL bShake;
        UBOOL bRumble;
    } Parms;
    Parms.strenght = strenght;
    Parms.speed = speed;
    Parms.FadeOut = FadeOut;
    Parms.bTilt = bTilt;
    Parms.bShake = bShake;
    Parms.bRumble = bRumble;
    ProcessEvent(FindFunctionChecked(NAME_ClientShake, 0), &Parms, 0);
}

// ASMineLaser::eventDetectedPawnInLaser
void UnkType_10a94770::eventDetectedPawnInLaser()
{
    ProcessEvent(FindFunctionChecked(NAME_DetectedPawnInLaser, 0), 0, 0);
}

// ASSmokeEmitter::eventDetectedSPlayerController
void UnkType_10a9a210::eventDetectedSPlayerController(ASPlayerController *Target)
{
    struct FParms {
        ASPlayerController *Target;
    } Parms;
    Parms.Target = Target;
    ProcessEvent(FindFunctionChecked(NAME_DetectedSPlayerController, 0), &Parms, 0);
}

// ASGadStickyCam::eventSpawnCam
void UnkType_10aa2bc0::eventSpawnCam(UClass *CamClass, APawn *P, FVector Loc, FRotator Rot,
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
void UnkType_10aa2c40::eventRemoveActorInList(ASPAWNDEFENSE *ActorToRemove)
{
    struct FParms {
        ASPAWNDEFENSE *ActorToRemove;
    } Parms;
    Parms.ActorToRemove = ActorToRemove;
    ProcessEvent(FindFunctionChecked(NAME_RemoveActorInList, 0), &Parms, 0);
}

// ASGameInfo::eventBroadcastTeamLocalizedMessage
void UnkType_10aa2c70::eventBroadcastTeamLocalizedMessage(BYTE Team, UClass *MessageClass,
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
void UnkType_10aa2cc0::eventHitBySpyBullet(INT Team)
{
    struct FParms {
        INT Team;
    } Parms;
    Parms.Team = Team;
    ProcessEvent(FindFunctionChecked(NAME_HitBySpyBullet, 0), &Parms, 0);
}

// ASSpyBulletLauncher::eventThrowBullet
void UnkType_10aa2cf0::eventThrowBullet(FVector GrOrigin, FVector GrRotation)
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
void UnkType_10aa2d50::eventSpawnNoiseEmitter(UClass *NoiseEmitterClass, APawn *P, FVector Loc,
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
UBOOL UnkType_10aa2dc0::eventAcceptStickableGPO()
{
    struct FParms {
        UBOOL ReturnValue;
    } Parms;
    Parms.ReturnValue = 0;
    ProcessEvent(FindFunctionChecked(NAME_AcceptStickableGPO, 0), &Parms, 0);
    return Parms.ReturnValue;
}

// ASGadTazerLauncher::eventDamagePawn
void UnkType_10aa2df0::eventDamagePawn(APawn *Touched, APawn *PawnDef, FVector HitLocation,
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
void UnkType_10aa2e60::eventThrowGren(INT Force, FVector GrOrigin, FRotator GrRotation,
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

// ASPlayerController::eventAddMessageOnHud
void UnkType_10aa2ed0::eventAddMessageOnHud(INT Message)
{
    struct FParms {
        INT Message;
    } Parms;
    Parms.Message = Message;
    ProcessEvent(FindFunctionChecked(NAME_AddMessageOnHud, 0), &Parms, 0);
}

// ASGadMultiMinesLauncher::eventSpawnMine
void UnkType_10aa2f90::eventSpawnMine(UClass *MineClass, APawn *P, FVector Loc, FRotator Rot)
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
void UnkType_10aa3000::eventDecCharge(BYTE NbCharge)
{
    struct FParms {
        BYTE NbCharge;
    } Parms;
    Parms.NbCharge = NbCharge;
    ProcessEvent(FindFunctionChecked(NAME_DecCharge, 0), &Parms, 0);
}

// ASPlayerController::eventGoInSmoke
void UnkType_10aa3410::eventGoInSmoke(FLOAT _fTimeCough, FLOAT _fTimeStandUp,
    FLOAT _fTimeMoveHud, FLOAT _brouillagevue)
{
    struct FParms {
        FLOAT _fTimeCough;
        FLOAT _fTimeStandUp;
        FLOAT _fTimeMoveHud;
        FLOAT _brouillagevue;
    } Parms;
    Parms._fTimeCough = _fTimeCough;
    Parms._fTimeStandUp = _fTimeStandUp;
    Parms._fTimeMoveHud = _fTimeMoveHud;
    Parms._brouillagevue = _brouillagevue;
    ProcessEvent(FindFunctionChecked(NAME_GoInSmoke, 0), &Parms, 0);
}

// ASPlayerController::eventPlayerAreReady
void UnkType_10ab26f0::eventPlayerAreReady(ASPlayerController *Other)
{
    struct FParms {
        ASPlayerController *Other;
    } Parms;
    Parms.Other = Other;
    ProcessEvent(FindFunctionChecked(NAME_PlayerAreReady, 0), &Parms, 0);
}

// ASPlayerController::eventtravelFinished
void UnkType_10ab2720::eventtravelFinished(INT key1, INT key2)
{
    struct FParms {
        INT key1;
        INT key2;
    } Parms;
    Parms.key1 = key1;
    Parms.key2 = key2;
    ProcessEvent(FindFunctionChecked(NAME_travelFinished, 0), &Parms, 0);
}

// ASGoggle::eventSwitchMode
void UnkType_10ab27d0::eventSwitchMode(FLOAT i)
{
    struct FParms {
        FLOAT i;
    } Parms;
    Parms.i = i;
    ProcessEvent(FindFunctionChecked(NAME_SwitchMode, 0), &Parms, 0);
}

// AActor::eventChangeState
void UnkType_10ab2800::eventChangeState(FName nomdustate, FName nomduLabel,
    UBOOL bDontSaveCurrentState)
{
    struct FParms {
        FName nomdustate;
        FName nomduLabel;
        UBOOL bDontSaveCurrentState;
    } Parms;
    Parms.nomdustate = nomdustate;
    Parms.nomduLabel = nomduLabel;
    Parms.bDontSaveCurrentState = bDontSaveCurrentState;
    ProcessEvent(FindFunctionChecked(NAME_ChangeState, 0), &Parms, 0);
}

// ASBasePawn::eventSendZipPToServer
void UnkType_10ab2840::eventSendZipPToServer()
{
    ProcessEvent(FindFunctionChecked(NAME_SendZipPToServer, 0), 0, 0);
}

// ASPlayerController::eventScriptMyServerMoveWithPCRot
void UnkType_10ab2860::eventScriptMyServerMoveWithPCRot(FLOAT TimeStamp, FVector ClientLoc,
    INT View, BYTE DiversInfos, UBOOL bSendOldMove, BYTE OldTimeDelta, INT OldAccel)
{
    struct FParms {
        FLOAT TimeStamp;
        FVector ClientLoc;
        INT View;
        BYTE DiversInfos;
        UBOOL bSendOldMove;
        BYTE OldTimeDelta;
        INT OldAccel;
    } Parms;
    Parms.TimeStamp = TimeStamp;
    Parms.ClientLoc = ClientLoc;
    Parms.View = View;
    Parms.DiversInfos = DiversInfos;
    Parms.bSendOldMove = bSendOldMove;
    Parms.OldTimeDelta = OldTimeDelta;
    Parms.OldAccel = OldAccel;
    ProcessEvent(FindFunctionChecked(NAME_ScriptMyServerMoveWithPCRot, 0), &Parms, 0);
}

// ASPlayerController::eventScriptMyServerMove
void UnkType_10ab28e0::eventScriptMyServerMove(FLOAT TimeStamp, FVector InAccel,
    FVector ClientLoc, INT View, BYTE DiversInfos, UBOOL bSendOldMove, BYTE OldTimeDelta,
    INT OldAccel)
{
    struct FParms {
        FLOAT TimeStamp;
        FVector InAccel;
        FVector ClientLoc;
        INT View;
        BYTE DiversInfos;
        UBOOL bSendOldMove;
        BYTE OldTimeDelta;
        INT OldAccel;
    } Parms;
    Parms.TimeStamp = TimeStamp;
    Parms.InAccel = InAccel;
    Parms.ClientLoc = ClientLoc;
    Parms.View = View;
    Parms.DiversInfos = DiversInfos;
    Parms.bSendOldMove = bSendOldMove;
    Parms.OldTimeDelta = OldTimeDelta;
    Parms.OldAccel = OldAccel;
    ProcessEvent(FindFunctionChecked(NAME_ScriptMyServerMove, 0), &Parms, 0);
}

// ASPlayerController::eventScriptMyShortServerMove
void UnkType_10ab2970::eventScriptMyShortServerMove(FLOAT TimeStamp, FVector ClientLoc,
    INT View, BYTE DiversInfos, UBOOL bSendOldMove, BYTE OldTimeDelta, INT OldAccel)
{
    struct FParms {
        FLOAT TimeStamp;
        FVector ClientLoc;
        INT View;
        BYTE DiversInfos;
        UBOOL bSendOldMove;
        BYTE OldTimeDelta;
        INT OldAccel;
    } Parms;
    Parms.TimeStamp = TimeStamp;
    Parms.ClientLoc = ClientLoc;
    Parms.View = View;
    Parms.DiversInfos = DiversInfos;
    Parms.bSendOldMove = bSendOldMove;
    Parms.OldTimeDelta = OldTimeDelta;
    Parms.OldAccel = OldAccel;
    ProcessEvent(FindFunctionChecked(NAME_ScriptMyShortServerMove, 0), &Parms, 0);
}

// ASPlayerController::eventScriptUnreliableReplicateBigServerMove
void UnkType_10ab2ad0::eventScriptUnreliableReplicateBigServerMove(
    UnkType_10ab2ad0_Parameter BSMToResend)
{
    struct FParms {
        UnkType_10ab2ad0_Parameter BSMToResend;
    } Parms;
    Parms.BSMToResend = BSMToResend;
    ProcessEvent(FindFunctionChecked(NAME_ScriptUnreliableReplicateBigServerMove, 0), &Parms, 0);
}

// ASPlayerController::eventScriptMyClientAdjustPosition
void UnkType_10ab2b10::eventScriptMyClientAdjustPosition(FLOAT TimeStamp, FLOAT ClientLocX,
    FLOAT ClientLocY, FLOAT ClientLocZ, FLOAT ClientVelX, FLOAT ClientVelY, FLOAT ClientVelZ,
    AActor *ClientBase)
{
    struct FParms {
        FLOAT TimeStamp;
        FLOAT ClientLocX;
        FLOAT ClientLocY;
        FLOAT ClientLocZ;
        FLOAT ClientVelX;
        FLOAT ClientVelY;
        FLOAT ClientVelZ;
        AActor *ClientBase;
    } Parms;
    Parms.TimeStamp = TimeStamp;
    Parms.ClientLocX = ClientLocX;
    Parms.ClientLocY = ClientLocY;
    Parms.ClientLocZ = ClientLocZ;
    Parms.ClientVelX = ClientVelX;
    Parms.ClientVelY = ClientVelY;
    Parms.ClientVelZ = ClientVelZ;
    Parms.ClientBase = ClientBase;
    ProcessEvent(FindFunctionChecked(NAME_ScriptMyClientAdjustPosition, 0), &Parms, 0);
}

// ASPlayerController::eventScriptMyShortClientAdjustPosition
void UnkType_10ab2b80::eventScriptMyShortClientAdjustPosition(FLOAT TimeStamp, FLOAT ClientLocX,
    FLOAT ClientLocY, FLOAT ClientLocZ, AActor *ClientBase)
{
    struct FParms {
        FLOAT TimeStamp;
        FLOAT ClientLocX;
        FLOAT ClientLocY;
        FLOAT ClientLocZ;
        AActor *ClientBase;
    } Parms;
    Parms.TimeStamp = TimeStamp;
    Parms.ClientLocX = ClientLocX;
    Parms.ClientLocY = ClientLocY;
    Parms.ClientLocZ = ClientLocZ;
    Parms.ClientBase = ClientBase;
    ProcessEvent(FindFunctionChecked(NAME_ScriptMyShortClientAdjustPosition, 0), &Parms, 0);
}

// ASPlayerController::eventReinitPawnBecauseOfDivergences
void UnkType_10ab2be0::eventReinitPawnBecauseOfDivergences()
{
    ProcessEvent(FindFunctionChecked(NAME_ReinitPawnBecauseOfDivergences, 0), 0, 0);
}

// ASPlayerController::eventHandOverHand
void UnkType_10ab2c00::eventHandOverHand()
{
    ProcessEvent(FindFunctionChecked(NAME_HandOverHand, 0), 0, 0);
}

// ASPlayerController::eventFeetLedge
void UnkType_10ab2c20::eventFeetLedge()
{
    ProcessEvent(FindFunctionChecked(NAME_FeetLedge, 0), 0, 0);
}

// ASPlayerController::eventTopLadder
void UnkType_10ab2c40::eventTopLadder()
{
    ProcessEvent(FindFunctionChecked(NAME_TopLadder, 0), 0, 0);
}

// ASPlayerController::eventTopPipe
void UnkType_10ab2c60::eventTopPipe(UBOOL bLeft)
{
    struct FParms {
        UBOOL bLeft;
    } Parms;
    Parms.bLeft = bLeft;
    ProcessEvent(FindFunctionChecked(NAME_TopPipe, 0), &Parms, 0);
}

// ASPlayerController::eventNarrowLadder
void UnkType_10ab2c90::eventNarrowLadder()
{
    ProcessEvent(FindFunctionChecked(NAME_NarrowLadder, 0), 0, 0);
}

// ASPlayerController::eventPipe
void UnkType_10ab2cb0::eventPipe(FVector locationEnd, FRotator orientationEnd)
{
    struct FParms {
        FVector locationEnd;
        FRotator orientationEnd;
    } Parms;
    Parms.locationEnd = locationEnd;
    Parms.orientationEnd = orientationEnd;
    ProcessEvent(FindFunctionChecked(NAME_Pipe, 0), &Parms, 0);
}

// ASPlayerController::eventZipLine
void UnkType_10ab2d10::eventZipLine(FVector locationEnd, FRotator orientationEnd)
{
    struct FParms {
        FVector locationEnd;
        FRotator orientationEnd;
    } Parms;
    Parms.locationEnd = locationEnd;
    Parms.orientationEnd = orientationEnd;
    ProcessEvent(FindFunctionChecked(NAME_ZipLine, 0), &Parms, 0);
}

// ASPlayerController::eventFenceTop
void UnkType_10ab2d70::eventFenceTop(FVector locationEnd, FRotator orientationEnd)
{
    struct FParms {
        FVector locationEnd;
        FRotator orientationEnd;
    } Parms;
    Parms.locationEnd = locationEnd;
    Parms.orientationEnd = orientationEnd;
    ProcessEvent(FindFunctionChecked(NAME_FenceTop, 0), &Parms, 0);
}

// ASPlayerController::eventLedge
void UnkType_10ab2dd0::eventLedge()
{
    ProcessEvent(FindFunctionChecked(NAME_Ledge, 0), 0, 0);
}

// ASPlayerController::eventWaistLedge
void UnkType_10ab2df0::eventWaistLedge(UBOOL bCanGoNoCrouch)
{
    struct FParms {
        UBOOL bCanGoNoCrouch;
    } Parms;
    Parms.bCanGoNoCrouch = bCanGoNoCrouch;
    ProcessEvent(FindFunctionChecked(NAME_WaistLedge, 0), &Parms, 0);
}

// ASPlayerController::eventAutoFeetLedge
void UnkType_10ab2e20::eventAutoFeetLedge()
{
    ProcessEvent(FindFunctionChecked(NAME_AutoFeetLedge, 0), 0, 0);
}

// ASLANClientLink::eventEventSLANClientLink
void UnkType_10ab4370::eventEventSLANClientLink(BYTE EventType)
{
    struct FParms {
        BYTE EventType;
    } Parms;
    Parms.EventType = EventType;
    ProcessEvent(FindFunctionChecked(NAME_EventSLANClientLink, 0), &Parms, 0);
}

// ASMinePiegeSpy::eventDetectedPawn
void UnkType_10ab5820::eventDetectedPawn(ASBasePawn *HitActor)
{
    struct FParms {
        ASBasePawn *HitActor;
    } Parms;
    Parms.HitActor = HitActor;
    ProcessEvent(FindFunctionChecked(NAME_DetectedPawn, 0), &Parms, 0);
}

// ASWeaponAttaque::eventEventServerSound
void UnkType_10ab8390::eventEventServerSound(USound *MySound, BYTE Slot, INT Radius)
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
UBOOL UnkType_10ab97b0::eventCheckDropZone(AActor *A)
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
void UnkType_10ab9a70::eventReplicateMate(ASBasePawn *TheMate)
{
    struct FParms {
        ASBasePawn *TheMate;
    } Parms;
    Parms.TheMate = TheMate;
    ProcessEvent(FindFunctionChecked(NAME_ReplicateMate, 0), &Parms, 0);
}

// ASBasicGamePlayObject::eventRemoveFromHud
void UnkType_10abd980::eventRemoveFromHud()
{
    ProcessEvent(FindFunctionChecked(NAME_RemoveFromHud, 0), 0, 0);
}

// ASBasicGamePlayObject::eventAddOnHud
void UnkType_10abd9a0::eventAddOnHud()
{
    ProcessEvent(FindFunctionChecked(NAME_AddOnHud, 0), 0, 0);
}

// ASInteractObject::eventChangePresenceDetected
void UnkType_10abd9c0::eventChangePresenceDetected(UBOOL _b)
{
    struct FParms {
        UBOOL _b;
    } Parms;
    Parms._b = _b;
    ProcessEvent(FindFunctionChecked(NAME_ChangePresenceDetected, 0), &Parms, 0);
}

// ASObjective::eventNotifyTaken
void UnkType_10ac03b0::eventNotifyTaken(AController *Scorer, ASObjectiveTrigger *Trigger)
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
void UnkType_10ac03e0::eventDoBroadcastLocalizedMessage(INT i)
{
    struct FParms {
        INT i;
    } Parms;
    Parms.i = i;
    ProcessEvent(FindFunctionChecked(NAME_DoBroadcastLocalizedMessage, 0), &Parms, 0);
}

// ASPlayerController::eventSendPawnActions
void UnkType_10ae7380::eventSendPawnActions(ASBasePawn *WhichPawn, INT Val0, INT Val1,
    FLOAT fRepTimeOfLastActionChange, BYTE ZoneConfigForClient, AActor *Target,
    AActor *AttackedBy, INT iSpecialYaw)
{
    struct FParms {
        ASBasePawn *WhichPawn;
        INT Val0;
        INT Val1;
        FLOAT fRepTimeOfLastActionChange;
        BYTE ZoneConfigForClient;
        AActor *Target;
        AActor *AttackedBy;
        INT iSpecialYaw;
    } Parms;
    Parms.WhichPawn = WhichPawn;
    Parms.Val0 = Val0;
    Parms.Val1 = Val1;
    Parms.fRepTimeOfLastActionChange = fRepTimeOfLastActionChange;
    Parms.ZoneConfigForClient = ZoneConfigForClient;
    Parms.Target = Target;
    Parms.AttackedBy = AttackedBy;
    Parms.iSpecialYaw = iSpecialYaw;
    ProcessEvent(FindFunctionChecked(NAME_SendPawnActions, 0), &Parms, 0);
}

// ASPlayerController::eventSendPawnPosition
void UnkType_10ae73e0::eventSendPawnPosition(ASBasePawn *WhichPawn,
    FCompressedPosition CompPosition)
{
    struct FParms {
        ASBasePawn *WhichPawn;
        FCompressedPosition CompPosition;
    } Parms;
    Parms.WhichPawn = WhichPawn;
    Parms.CompPosition = CompPosition;
    ProcessEvent(FindFunctionChecked(NAME_SendPawnPosition, 0), &Parms, 0);
}

// ASPlayerController::eventSendPawnPositionAndActions
void UnkType_10ae7430::eventSendPawnPositionAndActions(ASBasePawn *WhichPawn,
    FCompressedPosition CompPosition, INT Val0, INT Val1, FLOAT fRepTimeOfLastActionChange,
    BYTE ZoneConfigForClient, AActor *Target, AActor *AttackedBy, INT iSpecialYaw)
{
    struct FParms {
        ASBasePawn *WhichPawn;
        FCompressedPosition CompPosition;
        INT Val0;
        INT Val1;
        FLOAT fRepTimeOfLastActionChange;
        BYTE ZoneConfigForClient;
        AActor *Target;
        AActor *AttackedBy;
        INT iSpecialYaw;
    } Parms;
    Parms.WhichPawn = WhichPawn;
    Parms.CompPosition = CompPosition;
    Parms.Val0 = Val0;
    Parms.Val1 = Val1;
    Parms.fRepTimeOfLastActionChange = fRepTimeOfLastActionChange;
    Parms.ZoneConfigForClient = ZoneConfigForClient;
    Parms.Target = Target;
    Parms.AttackedBy = AttackedBy;
    Parms.iSpecialYaw = iSpecialYaw;
    ProcessEvent(FindFunctionChecked(NAME_SendPawnPositionAndActions, 0), &Parms, 0);
}

// ASPlayerController::eventReliableSendPawnPositionAndActions
void UnkType_10ae74b0::eventReliableSendPawnPositionAndActions(ASBasePawn *WhichPawn,
    FCompressedPosition CompPosition, INT Val0, INT Val1, FLOAT fRepTimeOfLastActionChange,
    BYTE ZoneConfigForClient, AActor *Target, AActor *AttackedBy, INT iSpecialYaw)
{
    struct FParms {
        ASBasePawn *WhichPawn;
        FCompressedPosition CompPosition;
        INT Val0;
        INT Val1;
        FLOAT fRepTimeOfLastActionChange;
        BYTE ZoneConfigForClient;
        AActor *Target;
        AActor *AttackedBy;
        INT iSpecialYaw;
    } Parms;
    Parms.WhichPawn = WhichPawn;
    Parms.CompPosition = CompPosition;
    Parms.Val0 = Val0;
    Parms.Val1 = Val1;
    Parms.fRepTimeOfLastActionChange = fRepTimeOfLastActionChange;
    Parms.ZoneConfigForClient = ZoneConfigForClient;
    Parms.Target = Target;
    Parms.AttackedBy = AttackedBy;
    Parms.iSpecialYaw = iSpecialYaw;
    ProcessEvent(FindFunctionChecked(NAME_ReliableSendPawnPositionAndActions, 0), &Parms, 0);
}

// ASPlayerController::eventChangeLedge
void UnkType_10ae76c0::eventChangeLedge(INT iType, FVector P1, FVector P2)
{
    struct FParms {
        INT iType;
        FVector P1;
        FVector P2;
    } Parms;
    Parms.iType = iType;
    Parms.P1 = P1;
    Parms.P2 = P2;
    ProcessEvent(FindFunctionChecked(NAME_ChangeLedge, 0), &Parms, 0);
}

// ASPlayerController::eventMyNotifyLanded
UBOOL UnkType_10ae7720::eventMyNotifyLanded(FVector HitNormal, FLOAT fTimeLeft, AActor *LandedOn)
{
    struct FParms {
        FVector HitNormal;
        FLOAT fTimeLeft;
        AActor *LandedOn;
        UBOOL ReturnValue;
    } Parms;
    Parms.HitNormal = HitNormal;
    Parms.fTimeLeft = fTimeLeft;
    Parms.LandedOn = LandedOn;
    Parms.ReturnValue = 0;
    ProcessEvent(FindFunctionChecked(NAME_MyNotifyLanded, 0), &Parms, 0);
    return Parms.ReturnValue;
}

// ASImpactManager::eventAddImpact
void UnkType_10ae9590::eventAddImpact(UClass *Type, FVector Loc, FRotator Rot)
{
    struct FParms {
        UClass *Type;
        FVector Loc;
        FRotator Rot;
    } Parms;
    Parms.Type = Type;
    Parms.Loc = Loc;
    Parms.Rot = Rot;
    ProcessEvent(FindFunctionChecked(NAME_AddImpact, 0), &Parms, 0);
}

// ASBasePawn::eventSetDesiredGlassValue
void UnkType_10af60b0::eventSetDesiredGlassValue(BYTE DesiredValue, FLOAT Duration)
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
void UnkType_10afb540::eventStopHudShutDown()
{
    ProcessEvent(FindFunctionChecked(NAME_StopHudShutDown, 0), 0, 0);
}

// APlayerController::eventServerChangeVoiceChatter
void UnkType_10b0b070::eventServerChangeVoiceChatter(APlayerController *Player, UBOOL Add)
{
    struct FParms {
        APlayerController *Player;
        UBOOL Add;
    } Parms;
    Parms.Player = Player;
    Parms.Add = Add;
    ProcessEvent(FindFunctionChecked(NAME_ServerChangeVoiceChatter, 0), &Parms, 0);
}

// Scaffolding for the link, not part of the units: these callers stand for those of the program,
// so that the link gives each event its register convention.
INT CallEngineEvents(UObject *Object, INT Event, UScriptedTexture *ScriptedTexture1,
    APlayerController *PlayerController1, UGUIComponent *GUIComponent1, INT Int1, INT Int2,
    INT Int3, INT Int4, FLOAT Float1, FLOAT Float2, FIpAddr Address1, APawn *Pawn1,
    FVector Vector1, FVector Vector2, BYTE Byte1, FName Name1, FName Name2, AActor *Actor1,
    UBOOL bFlag1, UClass *Class1, FRotator Rotator1)
{
    switch (Event) {
    case 0:
        static_cast<UnkType_109e7030 *>(Object)->eventRenderTexture(ScriptedTexture1);
        break;
    case 1:
        static_cast<UnkType_10a312e0 *>(Object)->eventMonitoredPawnAlert();
        break;
    case 2:
        static_cast<UnkType_10a31350 *>(Object)->eventPlayerSeesMe(PlayerController1);
        break;
    case 3:
        static_cast<UnkType_10a63a80 *>(Object)->eventAlignThumb();
        break;
    case 4:
        static_cast<UnkType_10a64430 *>(Object)->eventMoveFocused(GUIComponent1, Int1, Int2,
            Int3, Int4, Float1, Float2);
        break;
    case 5:
        static_cast<UnkType_10a81830 *>(Object)->eventResolved(Address1);
        break;
    case 6:
        static_cast<UnkType_10a82180 *>(Object)->eventClosed();
        break;
    case 7:
        static_cast<UnkType_10a821a0 *>(Object)->eventAccepted();
        break;
    case 8:
        static_cast<UnkType_10a86140 *>(Object)->eventTakeDamage(Int1, Pawn1, Vector1, Vector2,
            Byte1, Int2);
        break;
    case 9:
        static_cast<UnkType_10a861c0 *>(Object)->eventPawnTakeDamage(Int1, Pawn1, Vector1,
            Vector2, Byte1, Int2, Int3);
        break;
    case 10:
        static_cast<UnkType_10a864c0 *>(Object)->eventUntriggerEvent(Name1, Actor1, Pawn1);
        break;
    case 11:
        static_cast<UnkType_10a86500 *>(Object)->eventTriggerEvent(Name1, Actor1, Pawn1);
        break;
    case 12:
        static_cast<UnkType_10ab2800 *>(Object)->eventChangeState(Name1, Name2, bFlag1);
        break;
    case 13:
        static_cast<UnkType_10ae9590 *>(Object)->eventAddImpact(Class1, Vector1, Rotator1);
        break;
    case 14:
        static_cast<UnkType_10b0b070 *>(
            Object)->eventServerChangeVoiceChatter(PlayerController1, bFlag1);
        break;
    }
    return 0;
}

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
        static_cast<UnkType_10a94770 *>(Object)->eventDetectedPawnInLaser();
        break;
    case 1:
        static_cast<UnkType_10a9a210 *>(
            Object)->eventDetectedSPlayerController(SPlayerController1);
        break;
    case 2:
        static_cast<UnkType_10aa2bc0 *>(Object)->eventSpawnCam(Class1, Pawn1, Vector1, Rotator1,
            Int1, Actor1);
        break;
    case 3:
        static_cast<UnkType_10aa2c40 *>(Object)->eventRemoveActorInList(SPAWNDEFENSE1);
        break;
    case 4:
        static_cast<UnkType_10aa2c70 *>(Object)->eventBroadcastTeamLocalizedMessage(Byte1,
            Class1, Int1, PlayerReplicationInfo1, PlayerReplicationInfo2, Object1);
        break;
    case 5:
        static_cast<UnkType_10aa2cc0 *>(Object)->eventHitBySpyBullet(Int1);
        break;
    case 6:
        static_cast<UnkType_10aa2cf0 *>(Object)->eventThrowBullet(Vector1, Vector2);
        break;
    case 7:
        static_cast<UnkType_10aa2d50 *>(Object)->eventSpawnNoiseEmitter(Class1, Pawn1, Vector1,
            Rotator1, Actor1);
        break;
    case 8:
        return static_cast<UnkType_10aa2dc0 *>(Object)->eventAcceptStickableGPO();
    case 9:
        static_cast<UnkType_10aa2df0 *>(Object)->eventDamagePawn(Pawn1, Pawn2, Vector1, Vector2,
            Int1);
        break;
    case 10:
        static_cast<UnkType_10aa2e60 *>(Object)->eventThrowGren(Int1, Vector1, Rotator1, bFlag1);
        break;
    case 11:
        static_cast<UnkType_10aa2f90 *>(Object)->eventSpawnMine(Class1, Pawn1, Vector1, Rotator1);
        break;
    case 12:
        static_cast<UnkType_10aa3000 *>(Object)->eventDecCharge(Byte1);
        break;
    case 13:
        static_cast<UnkType_10ab27d0 *>(Object)->eventSwitchMode(Float1);
        break;
    case 14:
        static_cast<UnkType_10ab2840 *>(Object)->eventSendZipPToServer();
        break;
    case 15:
        static_cast<UnkType_10ab4370 *>(Object)->eventEventSLANClientLink(Byte1);
        break;
    case 16:
        static_cast<UnkType_10ab5820 *>(Object)->eventDetectedPawn(SBasePawn1);
        break;
    case 17:
        static_cast<UnkType_10ab8390 *>(Object)->eventEventServerSound(Sound1, Byte1, Int1);
        break;
    case 18:
        return static_cast<UnkType_10ab97b0 *>(Object)->eventCheckDropZone(Actor1);
    case 19:
        static_cast<UnkType_10ab9a70 *>(Object)->eventReplicateMate(SBasePawn1);
        break;
    case 20:
        static_cast<UnkType_10abd980 *>(Object)->eventRemoveFromHud();
        break;
    case 21:
        static_cast<UnkType_10abd9a0 *>(Object)->eventAddOnHud();
        break;
    case 22:
        static_cast<UnkType_10abd9c0 *>(Object)->eventChangePresenceDetected(bFlag1);
        break;
    case 23:
        static_cast<UnkType_10ac03b0 *>(Object)->eventNotifyTaken(Controller1,
            SObjectiveTrigger1);
        break;
    case 24:
        static_cast<UnkType_10ac03e0 *>(Object)->eventDoBroadcastLocalizedMessage(Int1);
        break;
    case 25:
        static_cast<UnkType_10af60b0 *>(Object)->eventSetDesiredGlassValue(Byte1, Float1);
        break;
    case 26:
        static_cast<UnkType_10afb540 *>(Object)->eventStopHudShutDown();
        break;
    }
    return 0;
}

INT CallPlayerEvents(UObject *Object, INT Event, INT Int1, INT Int2, INT Int3, UBOOL bFlag1,
    UBOOL bFlag2, UBOOL bFlag3, FLOAT Float1, FLOAT Float2, FLOAT Float3, FLOAT Float4,
    FLOAT Float5, FLOAT Float6, FLOAT Float7, ASPlayerController *SPlayerController1,
    FVector Vector1, FVector Vector2, BYTE Byte1, BYTE Byte2, UnkType_10ab2ad0_Parameter Moves1,
    AActor *Actor1, AActor *Actor2, FRotator Rotator1, ASBasePawn *SBasePawn1,
    FCompressedPosition Position1)
{
    switch (Event) {
    case 0:
        return static_cast<UnkType_10a86240 *>(Object)->eventbIsDamageVolumeSensitive();
    case 1:
        static_cast<UnkType_10a86540 *>(Object)->eventClientShake(Int1, Int2, Int3, bFlag1,
            bFlag2, bFlag3);
        break;
    case 2:
        static_cast<UnkType_10aa2ed0 *>(Object)->eventAddMessageOnHud(Int1);
        break;
    case 3:
        static_cast<UnkType_10aa3410 *>(Object)->eventGoInSmoke(Float1, Float2, Float3, Float4);
        break;
    case 4:
        static_cast<UnkType_10ab26f0 *>(Object)->eventPlayerAreReady(SPlayerController1);
        break;
    case 5:
        static_cast<UnkType_10ab2720 *>(Object)->eventtravelFinished(Int1, Int2);
        break;
    case 6:
        static_cast<UnkType_10ab2860 *>(Object)->eventScriptMyServerMoveWithPCRot(Float1,
            Vector1, Int1, Byte1, bFlag1, Byte2, Int2);
        break;
    case 7:
        static_cast<UnkType_10ab28e0 *>(Object)->eventScriptMyServerMove(Float1, Vector1,
            Vector2, Int1, Byte1, bFlag1, Byte2, Int2);
        break;
    case 8:
        static_cast<UnkType_10ab2970 *>(Object)->eventScriptMyShortServerMove(Float1, Vector1,
            Int1, Byte1, bFlag1, Byte2, Int2);
        break;
    case 9:
        static_cast<UnkType_10ab2ad0 *>(
            Object)->eventScriptUnreliableReplicateBigServerMove(Moves1);
        break;
    case 10:
        static_cast<UnkType_10ab2b10 *>(Object)->eventScriptMyClientAdjustPosition(Float1,
            Float2, Float3, Float4, Float5, Float6, Float7, Actor1);
        break;
    case 11:
        static_cast<UnkType_10ab2b80 *>(Object)->eventScriptMyShortClientAdjustPosition(Float1,
            Float2, Float3, Float4, Actor1);
        break;
    case 12:
        static_cast<UnkType_10ab2be0 *>(Object)->eventReinitPawnBecauseOfDivergences();
        break;
    case 13:
        static_cast<UnkType_10ab2c00 *>(Object)->eventHandOverHand();
        break;
    case 14:
        static_cast<UnkType_10ab2c20 *>(Object)->eventFeetLedge();
        break;
    case 15:
        static_cast<UnkType_10ab2c40 *>(Object)->eventTopLadder();
        break;
    case 16:
        static_cast<UnkType_10ab2c60 *>(Object)->eventTopPipe(bFlag1);
        break;
    case 17:
        static_cast<UnkType_10ab2c90 *>(Object)->eventNarrowLadder();
        break;
    case 18:
        static_cast<UnkType_10ab2cb0 *>(Object)->eventPipe(Vector1, Rotator1);
        break;
    case 19:
        static_cast<UnkType_10ab2d10 *>(Object)->eventZipLine(Vector1, Rotator1);
        break;
    case 20:
        static_cast<UnkType_10ab2d70 *>(Object)->eventFenceTop(Vector1, Rotator1);
        break;
    case 21:
        static_cast<UnkType_10ab2dd0 *>(Object)->eventLedge();
        break;
    case 22:
        static_cast<UnkType_10ab2df0 *>(Object)->eventWaistLedge(bFlag1);
        break;
    case 23:
        static_cast<UnkType_10ab2e20 *>(Object)->eventAutoFeetLedge();
        break;
    case 24:
        static_cast<UnkType_10ae7380 *>(Object)->eventSendPawnActions(SBasePawn1, Int1, Int2,
            Float1, Byte1, Actor1, Actor2, Int3);
        break;
    case 25:
        static_cast<UnkType_10ae73e0 *>(Object)->eventSendPawnPosition(SBasePawn1, Position1);
        break;
    case 26:
        static_cast<UnkType_10ae7430 *>(Object)->eventSendPawnPositionAndActions(SBasePawn1,
            Position1, Int1, Int2, Float1, Byte1, Actor1, Actor2, Int3);
        break;
    case 27:
        static_cast<UnkType_10ae74b0 *>(
            Object)->eventReliableSendPawnPositionAndActions(SBasePawn1, Position1, Int1, Int2,
            Float1, Byte1, Actor1, Actor2, Int3);
        break;
    case 28:
        static_cast<UnkType_10ae76c0 *>(Object)->eventChangeLedge(Int1, Vector1, Vector2);
        break;
    case 29:
        return static_cast<UnkType_10ae7720 *>(Object)->eventMyNotifyLanded(Vector1, Float1,
            Actor1);
    }
    return 0;
}
