// actor_visibility.cpp -- AActor: how well another actor sees it
#include "../level/level.h"
#include "actor_visibility.h"

// AActor::VirtualSlot121: how much light falls on a place. The name is invented.
FLOAT AActorVisibility::GetPointLuminosity(const FVector &Point, TArray<AActor *> &Lights, FColor &LightColor)
{
    return XLevel->GetPointLuminosity(Point, Lights, LightColor, this);
}

// AActor::ValidToActor: whether an actor can see this one where it stands. The name comes from the C++ block of the
// package.
EValidToActorReturn AActor::ValidToActor(AActor *actor, INT currentStep, UBOOL bCheckLuminosity, INT *NextStep)
{
    if (actor->CheckVisibilityCone(Location) && (!bCheckLuminosity || XLevel->GetLuminosity(Location, 0, 0) != 0.0f)
        && actor->SeePoint(Location, this))
        return EVAR_True;
    return EVAR_False;
}
