// versus_lod_model_point_normals.cpp -- point normals of a skeletal detail level, packed for
// skinning (Versus 0x1448f0)
#include "versus_lod_model_point_normals.h"

// PackPointNormals (invented name; the shipped editor traces the same function as
// UnSkeletalTools_CalculateNormals): sums the face normals at every skinning point, normalizes
// the sums and stores each in ten bits per component.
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
        Normals(Point[0]) += Normal;
        Normals(Point[1]) += Normal;
        Normals(Point[2]) += Normal;
    }

    for (INT i = 0; i < Normals.Num(); i++) {
        FVector &Normal = Normals(i);
        FLOAT Scale = 1.f / appSqrt((Normal | Normal) + 0.0001f);
        Normal = Normal * Scale;
        Model->SkinPoints(i).Normal = FPackedNormal(appRound((Normals(i).X + 1.f) * 511.f),
                                                    appRound((Normals(i).Y + 1.f) * 511.f),
                                                    appRound((Normals(i).Z + 1.f) * 511.f));
    }
}

// Scaffolding for the link, not part of the unit.
void BuildSkinningStreamsTail(FStaticLODModel *Model);
void Driver_1448f0(FStaticLODModel *Model)
{
    PackPointNormals(Model);
    BuildSkinningStreamsTail(Model);
}
