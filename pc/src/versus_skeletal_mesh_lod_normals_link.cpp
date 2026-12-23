// versus_skeletal_mesh_lod_normals_link.cpp -- link context for the detail level builder
//
// BuildSkinningStreams takes its registers from this callee. It is not a unit.
#include "versus_core_math.h"

#include "versus_lod_model_streams.h"

extern "C" DOUBLE __cdecl sqrt(DOUBLE X);
extern "C" __declspec(dllimport) DOUBLE __cdecl floor(DOUBLE X);
#pragma intrinsic(sqrt)

inline FLOAT appFloor(FLOAT Value) { return (FLOAT)floor(Value); }

struct FPackedNormal {
    DWORD X : 10;
    DWORD Y : 10;
    DWORD Z : 10;
    DWORD unk_30 : 2;
};

// FAKEMATCH: the original is 0x1448f0. This body differs from it in a few instructions.
// PackPointNormals (invented name): sums the face normals at every skinning point and packs
// each into three ten-bit fields.
void PackPointNormals(FStaticLODModel *Model)
{
    if (!Model->Faces.Items.Num())
        return;
    TArray<FVector> Normals;
    Normals.AddZeroed(Model->SkinPoints.Num());
    for (INT i = 0; i < Model->Faces.Items.Num(); i++) {
        INT Point[3];
        for (INT k = 0; k < 3; k++)
            Point[k] = Model->Wedges.Items(Model->Faces.Items(i).iWedge[k]).iVertex;
        FVector Normal = (Model->SkinPoints(Point[0]).Point - Model->SkinPoints(Point[1]).Point) ^
                         (Model->SkinPoints(Point[2]).Point - Model->SkinPoints(Point[0]).Point);
        for (INT k = 0; k < 3; k++)
            Normals(Point[k]) += Normal;
    }
    for (INT i = 0; i < Normals.Num(); i++) {
        FVector &Normal = Normals(i);
        FLOAT Scale = 1.f / appSqrt(Normal.X * Normal.X + Normal.Y * Normal.Y +
                                    Normal.Z * Normal.Z + 0.0001f);
        Normal = FVector(Normal.X * Scale, Normal.Y * Scale, Normal.Z * Scale);
        FLOAT PZ = appFloor((Normals(i).Z + 1.f) * 511.f + 0.5f);
        FLOAT PY = appFloor((Normals(i).Y + 1.f) * 511.f + 0.5f);
        FLOAT PX = appFloor((Normals(i).X + 1.f) * 511.f + 0.5f);
        FPackedNormal Packed;
        Packed.Z = (INT)PZ;
        Packed.Y = (INT)PY;
        Packed.X = (INT)PX;
        Model->SkinPoints(i).Normal = *(DWORD *)&Packed;
    }
}
