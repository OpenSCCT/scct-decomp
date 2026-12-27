// pawn_unk_1cb2b0.cpp -- the pawn's per-step state copy at RVA 0x1cb2b0

#include "../../build.h"
#include "../../../unreal_types.h"
#include "../../math/core_math.h"
#include "../../object/object.h"
#include "spawns.h"

// ASBasePawn::TickSpecial
void ASBasePawn::TickSpecial(FLOAT DeltaSeconds)
{
    if (!bInterpolating && bPhysicsAnimUpdate && Mesh) {
        UpdateMovementAnimation(DeltaSeconds);
    }
    OldPhysics = Physics;
    OldRotYaw = (FLOAT)Rotation.Yaw;
    OldAcceleration = Acceleration;
    if (bUpdateEyeheight) {
        eventUpdateEyeHeight(DeltaSeconds);
    }
}
