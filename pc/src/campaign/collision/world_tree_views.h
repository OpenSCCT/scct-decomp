// world_tree_views.h -- AABT, a tree of axis-aligned boxes over the triangles or actors of a level
//
// The class names come from the tags of the allocations (L"AABT", L"AABTObject", L"AABTLeafNode",
// L"AABTParentNodeX"). The names of functions and members are invented.
//
// VIEW: the classes of aabb_tree.h with more members known, to be joined with that header. Both have the same guard.
#ifndef CAMPAIGN_COLLISION_AABB_TREE_H
#define CAMPAIGN_COLLISION_AABB_TREE_H

#include "../core/archive.h"
#include "../core/containers.h"
#include "../math/core_math.h"

class AABT;
class AActor;

// What an object of the tree is; the number is saved before it. The names follow the tags of the allocations.
enum {
    AABT_Pole = 1,
    AABT_Fence = 2,
    AABT_Actor = 3,
    AABT_HandOverHand = 4,
    AABT_NarrowGap = 5,
    AABT_Rapel = 6,
    AABT_Poutre = 7,
    AABT_LedgeGrab = 8,
    AABT_NarrowLadder = 16,
    AABT_Pipe = 32,
    AABT_ZipLine = 64
};

// Something that lies in a tree (table at 0x110db52c).
class AABTObject {
public:
    // Cuts the box of the object with the box from Min to Max. The result tells whether anything is left.
    virtual UBOOL Intersect(FVector &OutMin, FVector &OutMax, const FVector &Min, const FVector &Max) = 0;  // 0
    virtual void  GetBounds(FVector &Min, FVector &Max) = 0;    // 1
    virtual INT   GetMemorySize() = 0;                          // 2
    virtual UBOOL VirtualSlot3(INT) { return 0; }               // 3: 0x1df2b0
    virtual BYTE  GetType() = 0;                                // 4
    virtual void  Serialize(FArchive &Ar) = 0;                  // 5
};

// An actor in a tree: 8 bytes (table at 0x110db544)
class CollisionActor : public AABTObject {
public:
    AActor *Actor;                                              // 0x4

    virtual UBOOL Intersect(FVector &OutMin, FVector &OutMax, const FVector &Min, const FVector &Max);  // 0x1e2fd0
    virtual void  GetBounds(FVector &Min, FVector &Max);        // 0x1e2da0
    virtual INT   GetMemorySize() { return sizeof(*this); }     // 0x1e2940
    virtual BYTE  GetType() { return AABT_Actor; }              // 0x1e2950
    virtual void  Serialize(FArchive &Ar);                      // 0x1e2b70
};

// An object that a leaf names. An archive stores its place in the list of the tree. The name is invented.
struct AABTObjectRef {
    AABTObject *Object;
};
FArchive &operator<<(FArchive &Ar, AABTObjectRef &Ref);         // 0x1e0c40

// A box of the tree (table at 0x110db4f4).
class AABTNode {
public:
    virtual ~AABTNode() {}                                                                  // 0: 0x1df220
    // Put the objects that a box or a line may touch on the stack of the tree.
    virtual void CollectBox(AABT *Tree, const FVector &Min, const FVector &Max) = 0;        // 1
    virtual void CollectLine(AABT *Tree, const FVector &Start, const FVector &End) = 0;     // 2
    virtual INT  GetMemorySize() = 0;                                                       // 3
    virtual BYTE GetType() { return 1; }                                                    // 4: 0x1df210
    virtual void SortObjects() = 0;                                                         // 5
    virtual void Serialize(FArchive &Ar) = 0;                                               // 6
};
FArchive &operator<<(FArchive &Ar, AABTNode *&Node);            // 0x1e12f0

// A box that a plane parts in two: 0x10 bytes (table at 0x110db510)
class AABTParentNode : public AABTNode {
public:
    AABTNode *Children[2];                                      // 0x4, below and above the plane
    FLOAT     Plane;                                            // 0xc

    AABTParentNode()
    {
        Children[0] = 0;
        Children[1] = 0;
    }
    virtual ~AABTParentNode()                                   // 0x1df7c0
    {
        delete Children[0];
        delete Children[1];
    }
    virtual INT  GetMemorySize();                               // 0x1dec80
    virtual void SortObjects();                                 // 0x1decc0
    virtual void Serialize(FArchive &Ar);                       // 0x1e14b0

    // The same for a plane across one axis.
    void CollectLineAcross(AABT *Tree, const FVector &Start, const FVector &End, INT Axis);     // 0x1df320
};

