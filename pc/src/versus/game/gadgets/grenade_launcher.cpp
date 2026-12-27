// grenade_launcher.cpp -- the grenade launcher: quick use and throwing a grenade from the weapon
// of the player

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

struct ASProjGrenade_eventLaunch_Parms {
    INT   Force;
    UBOOL bQuickLaunch;
};

// ASProjGrenade::eventLaunch
inline void ASProjGrenade::eventLaunch(INT Force, UBOOL bQuickLaunch)
{
    ASProjGrenade_eventLaunch_Parms Parms;
    Parms.Force = Force;
    Parms.bQuickLaunch = bQuickLaunch;
    ProcessEvent(FindFunctionChecked(NAME_Launch, 0), &Parms, 0);
}

// SBase.SGadGrenLauncher.ThrowGren: spawns the launcher's projectile and launches it
void ASGadGrenLauncher::execThrowGren(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Force);
    P_GET_VECTOR(GrOrigin);
    P_GET_ROTATOR(GrRotation);
    P_GET_UBOOL(QuickLaunch);
    P_FINISH;

    FVector Origin = GrOrigin;
    FRotator Direction = GrRotation;
    AActor *Thrower = Owner;
    UClass *GrenadeClass = ProjectileClass;
    if (GrenadeClass) {
        ASProjGrenade *Grenade = (ASProjGrenade *)GetLevel()->SpawnActor(
            GrenadeClass, NAME_None, Origin, Direction, 0, 0, 0, Thrower, Instigator);
        if (Grenade)
            Grenade->eventLaunch(Force, QuickLaunch);
    }
}

// Scaffolding for the link, not part of the units.
typedef void (ASGadGrenLauncher::*GrenNative)(FFrame &Stack, RESULT_DECL);
void EscapeNative(GrenNative);
void Driver_UseGren()
{
    EscapeNative(&ASGadGrenLauncher::execUseGren);
}

void Driver_ThrowGren()
{
    EscapeNative(&ASGadGrenLauncher::execThrowGren);
}

// Never a unit of its own. Retail has this function out of line at 0x1a3000, where it takes its
// arguments in registers, and its recorded source is script/event_parameter_thunks.cpp.

// The link reads the functions below as context. Other sources record them.

struct ASGadget_eventDecCharge_Parms {
    BYTE NbCharge;
};

// FAKEMATCH: the original is ASGadget::eventDecCharge, 0x1a3000
__declspec(noinline) void ASGadget::eventDecCharge(BYTE NbCharge)
{
    ASGadget_eventDecCharge_Parms Parms;
    Parms.NbCharge = NbCharge;
    ProcessEvent(FindFunctionChecked(NAME_DecCharge, 0), &Parms, 0);
}

// Scaffolding for the link: further callers of the event, as in retail.
void Driver_GadgetCharge(ASGadget **G)
{
    G[0]->eventDecCharge(1);
    G[1]->eventDecCharge(2);
}
