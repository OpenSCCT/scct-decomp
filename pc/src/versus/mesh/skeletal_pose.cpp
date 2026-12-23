// skeletal_pose.cpp -- posing a whole skeleton from one motion chunk
#include "../core/array_clear_plain.h"
#include "../math/quat_coords.h"

// ComposeBonePose (descriptive name): samples every bone of Chunk at Time, composes the bones
// along the hierarchy, and returns the frame of BoneIndex. A bone without a track keeps its
// reference pose.
void ComposeBonePose(USkeletalMesh *Mesh, FCoords *OutCoords, INT BoneIndex,
                     TArray<FQuat> *Orientations, TArray<FVector> &P, MotionChunk *Chunk,
                     FBoneMap *Map, FLOAT Time, USkeletalMeshInstance *Instance)
{
    TArray<FQuat> &Q = *Orientations;
    INT Num = Map->Num;
    Q.Empty(Num);
    Q.Add(Num);
    P.Empty(Num);
    P.Add(Num);
    TArray<FCoords> Coords;
    Coords.Empty(Num);
    Coords.Add(Num);
    TArray<FMeshBone> &Bones = Mesh->RefSkeleton;
    INT i;
    for (i = 0; i < Num; i++) {
        if (Map->Map[i] < 0) {
            P(i) = Bones(i).BonePos.Position;
            Q(i) = Bones(i).BonePos.Orientation;
        } else {
            Chunk->SampleTrack(i, Time, Q(i), P(i), Instance, 0, 0, 0);
        }
    }
    for (i = 0; i < Bones.Num(); i++) {
        Coords(i) = FCoords(Q(i));
        Coords(i).Origin = P(i);
    }
    for (i = 1; i < Num; i++)
        Coords(i) = Coords(i).ApplyPivot(Coords(Bones(i).ParentIndex));
    *OutCoords = Coords(BoneIndex);
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_ComposePose(USkeletalMeshInstance *Instance, USkeletalMesh *Mesh, INT First,
                        MotionChunk *Chunk, FBoneMap *Map, FLOAT Time)
{
    Escape(&GMalloc);
    TArray<FQuat> Q;
    TArray<FVector> P;
    FCoords Coords;
    ComposeBonePose(Mesh, &Coords, First, &Q, P, Chunk, Map, Time, Instance);
    Escape(&Coords);
    ComposeBonePose(Mesh, &Coords, First + 1, &Q, P, Chunk, Map, Time + 1.f, Instance);
    Escape(&Coords);
}
