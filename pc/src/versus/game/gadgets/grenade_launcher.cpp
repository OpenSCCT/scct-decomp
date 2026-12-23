// grenade_launcher.cpp -- throws a grenade from the weapon of the player
#define VERSUS_VECTOR_CALL       __declspec(noinline)
#define VERSUS_SCALE_VECTOR_CALL __declspec(noinline)
#define VERSUS_IS_A_CALL         __declspec(noinline)
#define VERSUS_SCALE_VECTOR_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_SUBTRACT_CALLED   // retail calls the copy out of line
#include "launchers_layout.h"

// Retail calls this copy here; the link would expand it.
__declspec(noinline) inline FVector operator*(FLOAT Scale, const FVector &V)
{
    return FVector(V.X * Scale, V.Y * Scale, V.Z * Scale);
}

// Retail calls this copy here; the link would expand it.
__declspec(noinline) inline FVector FVector::operator-(const FVector &V) const
{
    return FVector(X - V.X, Y - V.Y, Z - V.Z);
}

enum PawnType { SPAWNOFFENSE, SPAWNDEFENSE };

// The name is invented.
inline USPersistentData *GetPersistentData() { return GGlobalContext->PersistentData; }

// SBase.SGadGrenLauncher.UseGren: throws a grenade from the muzzle of the weapon, along it for an
// attacker and along the view for a defender
void ASGadGrenLauncher::execUseGren(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Force);
    P_FINISH;

    INT NumTut, NumTeam;
    ASBasePawn *Pawn = (ASBasePawn *)Owner;
    if (!Pawn->WeaponLoaded)
        return;
    if (Level->TimeSeconds - LastUsed < RefireRate)
        return;
    if (Charge <= 0 && !GetPersistentData()->eventCurLevelIsTutorial(NumTut, NumTeam)) {
        if (GetLevel()->Engine->Audio)
            GetLevel()->Engine->Audio->PlaySound(this, 1, SND_EmptyCharge, Location, 1.0f, 100.0f,
                                                 1.0f, 0, 0, 0, -1);
        return;
    }

    LastUsed = Level->TimeSeconds;
    if (Pawn->MyWeapon && Pawn->MyWeapon->Mesh
        && Pawn->MyWeapon->Mesh->IsA(USkeletalMesh::StaticClass())) {
        Pawn->MyWeapon->Mesh->MeshGetInstance(Pawn->MyWeapon);
        INT Bone = ((USkeletalMeshInstance *)Pawn->MyWeapon->MeshInstance)->MatchRefBone(NAME_FX);
        FCoords Coords;
        if (Bone >= 0)
            Coords = ((USkeletalMeshInstance *)Pawn->MyWeapon->MeshInstance)
                         ->GetBoneCoords(Bone, 1);
        else
            Coords = ((USkeletalMeshInstance *)Pawn->MyWeapon->MeshInstance)->GetBoneCoords(0, 1);
        if (Pawn->SPawnType == SPAWNOFFENSE) {
            FRotator BoneRot;
            if (Bone >= 0)
                BoneRot = ((USkeletalMeshInstance *)Pawn->MyWeapon->MeshInstance)
                              ->GetBoneRotation(Bone, 0);
            else
                BoneRot = FRotator(0, 0, 0);
            FRotator Direction = BoneRot;
            eventThrowGren(Force, Coords.Origin - 10.0f * Direction.Vector(), Direction, 0);
        } else {
            ASPlayerController *Player = (ASPlayerController *)Pawn->Controller;
            eventThrowGren(Force, Coords.Origin - 40.0f * Player->MyDesiredRotation.Vector(),
                           Player->MyDesiredRotation, 0);
        }
        eventDecCharge(1);
    }
}

// Scaffolding for the link, not part of the unit.
typedef void (ASGadGrenLauncher::*GrenNative)(FFrame &Stack, RESULT_DECL);
void EscapeNative(GrenNative);
void Driver_UseGren()
{
    EscapeNative(&ASGadGrenLauncher::execUseGren);
}
