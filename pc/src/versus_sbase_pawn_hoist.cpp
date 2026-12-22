// versus_sbase_pawn_hoist.cpp -- finds a ledge the pawn can climb and has a free way to
#include "versus_sbase_ledge_types.h"
#include "versus_sbase_default_object.h"

// ASBasePawn::FindReachableHoist: the kind of ledge in Direction of Start, or none when the pawn's
// cylinder cannot move from where it is to Start. Name invented.
BYTE ASBasePawn::FindReachableHoist(FGeometricElement *Ledge, FVector Start, FVector Direction,
                                    UBOOL bThroughPawns)
{
    FVector Extent(CollisionRadius, CollisionRadius, CollisionHeight);
    Start.Z += ((AActor *)GetDefaultObject(GetClass()))->CollisionHeight - CollisionHeight;
    DWORD TraceFlags = bThroughPawns ? 0x284 : 0x2df;
    INT ClimbType = FindHoistClimbType(Ledge, Start, Direction, bThroughPawns, 0);
    if (ClimbType) {
        FCheckResult Hit;
        if (GetLevel()->SingleLineCheck(Hit, this, Start, Location, TraceFlags, Extent))
            return ClimbType;
    }
    return 0;
}

// Scaffolding for the link, not part of the unit.
void Driver_Hoist(ASBasePawn *Pawn, FGeometricElement *Ledge, const FVector &Start,
                  const FVector &Direction, BYTE *Type)
{
    Type[0] = Pawn->FindReachableHoist(Ledge, Start, Direction, 0);
    Type[1] = Pawn->FindReachableHoist(Ledge, Direction, Start, 1);
}
