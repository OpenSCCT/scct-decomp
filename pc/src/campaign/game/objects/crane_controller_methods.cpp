// crane_controller_methods.cpp -- AECraneController: the crane that lifts the missile
#include <math.h>
#include "../../level/level.h"
#include "../../object/class.h"
#include "crane_controller.h"
#include "../interactions/interact_object.h"
#include "../player/echelon_player_controller.h"
#include "crane_controller_stick.h"
#include "cruise_missile.h"
#include "part_meshes.h"
#include "volume_trigger.h"

// AECraneController::CollectStaticMeshes: overrides the virtual function in slot 143. Adds the mesh
// of the chains.
UBOOL AECraneController::CollectStaticMeshes(TArray<UStaticMesh *> &sm, const FZoneBits *_zonebits)
{
    if (AEGameplayObject::CollectStaticMeshes(sm, _zonebits)) {
        AddUsedMesh(ChainMesh, sm);
        return 1;
    }
    return 0;
}

// PlaceBeam: moves the beam along its rail, not farther than the two limits. The name is invented.
void PlaceBeam(AEGameplayObject *Beam, FVector Place, const FLOAT &Lowest, const FLOAT &Highest)
{
    Place.X = Place.Z = 0;
    Place.Y = Clamp(Place.Y, Lowest, Highest);
    Beam->SetRelativeLocation(Place);
    Beam->SetRelativeRotation(FRotator(0, 0, 0));
}

// AECraneController::RefreshAllParts: overrides the virtual function in slot 168. Hangs the parts
// on each other.
void AECraneController::RefreshAllParts()
{
    if (CraneArm && CraneBeam) {
        CraneArm->SetBase(0);
        CraneArm->SetBase(CraneBeam);
        {
            AEGameplayObject *Part = CraneArm;
            PlaceBeam(Part, Part->RelativeLocation, -BeamHalfLength, BeamHalfLength);
        }
    }
    if (CraneClaw && CraneArm) {
        CraneClaw->SetBase(0);
        CraneClaw->SetBase(CraneArm);
        FVector Place = CraneClaw->RelativeLocation;
        Place.X = Place.Y = 0;
        Place.Z = Clamp(Place.Z, -CableLengthMax, -CableLengthMin);
        CraneClaw->SetRelativeLocation(Place);
        CraneClaw->SetRelativeRotation(FRotator(0, 0, 0));
    }
    if (CruiseMissile && CraneClaw) {
        CruiseMissile->SetBase(0);
        CruiseMissile->SetBase(CraneClaw);
        FVector Place = CruiseMissile->RelativeLocation;
        Place.X = 30.0f;
        Place.Y = 0;
        Place.Z = -128.0f;
        CruiseMissile->SetRelativeLocation(Place);
        CruiseMissile->SetRelativeRotation(FRotator(0, 0, 0));
    }
}

// AECraneController::PostBeginPlay: overrides the virtual function in slot 81. Makes the chains of
// the claw.
void AECraneController::PostBeginPlay()
{
    AEGameplayObject::PostBeginPlay();
    BeamInitialLocation = CraneBeam->Location;
    if (!Chains) {
        Chains = Cast<AEGameplayObject>(XLevel->SpawnActor(
            AEGameplayObject::StaticClass(), NAME_None, Location, Rotation, 0, 0, 0, CraneArm));
        Chains->SetBase(CraneArm);
        Chains->SetRelativeLocation(FVector(-0.706f, 0, -50.75f));
        Chains->SetRelativeRotation(FRotator(0, 0, 0));
        Chains->SetStaticMesh(ChainMesh);
        Chains->bDamageable = 0;
        Chains->SetDrawScale3D(FVector(1.0f, 1.0f, CraneClaw->RelativeLocation.Z + 40.0f));
    }
}
