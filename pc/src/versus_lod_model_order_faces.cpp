// versus_lod_model_order_faces.cpp -- face order of a skeletal detail level for the vertex cache
// (Versus 0x145a10).
#include "versus_lod_model_streams.h"

// Copies a face member by member, as retail does here.
inline void CopyFace(FMeshFace &Dest, const FMeshFace &Src)
{
    for (INT k = 0; k < 3; k++)
        Dest.iWedge[k] = Src.iWedge[k];
    Dest.MaterialIndex = Src.MaterialIndex;
}

// TArray<FMeshFace>::AddItem with the copy above.
inline void AddFace(TArray<FMeshFace> &Faces, const FMeshFace &Item)
{
    INT Index = Faces.Add();
    CopyFace(Faces(Index), Item);
}

// FAKEMATCH: the original is FArray::Add (0x44e0). Retail calls it for the first item and expands it
// inside the loops; this twin marks the call.
struct FArrayCall : public FArray {
    INT AddCall(INT Count, INT ElementSize);
};

// OrderFaces (invented name): reorders the faces of a detail level so that each one is followed by the
// unused face of the same material whose corners it shares or that were used before.
void OrderFaces(FStaticLODModel *Model)
{
    TArray<INT> Order;
    TArray<INT> FaceUsed;
    TArray<INT> WedgeUsed;

    WedgeUsed.AddZeroed(Model->Wedges.Items.Num());
    FaceUsed.AddZeroed(Model->Faces.Items.Num());

    INT Current = 0;
    Order(((FArrayCall &)Order).AddCall(1, sizeof(INT))) = 0;
    for (INT i = 0; i < Model->Faces.Items.Num() - 1; i++) {
        FaceUsed(Current) = 1;
        INT Material = Model->Faces.Items(Current).MaterialIndex;
        INT Corner[3];
        for (INT k = 0; k < 3; k++) {
            Corner[k] = Model->Faces.Items(Current).iWedge[k];
            WedgeUsed(Corner[k]) = 1;
        }

        INT Best = -1;
        INT BestScore = -1;
        for (INT j = 0; j < Model->Faces.Items.Num(); j++) {
            if (FaceUsed(j) == 0) {
                INT Score = 0;
                for (INT k = 0; k < 3; k++) {
                    for (INT l = 0; l < 3; l++) {
                        if (Corner[l] == Model->Faces.Items(j).iWedge[k])
                            Score += 16;
                        Score += WedgeUsed(Model->Faces.Items(j).iWedge[k]);
                    }
                }
                if (Model->Faces.Items(j).MaterialIndex != Material)
                    Score = 0;
                if (Score > BestScore || Best == -1) {
                    BestScore = Score;
                    Best = j;
                }
            }
        }
        Order.AddItem(Best);
        Current = Best;
    }

    TArray<FMeshFace> Faces;
    for (INT i = 0; i < Model->Faces.Items.Num(); i++)
        AddFace(Faces, Model->Faces.Items(Order(i)));
    for (INT i = 0; i < Model->Faces.Items.Num(); i++)
        CopyFace(Model->Faces.Items(i), Faces(i));
    Faces.Empty();
    Order.Empty();
    FaceUsed.Empty();
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void CollectActiveBones(FStaticLODModel *Model, USkeletalMesh *Mesh);
void Driver_145a10(USkeletalMesh *Mesh, FStaticLODModel *Models, INT Lod)
{
    FStaticLODModel *Model = &Models[Lod];
    Escape(&GMalloc);
    OrderFaces(Model);
    CollectActiveBones(Model, Mesh);
}
