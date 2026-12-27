// presence_detector.cpp -- how the presence detector finds the attackers around it
#include "../gadgets/defense_layout.h"
#include "presence_tick.h"

enum { HUDMSG_Detected = 1, GAMEMSG_PresenceDetected = 254, TEAM_Defense = 1 };  // names invented

// ASPresDetector::Tick: scans at every DetectionPeriod, tells the detected players and the guards of
// a new detection, and forgets it after fWarningDuration
UBOOL ASPresDetector::Tick(FLOAT DeltaTime, ELevelTick TickType)
{
    if (!AActor::Tick(DeltaTime, TickType))
        return 0;
    bDamageable = !bDetected;
    if (InteractionObj) {
        if (bDetected) {
            if (!InteractionObj->bPresenceDetected && fDetectionTime > 0.0f
                && fWarningDuration + fDetectionTime >= GetLevel()->TimeSeconds)
                InteractionObj->eventChangePresenceDetected(1);
        } else if (InteractionObj->bPresenceDetected
                   && fDetectionTime + fWarningDuration < GetLevel()->TimeSeconds) {
            InteractionObj->eventChangePresenceDetected(0);
        }
    }
    if (Role == ROLE_Authority) {
        ASBasePawn *First = DetectedPawn[0];
        ASBasePawn *Second = DetectedPawn[1];
        if ((DetectionPeriod == 0.0f || fLastScanTime + DetectionPeriod < Level->TimeSeconds)
            && DetectPawns()) {
            bool bNewPawn = false;
            if (First != DetectedPawn[0] && DetectedPawn[0]) {
                bNewPawn = true;
                ((ASPlayerController *)DetectedPawn[0]->Controller)
                    ->eventAddMessageOnHud(HUDMSG_Detected);
            }
            if (Second != DetectedPawn[1] && DetectedPawn[1]) {
                bNewPawn = true;
                ((ASPlayerController *)DetectedPawn[1]->Controller)
                    ->eventAddMessageOnHud(HUDMSG_Detected);
            }
            if (bNewPawn) {
                eventAddOnHud();
                ((ASGameInfo *)Level->Game)
                    ->eventBroadcastTeamLocalizedMessage(TEAM_Defense, ASGameMessages::StaticClass(),
                                                         GAMEMSG_PresenceDetected, 0, 0, 0);
            }
            fDetectionTime = GetLevel()->TimeSeconds;
            bDetected = 1;
        } else if ((DetectedPawn[0] || DetectedPawn[1])
                   && GetLevel()->TimeSeconds - fDetectionTime > fWarningDuration) {
            DetectedPawn[0] = 0;
            DetectedPawn[1] = 0;
            eventRemoveFromHud();
            bDetected = 0;
        }
    }
    return 1;
}

// The link reads the functions below as context. Other sources record them.
struct ASInteractObject_eventChangePresenceDetected_Parms {
    UBOOL _b;
};

struct ASPlayerController_eventAddMessageOnHud_Parms {
    INT Message;
};

struct ASGameInfo_eventBroadcastTeamLocalizedMessage_Parms {
    BYTE Team;
    UClass *MessageClass;
    INT Switch;
    APlayerReplicationInfo *RelatedPRI_1;
    APlayerReplicationInfo *RelatedPRI_2;
    UObject *OptionalObject;
};

// ASInteractObject::eventChangePresenceDetected (0x1bd9c0)
__declspec(noinline) void ASInteractObject::eventChangePresenceDetected(UBOOL _b)
{
    ASInteractObject_eventChangePresenceDetected_Parms Parms;
    Parms._b = _b;
    ProcessEvent(FindFunctionChecked(NAME_ChangePresenceDetected, 0), &Parms, 0);
}

// ASPlayerController::eventAddMessageOnHud (0x1a2ed0)
__declspec(noinline) void ASPlayerController::eventAddMessageOnHud(INT Message)
{
    ASPlayerController_eventAddMessageOnHud_Parms Parms;
    Parms.Message = Message;
    ProcessEvent(FindFunctionChecked(NAME_AddMessageOnHud, 0), &Parms, 0);
}

