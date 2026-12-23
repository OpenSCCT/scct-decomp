// scene_node_project.cpp --
#include "../build.h"
#include "../../unreal_types.h"
#include "../math/core_math.h"

void *operator new(unsigned int Size);
class UViewport;
class FRenderTarget;

class FSceneNode
{
public:
    UViewport *Viewport;            // +0x04
    FRenderTarget *RenderTarget;    // +0x08
    FSceneNode *Parent;             // +0x0c
    INT Recursion;                  // +0x10
    FMatrix WorldToCamera;          // +0x14
    FMatrix CameraToWorld;          // +0x54
    FMatrix CameraToScreen;         // +0x94
    FMatrix ScreenToCamera;         // +0xd4
    FMatrix WorldToScreen;          // +0x114
    FMatrix ScreenToWorld;          // +0x154
    FVector ViewOrigin;             // +0x194
    FVector CameraX;                // +0x1a0
    FVector CameraY;                // +0x1ac
    FLOAT Determinant;              // +0x1b8

    FSceneNode(FSceneNode *InParent);
    virtual ~FSceneNode() {}
    FPlane Project(const FVector &Point);
    FVector Deproject(const FPlane &Screen);
};

#include "scene_child.inl"

// FSceneNode::Project
FPlane FSceneNode::Project(const FVector &Point)
{
    FPlane Result = WorldToScreen.TransformFPlane(FPlane(Point, 1.0f));
    FLOAT RHW = 1.0f / Result.W;
    return FPlane(Result.X * RHW, Result.Y * RHW, Result.Z * RHW, Result.W);
}

struct FCoronaEntry
{
    INT A, B, C, D, E, F;
    FCoronaEntry() { A = 0; B = 0; C = 0; D = 0; E = 0; F = 0; }
};

extern "C" void *memset(void *Dest, int C, unsigned int Count);
#pragma intrinsic(memset)
inline void appMemzero(void *Dest, INT Count) { memset(Dest, 0, Count); }

class FCoronaActorTable
{
public:
    FCoronaEntry Entries[64];   // +0x004
    INT Items[64];              // +0x604
    INT unk_704;                // +0x704
    INT unk_708;                // +0x708
    INT unk_70c;                // +0x70c
    INT unk_710;                // +0x710
    INT Count;                  // +0x714

    FCoronaActorTable();
    virtual ~FCoronaActorTable() {}
    void Reset();
    void AddItem(INT Item);
};

// FCoronaActorTable::FCoronaActorTable
__declspec(noinline) FCoronaActorTable::FCoronaActorTable()
{
    Reset();
}

// 0x112e60. Retail inlines UE2's inline-asm appMemzero (UnVcWin32.h); this C memset
// version is a near miss kept within the brief's no-asm rule.
__declspec(noinline) void FCoronaActorTable::Reset()
{
    unk_70c = 0;
    unk_704 = 0;
    unk_708 = 0;
    unk_710 = 0;
    Count = 0;
    appMemzero(Entries, sizeof(Entries));
    appMemzero(Items, sizeof(Items));
}

// FCoronaActorTable::AddItem
void FCoronaActorTable::AddItem(INT Item)
{
    INT Num = Count;
    INT i;
    for (i = 0; i < Count; i++)
        if (Items[i] == Item)
            break;
    if (i == Num)
    {
        Items[Num] = Item;
        Count++;
    }
    Count = Count % 64;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
inline void *operator new(unsigned int Size, void *Mem) { return Mem; }
void Driver_112c70(void *Mem, FSceneNode *Parent) { FSceneNode *N = new(Mem) FSceneNode(Parent); N->Recursion = 5; Escape(N); }
void Driver_112d60(FSceneNode *N, FVector *V, FPlane *Out) { *Out = N->Project(*V); }
void Driver_112e30(FCoronaActorTable *T, FCoronaActorTable *U) { new(T) FCoronaActorTable; Escape(T); U->Reset(); Escape(U); }
void Driver_112ef0(FCoronaActorTable *T, INT I) { T->AddItem(I); }
