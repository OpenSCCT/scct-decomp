// sprinkler_methods.cpp -- AESprinkler: a sprinkler that rains on what stands below it
#include <math.h>
#include "../../engine/weather.h"
#include "../../math/app_math.h"
#include "../../sound/audio_subsystem.h"
#include "scaling_actor.h"
#include "sprinkler.h"

// AESprinkler::GetRainAttenuation: overrides the virtual function in slot 155. How much an actor
// near the edge is spared.
void AESprinkler::GetRainAttenuation(AActor *other, FLOAT *_attenuate, FLOAT *_transit)
{
    FLOAT X = Location.X - other->Location.X;
    FLOAT Y = Location.Y - other->Location.Y;
    X *= X;
    FLOAT DistanceSquared = X + Y * Y;
    FLOAT InnerRadius = CollisionRadius - attenuationOuterRadius;
    FLOAT Attenuation;
    FLOAT Transit;
    if (DistanceSquared > InnerRadius * InnerRadius) {
        Attenuation = Clamp<FLOAT>(
            (appSqrt(DistanceSquared) - InnerRadius) / attenuationOuterRadius
                * attenuationThreshold, 0.0f, 1.0f);
        Transit = attenuationTransitTime;
    } else {
        Attenuation = 0.0f;
        Transit = attenuationTransitTime;
    }
    if (_attenuate)
        *_attenuate = Attenuation;
    if (_transit)
        *_transit = Transit;
}

// The level direction across the way from one place to another. ValidToActor holds it in line, the
// name is invented.
static __forceinline FVector GetSideDirection(const FVector &From, const FVector &To)
{
    FVector Way = To - From;
    Way.Z = 0;
    Way.Normalize();
    return Way ^ FVector(0, 0, 1.0f);
}

// AESprinkler::ValidToActor: overrides the virtual function in slot 124. Whether an actor sees the
// water. The steps go through places beside each other, three at every height.
EValidToActorReturn AESprinkler::ValidToActor(AActor *actor, INT currentStep,
    UBOOL bCheckLuminosity,
    INT *NextStep)
{
    FVector Side = GetSideDirection(Location, actor->Location);
    FVector Point = Location;
    INT Column = currentStep % 3;
    INT Row = currentStep / 3;
    if (Column == 1)
        Point += Side * 100.0f;
    else if (Column == 2)
        Point -= Side * 100.0f;
    Point -= FVector(0, 0, 50.0f);
    Point -= FVector(0, 0, 100.0f) * Row;
    if (actor->CheckVisibilityCone(Point) && actor->SeePoint(Point, this))
        return EVAR_True;
    return currentStep == 11 ? EVAR_False : EVAR_Pending;
}
