// pawn_tick_simulated_link.cpp -- link context of ASBasePawn::TickSimulated: stand-in bodies
// that give the calls the registers the retail functions take their arguments in
#define VERSUS_VECTOR_DIVIDE_BY_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_DIVIDE_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_SUBTRACT_FROM_CALLED   // retail calls the copy out of line
#include "../../math/core_math.h"

#include "pawn_modes_layout.h"

INT Outside(ASBasePawn *Pawn, INT Value);

__declspec(noinline) FVector FVector::operator/(FLOAT Scale) const
{
    FLOAT RScale = 1.f / Scale;
    return FVector(X * RScale, Y * RScale, Z * RScale);
}

__declspec(noinline) FVector FVector::operator-=(const FVector &V)
{
    X -= V.X;
    Y -= V.Y;
    Z -= V.Z;
    return *this;
}

// FAKEMATCH: the original is ASBasePawn::physWalkingSimulated, 0x1c5db0. Retail takes the pawn
// in EAX and both arguments on the stack, as with this body.
__declspec(noinline) void ASBasePawn::physWalkingSimulated(FLOAT DeltaTime, INT Iterations)
{
    FVector ToTarget = vVandammePos - Location;
    FLOAT Distance = ToTarget.Size();
    FVector Step = ToTarget.SafeNormal() * (DeltaTime * 21.f);
    FVector Delta;
    if (Step.Size() < Distance && Distance > 0.1f)
        Delta = Step;
    else
        Delta = ToTarget;
    FVector OldLocation = Location;
    FCheckResult Hit(1.f);
    GetLevel()->MoveActor(this, Delta, Rotation, Hit);
    Velocity = (Location - OldLocation) * DeltaTime;
}

// The body of game/pawn/pawn_move_smooth.cpp. Retail takes the pawn in ESI and the vector in EDI.
__declspec(noinline) void ASBasePawn::moveSmooth(const FVector &Delta)
{
    FCheckResult Hit(1.f);
    GetLevel()->MoveActor(this, Delta, Rotation, Hit);
    if (Hit.Time < 1.f) {
        FVector Slide = (Delta - Hit.Normal * (Delta | Hit.Normal)) * (1.f - Hit.Time);
        if ((Slide | Delta) >= 0.f)
            GetLevel()->MoveActor(this, Slide, Rotation, Hit);
    }
}

// FAKEMATCH: the original is ASBasePawn::ReinitBecauseOfDivergences, 0x1e5000. This body gives the
// link the register retail takes the pawn in, EAX.
__declspec(noinline) void ASBasePawn::ReinitBecauseOfDivergences()
{
    FVector OldLocation = Location;
    FCheckResult Hit(1.f);
    GetLevel()->MoveActor(this, vVandammePos, Rotation, Hit);
    Velocity = Location - OldLocation;
}

// 0x53200, the body of math/interpolation.cpp
__declspec(noinline) INT FixedTurnTo(INT Desired, FLOAT Rate, INT Current)
{
    Current &= 0xFFFF;
    Desired &= 0xFFFF;
    INT Result = 0;
    if (Current == Desired)
        Result = Current;
    if (Current > Desired)
    {
        INT Delta = Current - Desired;
        if (Delta < 0x8000)
        {
            if (Delta > Rate)
                Result = (INT)(Current - Rate);
            else
                Result = Desired;
        }
        else
        {
            if (0x10000 - Delta > Rate)
                Result = (INT)(Current + Rate);
            else
                Result = Desired;
        }
    }
    else if (Desired > Current)
    {
        INT Delta = Desired - Current;
        if (Delta < 0x8000)
        {
            if (Delta > Rate)
                Result = (INT)(Current + Rate);
            else
                Result = Desired;
        }
        else
        {
            if (0x10000 - Delta > Rate)
                Result = (INT)(Current - Rate);
            else
                Result = Desired;
        }
    }
    return Result & 0xFFFF;
}
