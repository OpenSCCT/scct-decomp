// skeletal_frame_link.cpp -- callees of USkeletalMeshInstance::GetFrame as link context
//
// Never a unit of its own: GetFrame (0xba4f0) takes the register conventions of these functions
// from their bodies. The bodies follow the recorded units in
// mesh/skeletal_archives_quat_constructor.cpp, math/coords_pivot_inverse.cpp,
// mesh/skeletal_animation_linkup_build.cpp, core/arrays.c and mesh/skeletal_pose.cpp.
#include "skeletal_frame_types.h"

extern "C" __declspec(dllimport) void *__cdecl memmove(void *, const void *, unsigned int);

inline FLOAT appInvSqrt(FLOAT F)
{
    FLOAT R = 1.0f;
    R /= (FLOAT)sqrt(F);
    return R;
}

// FQuat::FQuat (0xc3030): the rotation of a coordinate system.
FQuat::FQuat(const FCoords &C)
{
    FQuat &CQ = *this;
    FLOAT Trace = C.XAxis.X + C.YAxis.Y + C.ZAxis.Z + 1.0f;
    if (Trace > 0.0f) {
        FLOAT S = appInvSqrt(Trace) * 0.5f;
        CQ.W = 0.25f / S;
        CQ.X = (C.ZAxis.Y - C.YAxis.Z) * S;
        CQ.Y = (C.XAxis.Z - C.ZAxis.X) * S;
        CQ.Z = (C.YAxis.X - C.XAxis.Y) * S;
    } else if (C.XAxis.X > C.YAxis.Y && C.XAxis.X > C.ZAxis.Z) {
        FLOAT S = appInvSqrt(C.XAxis.X + 1.0f - C.YAxis.Y - C.ZAxis.Z) * 0.5f;
        CQ.X = 0.5f * S;
        CQ.Y = (C.YAxis.X + C.XAxis.Y) * S;
        CQ.Z = (C.ZAxis.X + C.XAxis.Z) * S;
        CQ.W = (C.ZAxis.Y + C.YAxis.Z) * S;
    } else if (C.YAxis.Y > C.ZAxis.Z) {
        FLOAT S = appInvSqrt(C.YAxis.Y + 1.0f - C.XAxis.X - C.ZAxis.Z) * 0.5f;
        CQ.X = (C.YAxis.X + C.XAxis.Y) * S;
        CQ.Y = 0.5f * S;
        CQ.Z = (C.ZAxis.Y + C.YAxis.Z) * S;
        CQ.W = (C.ZAxis.X + C.XAxis.Z) * S;
    } else {
        FLOAT S = appInvSqrt(C.ZAxis.Z + 1.0f - C.XAxis.X - C.YAxis.Y) * 0.5f;
        CQ.X = (C.ZAxis.X + C.XAxis.Z) * S;
        CQ.Y = (C.ZAxis.Y + C.YAxis.Z) * S;
        CQ.Z = 0.5f * S;
        CQ.W = (C.YAxis.X + C.XAxis.Y) * S;
    }
}

// FCoords::PivotInverse (0x50480, name invented): this coordinate system relative to Other.
__declspec(noinline) FCoords FCoords::PivotInverse(const FCoords &Other) const
{
    FCoords InvOther = Other.Inverse();
    FCoords Temp;
    Temp.Origin = (Origin - Other.Origin).TransformVectorBy(InvOther);
    FCoords InvThis = Inverse();
    Temp.XAxis = InvThis.XAxis.TransformVectorBy(InvOther);
    Temp.YAxis = InvThis.YAxis.TransformVectorBy(InvOther);
    Temp.ZAxis = InvThis.ZAxis.TransformVectorBy(InvOther);
    return Temp;
}

// MeshAnimLinkup::Build (0xb6240, name invented): the bone of RefMesh for each bone of Mesh.
INT __cdecl MeshAnimLinkup::Build(USkeletalMesh *Mesh, USkeletalMesh *RefMesh)
{
    INT Matched = 0;
    BoneLinks.FArray::Empty(sizeof(INT), 0);
    BoneLinks.Add(Mesh->RefSkeleton.Num());
    for (INT i = 0; i < Mesh->RefSkeleton.Num(); i++) {
        BoneLinks(i) = -1;
        for (INT j = 0; j < RefMesh->RefSkeleton.Num(); j++) {
            if (RefMesh->RefSkeleton(j).Name == Mesh->RefSkeleton(i).Name) {
                BoneLinks(i) = j;
                Matched++;
                break;
            }
        }
    }
    return Matched;
}

// FArray::Remove (0x119c0)
void FArray::Remove(INT Index, INT Count, INT ElementSize)
{
    if (Count) {
        memmove((BYTE *)Data + Index * ElementSize, (BYTE *)Data + (Index + Count) * ElementSize,
                (ArrayNum - Index - Count) * ElementSize);
        ArrayNum -= Count;
        if ((3 * ArrayNum < 2 * ArrayMax || (ArrayMax - ArrayNum) * ElementSize >= 16384)
            && (ArrayMax - ArrayNum > 64 || ArrayNum == 0)) {
            ArrayMax = ArrayNum;
            if (!ArrayNum) {
                appFree(Data);
                Data = 0;
            } else
                Realloc(ElementSize);
        }
    }
}

// ComposeBonePose (0xb8540, name descriptive): poses the whole skeleton from one motion chunk.
void ComposeBonePose(USkeletalMesh *Mesh, FCoords *OutCoords, INT BoneIndex,
                     TArray<FQuat> *Orientations, TArray<FVector> &P, MotionChunk *Chunk,
                     MeshAnimLinkup *Map, FLOAT Time, USkeletalMeshInstance *Instance)
{
    TArray<FQuat> &Q = *Orientations;
    INT Num = Map->BoneLinks.Num();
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
        if (Map->BoneLinks(i) < 0) {
            P(i) = Bones(i).BonePos.Position;
            Q(i) = Bones(i).BonePos.Orientation;
        } else {
            Chunk->SampleTrack(i, Time, Q(i), P(i), Instance, 0, 0, 0);
        }
    }
    for (i = 0; i < Bones.Num(); i++) {
        Coords(i) = FQuatCoords(Q(i));
        Coords(i).Origin = P(i);
    }
    for (i = 1; i < Num; i++)
        Coords(i) = Coords(i).ApplyPivot(Coords(Bones(i).ParentIndex));
    *OutCoords = Coords(BoneIndex);
}

// Retail also calls these from objects built without link-time code generation, which holds them
// to the ordinary member convention. Taking their addresses has the same effect here.
INT (FArray::*GFrameLinkAdd)(INT, INT) = &FArray::Add;
void (FArray::*GFrameLinkRemove)(INT, INT, INT) = &FArray::Remove;
void (FArray::*GFrameLinkEmpty)(INT, INT) = &FArray::Empty;

// Retail reaches the allocator pointer from objects built without link-time code generation.
FMalloc **GFrameLinkMalloc = &GMalloc;
