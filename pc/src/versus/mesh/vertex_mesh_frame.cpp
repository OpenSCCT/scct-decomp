// vertex_mesh_frame.cpp -- the current animation frame of a vertex mesh instance
#include "../core/array_empty_all_plain.h"
#include "vertex_mesh_frame.h"

// FAKEMATCH: the original is FVector::operator+=. Without the copy of the sum that the operator returns,
// the index operands of the tween loop come in retail's order.
inline void AddTo(FVector &Sum, const FVector &V)
{
    Sum.X += V.X;
    Sum.Y += V.Y;
    Sum.Z += V.Z;
}

// UVertMeshInstance::GetFrame. Brings the cached vertices and normals to the current point of the
// animation, then copies them out: the positions alone for task 1, else position and normal for
// every wedge. A negative AnimFrame is a tween from the cached pose to the first frame.
void UVertMeshInstance::GetFrame(AActor *Owner, FLevelSceneNode *SceneNode, FVector *ResultVerts,
                                 INT Stride, INT &VertexCount, INT Task)
{
    UVertMesh *Mesh = (UVertMesh *)GetMesh();
    INT VertsRequested = Min(VertexCount, Mesh->VertexCount);
    INT NumVerts = VertsRequested;
    UBOOL bCacheValid = 1;

    if (!CachedVerts.Num() || CachedMesh != GetMesh()) {
        if (CachedMesh != GetMesh()) {
            CachedVerts.Empty();
            CachedNormals.Empty();
        }
        CachedVerts.Add(Mesh->VertexCount);
        CachedNormals.Add(Mesh->VertexCount);
        bCacheValid = 0;
        TweenProgress = 1.f;
        CachedMesh = GetMesh();
        CachedSequence = NAME_None;
        CachedFrame = 0.f;
    }

    FVector *Verts = &CachedVerts(0);
    FVector *Normals = &CachedNormals(0);
    FMeshAnimSeq *Seq = FindAnimSeq(AnimSequence);

    if (!(AnimFrame >= 0.f) && bCacheValid) {
        // Vertices that were not cached before wait until the tween is nearly done.
        NumVerts = Min(NumVerts, CachedVertexCount);
        CachedVertexCount = NumVerts;
        VertexCount = NumVerts;

        FLOAT TweenStart = Seq ? -1.f / Seq->NumFrames : 0.f;
        INT FrameOffset = Seq ? Seq->StartFrame * Mesh->VertexCount : 0;
        FLOAT Alpha = 1.f - AnimFrame / CachedFrame;
        if (CachedSequence != AnimSequence)
            TweenProgress = 0.f;
        if (CachedSequence != AnimSequence || Alpha < 0.f || Alpha > 1.f) {
            CachedFrame = TweenStart;
            Alpha = 0.f;
            CachedSequence = AnimSequence;
        }
        TweenProgress += (1.f - TweenProgress) * Alpha;

        if (TweenProgress > 0.97f) {
            if (NumVerts < VertsRequested) {
                FMeshVert *MeshVerts = &Mesh->Verts(FrameOffset);
                FMeshNorm *MeshNormals = &Mesh->Normals(FrameOffset);
                for (INT i = NumVerts; i < VertsRequested; i++) {
                    FVector &Vertex = Verts[i];
                    Vertex = MeshVerts[i].Vector();
                    Normals[i] = FVector(MeshNormals[i].X - 512.f, MeshNormals[i].Y - 512.f,
                                         MeshNormals[i].Z - 512.f);
                }
                VertexCount = VertsRequested;
                NumVerts = VertsRequested;
                CachedVertexCount = VertsRequested;
            }
        } else if (!(Alpha <= 0.f)) {
            FMeshVert *MeshVerts = &Mesh->Verts(FrameOffset);
            FMeshNorm *MeshNormals = &Mesh->Normals(FrameOffset);
            for (INT i = 0; i < NumVerts; i++) {
                FVector &Vertex = Verts[i];
                AddTo(Vertex, (MeshVerts[i].Vector() - Vertex) * Alpha);
                AddTo(Normals[i], (FVector(MeshNormals[i].X - 512.f, MeshNormals[i].Y - 512.f,
                                           MeshNormals[i].Z - 512.f) - Normals[i]) * Alpha);
            }
        }
        CachedFrame = AnimFrame;
    } else {
        INT FrameOffset1 = 0;
        INT FrameOffset2 = 0;
        FLOAT Alpha = 0.f;
        VertexCount = VertsRequested;
        CachedVertexCount = VertsRequested;
        if (Seq) {
            FLOAT Frame = ::Max(AnimFrame, 0.f) * Seq->NumFrames;
            INT Whole = appFloor(Frame);
            Alpha = Frame - Whole;
            FrameOffset1 = (Seq->StartFrame + Whole % Seq->NumFrames) * Mesh->VertexCount;
            FrameOffset2 = (Seq->StartFrame + (Whole + 1) % Seq->NumFrames) * Mesh->VertexCount;
        }
        if (Alpha <= 0.f) {
            FMeshVert *MeshVerts = &Mesh->Verts(FrameOffset1);
            FMeshNorm *MeshNormals = &Mesh->Normals(FrameOffset1);
            for (INT i = 0; i < VertsRequested; i++) {
                FVector &Vertex = Verts[i];
                Vertex = MeshVerts[i].Vector();
                Normals[i] = FVector(MeshNormals[i].X - 512.f, MeshNormals[i].Y - 512.f,
                                     MeshNormals[i].Z - 512.f);
            }
        } else {
            FMeshVert *MeshVerts1 = &Mesh->Verts(FrameOffset1);
            FMeshVert *MeshVerts2 = &Mesh->Verts(FrameOffset2);
            FMeshNorm *MeshNormals1 = &Mesh->Normals(FrameOffset1);
            FMeshNorm *MeshNormals2 = &Mesh->Normals(FrameOffset2);
            for (INT i = 0; i < VertsRequested; i++) {
                // Next is the following frame's value, of the vertex and then of its normal.
                FVector FrameVertex(MeshVerts1[i].X, MeshVerts1[i].Y, MeshVerts1[i].Z);
                FVector Next(MeshVerts2[i].X, MeshVerts2[i].Y, MeshVerts2[i].Z);
                FVector &Vertex = Verts[i];
                Vertex = FrameVertex + (Next - FrameVertex) * Alpha;
                FVector FrameNormal = FVector(MeshNormals1[i].X - 512.f, MeshNormals1[i].Y - 512.f,
                                              MeshNormals1[i].Z - 512.f);
                Next = FVector(MeshNormals2[i].X - 512.f, MeshNormals2[i].Y - 512.f,
                               MeshNormals2[i].Z - 512.f);
                Normals[i] = FrameNormal + (Next - FrameNormal) * Alpha;
            }
        }
    }

    if (Task == 1) {
        for (INT i = 0; i < VertexCount; i++) {
            *ResultVerts = Verts[i];
            ResultVerts = (FVector *)((BYTE *)ResultVerts + Stride);
        }
    } else {
        for (INT i = 0; i < Mesh->Wedges.Num(); i++) {
            INT Index = Mesh->Wedges(i).iVertex;
            if (Index < NumVerts) {
                FStreamVertex *Vertex = (FStreamVertex *)ResultVerts;
                Vertex->Position = Verts[Index];
                Vertex->Normal = Normals[Index];
            }
            ResultVerts = (FVector *)((BYTE *)ResultVerts + Stride);
        }
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_GetFrame(UVertMeshInstance *Instance, AActor *Owner, FLevelSceneNode *SceneNode,
                     FVector *Verts, INT Stride, INT &Count, INT Task)
{
    Escape(&GMalloc);
    Instance->UVertMeshInstance::GetFrame(Owner, SceneNode, Verts, Stride, Count, Task);
    Instance->UVertMeshInstance::GetFrame(Owner, SceneNode, Verts, Stride, Count, Task);
}
