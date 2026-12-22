// versus_tazer_launcher_use_bullet_set.cpp -- the shot of the tazer launcher
#include "versus_tazer_launcher_layout.h"

// Units of FRotator in a radian.
#define ROTATOR_PER_RADIAN (65535.0f / (2.0f * 3.1415926535897932f))

// FVector::Rotation, 0x500c0
FRotator FVector::Rotation()
{
    FRotator R;
    R.Yaw = (INT)(appAtan2(Y, X) * ROTATOR_PER_RADIAN);
    R.Pitch = (INT)(appAtan2(Z, appSqrt(X * X + Y * Y)) * ROTATOR_PER_RADIAN);
    R.Roll = 0;
    return R;
}

// AActor::SpawnTagged, 0x920b0: the name is invented. A zero tag leaves the class's own tag in place.
AActor *AActor::SpawnTagged(UClass *SpawnClass, AActor *SpawnOwner, FName SpawnTag,
                            FVector SpawnLocation, FRotator SpawnRotation)
{
    AActor *Spawned = SpawnClass ? GetLevel()->SpawnActor(SpawnClass, NAME_None, SpawnLocation,
                                                          SpawnRotation, 0, 0, 0, SpawnOwner,
                                                          Instigator)
                                 : 0;
    if (Spawned && SpawnTag != NAME_None)
        Spawned->Tag = SpawnTag;
    return Spawned;
}

struct ASPlayerController_eventForceRotateTo_Parms {
    FRotator Rot;
    INT      Side;
    INT      Step;
};

// ASPlayerController::eventForceRotateTo, inline as every script event
__forceinline void ASPlayerController::eventForceRotateTo(FRotator Rot, INT Side, INT Step)
{
    ASPlayerController_eventForceRotateTo_Parms Parms;
    Parms.Rot = Rot;
    Parms.Side = Side;
    Parms.Step = Step;
    ProcessEvent(FindFunctionChecked(NAME_ForceRotateTo, 0), &Parms, 0);
}

// An angle between -32768 and 32767. Name invented.
inline INT NormalizeAngle(INT Angle)
{
    Angle &= 0xffff;
    if (Angle > 0x7fff)
        Angle -= 0x10000;
    return Angle;
}

enum { TRACE_Shot = 0x86 };        // the flags of the trace, name invented

// ASGadTazerLauncher::execUseBulletSet: every player hears the shot. Each pawn in range, near the
// line of the weapon and in sight of it is hit and gets an emitter that joins it to the shooter.
// Without a hit the emitter shows a shot that missed, otherwise the shooter turns to the last pawn.
void ASGadTazerLauncher::execUseBulletSet(FFrame &Stack, void *const Result)
{
    Stack.Code++;

    for (AController *C = Level->ControllerList; C; C = C->nextController) {
        if (C->bIsPlayer)
            C->CheckHearSound(Owner, 1, FireSound, FVector(1.5f, 150.0f, 1.0f), 150.0f, 1, 0);
    }

    ASBasePawn *Shooter = (ASBasePawn *)Owner;
    if (!Shooter || !Shooter->MyWeapon)
        return;

    Shooter->MyWeapon->Mesh->MeshGetInstance(Shooter->MyWeapon);
    INT Bone = ((USkeletalMeshInstance *)Shooter->MyWeapon->MeshInstance)->MatchRefBone(NAME_FX);
    FCoords Muzzle;
    if (Bone >= 0)
        Muzzle = ((USkeletalMeshInstance *)Shooter->MyWeapon->MeshInstance)->GetBoneCoords(Bone, 1);
    else
        Muzzle = ((USkeletalMeshInstance *)Shooter->MyWeapon->MeshInstance)->GetBoneCoords(0, 1);

    FVector Start = Muzzle.Origin - Muzzle.XAxis * 50.0f;
    FVector TraceStart = Muzzle.Origin - Muzzle.XAxis * 40.0f;
    FVector Extent(15.0f, 15.0f, 15.0f);
    ASTazerEmitter *Emitter = 0;
    for (INT i = 0; i < GetLevel()->DynamicActors.Num(); i++) {
        ASBasePawn *Other = (ASBasePawn *)GetLevel()->DynamicActors(i);
        if (!Other)
            continue;
        FVector Target = Other->Location;
        UBOOL bLying = Other->bLyingOnGround;
        if (bLying)
            Target.Z -= Other->CollisionHeight * 0.95;
        else if (!Other->bIsCrouched)
            Target.Z += 25.0f;
        if (Other->Health > 0 && Other != Shooter && !Other->m_AttackedBy
            && !Other->bStickyShocking) {
            FLOAT Distance = (Target - Start).Size();
            if (Distance < fBulletRange) {
                FLOAT Aim = Muzzle.XAxis | (Target - Start).SafeNormal();
                FLOAT Limit = appCos((fBulletRange - Distance) * 0.01f * 0.345 + 0.35);
                if (Aim > Limit) {
                    if (bLying)
                        Target.Z += 20.0f;
                    FCheckResult Hit(1.0f);
                    GetLevel()->SingleLineCheck(Hit, this, Target, TraceStart, TRACE_Shot, Extent);
                    if (Hit.Time == 1.0f) {
                        eventDamagePawn(Other, Shooter, Target, Shooter->Location, -10);
                        Emitter = (ASTazerEmitter *)SpawnTagged(
                            ASTazerEmitter::StaticClass(), Owner, NAME_None, Muzzle.Origin,
                            (Target - Shooter->Location).Rotation());
                        Emitter->PawnOwner = (ASPAWNDEFENSE *)Owner;
                        Emitter->PawnTarget = Other;
                    }
                }
            }
        }
    }

    if (!Emitter) {
        Emitter = (ASTazerEmitter *)SpawnTagged(ASTazerEmitter::StaticClass(), Owner, NAME_None,
                                                Muzzle.Origin, Muzzle.XAxis.Rotation());
        Emitter->PawnOwner = (ASPAWNDEFENSE *)Owner;
        Emitter->PawnTarget = (ASBasePawn *)Owner;
        return;
    }

    ASBasePawn *Victim = Emitter->PawnTarget;
    FRotator Direction = (Victim->Location - Shooter->Location).Rotation();
    FRotator Turn(NormalizeAngle(Direction.Pitch), Direction.Yaw, 0);
    Turn.Yaw = NormalizeAngle(Turn.Yaw);
    ((ASPlayerController *)Shooter->Controller)->eventForceRotateTo(
        Turn,
        ((Victim->Location - Shooter->Location).SafeNormal() ^ Muzzle.XAxis).Z < 0.0f ? 1 : -1,
        3);
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void EscapeNative(void (ASGadTazerLauncher::*)(FFrame &, void *const));
void Driver_TazerLauncher()
{
    EscapeNative(&ASGadTazerLauncher::execUseBulletSet);
}
