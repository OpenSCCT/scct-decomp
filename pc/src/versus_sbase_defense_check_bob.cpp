// versus_sbase_defense_check_bob.cpp -- how the view of a guard bobs as he walks
#include "versus_sbase_defense_layout.h"

extern "C" double __cdecl sin(double);
#pragma intrinsic(sin)

inline FLOAT appSin(FLOAT Value) { return (FLOAT)sin(Value); }

// ASPAWNDEFENSE::execMyCheckBob: sways the view sideways and up and down in step with the walk. The
// script declaration names DeltaTime only. The names of the other two parameters are invented.
void ASPAWNDEFENSE::execMyCheckBob(FFrame &Stack, void *const Result)
{
    P_GET_FLOAT(DeltaTime);
    P_GET_FLOAT(TurnSpeed);
    P_GET_FLOAT(Forward);
    P_FINISH;

    if (!Controller)
        return;
    DOUBLE Length = Velocity.Size();
    FLOAT Speed = Length;
    FCoords Coords = GMath.UnitCoords / Rotation;
    if (!bIsCrouched) {
        if (Speed < 10.0f)
            bobtime += 0.2 * DeltaTime;
        else if (GroundSpeed > 0.0f)
            bobtime += DeltaTime * (0.3 + 0.7 * Speed / GroundSpeed);
        if (Abs(TurnSpeed) < 1800.0f)
            WalkBob = Coords.YAxis * WalkingBob * 2.0f * Speed * appSin(8.0f * bobtime);
        AppliedBob = AppliedBob * (1.0f - Min(1.0f, 16.0f * DeltaTime));
        WalkBob.Z = AppliedBob;
        if (Speed > 10.0f)
            WalkBob.Z = WalkBob.Z + 0.75 * WalkingBob * Speed * appSin(16.0f * bobtime);
    } else if ((Forward < 0.0f && Speed > 80.0f) || (Forward > 0.0f && Speed > 110.0f)) {
        if (Speed < 10.0f)
            bobtime += 0.2 * DeltaTime;
        else if (GroundSpeed > 0.0f)
            bobtime += DeltaTime * (0.3 + 0.7 * Speed / (2.0f * GroundSpeed));
        if (Abs(TurnSpeed) < 1800.0f)
            WalkBob = Coords.YAxis * CrouchingBob * 2.0f * Speed * appSin(8.0f * bobtime);
        AppliedBob = AppliedBob * (1.0f - Min(1.0f, 16.0f * DeltaTime));
        WalkBob.Z = AppliedBob;
        if (Speed > 10.0f)
            WalkBob.Z = WalkBob.Z + 0.75 * CrouchingBob * Speed * appSin(16.0f * bobtime);
    }
}

// Scaffolding for the link, not part of the unit.
void RegisterDefenseNative(void (ASPAWNDEFENSE::*Native)(FFrame &, void *const));
void Driver_CheckBob()
{
    RegisterDefenseNative(&ASPAWNDEFENSE::execMyCheckBob);
}