// Boxes that a plane across one axis parts (tables at 0x110db55c, 0x110db578 and 0x110db594)
class AABTParentNodeX : public AABTParentNode {
public:
    virtual void CollectBox(AABT *Tree, const FVector &Min, const FVector &Max);            // 0x1decf0
    virtual void CollectLine(AABT *Tree, const FVector &Start, const FVector &End)          // 0x1e0380
    {
        CollectLineAcross(Tree, Start, End, 0);
    }
    virtual BYTE GetType() { return 2; }                                                    // 0x1dfed0
};
class AABTParentNodeY : public AABTParentNode {
public:
    virtual void CollectBox(AABT *Tree, const FVector &Min, const FVector &Max);            // 0x1ded50
    virtual void CollectLine(AABT *Tree, const FVector &Start, const FVector &End)          // 0x1e03a0
    {
        CollectLineAcross(Tree, Start, End, 1);
    }
    virtual BYTE GetType() { return 4; }                                                    // 0x1dff30
};
class AABTParentNodeZ : public AABTParentNode {
public:
    virtual void CollectBox(AABT *Tree, const FVector &Min, const FVector &Max);            // 0x1dedb0
    virtual void CollectLine(AABT *Tree, const FVector &Start, const FVector &End)          // 0x1e03c0
    {
        CollectLineAcross(Tree, Start, End, 2);
    }
    virtual BYTE GetType() { return 8; }                                                    // 0x1dff90
};

// A box with its objects: 0xc bytes (table at 0x110db6a8)
class AABTLeafNode : public AABTNode {
public:
    TSArray<AABTObjectRef> Objects;                             // 0x4

    virtual ~AABTLeafNode() {}                                                              // 0x1e0ff0
    virtual void CollectBox(AABT *Tree, const FVector &Min, const FVector &Max);            // 0x1df770
    virtual void CollectLine(AABT *Tree, const FVector &Start, const FVector &End);         // 0x1df300
    virtual INT  GetMemorySize() { return sizeof(*this) + Objects.Num() * sizeof(AABTObjectRef); }  // 0x1df790
    virtual BYTE GetType() { return 16; }                                                   // 0x1e0fe0
    virtual void SortObjects();                                                             // 0x1df7a0
    virtual void Serialize(FArchive &Ar);                                                   // 0x1e1490
};

// 0x40 bytes (table at 0x110db6c4)
class AABT {
public:
    AABTNode            *Root;                      // 0x04
    TArray<AABTObject *> Objects;                   // 0x08
    FVector              BoundsMin;                 // 0x14, of all objects
    FVector              BoundsMax;                 // 0x20
    FLOAT                unk_2c;                    // 1 at first
    FLOAT                unk_30;                    // 100 at first
    AABTObjectRef       *StackData;                 // 0x34, room for one at first: the objects that a search found
    AABTObjectRef       *StackTop;                  // 0x38
    AABTObjectRef       *StackEnd;                  // 0x3c

    AABT();                                         // 0x1e1020
    virtual void VirtualSlot0();                    // 0: 0x1e2720
    virtual void DeleteNodes();                     // 1: 0x1debf0
    virtual INT  GetMemorySize();                   // 2: 0x1df520
    virtual ~AABT();                                // 3: 0x1e10c0

    void Empty();                                   // 0x1e1150
    void Build();                                   // 0x1e2640
    void AddActor(AActor *Actor);                   // 0x1e39a0
    UBOOL CollectBox(const FVector &Min, const FVector &Max);       // 0x1e0300
    UBOOL CollectLine(const FVector &Start, const FVector &End);    // 0x1e0cd0
    // All objects in a box, each once
    void GetObjects(const FVector &Min, const FVector &Max, TArray<AABTObjectRef> &Found);  // 0x1e28a0

    // An archive stores the place of an object in the list, or -1.
    AABTObject *LoadObject(FArchive &Ar)            // 0x1df4f0
    {
        INT Index;
        Ar << Index;
        if (Index == -1)
            return 0;
        return Objects(Index);
    }
    void SaveObject(FArchive &Ar, AABTObject *Object)
    {
        INT Index;
        if (!Objects.FindItem(Object, Index))
            Index = -1;
        Ar << Index;
    }

    friend FArchive &operator<<(FArchive &Ar, AABT &Tree);      // 0x1e17b0
};

// The tree of the level itself: 0x40 bytes (table at 0x110d3d84). The name is invented.
class FLevelTree : public AABT {
};

// The tree of the actors that do not move: 0x4c bytes (table at 0x110d3dac). The name is invented.
class FStaticActorTree : public AABT {
public:
    TArray<AActor *> unk_40;                        // the element type is unproved

    virtual void VirtualSlot0() {}                  // 0: 0x1327e0
};

#endif // CAMPAIGN_COLLISION_AABB_TREE_H
