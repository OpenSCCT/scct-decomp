// mesh_vertex_places.cpp -- the places of the vertices of an instance for callers outside the renderer
#include "skeletal_views.h"

// Draws an instance whose bones are up to date. The name and the last parameter are invented.
void DrawSkeletalMesh(FLevelSceneNode *SceneNode, void *Lights, AActor *Owner, FRenderInterface *RI, UBOOL unk5); // 0xf4c60

// USkeletalMeshInstance::Render: slot 38. The name is invented.
void USkeletalMeshInstance::Render(FLevelSceneNode *SceneNode, void *Lights, FRenderInterface *RI)
{
    INT NumBones;
    GetFrame(Owner, SceneNode, 0, 0, NumBones, 0);
    DrawSkeletalMesh(SceneNode, Lights, Owner, RI, 1);
}

// NoteVertexCount: reads how many vertices a mesh has and how many a frame has. What was done with the numbers is no longer in
// the program. All names are invented.
// FAKEMATCH: the original used the number in code that left nothing but these two stores; volatile keeps them here.
inline void NoteVertexCount(USkeletalMeshInstance *Instance, USkeletalMesh *SkeletalMesh, AActor *Owner, FVector *Out,
                            INT Stride, INT &Count)
{
    volatile DWORD NumVerts = SkeletalMesh->Points.Num();
    NumVerts = (DWORD)Count;
}
extern void (*const NoteVertexCountCopy)(USkeletalMeshInstance *, USkeletalMesh *, AActor *, FVector *, INT, INT &) =
    NoteVertexCount;

// USkeletalMeshInstance::GetMeshVerts: slot 79. The vertices are counted by the mesh and by the frame.
void USkeletalMeshInstance::GetMeshVerts(AActor *InOwner, FVector *Out, INT Stride, INT &Count)
{
    static TArray<FVector> Vertices;
    USkeletalMesh *SkeletalMesh = (USkeletalMesh *)GetMesh();
    Vertices.AddZeroed(SkeletalMesh->Points.Num());
    GetFrame(InOwner, 0, &Vertices(0), sizeof(FVector), Count, 1);
    FVector *Dest = Out;
    NoteVertexCount(this, SkeletalMesh, InOwner, Out, Stride, Count);
    for (INT i = 0; i < Count; i++) {
        *Dest = Vertices(i);
        Dest = (FVector *)((BYTE *)Dest + Stride);
    }
    Vertices.Reset();
}
