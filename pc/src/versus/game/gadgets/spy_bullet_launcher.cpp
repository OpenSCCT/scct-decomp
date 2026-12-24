// spy_bullet_launcher.cpp -- a spy bullet's flight and what it hits
//

#define VERSUS_CHECK_RESULT_CLEARS
#define VERSUS_IS_A_CALL __declspec(noinline)
#define VERSUS_ROTATION_ELSEWHERE
#include "spy_bullet_events.h"
#include "../../math/core_math.h"

enum { TRACE_Bullet = 0xc10bf };            // name invented
enum { MESSAGE_SpyBulletHit = 13 };         // name invented

// FAKEMATCH: the original is UObject::IsA (0x92b40), which the link expands at these calls
__forceinline UBOOL IsAHere(AActor *Actor, UClass *SomeBase)
{
    if (!SomeBase || Actor->GetClass() == SomeBase)
        return 1;
    return Actor->GetClass()->PrimeProduct % SomeBase->Prime == 0;
}

// SBase.SSpyBulletLauncher.ThrowBullet: traces the bullet's flight. A pawn it hits is told, a wall
// it hits gets a marker.
void ASSpyBulletLauncher::execThrowBullet(FFrame &Stack, RESULT_DECL)
{
    P_GET_VECTOR(GrOrigin);
    P_GET_VECTOR(GrRotation);
    P_FINISH;

    APawn *Pawn = (APawn *)Owner;
    FCheckResult Hit;
    FCheckResult *Check = &Hit;
    GetLevel()->SingleLineCheck(Hit, Pawn, GrRotation, GrOrigin, TRACE_Bullet, GMath_Zero);
    ASPlayerController *PC = (ASPlayerController *)Pawn->Controller;
    for (; Check; Check = Check->Next) {
        if (!Check->Actor || IsAHere(Check->Actor, AMover::StaticClass()))
            return;
        if (IsAHere(Check->Actor, ASBasePawn::StaticClass())) {
            ASBasePawn *HitPawn = (ASBasePawn *)Check->Actor;
            if (HitPawn->Health <= 0)
                return;
            ((ASBasePawnEvents *)(UObject *)HitPawn)->eventHitBySpyBullet(0);
            PC->CheckHearSound(Owner, 1, HitPawnSound, FVector(1.0f, 100.0f, 1.0f), 100.0f, 1, 0);
            if (Check->Actor->IsA(ASPAWNDEFENSE::StaticClass()))
                ((ASGameInfo *)(UObject *)Level->Game)
                    ->eventBroadcastTeamLocalizedMessage(0, ASGameMessages::StaticClass(),
                                                         MESSAGE_SpyBulletHit, 0, 0, 0);
            for (AController *C = Level->ControllerList; C; C = C->nextController) {
                if (C->bIsPlayer)
                    C->CheckHearSound(Owner, 1, FireSound, FVector(1.0f, 100.0f, 1.0f), 100.0f, 1,
                                      0);
            }
            if (IsAHere(Check->Actor, ASPAWNDEFENSE::StaticClass())
                && ((ASPAWNDEFENSE *)Check->Actor)->bSpyBulletOn) {
                for (INT i = 0; i < GetLevel()->Actors.Num(); i++) {
                    ASProjMarqueurSpy *Marker = (ASProjMarqueurSpy *)GetLevel()->Actors(i);
                    if (Marker && IsAHere(Marker, ASProjMarqueurSpy::StaticClass())
                        && (Marker->Location - Check->Actor->Location).Size()
                               < Marker->fDetectionRadius)
                        Marker->eventRemoveActorInList((ASPAWNDEFENSE *)Check->Actor);
                }
            }
            break;
        }
        if (!IsAHere(Check->Actor, ASLaserProjector::StaticClass())) {
            SpawnTagged(ASProjMarqueurSpy::StaticClass(), Owner, NAME_None, Check->Location,
                        Check->Normal.Rotation());
            PC->CheckHearSound(Owner, 1, HitWallSound, FVector(1.0f, 100.0f, 1.0f), 100.0f, 1, 0);
            eventLocalMessage(MessageOnWall, 3.0f);
            for (AController *C = Level->ControllerList; C; C = C->nextController) {
                if (C->bIsPlayer)
                    C->CheckHearSound(Owner, 1, FireSound, FVector(1.0f, 100.0f, 1.0f), 100.0f, 1,
                                      0);
            }
            break;
        }
    }
    if (!Check)
        return;
    Charge--;
    bNetDirty = 1;
}

// Scaffolding for the link, not part of the unit.
typedef void (ASSpyBulletLauncher::*BulletNative)(FFrame &Stack, RESULT_DECL);
void EscapeNative(BulletNative);
void Driver_ThrowBullet()
{
    EscapeNative(&ASSpyBulletLauncher::execThrowBullet);
}

// Never a unit of its own: retail's script events are recorded elsewhere as thunks.

// The link reads the functions below as context. Other sources record them.

struct ASProjMarqueurSpy_eventRemoveActorInList_Parms {
    ASPAWNDEFENSE *ActorToRemove;
};

struct ASGameInfo_eventBroadcastTeamLocalizedMessage_Parms {
    BYTE Team;
    UClass *MessageClass;
    INT Switch;
    APlayerReplicationInfo *RelatedPRI_1;
    APlayerReplicationInfo *RelatedPRI_2;
    UObject *OptionalObject;
};

struct ASBasePawn_eventHitBySpyBullet_Parms {
    INT Team;
};

// FAKEMATCH: the original is ASProjMarqueurSpy::eventRemoveActorInList, 0x1a2c40
__declspec(noinline) void ASProjMarqueurSpy::eventRemoveActorInList(ASPAWNDEFENSE *ActorToRemove)
{
    ASProjMarqueurSpy_eventRemoveActorInList_Parms Parms;
    Parms.ActorToRemove = ActorToRemove;
    ProcessEvent(FindFunctionChecked(NAME_RemoveActorInList, 0), &Parms, 0);
}

// FAKEMATCH: the original is ASGameInfo::eventBroadcastTeamLocalizedMessage, 0x1a2c70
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

// FAKEMATCH: the original is ASBasePawn::eventHitBySpyBullet, 0x1a2cc0
__declspec(noinline) void ASBasePawnEvents::eventHitBySpyBullet(INT Team)
{
    ASBasePawn_eventHitBySpyBullet_Parms Parms;
    Parms.Team = Team;
    ProcessEvent(FindFunctionChecked(NAME_HitBySpyBullet, 0), &Parms, 0);
}

// Scaffolding for the link, not part of the unit.
void Driver_SpyBulletEvents(UObject **O, INT *I, APlayerReplicationInfo **P, ASPAWNDEFENSE **D)
{
    ((ASProjMarqueurSpy *)O[0])->eventRemoveActorInList(D[0]);
    ((ASProjMarqueurSpy *)O[1])->eventRemoveActorInList(D[1]);
    ((ASGameInfo *)O[2])->eventBroadcastTeamLocalizedMessage(I[0], (UClass *)O[3], I[1], P[0],
                                                             P[1], O[4]);
    ((ASGameInfo *)O[5])->eventBroadcastTeamLocalizedMessage(I[2], (UClass *)O[6], I[3], P[2],
                                                             P[3], O[7]);
    ((ASBasePawnEvents *)O[8])->eventHitBySpyBullet(I[4]);
    ((ASBasePawnEvents *)O[9])->eventHitBySpyBullet(I[5]);
}