// ASBasicGamePlayObject::eventAddOnHud (0x1bd9a0)
__declspec(noinline) void ASBasicGamePlayObject::eventAddOnHud()
{
    ProcessEvent(FindFunctionChecked(NAME_AddOnHud, 0), 0, 0);
}

// ASBasicGamePlayObject::eventRemoveFromHud (0x1bd980)
__declspec(noinline) void ASBasicGamePlayObject::eventRemoveFromHud()
{
    ProcessEvent(FindFunctionChecked(NAME_RemoveFromHud, 0), 0, 0);
}

// ASGameInfo::eventBroadcastTeamLocalizedMessage (0x1a2c70)
__declspec(noinline) void ASGameInfo::eventBroadcastTeamLocalizedMessage(
    BYTE Team, UClass *MessageClass, INT Switch, APlayerReplicationInfo *RelatedPRI_1,
    APlayerReplicationInfo *RelatedPRI_2, UObject *OptionalObject)
{
    ASGameInfo_eventBroadcastTeamLocalizedMessage_Parms Parms;
    Parms.Team = Team;
    Parms.MessageClass = MessageClass;
    Parms.Switch = Switch;
    Parms.RelatedPRI_1 = RelatedPRI_1;
    Parms.RelatedPRI_2 = RelatedPRI_2;
    Parms.OptionalObject = OptionalObject;
    ProcessEvent(FindFunctionChecked(NAME_BroadcastTeamLocalizedMessage, 0), &Parms, 0);
}

// ASPresDetector::DetectPawns: makes the scan heard and remembers up to two attackers within the
// radius that move faster than the detector's threshold and that nothing hides
UBOOL ASPresDetector::DetectPawns()
{
    INT Count = 0;
    if (bChaffed)
        return 0;
    fLastScanTime = Level->TimeSeconds;
    FLOAT MinSpeedSquared = VitesseMin * VitesseMin;
    for (AController *C = Level->ControllerList; C; C = C->nextController)
        if (C->bIsPlayer)
            C->CheckHearSound(this, 1, Snd_ScanPresDec,
                              FVector(1.0f, fDetectionRadius * 2.0f, 1.0f),
                              fDetectionRadius * 2.0f, 1, 0);
    for (INT i = 0; i < GetLevel()->Pawns.Num(); i++) {
        ASBasePawn *Pawn = (ASBasePawn *)GetLevel()->Pawns(i);
        if (!Pawn || !IsKindOf(Pawn, ASPawnAttaque::StaticClass()))
            continue;
        if ((Pawn->Location - Location).SizeSquared() < fDetectionRadius * fDetectionRadius) {
            FLOAT SpeedSquared;
            if (Pawn->Velocity.Z > 0.0f)
                SpeedSquared = Pawn->Velocity.SizeSquared();
            else
                SpeedSquared = Pawn->Velocity.X * Pawn->Velocity.X
                    + Pawn->Velocity.Y * Pawn->Velocity.Y;
            if (SpeedSquared > MinSpeedSquared) {
                FCheckResult Hit = TraceBone(Pawn->Location, Location, false, false);
                if (Hit.Actor == Pawn || (Hit.Time == 1.0f && !Hit.Actor)) {
                    DetectedPawn[Count++] = Pawn;
                    if (Count > 1)
                        return 1;
                }
            }
        }
    }
    return bool(Count > 0);
}

// Scaffolding for the link, not part of the units.
void Driver_PresenceEvents(ASGameInfo *Game, BYTE Team, INT Switch, UObject *Object)
{
    Game->eventBroadcastTeamLocalizedMessage(Team, ASGameMessages::StaticClass(), Switch, 0, 0,
                                             Object);
}

UBOOL Driver_DetectPawns(ASPresDetector *Detector)
{
    return Detector->ASPresDetector::DetectPawns();
}
