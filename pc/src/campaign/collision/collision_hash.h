// collision_hash.h -- FCollisionHash, the lists of the actors that touch each cell of the world
//
// The world is cut into cells of 256 units. Three random tables turn the three cell numbers into the number of a list.
// FCollisionLink is the tag of the allocations (L"FCollisionLink"); FCollisionHash and the names of the members and
// functions are invented, except those that level.h takes from Versus.
#ifndef CAMPAIGN_COLLISION_COLLISION_HASH_H
#define CAMPAIGN_COLLISION_COLLISION_HASH_H

#include "world_tree_views.h"
#include "../core/mem_stack.h"
#include "../level/check_result.h"
#include "../level/level.h"
#include "../level/primitive.h"

enum {
    HASH_Cells = 0x4000,                    // along each axis, and the number of lists
    HASH_LinksPerBlock = 1024
};

// One actor in one cell
struct FCollisionLink {
    AActor         *Actor;
    FCollisionLink *Next;
    INT             Location;               // the three cell numbers, ten bits apart
};

// What a search for actors in a box finds; a list on the memory stack
struct FFoundActor {
    FFoundActor *Next;
    AActor      *Actor;
};

// VIEW: the tree of the actors that do not move, 0x4c bytes, to be joined with world_tree_views.h
class AABTActorTree : public AABT {
public:
    TArray<AActor *> Actors;                // 0x40, what the last search found

    void CollectActors();                   // 0x1e3890: fills Actors from the stack and sorts them
    // The actors that a box or a line may touch
    TArray<AActor *> &GetActors(const FVector &Min, const FVector &Max)         // 0x1e3920
    {
        TArray<AActor *> &Found = Actors;
        Found.ArrayNum = 0;
        if (CollectBox(Min, Max))
            CollectActors();
        return Found;
    }
    TArray<AActor *> &GetLineActors(const FVector &Start, const FVector &End)   // 0x1e3960
    {
        TArray<AActor *> &Found = Actors;
        Found.ArrayNum = 0;
        if (CollectLine(Start, End))
            CollectActors();
        return Found;
    }
};

inline FCollisionHashBase::~FCollisionHashBase() {}

// 0x10018 bytes (table at 0x110db784)
class FCollisionHash : public FCollisionHashBase {
public:
    FCollisionLink          *Lists[HASH_Cells];     // 0x8
    FCollisionLink          *Available;             // 0x10008, links that no cell uses
    TArray<FCollisionLink *> Blocks;                // 0x1000c, the allocations

    static UBOOL bTablesMade;                       // 0x11223750
    static INT   Query;                             // 0x11223754, the number of the last search
    static INT   NumActors;                         // 0x11223758
    static INT   NumAdded;                          // 0x1122375c
    static INT   NumChecks;                         // 0x11223764
    static _WORD TableX[HASH_Cells];                // 0x1121b750
    static _WORD TableY[HASH_Cells];                // 0x11213750
    static _WORD TableZ[HASH_Cells];                // 0x1120b750

    FCollisionHash();                                                                       // 0x1e39e0
    virtual ~FCollisionHash();                                                              // 0x1e3b00
    virtual void Tick();                                                                    // 1: 0x1e2970
    virtual void AddActor(AActor *Actor);                                                   // 2: 0x1e3b90
    virtual void RemoveActor(AActor *Actor);                                                // 3: 0x1e3500
    virtual FCheckResult *ActorPointCheck(FMemStack &Mem, FVector Location, FVector Extent, DWORD TraceFlags,
                                          AActor *SourceActor);                             // 5: 0x1e3e30
    virtual FCheckResult *ActorBoxCheck(FMemStack &Mem, const FVector &Center, const FVector &Extent);  // 6: 0x1e43e0

    // The list of a cell, and what its links carry as their place
    FCollisionLink *&GetList(INT X, INT Y, INT Z, INT &Location)        // 0x1e2b20
    {
        Location = (((Z << 10) + Y) << 10) + X;
        return Lists[TableX[X] ^ TableY[Y] ^ TableZ[Z]];
    }
    void GetCell(FVector Place, INT &X, INT &Y, INT &Z);                // 0x1e2cd0
    void GetActorCells(AActor *Actor, INT &MinX, INT &MaxX, INT &MinY, INT &MaxY, INT &MinZ, INT &MaxZ,
                       FBox *OutBox);                                   // 0x1e32b0
    FLOAT GetCrossing(INT Cell, FLOAT Direction, FLOAT Start, INT Size);    // 0x1e2990

    AABTActorTree *GetTree() const { return (AABTActorTree *)StaticActorTree; }
};

#endif // CAMPAIGN_COLLISION_COLLISION_HASH_H
