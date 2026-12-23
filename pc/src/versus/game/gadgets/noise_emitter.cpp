// noise_emitter.cpp -- fires the launcher of the noise emitters
#define VERSUS_CHECK_RESULT_CLEARS
#define VERSUS_SCALE_VECTOR_CALL __declspec(noinline)
#define VERSUS_IS_A_CALL __declspec(noinline)
#define VERSUS_ROTATION_ELSEWHERE
#define VERSUS_SCALE_VECTOR_CALLED   // retail calls the copy out of line
#include "launchers_layout.h"

// Retail calls this copy here; the link would expand it.
__declspec(noinline) inline FVector operator*(FLOAT Scale, const FVector &V)
{
    return FVector(V.X * Scale, V.Y * Scale, V.Z * Scale);
}

enum { TRACE_StickySurface = 0xc10bf };     // name invented

// FAKEMATCH: the original is UObject::IsA (0x92b40), which the link expands at these calls
__forceinline UBOOL IsAHere(AActor *Actor, UClass *SomeBase)
{
    if (!SomeBase || Actor->GetClass() == SomeBase)
        return 1;
    return Actor->GetClass()->PrimeProduct % SomeBase->Prime == 0;
}

// SBase.SGadNoiseEmitter.UseEmitter: traces from the muzzle of the weapon to a wall, or to an
// object that lets things stick to it, and spawns an emitter there
void ASGadNoiseEmitter::execUseEmitter(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;

    ASBasePawn *Pawn = (ASBasePawn *)Owner;
    if (!Pawn->WeaponLoaded)
        return;
    if (Level->TimeSeconds - LastUsed < RefireRate)
        return;
    if (Charge <= 0) {
        if (GetLevel()->Engine->Audio)
            GetLevel()->Engine->Audio->PlaySound(this, 1, SND_EmptyCharge, Location, 1.0f, 100.0f,
                                                 1.0f, 0, 0, 0, -1);
        return;
    }
    if (!Pawn->MyWeapon)
        return;

    Pawn->MyWeapon->Mesh->MeshGetInstance(Pawn->MyWeapon);
    INT Bone = ((USkeletalMeshInstance *)Pawn->MyWeapon->MeshInstance)->MatchRefBone(NAME_FX);
    FCoords Coords = ((USkeletalMeshInstance *)Pawn->MyWeapon->MeshInstance)
                         ->GetBoneCoords(Bone < 0 ? 0 : Bone, 1);
    FVector Start = Coords.Origin - Coords.XAxis * 10.0f;
    // The trace has a block of its own: retail reuses the stack of what it declares.
    {
        FVector End = Start + MaxLaunchDist * Coords.XAxis;
        FCheckResult Hit;
        FCheckResult *Check = &Hit;
        GetLevel()->SingleLineCheck(Hit, Pawn, End, Start, TRACE_StickySurface, GMath_Zero);
        for (; Check; Check = Check->Next) {
            AActor *Actor = Check->Actor;
            if (!Actor)
                return;
            if ((Actor->bWorldGeometry && !Actor->IsA(ASBasicGamePlayObject::StaticClass()))
                || (IsAHere(Actor, ASBasicGamePlayObject::StaticClass())
                    && ((ASBasicGamePlayObject *)Actor)->eventAcceptStickableGPO())) {
                eventDecCharge(1);
                LastUsed = Level->TimeSeconds;
                Check->Normal =
                    (Check->Normal | Coords.XAxis) < 0.0f ? Check->Normal : -Check->Normal;
                eventSpawnNoiseEmitter(NoiseEmitterClass, Pawn, Check->Location,
                                       Check->Normal.Rotation(), Check->Actor);
                return;
            }
            if (!IsAHere(Check->Actor, ASLaserProjector::StaticClass()))
                return;
        }
    }
}

// Scaffolding for the link, not part of the unit.
typedef void (ASGadNoiseEmitter::*NoiseNative)(FFrame &Stack, RESULT_DECL);
typedef FVector (*ScaleVector)(FLOAT Scale, const FVector &V);
void EscapeNative(NoiseNative);
void EscapeScale(ScaleVector);
void Driver_UseEmitter()
{
    EscapeScale(&operator*);
    EscapeNative(&ASGadNoiseEmitter::execUseEmitter);
}
