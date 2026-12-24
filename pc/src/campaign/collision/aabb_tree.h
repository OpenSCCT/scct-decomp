// aabb_tree.h -- AABT, a tree of axis-aligned boxes over the triangles or actors of a level
//
// The class names come from the tags of the allocations (L"AABT", L"AABTObject", L"AABTLeafNode",
// L"AABTParentNodeX"). The names of functions and members are invented.
#ifndef CAMPAIGN_COLLISION_AABB_TREE_H
#define CAMPAIGN_COLLISION_AABB_TREE_H

#include "../core/archive.h"
#include "../core/containers.h"
#include "../math/core_math.h"

class AActor;

// Something that lies in a tree.
class AABTObject {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual INT  GetMemorySize();                   // 2
};

// A box of the tree.
class AABTNode {
public:
    virtual ~AABTNode();                            // 0
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual INT  GetMemorySize();                   // 3
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
};

// 0x40 bytes (table at 0x110db6c4)
class AABT {
public:
    AABTNode            *Root;                      // 0x04
    TArray<AABTObject *> Objects;                   // 0x08
    FVector              unk_14;                    // two saved vectors, 0 at first
    FVector              unk_20;
    FLOAT                unk_2c;                    // 1 at first
    FLOAT                unk_30;                    // 100 at first
    void                *StackData;                 // 0x34, four bytes at first
    void                *StackTop;                  // 0x38
    void                *StackEnd;                  // 0x3c

    AABT();                                         // 0x1e1020
    virtual void VirtualSlot0();                    // 0: 0x1e2720
    virtual void DeleteNodes();                     // 1: 0x1debf0
    virtual INT  GetMemorySize();                   // 2: 0x1df520
    virtual ~AABT();                                // 3: 0x1e10c0

    void Empty();                                   // 0x1e1150
    void Build();                                   // 0x1e2640
    void AddActor(AActor *Actor);                   // 0x1e39a0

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
