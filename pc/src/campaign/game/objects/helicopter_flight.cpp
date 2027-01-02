// helicopter_flight.cpp -- AEHelicopter: how the helicopter shakes the ground and swings
#include "../../engine/rotation_component.h"
#include "../../level/level.h"
#include "../../object/class.h"
#include "dynamic_light.h"
#include "helicopter.h"

// AEHelicopter::Tick: overrides the virtual function in slot 44. The ground shakes near the helicopter. When it
// shall move smoothly it swings to and fro.
UBOOL AEHelicopter::Tick(FLOAT DeltaTime, ELevelTick TickType)
{
    if (!AEGameplayObject::Tick(DeltaTime, TickType))
        return 0;
    if (Level)
        Level->DistantRumble(Location, 1600.0f, 0.6f, 0.35f);
    if (!ShowSmoothMovement)
        return 0;
    static FLOAT SwingTime = 0;
    static FVector Middle = Location;
    SwingTime += DeltaTime;
    FLOAT Swing = appSin(SwingTime);
    FCheckResult Hit(1.0f);
    GetLevel()->FarMoveActor(this, Middle + FVector(0, 1.0f, 0) * Swing * 200.0f, 0, 0, 1);
    GetLevel()->MoveActor(this, GDefaultVector, FRotator(0, 0, Swing * -12000.0f), Hit);
    return 1;
}
