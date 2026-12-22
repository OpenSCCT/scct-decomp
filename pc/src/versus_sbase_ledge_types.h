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

// A ledge, ladder, pipe or the like: two points, or two points and a direction.
class FGeometricElement {
public:
    INT     unk_4;
    DWORD   Flags;
    INT     unk_c;
    BYTE    unk_10;
    FVector Start;
    FVector End;

    virtual UBOOL Clip(FVector &First, FVector &Second, const FVector &Min, const FVector &Max);
    virtual void GetBounds(FVector &Min, FVector &Max);
    virtual UBOOL IsDisabled();
    virtual void Enable();
    virtual void GetPoints(FVector *&First, FVector *&Second, FVector *&Third);
    virtual UBOOL Touches(FGeometricElement *Other);
    virtual FLOAT Distance(const FVector &Point);
    virtual INT GetKind();
    virtual UBOOL IsSame(FGeometricElement *Other);
    virtual void Log(class FOutputDevice *Out);
    virtual void VirtualSlot10(INT);
    virtual void Serialize(class FArchive &Ar);
    virtual void Project(FVector &Closest, FVector &Direction, const FVector &Point);
    virtual void GetEnds(FVector &First, FVector &Second);
};

// The point of the segment from Start to End that is nearest to Point.
void ClosestPointOnSegment(FVector &Closest, const FVector &Point, const FVector &Start,
                           const FVector &End);

#endif // VERSUS_SBASE_LEDGE_TYPES_H
