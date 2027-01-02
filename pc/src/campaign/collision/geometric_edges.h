// geometric_edges.h -- the edges and shapes of a level that a pawn can climb, walk or slide along
//
// The class names of the kinds are the tags of their allocations; GEdge and all other names are invented.
#ifndef CAMPAIGN_COLLISION_GEOMETRIC_EDGES_H
#define CAMPAIGN_COLLISION_GEOMETRIC_EDGES_H

#include "aabb_tree.h"

// 0x28 bytes
class GEdge : public AABTObject {
public:
    INT     Number;             // 0x4, its place in the list of its tree, counted from 1
    INT     unk_8;
    INT     unk_c;
    FVector unk_10;
    FVector unk_1c;

    virtual UBOOL Intersect(FVector &OutMin, FVector &OutMax, const FVector &Min, const FVector &Max);
    virtual void  GetBounds(FVector &Min, FVector &Max);
    virtual INT   GetMemorySize();
    virtual BYTE  GetType();
    virtual void  Serialize(FArchive &Ar);
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    // How far a place is away
    virtual FLOAT GetDistance(const FVector &Location);     // 8
};

class GEPole : public GEdge {
public:
    GEPole();                   // 0x1ef000
};
class GEFence : public GEdge {
public:
    GEFence();                  // 0x1eeea0
};
class GEHandOverHand : public GEdge {
public:
    GEHandOverHand();           // 0x1eec90
};
class GEPoutre : public GEdge {
public:
    GEPoutre();                 // 0x1eedf0
};
class GELedgeGrab : public GEdge {
public:
    GELedgeGrab();              // 0x1eeb00
};
class GERapel : public GEdge {
public:
    GERapel();                  // 0x1eed40
};
class GEZipLine : public GEdge {
public:
    GEZipLine();                // 0x1eef50
};

// 0x34 bytes
class GENarrowLadder : public GEdge {
public:
    FVector unk_28;

    GENarrowLadder();           // 0x1ee9a0
};
class GEPipe : public GEdge {
public:
    FVector unk_28;

    GEPipe();                   // 0x1ef0b0
};
class GENarrowGap : public GEdge {
public:
    FVector unk_28;

    GENarrowGap();              // 0x1ef130
};

#endif // CAMPAIGN_COLLISION_GEOMETRIC_EDGES_H
