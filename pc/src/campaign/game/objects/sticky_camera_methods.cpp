// sticky_camera_methods.cpp -- AEStickyCamera: a camera that sticks where it hits
#include "../../actor/volumes.h"
#include "../../level/level.h"
#include "../../math/app_math.h"
#include "../../object/class.h"
#include "echelon_volume.h"
#include "fire_volume.h"
#include "sticky_camera.h"

// AEStickyCamera::processHitWall: overrides the virtual function in slot 85. A camera that falls or
// that lost its hold behind it bounces off or goes.
void AEStickyCamera::processHitWall(FVector HitNormal, AActor *HitActor)
{
    if (Physics == PHYS_Falling) {
        if (!IsBasedOnPawn(HitActor))
            eventDestroyObject();
        else
            AEGameplayObject::processHitWall(HitNormal, HitActor);
        return;
    }
    if (Base && (HitNormal | Rotation.Vector()) < -0.5f) {
        eventDestroyObject();
        return;
    }
    bIsProjectile = 1;
    AEGameplayObject::processHitWall(HitNormal, HitActor);
    FLOAT Random = appFrand();
    Velocity = (HitNormal + Rotation.Vector()) * (Random * 75.0f + 5.0f);
    eventTakeHit();
}
