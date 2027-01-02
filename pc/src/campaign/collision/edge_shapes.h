// edge_shapes.h -- the edges of a level that a pawn can climb, walk or slide along, with all their functions
//
// VIEW: the same classes as geometric_edges.h, to be joined with it. The class names of the kinds are the tags of
// their allocations. GEdge and all other names are invented.
#ifndef CAMPAIGN_COLLISION_EDGE_SHAPES_H
#define CAMPAIGN_COLLISION_EDGE_SHAPES_H

#include "../core/archive.h"
#include "../core/containers.h"
#include "../object/name.h"
#include "../math/core_math.h"

// What GetType answers: the number of a kind. The names are ours.
enum EGeometricEdgeType {
    EDGE_Pole = 0x01,
    EDGE_Fence = 0x02,
    EDGE_HandOverHand = 0x04,
    EDGE_NarrowGap = 0x05,
    EDGE_Rapel = 0x06,
    EDGE_Poutre = 0x07,
    EDGE_LedgeGrab = 0x08,
    EDGE_NarrowLadder = 0x10,
    EDGE_Pipe = 0x20,
    EDGE_ZipLine = 0x40
};

// Something that lies in a tree.
class AABTObject {
public:
    virtual UBOOL Intersect(FVector &OutMin, FVector &OutMax, const FVector &BoxMin, const FVector &BoxMax) = 0;
    virtual void  GetBounds(FVector &OutMin, FVector &OutMax) = 0;
    virtual INT   GetMemorySize() = 0;
};

// An edge (table at 0x110dc120).
class GEdge : public AABTObject {
public:
    INT   Number;               // 0x04, its place in the list of its tree, counted from 1
    INT   Flags;                // 0x08
    FName Tag;                  // 0x0c, since version 62 of the packages

    GEdge();

    UBOOL HasFlag10();
    UBOOL HasFlag20();

    virtual UBOOL VirtualSlot3(INT Option);                                             // 3
    virtual INT   GetType() = 0;                                                        // 4
    virtual void  Serialize(FArchive &Ar);                                              // 5
    virtual void  GetPoints(FVector *&First, FVector *&Second, FVector *&Third);        // 6
    virtual UBOOL Touches(GEdge *Other);                                                // 7
    virtual FLOAT GetDistance(const FVector &Location) = 0;                             // 8
    virtual void  FindClosest(FVector &OutPoint, FVector &OutNormal, const FVector &Point) = 0;     // 9
    virtual UBOOL IsSame(GEdge *Other);                                                 // 10
    virtual void  GetEnds(FVector &First, FVector &Second);                             // 11
};

// The edge of a wall or a box that a pawn hangs from (table at 0x110dc178).
class GELedgeGrab : public GEdge {
public:
    FVector Start;              // 0x10
    FVector End;                // 0x1c

    GELedgeGrab();
    GELedgeGrab(const FVector &InStart, const FVector &InEnd);

    virtual UBOOL Intersect(FVector &OutMin, FVector &OutMax, const FVector &BoxMin, const FVector &BoxMax);
    virtual void  GetBounds(FVector &OutMin, FVector &OutMax);
    virtual INT   GetMemorySize();
    virtual INT   GetType();
    virtual void  Serialize(FArchive &Ar);
    virtual void  GetPoints(FVector *&First, FVector *&Second, FVector *&Third);
    virtual UBOOL Touches(GEdge *Other);
    virtual FLOAT GetDistance(const FVector &Location);
    virtual void  FindClosest(FVector &OutPoint, FVector &OutNormal, const FVector &Point);
    virtual UBOOL IsSame(GEdge *Other);
    virtual void  GetEnds(FVector &First, FVector &Second);
};

// A ladder that only one pawn can use (table at 0x110dc148).
class GENarrowLadder : public GEdge {
public:
    FVector Start;              // 0x10
    FVector End;                // 0x1c
    FVector Side;               // 0x28, a place on the side from which it is climbed

    GENarrowLadder();
    GENarrowLadder(const FVector &InStart, const FVector &InEnd, const FVector &InSide);

    virtual UBOOL Intersect(FVector &OutMin, FVector &OutMax, const FVector &BoxMin, const FVector &BoxMax);
    virtual void  GetBounds(FVector &OutMin, FVector &OutMax);
    virtual INT   GetMemorySize();
    virtual INT   GetType();
    virtual void  Serialize(FArchive &Ar);
    virtual void  GetPoints(FVector *&First, FVector *&Second, FVector *&Third);
    virtual FLOAT GetDistance(const FVector &Location);
    virtual void  FindClosest(FVector &OutPoint, FVector &OutNormal, const FVector &Point);
    virtual UBOOL IsSame(GEdge *Other);
    virtual void  GetEnds(FVector &First, FVector &Second);
};

// A kind of edge with two points that differs in its type only.
#define DECLARE_LEDGE_KIND(Name)                                                        \
    Name();                                                                             \
    Name(const FVector &InStart, const FVector &InEnd);                                 \
    virtual INT GetType();

// A pipe or a beam that a pawn hangs from and moves along hand over hand (table at 0x110dc1a8).
class GEHandOverHand : public GELedgeGrab {
public:
    DECLARE_LEDGE_KIND(GEHandOverHand)
};

// A place to let a rope down (table at 0x110dc1d8).
class GERapel : public GELedgeGrab {
public:
    DECLARE_LEDGE_KIND(GERapel)
};

// A beam to walk on (table at 0x110dc208).
class GEPoutre : public GELedgeGrab {
public:
    DECLARE_LEDGE_KIND(GEPoutre)
    virtual void FindClosest(FVector &OutPoint, FVector &OutNormal, const FVector &Point);
};

// A fence (table at 0x110dc238).
class GEFence : public GELedgeGrab {
public:
    DECLARE_LEDGE_KIND(GEFence)
};

// A line to slide down (table at 0x110dc268).
class GEZipLine : public GELedgeGrab {
public:
    DECLARE_LEDGE_KIND(GEZipLine)
    virtual void FindClosest(FVector &OutPoint, FVector &OutNormal, const FVector &Point);
};

// A pole (table at 0x110dc298).
class GEPole : public GELedgeGrab {
public:
    DECLARE_LEDGE_KIND(GEPole)
    virtual void FindClosest(FVector &OutPoint, FVector &OutNormal, const FVector &Point);
};

// A pipe to climb (table at 0x110dc2c8).
class GEPipe : public GENarrowLadder {
public:
    GEPipe();
    GEPipe(const FVector &InStart, const FVector &InEnd, const FVector &InSide);
    virtual INT  GetType();
    virtual void GetPoints(FVector *&First, FVector *&Second, FVector *&Third);
};

// A gap between two walls that a pawn squeezes through (table at 0x110dc2f8).
class GENarrowGap : public GENarrowLadder {
public:
    GENarrowGap();
    GENarrowGap(const FVector &InStart, const FVector &InEnd, const FVector &InSide);
    virtual INT  GetType();
    virtual void GetPoints(FVector *&First, FVector *&Second, FVector *&Third);
};

#endif // CAMPAIGN_COLLISION_EDGE_SHAPES_H
