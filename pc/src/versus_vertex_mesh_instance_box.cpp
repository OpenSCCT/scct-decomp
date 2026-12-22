// versus_vertex_mesh_instance_box.cpp -- the box a vertex mesh instance is culled with
#include "versus_vertex_mesh_instance.h"

// UVertMeshInstance::GetRenderBoundingBox. A playing sequence is bounded by the boxes of the two
// frames it blends.
FBox UVertMeshInstance::GetRenderBoundingBox(const AActor *Owner)
{
    UVertMesh *VertMesh = GetVertMesh();
    FMeshAnimSeq *Seq = FindAnimSeq(AnimSequence);
    FBox Box;
    if (Seq && AnimFrame >= 0.f) {
        INT Frame = (INT)floor((AnimFrame + 1.f) * Seq->NumFrames);
        INT First = Seq->StartFrame + Frame % Seq->NumFrames;
        INT Second = Seq->StartFrame + (Frame + 1) % Seq->NumFrames;
        Box = VertMesh->BoundingBoxes(First) + VertMesh->BoundingBoxes(Second);
    } else {
        Box = VertMesh->BoundingBox;
    }
    return Box;
}
