// versus_gren_launcher_quick_use.cpp -- throws a grenade to the ground at the player's feet
#include "versus_sbase_launchers_layout.h"

enum PawnType { SPAWNOFFENSE, SPAWNDEFENSE };

enum {
    TRACE_QuickLaunch = 0x86,       // names invented
    QUICKLAUNCH_Pitch = -15000
};

// The name is invented.
inline USPersistentData *GetPersistentData() { return GGlobalContext->PersistentData; }

// Whether something stands between two places. Name invented.
__forceinline UBOOL IsBlocked(AActor *Here, AActor *Source, const FVector &End,
                              const FVector &Start, const FVector &Extent)
{
    FCheckResult Hit(1.0f, 0);
    Here->GetLevel()->SingleLineCheck(Hit, Source, End, Start, TRACE_QuickLaunch, Extent);
    return Hit.Time < 1.0f;
}

struct ASGadget_eventUse_Parms {
    FLOAT Value;
};

// ASGadget::eventUse
inline void ASGadget::eventUse(FLOAT Value)
{
    ASGadget_eventUse_Parms Parms;
    Parms.Value = Value;
    ProcessEvent(FindFunctionChecked(NAME_Use, 0), &Parms, 0);
}

// SBase.SGadGrenLauncher.QuickUse: drops a grenade from the hand of an attacker, or from the
// weapon where the hand is inside a wall, and from the weapon of a defender. A launcher that
// cannot do this is used as usual.
void ASGadGrenLauncher::execQuickUse(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;

    INT NumTut, NumTeam;
    if (CanQuickLaunch) {
        if (Level->TimeSeconds - LastUsed < RefireRate)
            return;
        if (Charge <= 0 && !GetPersistentData()->eventCurLevelIsTutorial(NumTut, NumTeam))
            return;

        LastUsed = Level->TimeSeconds;
        ASBasePawn *Pawn = (ASBasePawn *)Owner;
        if (!Pawn)
            return;
        FRotator Direction;
        if (Pawn->SPawnType == SPAWNOFFENSE) {
            FCoords Coords;
            INT Bone = ((USkeletalMeshInstance *)Pawn->MeshInstance)->MatchRefBone(NAME_B_R_Hand);
            Coords = ((USkeletalMeshInstance *)Pawn->MeshInstance)->GetBoneCoords(Bone, 1);
            FVector Start = Coords.Origin - FVector(0, 0, 10.0f);
            FVector Extent(15.0f, 15.0f, 15.0f);
            if (IsBlocked(this, Pawn, Start, Pawn->Location, Extent)) {
                if (!Pawn->MyWeapon)
                    return;
                Pawn->MyWeapon->Mesh->MeshGetInstance(Pawn->MyWeapon);
                Bone = ((USkeletalMeshInstance *)Pawn->MyWeapon->MeshInstance)
                           ->MatchRefBone(NAME_FX);
                if (Bone >= 0)
                    Coords = ((USkeletalMeshInstance *)Pawn->MyWeapon->MeshInstance)
                                 ->GetBoneCoords(Bone, 1);
                else
                    Coords = ((USkeletalMeshInstance *)Pawn->MyWeapon->MeshInstance)
                                 ->GetBoneCoords(0, 1);
                Start = Coords.Origin + FVector(0, 0, 5.0f);
            }
            Direction =
                ((USkeletalMeshInstance *)Pawn->MeshInstance)->GetBoneRotation(Bone, 0);
            Direction.Pitch = QUICKLAUNCH_Pitch;
            eventThrowGren(Pawn->bQuickGadgetHasBegun ? -200 : 20, Start, Direction, 1);
        } else {
            if (!Pawn->MyWeapon)
                return;
            Pawn->MyWeapon->Mesh->MeshGetInstance(Pawn->MyWeapon);
            FCoords Coords;
            INT Bone =
                ((USkeletalMeshInstance *)Pawn->MyWeapon->MeshInstance)->MatchRefBone(NAME_FX);
            if (Bone >= 0)
                Coords = ((USkeletalMeshInstance *)Pawn->MyWeapon->MeshInstance)
                             ->GetBoneCoords(Bone, 1);
            else
                Coords = ((USkeletalMeshInstance *)Pawn->MyWeapon->MeshInstance)
                             ->GetBoneCoords(0, 1);
            Direction = ((ASPlayerController *)Pawn->Controller)->MyDesiredRotation;
            Direction.Pitch = QUICKLAUNCH_Pitch;
            eventThrowGren(1, Coords.Origin + FVector(0, 0, 5.0f), Direction, 1);
        }
        eventDecCharge(1);
    } else {
        eventUse(1.0f);
    }
}

// Scaffolding for the link, not part of the unit.
typedef void (ASGadGrenLauncher::*GrenNative)(FFrame &Stack, RESULT_DECL);
void EscapeNative(GrenNative);
void Driver_QuickUse()
{
    EscapeNative(&ASGadGrenLauncher::execQuickUse);
}
