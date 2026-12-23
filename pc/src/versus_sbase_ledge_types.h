// versus_sbase_ledge_types.h -- the ledges a pawn can hoist itself on to
#ifndef VERSUS_SBASE_LEDGE_TYPES_H
#define VERSUS_SBASE_LEDGE_TYPES_H

#include "versus_sbase_items_helpers.h"

template<class T> inline T Square(const T A) { return A * A; }

// The kinds of geometric elements. Names from the lines the elements log.
enum EGeometricKind {
    GE_Pole = 0x01,
    GE_Fence = 0x02,
    GE_HandOverHand = 0x04,
    GE_Ledge = 0x08,
    GE_Ladder = 0x10,
    GE_Pipe = 0x20,
    GE_ZipLine = 0x40
};

#include "versus_geometric_base.h"
#include "versus_geometric_ledge.h"

// The point of the segment from Start to End that is nearest to Point.
void ClosestPointOnSegment(FVector &Closest, const FVector &Point, const FVector &Start,
                           const FVector &End);

#endif // VERSUS_SBASE_LEDGE_TYPES_H
