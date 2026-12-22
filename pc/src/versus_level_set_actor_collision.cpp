// versus_level_set_actor_collision.cpp -- builds or drops the octree that finds a level's actors
#include "versus_build.h"
#include "unreal_types.h"

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag);
    virtual void Free(void *Original);
};
extern FMalloc *GMalloc;

inline void *operator new(unsigned int Size, const TCHAR *Tag) { return GMalloc->Malloc(Size, Tag); }
inline void operator delete(void *Ptr) { GMalloc->Free(Ptr); }

template <class T> class TArray {
public:
    T &operator()(INT i) { return Data[i]; }
    INT Num() const { return ArrayNum; }

    T  *Data;
    INT ArrayNum;
    INT ArrayMax;
};

class AActor {
public:
    BYTE     unk_0[0x2f0];
    BITFIELD unk_2f0 : 12;
    BITFIELD bCollideActors : 1;        // +0x2f0, bit 12
};

class FCollisionOctree;

class FOctreeNode {
public:
    ~FOctreeNode();                             // 0x1183c0
    void RemoveAll(FCollisionOctree *Octree);   // 0x118440
};

// The octree. The units that define its members declare it under two names.
class FCollisionOctreeA {
public:
    void AddActor(AActor *Actor);               // 0x1198a0
    void RemoveActor(AActor *Actor);            // 0x119a20

    FOctreeNode *RootNode;
    BYTE         unk_4[0x9c - 0x4];
};
class FCollisionOctree : public FCollisionOctreeA {
public:
    FCollisionOctree();                         // 0x119860
    ~FCollisionOctree()
    {
        RootNode->RemoveAll(this);
        delete RootNode;
    }
};

class ULevel {
public:
    void SetActorCollision(UBOOL bCollision, UBOOL bKeepActorNodes);

    BYTE              unk_0[0x2c];
    TArray<AActor *>  Actors;                   // +0x2c
    BYTE              unk_38[0x3a48 - 0x38];
    FCollisionOctree *Hash;                     // +0x3a48
};

// ULevel::SetActorCollision: with bKeepActorNodes the octree goes away without telling the actors.
void ULevel::SetActorCollision(UBOOL bCollision, UBOOL bKeepActorNodes)
{
    if (bCollision && !Hash) {
        Hash = new(L"CollisionSystem") FCollisionOctree;
        for (INT i = 0; i < Actors.Num(); i++)
            if (Actors(i) && Actors(i)->bCollideActors)
                Hash->AddActor(Actors(i));
    } else if (Hash && !bCollision) {
        if (!bKeepActorNodes) {
            for (INT i = 0; i < Actors.Num(); i++)
                if (Actors(i) && Actors(i)->bCollideActors)
                    Hash->RemoveActor(Actors(i));
        }
        delete Hash;
        Hash = 0;
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_f5df0(ULevel *A, ULevel *B, UBOOL C, UBOOL D)
{
    Escape(&GMalloc);
    A->SetActorCollision(C, D);
    B->SetActorCollision(D, C);
}
