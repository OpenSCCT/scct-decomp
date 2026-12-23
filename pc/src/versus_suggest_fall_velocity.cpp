// versus_suggest_fall_velocity.cpp -- the velocity that lands a falling actor on a point
#include "versus_build.h"
#include "versus_unreal_object.h"

extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)
inline FLOAT appSqrt(FLOAT Value) { return (FLOAT)sqrt(Value); }

template<class T> inline T Max(const T A, const T B) { return A >= B ? A : B; }
template<class T> inline T Min(const T A, const T B) { return A <= B ? A : B; }

struct FVector {
    FLOAT X;
    FLOAT Y;
    FLOAT Z;

    FVector() {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector operator-(const FVector &V) const { return FVector(X - V.X, Y - V.Y, Z - V.Z); }
    FVector operator/(FLOAT Scale) const
    {
        FLOAT RScale = 1.f / Scale;
        return FVector(X * RScale, Y * RScale, Z * RScale);
    }
    FLOAT Size() const { return appSqrt(X * X + Y * Y + Z * Z); }
};

class AActor : public UObject {
public:
    FVector SuggestFallVelocity(const FVector &Dest, const FVector &Start, FLOAT XYSpeed,
        FLOAT BaseZ, FLOAT JumpZ, FLOAT MaxXYSpeed);
};

// AActor::SuggestFallVelocity
// The velocity that takes an actor from Start to Dest under the default gravity of 1500, moving
// sideways at about XYSpeed. It leaves the ground at BaseZ to BaseZ + JumpZ.
FVector AActor::SuggestFallVelocity(const FVector &Dest, const FVector &Start, FLOAT XYSpeed,
    FLOAT BaseZ, FLOAT JumpZ, FLOAT MaxXYSpeed)
{
    FVector Velocity = Dest - Start;
    FLOAT DistZ = Velocity.Z;
    Velocity.Z = 0.f;
    FLOAT XYDist = Velocity.Size();
    if (XYDist == 0.f || XYSpeed == 0.f)
        return FVector(0.f, 0.f, Max(BaseZ, JumpZ));
    Velocity = Velocity / XYDist;

    FLOAT ReachTime = XYDist / XYSpeed;
    if (DistZ < 0.f)
        ReachTime -= appSqrt(DistZ * (-2.f / 1500.f));
    Velocity.Z = DistZ / ReachTime - ReachTime * -750.f;
    if (DistZ > 0.f)
        Velocity.Z += 50.f;
    if (Velocity.Z < BaseZ) {
        FLOAT FallTime = (appSqrt(BaseZ * BaseZ - DistZ * 3000.f) - BaseZ) * (-1.f / 1500.f);
        FallTime = Max(FallTime, 0.05f);
        XYSpeed = Min(MaxXYSpeed, XYDist / FallTime);
        Velocity.Z = BaseZ;
    } else if (Velocity.Z > BaseZ + JumpZ) {
        XYSpeed = XYSpeed * ((BaseZ + JumpZ) / Velocity.Z);
        Velocity.Z = BaseZ + JumpZ;
    }
    Velocity.X *= XYSpeed;
    Velocity.Y *= XYSpeed;
    return Velocity;
}

// Scaffolding for the link, not part of the unit.
void Driver_SuggestFallVelocity(AActor *Actor, FVector *Points, FLOAT *Speeds)
{
    Points[0] = Actor->SuggestFallVelocity(Points[1], Points[2], Speeds[0], Speeds[1], Speeds[2],
        Speeds[3]);
    Points[3] = Actor->SuggestFallVelocity(Points[4], Points[5], Speeds[4], Speeds[1], Speeds[3],
        Speeds[5]);
}
