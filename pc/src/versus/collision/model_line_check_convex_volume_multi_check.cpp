// model_line_check_convex_volume_multi_check.cpp -- FConvexVolume: a line or box against a convex
// volume

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/integer_types.h"
#include "../core/memory_allocator.h"
#include "../math/core_math.h"
#include "../core/containers.h"
#include "../core/array_add_item.h"
#include "../core/array_remove.h"
#include "../core/array_empty_all.h"
#include "../level/model_vertex.h"

#define INDEX_NONE -1
#define PF_Invisible 0x00000001

template <class T> class TTransArray : public TArray<T>
{
public:
    void *Owner;
};

FLOAT BoxPushOut(const FVector &Normal, const FVector &Size);

struct FBspNode
{
    FPlane Plane;               // 0x00
    BYTE unk_10[0x28 - 0x10];
    INT iVertPool;              // 0x28
    INT iSurf;                  // 0x2c
    INT iBack;                  // 0x30
    INT iFront;                 // 0x34
    INT iPlane;                 // 0x38
    BYTE unk_3c[0x5a - 0x3c];
    BYTE NumVertices;           // 0x5a
    BYTE unk_5b;
};

struct FBspSurf
{
    BYTE unk_00[0x14];
    DWORD PolyFlags;            // 0x14
    BYTE unk_18[0x2c - 0x18];
};

class UModel
{
public:
    BYTE unk_00[0x54];
    TTransArray<FBspNode> Nodes;    // 0x54
    TTransArray<FVert> Verts;       // 0x64
    TTransArray<FVector> Vectors;   // 0x74
    TTransArray<FVector> Points;    // 0x84
    TTransArray<FBspSurf> Surfs;    // 0x94

    INT ConvexVolumeMultiCheck(
        FBox &Box, FPlane *Planes, INT NumPlanes, const FVector &Dir, TArray<INT> &Result);
};

// recursive BSP node filter for ConvexVolumeMultiCheck.
void ConvexVolumeMultiCheckFilter(
    UModel *Model, INT iNode, const FVector &Location, const FVector &Extent,
    const FVector &Dir, TArray<INT> &Result)
{
    while (iNode != INDEX_NONE)
    {
        FBspNode &Node = Model->Nodes(iNode);
        FLOAT PushOut = BoxPushOut(Node.Plane, Extent);
        FLOAT Dist = Node.Plane.PlaneDot(Location);

        if (Dist > PushOut)
        {
            iNode = Node.iFront;
        }
        else if (Dist < -PushOut)
        {
            iNode = Node.iBack;
        }
        else
        {
            while (iNode != INDEX_NONE)
            {
                FVector Normal = Model->Nodes(iNode).Plane;
                if ((Normal | Dir) < -0.0001f)
                    Result.AddItem(iNode);
                iNode = Model->Nodes(iNode).iPlane;
            }
            ConvexVolumeMultiCheckFilter(Model, Node.iFront, Location, Extent, Dir, Result);
            iNode = Node.iBack;
        }
    }
}

// UModel::ConvexVolumeMultiCheck.
INT UModel::ConvexVolumeMultiCheck(
    FBox &Box, FPlane *Planes, INT NumPlanes, const FVector &Dir, TArray<INT> &Result)
{
    Result.Empty();
    if (Nodes.Num())
    {
        ConvexVolumeMultiCheckFilter(
            this, 0, Box.GetCenter(), Box.GetExtent() * 1.1f, Dir, Result);
        for (INT NodeIndex = 0; NodeIndex < Result.Num(); NodeIndex++)
        {
            FBspNode &Node = Nodes(Result(NodeIndex));
            if (!(Surfs(Node.iSurf).PolyFlags & PF_Invisible))
            {
                for (INT PlaneIndex = 0; PlaneIndex < NumPlanes; PlaneIndex++)
                {
                    UBOOL Outside = 1;
                    for (INT VertexIndex = 0; VertexIndex < Node.NumVertices; VertexIndex++)
                    {
                        if (Planes[PlaneIndex].PlaneDot(
                                Points(Verts(Node.iVertPool + VertexIndex).pVertex)) > 0.0f)
                        {
                            Outside = 0;
                            break;
                        }
                    }
                    if (Outside)
                    {
                        Result.Remove(NodeIndex--);
                        break;
                    }
                }
            }
        }
    }
    return Result.Num();
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);

// BoxPushOut
__declspec(noinline) FLOAT BoxPushOut(const FVector &Normal, const FVector &Size)
{
    FLOAT PX = Normal.X * Size.X;
    FLOAT PY = Normal.Y * Size.Y;
    FLOAT PZ = Normal.Z * Size.Z;
    DWORD A = *(DWORD *)&PX & 0x7fffffff;
    DWORD B = *(DWORD *)&PY & 0x7fffffff;
    DWORD C = *(DWORD *)&PZ & 0x7fffffff;
    *(DWORD *)&PX = A % (B | 1);
    *(DWORD *)&PY = B;
    *(DWORD *)&PZ = C;
    return PX + PY + PZ;
}

#pragma inline_depth(0)
INT Driver_143590(
    UModel *Model, FBox *Box, FPlane *Planes, INT NumPlanes,
    const FVector *Dir, TArray<INT> *Result)
{
    Escape(&GMalloc);
    return Model->ConvexVolumeMultiCheck(*Box, Planes, NumPlanes, *Dir, *Result);
}
#pragma inline_depth()
