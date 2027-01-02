// navigation_point_ways.cpp -- ANavigationPoint: where the point stands and to which others a way may be built
#include "../level/check_result.h"
#include "../level/level.h"
#include "navigation_point_paths.h"

// ANavigationPoint::VirtualSlot166: whether a way to another point may be built. 1 means that it lies too far away or
// behind a point with only one direction, 2 that the map rules it out by name.
INT ANavigationPoint::VirtualSlot166(ANavigationPoint *Nav)
{
    if (bOneWayPath && ((Nav->Location - Location) | Rotation.Vector()) <= 0.0f)
        return 1;
    if ((Location - Nav->Location).SizeSquared() > 2560000.0f)
        return 1;
    for (INT i = 0; i < 4; i++)
        if (Nav->GetFName() == ProscribedPaths[i])
            return 2;
    return 0;
}

// ANavigationPoint::VirtualSlot171: looks for the floor below the point and stands on it.
void ANavigationPoint::VirtualSlot171()
{
    if (!Region.ZoneNumber)
        return;
    FCheckResult Hit(1.0f);
    FVector Extent(36.0f, 36.0f, 1.0f);
    if (CollisionRadius < 36.0f)
        Extent = FVector(CollisionRadius, CollisionRadius, 1.0f);
    GetLevel()->SingleLineCheck(Hit, this, Location - FVector(0, 0, 2.0f * CollisionHeight), Location,
        0x10008, Extent);
    if (Hit.Actor) {
        if (Hit.Actor->bIsPawn)
            Hit.Actor = 0;
        if (Hit.Normal.Z > 0.707f)
            GetLevel()->FarMoveActor(this, Hit.Location + FVector(0, 0, CollisionHeight - 1.0f), 0, 1);
        else
            Hit.Actor = 0;
    }
    SetBase(Hit.Actor, Hit.Normal);
}
