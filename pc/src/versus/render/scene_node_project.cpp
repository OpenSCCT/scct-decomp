// scene_node_project.cpp --
#include "../build.h"
#include "../../unreal_types.h"
#include "../math/core_math.h"

void *operator new(unsigned int Size);
class UViewport;
class FRenderTarget;

// 0x4ff90, from UnMath.h; defined here so LTCG gives it its register convention.
FLOAT FMatrix::Determinant() const
{
    return  M[0][0] * (
                M[1][1] * (M[2][2] * M[3][3] - M[2][3] * M[3][2]) -
                M[2][1] * (M[1][2] * M[3][3] - M[1][3] * M[3][2]) +
                M[3][1] * (M[1][2] * M[2][3] - M[1][3] * M[2][2])
                ) -
            M[1][0] * (
                M[0][1] * (M[2][2] * M[3][3] - M[2][3] * M[3][2]) -
                M[2][1] * (M[0][2] * M[3][3] - M[0][3] * M[3][2]) +
                M[3][1] * (M[0][2] * M[2][3] - M[0][3] * M[2][2])
                ) +
            M[2][0] * (
                M[0][1] * (M[1][2] * M[3][3] - M[1][3] * M[3][2]) -
                M[1][1] * (M[0][2] * M[3][3] - M[0][3] * M[3][2]) +
                M[3][1] * (M[0][2] * M[1][3] - M[0][3] * M[1][2])
                ) -
            M[3][0] * (
                M[0][1] * (M[1][2] * M[2][3] - M[1][3] * M[2][2]) -
                M[1][1] * (M[0][2] * M[2][3] - M[0][3] * M[2][2]) +
                M[2][1] * (M[0][2] * M[1][3] - M[0][3] * M[1][2])
                );
}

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

// FSceneNode::Deproject
__declspec(noinline) FVector FSceneNode::Deproject(const FPlane &Screen)
{
    return ScreenToWorld.TransformFPlane(FPlane(Screen.X * Screen.W, Screen.Y * Screen.W, Screen.Z * Screen.W, Screen.W));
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
class FTestSceneNode : public FSceneNode
{
public:
    INT Extra1BC, Extra1C0, Extra1C4, Extra1C8;
    FTestSceneNode(FSceneNode *InParent, INT InExtra);
};
// FTestSceneNode::FTestSceneNode
FTestSceneNode::FTestSceneNode(FSceneNode *InParent, INT InExtra)
    : FSceneNode(InParent)
{
    Extra1BC = ((FTestSceneNode *)InParent)->Extra1BC;
    Extra1C0 = ((FTestSceneNode *)InParent)->Extra1C0;
    Extra1C8 = InExtra;
    Extra1C4 = 0;
    Escape(this);
}
inline void *operator new(unsigned int Size, void *Mem) { return Mem; }
void Driver_112c70(void *Mem, FSceneNode *Parent) { FSceneNode *N = new(Mem) FSceneNode(Parent); N->Recursion = 5; Escape(N); }
void Driver_112d60(FSceneNode *N, FVector *V, FPlane *Out) { *Out = N->Project(*V); }
void Driver_112dd0(FSceneNode *N, FPlane *P, FVector *Out) { for (INT i = 0; i < 7; i++) { Out[i] = N->Deproject(P[i]); Escape(Out); } Out[9] = N->Deproject(P[9]); Escape(N); Out[8] = N->Deproject(P[8]); Escape(N); Out[10] = N->Deproject(P[10]); Escape(N); Out[11] = N->Deproject(P[11]); }
void Driver_112e30(FCoronaActorTable *T, FCoronaActorTable *U) { new(T) FCoronaActorTable; Escape(T); U->Reset(); Escape(U); }
void Driver_112ef0(FCoronaActorTable *T, INT I) { T->AddItem(I); }
