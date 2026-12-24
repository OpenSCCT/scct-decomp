// tazer_emitter_tick.cpp -- ASTazerEmitter::Tick

#include "defense_layout.h"

#pragma intrinsic(sqrt)

// SBase.STazerEmitter: 0x308 bytes
class ASTazerEmitter : public AEffects {
public:
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);

    ASPAWNDEFENSE *PawnOwner;
    ASBasePawn    *PawnTarget;
    FLOAT          LaserLenghtWithoutPawn;
    FLOAT          fDefaultLength;
};

typedef char SizeOfASTazerEmitter[sizeof(ASTazerEmitter) == 0x308 ? 1 : -1];

class UMesh {
public:
    UMeshInstance *MeshGetInstance(const AActor *Owner);
};

class USkeletalMeshInstance {
public:
    INT MatchRefBone(FName Name);
    FCoords GetBoneCoords(DWORD BoneIndex, UBOOL bForce);
};

// Names invented.
enum { TRACE_Tazer = 0x86 };
#define BEAM_WIDTH      15.0f
#define TRACE_SETBACK   30.0f       // the trace starts this far behind the muzzle

// The square root of a squared length, bracketed as a whole like the one in FVector::Size.
// Name invented.
inline FLOAT Root(FLOAT Value) { return ((FLOAT)sqrt(Value)); }

// ASTazerEmitter::Tick: stretches the beam from the muzzle of its owner's weapon to the pawn it
// hits. When the owner is also the target, the beam ends at what the weapon points at instead.
UBOOL ASTazerEmitter::Tick(FLOAT DeltaTime, ELevelTick TickType)
{
    if (!AActor::Tick(DeltaTime, TickType))
        return 0;
    if (PawnOwner && PawnTarget) {
        FCoords Coords;
        bHidden = 0;

        // guess: a local player sees MyWeapon in the hand of the owner, others see WeaponDummy.
        if (PawnOwner->Controller
            && Cast<UViewport>((UObject *)((APlayerController *)PawnOwner->Controller)->Player)
            && PawnOwner->MyWeapon) {
            if (PawnOwner->IsA(ASPAWNDEFENSE::StaticClass())) {
                PawnOwner->MyWeapon->Mesh->MeshGetInstance(PawnOwner->MyWeapon);
                INT Bone = ((USkeletalMeshInstance *)PawnOwner->MyWeapon->MeshInstance)
                               ->MatchRefBone(NAME_FX);
                if (Bone >= 0)
                    Coords = ((USkeletalMeshInstance *)PawnOwner->MyWeapon->MeshInstance)
                                 ->GetBoneCoords(Bone, 0);
                else
                    Coords = ((USkeletalMeshInstance *)PawnOwner->MyWeapon->MeshInstance)
                                 ->GetBoneCoords(0, 0);
            } else {
                Coords.Origin = PawnOwner->Location;
            }
        } else if (PawnOwner->WeaponDummy && PawnOwner->IsA(ASPAWNDEFENSE::StaticClass())) {
            PawnOwner->WeaponDummy->Mesh->MeshGetInstance(PawnOwner->WeaponDummy);
            INT Bone = ((USkeletalMeshInstance *)PawnOwner->WeaponDummy->MeshInstance)
                           ->MatchRefBone(NAME_FX);
            if (Bone >= 0)
                Coords = ((USkeletalMeshInstance *)PawnOwner->WeaponDummy->MeshInstance)
                             ->GetBoneCoords(Bone, 0);
            else
                Coords = ((USkeletalMeshInstance *)PawnOwner->WeaponDummy->MeshInstance)
                             ->GetBoneCoords(0, 0);
        } else {
            Coords.Origin = PawnOwner->Location;
        }
        GetLevel()->FarMoveActor(this, Coords.Origin, 0, 0, 0);

        if (PawnTarget == PawnOwner) {
            if (LaserLenghtWithoutPawn == 0.0) {
                FCheckResult Hit(1.0f, 0);
                GetLevel()->SingleLineCheck(Hit, this,
                                            Coords.Origin + Coords.XAxis * fDefaultLength,
                                            Coords.Origin - Coords.XAxis * TRACE_SETBACK,
                                            TRACE_Tazer,
                                            FVector(BEAM_WIDTH, BEAM_WIDTH, BEAM_WIDTH));
                if (Hit.Time != 1.0f) {
                    if (((Hit.Location - Coords.Origin) | Coords.XAxis) < 0.0f)
                        LaserLenghtWithoutPawn = 0.0f;
                    else
                        LaserLenghtWithoutPawn = (Hit.Location - Coords.Origin).Size();
                } else {
                    LaserLenghtWithoutPawn = fDefaultLength;
                }
            }
            SetB0(FVector(LaserLenghtWithoutPawn, BEAM_WIDTH, BEAM_WIDTH));
            Rotation = Coords.XAxis.Rotation();
        // FAKEMATCH: the original is probably a plain else. The link drops this test, which is
        // always true here, but weighs the code below it as less frequent and so calls the two
        // vector operators for the lying pawn, as retail does.
        } else if (PawnTarget != PawnOwner) {
            // The beam ends lower by the collision height on a pawn that lies on the ground.
            SetB0(FVector(1.0f, 0.0f, 0.0f)
                      * Root((Coords.Origin
                              - (PawnTarget->bLyingOnGround
                                     ? PawnTarget->Location
                                           - PawnTarget->CollisionHeight * GMath_UnitZ
                                     : PawnTarget->Location))
                                 .SizeSquared())
                  + FVector(0.0f, BEAM_WIDTH, BEAM_WIDTH));
            Rotation = ((PawnTarget->bLyingOnGround
                             ? PawnTarget->Location - PawnTarget->CollisionHeight * GMath_UnitZ
                             : PawnTarget->Location)
                        - Coords.Origin)
                           .Rotation();
        }
    }
    return 1;
}

// Scaffolding for the link, not part of the unit.
void Driver_TazerEmitterTick(ASTazerEmitter *Emitter, FVector *V)
{
    Emitter->ASTazerEmitter::Tick(V->X, LEVELTICK_All);
}

// Never a unit of its own. FVector::Rotation is recorded from math/coords_pivot_inverse.cpp, which
// also defines functions that other context files define.

// The link reads the functions below as context. Other sources record them.

extern "C" double __cdecl atan2(double Y, double X);
#pragma intrinsic(sqrt, atan2)

#define PI 3.1415926535897932f
#define MAXWORD 0xffff

// FVector::Rotation (retail 0x500c0)
FRotator FVector::Rotation()
{
    FRotator R;
    R.Yaw = (INT)((FLOAT)atan2(Y, X) * (FLOAT)MAXWORD / (2.f * PI));
    R.Pitch = (INT)((FLOAT)atan2(Z, (FLOAT)sqrt(X * X + Y * Y)) * (FLOAT)MAXWORD / (2.f * PI));
    R.Roll = 0;
    return R;
}
