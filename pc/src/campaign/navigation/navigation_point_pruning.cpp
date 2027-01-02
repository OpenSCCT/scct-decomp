// navigation_point_pruning.cpp -- ANavigationPoint: takes out the ways that others make needless
#include "navigation_point_paths.h"
#include "reach_spec_paths.h"

// ANavigationPoint::HasOtherWay: whether the end of a way can be reached from here over other ways that fit the same
// pawns and are not much longer. Distance is the length of the way up to here. The name is invented.
UBOOL ANavigationPoint::HasOtherWay(UReachSpec *Path, INT Distance)
{
    FVector Direction = Path->End->Location - Path->Start->Location;
    for (INT i = 0; i < PathList.Num(); i++) {
        if (!PathList(i)->bPruned && PathList(i)->End == Path->End
            && (Direction | (Path->End->Location - Location)) >= 0.0f) {
            if (Distance + PathList(i)->Distance < Path->Distance * 1.2f && PathList(i)->IsAsGoodAs(Path))
                return 1;
            return 0;
        }
    }

    for (INT i = 0; i < PathList.Num(); i++) {
        if (!PathList(i)->bPruned && Distance + PathList(i)->Distance < Path->Distance * 1.2f
            && PathList(i)->Distance > 0.0f && PathList(i)->IsAsGoodAs(Path)
            && (Direction | (PathList(i)->End->Location - Location)) >= 0.0f && PathList(i)->End != Path->Start
            && PathList(i)->End->HasOtherWay(Path, Distance + PathList(i)->Distance))
            return 1;
    }
    return 0;
}

// ANavigationPoint::RemovePruned: drops the ways that are marked as needless. The name is invented.
void ANavigationPoint::RemovePruned()
{
    for (INT i = PathList.Num() - 1; i >= 0; i--)
        if (PathList(i) && PathList(i)->bPruned)
            PathList.Remove(i);
    PathList.Shrink();
}

// ANavigationPoint::VirtualSlot170: forgets the ways and the place in the lists of a search.
void ANavigationPoint::VirtualSlot170()
{
    nextNavigationPoint = 0;
    nextOrdered = 0;
    prevOrdered = 0;
    previousPath = 0;
    PathList.Empty();
}

// ANavigationPoint::PrunePaths: marks the ways that another way makes needless, drops them and returns their number.
// The name is invented.
INT ANavigationPoint::PrunePaths()
{
    INT Count = 0;
    for (INT i = 0; i < PathList.Num(); i++) {
        for (INT j = 0; j < PathList.Num(); j++) {
            if (i != j && !PathList(j)->bPruned && PathList(j)->IsAsGoodAs(PathList(i))
                && PathList(j)->End->HasOtherWay(PathList(i), PathList(j)->Distance)) {
                PathList(i)->bPruned = 1;
                j = PathList.Num();
                Count++;
            }
        }
    }
    RemovePruned();
    return Count;
}
