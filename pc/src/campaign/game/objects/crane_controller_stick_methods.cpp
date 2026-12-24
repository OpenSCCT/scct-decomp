// crane_controller_stick_methods.cpp -- AECraneControllerStick: the stick and the lever of the
// crane
#include "../../engine/engine.h"
#include "../../level/level.h"
#include "../../object/class.h"
#include "../player/echelon_player_controller.h"
#include "crane_controller_stick.h"
#include "part_meshes.h"

// AECraneControllerStick::CollectStaticMeshes: overrides the virtual function in slot 143. Adds the
// meshes of the parts.
UBOOL AECraneControllerStick::CollectStaticMeshes(TArray<UStaticMesh *> &sm,
    const FZoneBits *_zonebits)
{
    if (AEGameplayObject::CollectStaticMeshes(sm, _zonebits)) {
        AEGameplayObject::CollectStaticMeshes(StickInfo, sm);
        AEGameplayObject::CollectStaticMeshes(LevelerInfo, sm);
        return 1;
    }
    return 0;
}

// AECraneControllerStick::GetStickValue: tilts one axis of the stick towards the key that is held.
// The stick goes back to the middle when no key is held.
void AECraneControllerStick::GetStickValue(INT &fStickAxis, const FLOAT &fKeyMovement,
    const FLOAT &fDelta)
{
    if (fKeyMovement > 0.2f)
        fStickAxis = (INT)(fStickAxis + fDelta * 4000.0f);
    else if (fKeyMovement < -0.2f)
        fStickAxis = (INT)(fStickAxis - fDelta * 4000.0f);
    else {
        FLOAT Axis = fStickAxis;
        if (Axis > 0.0f) {
            fStickAxis = (INT)(Axis - fDelta * 4000.0f);
            fStickAxis = Clamp(fStickAxis, 0, 5000);
        } else {
            fStickAxis = (INT)(Axis + fDelta * 4000.0f);
            fStickAxis = Clamp(fStickAxis, -5000, 0);
        }
    }
    fStickAxis = Clamp(fStickAxis, -5000, 5000);
}

// AECraneControllerStick::MoveLeveler: tilts the lever that lifts and lowers the claw.
void AECraneControllerStick::MoveLeveler(const UBOOL &bUp, const UBOOL &bDown, const FLOAT &delta)
{
    if (Leveler) {
        FRotator Tilt = Leveler->RelativeRotation;
        if (bUp && !bDown)
            Tilt.Pitch = (INT)(Tilt.Pitch + delta * 2500.0f);
        else if (!bUp && bDown)
            Tilt.Pitch = (INT)(Tilt.Pitch - delta * 2500.0f);
        else if (Tilt.Pitch > 0) {
            Tilt.Pitch = (INT)(Tilt.Pitch - delta * 2500.0f);
            if (Tilt.Pitch < 0)
                Tilt.Pitch = 0;
        } else {
            Tilt.Pitch = (INT)(Tilt.Pitch + delta * 2500.0f);
            if (Tilt.Pitch >= 0)
                Tilt.Pitch = 0;
        }
        Tilt.Pitch = Clamp(Tilt.Pitch, -5000, 5000);
        Leveler->SetRelativeRotation(Tilt);
    }
}

// AECraneControllerStick::CustomizeViewPosRot: overrides the virtual function in slot 178. Where
// the camera looks at the stick on a split screen.
void AECraneControllerStick::CustomizeViewPosRot(FVector &relPos, FRotator &relRot)
{
    if (XLevel->Engine->bMultiplayer && !XLevel->Engine->bOnline) {
        relPos = FVector(900.0f, -102.0f, 50.0f);
        relRot = FRotator(-5000, 30500, 0);
    }
}

// AECraneControllerStick::CreatePart: puts one part in its place and makes it when it is missing.
void AECraneControllerStick::CreatePart(AEGameplayObject **part, FsPartInfo *info)
{
    if (!*part)
        *part = Cast<AEGameplayObject>(XLevel->SpawnActor(
            AEGameplayObject::StaticClass(), NAME_None, Location, Rotation, 0, 0, 0, this));
    (*part)->SetCollision(0);
    (*part)->SetStaticMesh(info->PartMesh);
    (*part)->SetBase(this);
    (*part)->SetRelativeLocation(info->PartTranslation);
    (*part)->SetRelativeRotation(info->PartRotation);
    (*part)->bRenderAtEndOfFrame = bRenderAtEndOfFrame;
    (*part)->bRemote = User->bRemote;
}

// AECraneControllerStick::LinkToController: makes the parts for the player that takes the stick.
void AECraneControllerStick::LinkToController(AECraneController *contrl, AEPlayerController *epc)
{
    User = epc;
    CreatePart(&Stick, &StickInfo);
    CreatePart(&Leveler, &LevelerInfo);
}
