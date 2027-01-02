// echelon_light_projection.cpp -- AELight: whether the surface its light falls on lights an actor
#include "../../level/level.h"
#include "../../level/model.h"
#include "../../math/core_math.h"
#include "echelon_light.h"

// AELight::CheckLightProjectionPoint: whether an actor is lit by what lies at the end of a line from the light. The C++
// block of the script class declares it.
UBOOL AELight::CheckLightProjectionPoint(AActor *actor, FVector &end, FVector &start)
{
    FCheckResult Hit(1.0f);
    XLevel->SingleLineCheck(Hit, this, end, start, 0x20007, GDefaultVector);
    if (Hit.Actor && Hit.Location != end)
        end = Hit.Location;
    if (actor->bIsNPCPawn && (FDist(end, actor->Location) > 1500.0f || !actor->CheckVisibilityCone(end)))
        return 0;
    return actor->SeePoint(end, this);
}
