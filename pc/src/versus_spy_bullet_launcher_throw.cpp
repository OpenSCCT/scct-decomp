// versus_spy_bullet_launcher_throw.cpp -- a spy bullet's flight and what it hits
//
// ULevel::SpawnActor was compiled with FName declared a structure, which its caller here follows.
struct FName;

#define VERSUS_CHECK_RESULT_CLEARS
#define VERSUS_IS_A_CALL __declspec(noinline)
#define VERSUS_ROTATION_ELSEWHERE
// The shared layout declares the zero vector a reference. Retail reads it as an imported object:
// the import changes how the compiler schedules the store before it.
#define GMath_Zero GMath_ZeroReference
#include "versus_spy_bullet_events.h"
#undef GMath_Zero

extern __declspec(dllimport) const FVector GMath_Zero;      // the zero vector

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
