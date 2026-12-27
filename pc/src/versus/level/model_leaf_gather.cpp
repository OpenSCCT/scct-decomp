// model_leaf_gather.cpp -- collect the BSP leaves that a box touches (Versus)
//
// The function takes its name from the recorded caller UModel::GetBoxLeaves (0x1085d0).
// Names marked (invented) follow their use here.
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/integer_types.h"
#include "model_leaf_nodes.h"
#include "../core/containers.h"
#include "../core/array_add_item.h"
#include "../math/core_math.h"

enum { INDEX_NONE = -1 };

TArray<INT> GLeafNodeStack;

extern "C" double __cdecl sqrt(double Value);
#pragma intrinsic(sqrt)

template <class T> inline T Min(const T A, const T B) { return (A <= B) ? A : B; }
template <class T> inline T Max(const T A, const T B) { return (A >= B) ? A : B; }

// The absolute value is taken by clearing the sign bit.
inline FLOAT appFabs(FLOAT Value)
{
    *(DWORD *)&Value &= 0x7fffffff;
    return Value;
}

inline FLOAT FVector::GetMin() const { return Min(Min(X, Y), Z); }

inline FLOAT FVector::GetMax() const { return Max(Max(X, Y), Z); }

struct FBspNode {
    FPlane Plane;        // 0x00
    BYTE unk_10[0x20];   // 0x10
    INT iBack;           // 0x30
    INT iFront;          // 0x34
    BYTE unk_38[0x14];   // 0x38
    SWORD iLeaf[2];      // 0x4c, back then front (invented)
    BYTE unk_50[0x0c];   // 0x50
};

class UModel {
public:
    BYTE unk_00[0x54];
    TArray<FBspNode> Nodes; // 0x54
};

// Nodes still to visit. The array is kept between calls (invented name).

// GatherLeaves: add to Leaves every leaf below iRoot that a box around Center reaches. A box that
// is nearly a cube is tested as its bounding sphere, any other by its extent along each normal.
void GatherLeaves(UModel *Model, INT iRoot, const FVector &Extent, const FVector &Center,
                  TArray<INT> &Leaves)
{
    if (GLeafNodeStack.Num() < Model->Nodes.Num())
        GLeafNodeStack.FArray::Add(Model->Nodes.Num() - GLeafNodeStack.Num(), sizeof(INT));
    INT *Stack = (INT *)GLeafNodeStack.Data;
    Stack[0] = iRoot;
    INT Top = 0;
    if (Extent.GetMin() * 2.f > Extent.GetMax()) {
        FLOAT Radius = ((FLOAT)sqrt((Extent.X * Extent.X) + (Extent.Y * Extent.Y)
                                    + (Extent.Z * Extent.Z)));
        do {
            INT iNode = Stack[Top--];
            FBspNode &Node = Model->Nodes(iNode);
            FLOAT Dist = Node.Plane.PlaneDot(Center);
            if (Dist < Radius) {
                if (Node.iBack != INDEX_NONE)
                    Stack[++Top] = Node.iBack;
                else if (Node.iLeaf[0] != INDEX_NONE)
                    Leaves.AddItem(Node.iLeaf[0]);
            }
            if (-Dist < Radius) {
                if (Node.iFront != INDEX_NONE)
                    Stack[++Top] = Node.iFront;
                else if (Node.iLeaf[1] != INDEX_NONE)
                    Leaves.AddItem(Node.iLeaf[1]);
            }
        } while (Top >= 0);
    } else {
        do {
            INT iNode = Stack[Top--];
            FBspNode &Node = Model->Nodes(iNode);
            FLOAT PushOut = appFabs(Node.Plane.X * Extent.X) + appFabs(Node.Plane.Y * Extent.Y)
                + appFabs(Node.Plane.Z * Extent.Z);
            FLOAT Dist = Node.Plane.PlaneDot(Center);
            if (Dist < PushOut) {
                if (Node.iBack != INDEX_NONE)
                    Stack[++Top] = Node.iBack;
                else if (Node.iLeaf[0] != INDEX_NONE)
                    Leaves.AddItem(Node.iLeaf[0]);
            }
            if (-Dist < PushOut) {
                if (Node.iFront != INDEX_NONE)
                    Stack[++Top] = Node.iFront;
                else if (Node.iLeaf[1] != INDEX_NONE)
                    Leaves.AddItem(Node.iLeaf[1]);
            }
        } while (Top >= 0);
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_GatherLeaves(UModel *Model, const FVector *Box, TArray<INT> *Leaves)
{
    GatherLeaves(Model, 0, Box[0], Box[1], Leaves[0]);
    GatherLeaves(Model, 1, Box[2], Box[3], Leaves[1]);
}
