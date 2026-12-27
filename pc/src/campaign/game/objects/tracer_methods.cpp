// tracer_methods.cpp -- AETracer: the light trail of a bullet
#include "../../level/level.h"
#include "tracer.h"

// AETracer::performPhysics: overrides the virtual function in slot 82. The trail flies until it
// hits something or leaves the level.
void AETracer::performPhysics(FLOAT DeltaSeconds)
{
    if (Region.ZoneNumber == 0) {
        XLevel->DestroyActor(this);
        return;
    }
    bJustTeleported = 0;
    FCheckResult Hit(1.0f);
    if (!(DeltaSeconds > 0))
        return;
    if (Acceleration.X != 0 || Acceleration.Y != 0 || Acceleration.Z != 0) {
        Velocity = Velocity + Acceleration * DeltaSeconds;
        VirtualSlot84();
    }
    Hit.Time = 1.0f;
    XLevel->MoveActor(this, Velocity * DeltaSeconds, Rotation, Hit);
    if (Hit.Time < 1.0f)
        XLevel->DestroyActor(this);
}
