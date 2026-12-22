// versus_skeletal_software_skinning.cpp -- the software skinner of the skeletal mesh
//
// Every rendered vertex is one record of the level of detail's skinning stream: a header word for
// each bone that moves it, then its texture coordinates. The headers are written by
// BuildSkinningStreams (versus_lod_model_streams.cpp). Names are descriptive.
#include "versus_skeletal_pose_types.h"

extern "C" void _mm_prefetch(const char *Address, int Hint);
#pragma intrinsic(_mm_prefetch)
#define _MM_HINT_T0 1

// A point as the skinning loop reads it: the normal is packed into the last word.
struct FSkinPoint {
    FVector Point;
    DWORD Normal;
};

// One vertex of the software skinner's output.
struct FSkinVertex {
    FVector Position;
    FVector Normal;
    FLOAT U, V;
};

// A skinned point that several vertices share.
struct FSharedVertex {
    FVector Position;
    FVector Normal;
};

// The members of a level of detail that the skinner reads.
struct FSkinLODModel {
    TArray<DWORD> SkinningStream;
    TArray<FSkinPoint> SkinPoints;
    BYTE unk_18[0x100 - 0x18];
    INT NumSharedWedges;
    BYTE unk_104[0x110 - 0x104];
};

// Prefetches the 64 bytes at Address, one 32-byte cache line at a time.
inline void Prefetch(const void *Address)
{
    const char *Line = (const char *)Address;
    _mm_prefetch(Line, _MM_HINT_T0);
    _mm_prefetch(Line + 32, _MM_HINT_T0);
}

// Unpacks three signed 10-bit components; the result is not scaled to unit length.
inline FVector UnpackNormal(DWORD Normal)
{
    return FVector((FLOAT)(INT)((Normal & 0x3ff) - 0x1ff),
                   (FLOAT)(INT)(((Normal >> 10) & 0x3ff) - 0x1ff),
                   (FLOAT)(INT)(((Normal >> 20) & 0x3ff) - 0x1ff));
}

// The low 28 bits of a header hold the bone's weight.
inline FLOAT BoneWeight(DWORD Header)
{
    FLOAT Weight = (FLOAT)((FLOAT)(INT)(Header & 0xfffffff) * (1.f / (65535.f * 4096.f)));
    return Weight;
}

// The low 12 bits of a header are the offset of the bone's transform in units of eight bytes.
inline const FCoords &BoneTransform(const TArray<FCoords> &Transforms, DWORD Header)
{
    return *(const FCoords *)((const FLOAT *)Transforms.Data + (Header & 0xfff) * 2);
}

// SkinMeshVertices (descriptive name): moves every vertex of the current level of detail by its
// bones and writes positions, unscaled normals and texture coordinates.
void SkinMeshVertices(USkeletalMesh *Mesh, USkeletalMeshInstance *Instance, FSkinVertex *Vertices,
                      INT Stride, INT &VertexCount)
{
    TArray<FCoords> &Bones = Instance->CachedCoords;
    TArray<FLOAT> Shared;
    TArray<FCoords> Transforms;
    FSkinLODModel &Lod = ((FSkinLODModel *)Mesh->LODModels.Data)[Instance->CurrentLOD];
    Transforms.Add(Bones.Num());
    Shared.Add(Lod.NumSharedWedges * 6);

    for (INT i = 0; i < Bones.Num(); i++) {
        FCoords &Bone = *((FCoords *)Bones.Data + i);
        FCoords *Ref = &Mesh->InverseReferencePose(i);
        FCoords &T = Transforms(i);
        Prefetch(&Bone + 1);
        Prefetch(Ref + 1);
        Prefetch(&T + 1);
        FVector &Origin = T.Origin;
        Origin = Bone.Origin;
        Origin.X += (Ref->Origin | Bone.XAxis);
        Origin.Y += (Ref->Origin | Bone.YAxis);
        Origin.Z += (Ref->Origin | Bone.ZAxis);
        T.XAxis = Ref->XAxis * Bone.XAxis.X + Ref->YAxis * Bone.XAxis.Y + Ref->ZAxis * Bone.XAxis.Z;
        T.YAxis = Ref->XAxis * Bone.YAxis.X + Ref->YAxis * Bone.YAxis.Y + Ref->ZAxis * Bone.YAxis.Z;
        T.ZAxis = Ref->XAxis * Bone.ZAxis.X + Ref->YAxis * Bone.ZAxis.Y + Ref->ZAxis * Bone.ZAxis.Z;
    }

    FSkinVertex *Vertex = Vertices;
    DWORD *Stream = (DWORD *)Lod.SkinningStream.Data;
    FSharedVertex *SharedVertex = (FSharedVertex *)Shared.Data;
    FSkinPoint *Point = (FSkinPoint *)Lod.SkinPoints.Data;
    DWORD Header;
    while ((Header = *Stream) < 0xffffffff) {
        DWORD PackedNormal;
        DWORD Kind = Header & 0xf0000000;
        if (Kind == 0) {
            const FSkinPoint &Source = *Point;
            const FCoords &M = BoneTransform(Transforms, Header);
            Vertex->Position.X = (Source.Point | M.XAxis) + M.Origin.X;
            Vertex->Position.Y = (Source.Point.X * M.YAxis.X + Source.Point.Y * M.YAxis.Y
                    + Source.Point.Z * M.YAxis.Z) + M.Origin.Y;
            Vertex->Position.Z = (Source.Point | M.ZAxis) + M.Origin.Z;
            PackedNormal = Source.Normal;
            FVector N = UnpackNormal(PackedNormal);
            Vertex->Normal.X = (N | M.XAxis);
            Vertex->Normal.Y = (N | M.YAxis);
            Vertex->Normal.Z = (N | M.ZAxis);
            Vertex->U = *(FLOAT *)&Stream[1];
            Vertex->V = *(FLOAT *)&Stream[2];
            Point++;
            Vertex++;
            Stream += 3;
        } else if (Header >= 0xf0000000) {
            DWORD Index = Header & 0xfffffff;
            Vertex->Position = *(FVector *)&Shared(Index);
            Vertex->Normal = *(FVector *)&Shared(Index + 3);
            Vertex->U = *(FLOAT *)&Stream[1];
            Vertex->V = *(FLOAT *)&Stream[2];
            Vertex++;
            Stream += 3;
        } else if (!(Header & 0xe0000000)) {
            DWORD Header2 = Stream[1];
            FLOAT Weight = BoneWeight(Header);
            FLOAT Weight2 = BoneWeight(Header2);
            const FVector &P = Point->Point;
            const FCoords &M = BoneTransform(Transforms, Header);
            const FCoords &M2 = BoneTransform(Transforms, Stream[1]);
            PackedNormal = Point->Normal;
            FVector N((FLOAT)((INT)(PackedNormal & 0x3ff) - 0x1ff),
                      (FLOAT)((INT)((PackedNormal >> 10) & 0x3ff) - 0x1ff),
                      (FLOAT)((INT)((PackedNormal >> 20) & 0x3ff) - 0x1ff));
            FVector P1, N1;
            P1.X = ((P | M.XAxis) + M.Origin.X) * Weight;
            P1.Y = ((P | M.YAxis) + M.Origin.Y) * Weight;
            P1.Z = ((P | M.ZAxis) + M.Origin.Z) * Weight;
            N1.X = (N.X * M.XAxis.X + N.Y * M.XAxis.Y + N.Z * M.XAxis.Z) * Weight;
            N1.Y = (N.X * M.YAxis.X + N.Y * M.YAxis.Y + N.Z * M.YAxis.Z) * Weight;
            N1.Z = (N.X * M.ZAxis.X + N.Y * M.ZAxis.Y + N.Z * M.ZAxis.Z) * Weight;
            FLOAT PositionX = P1.X + ((P | M2.XAxis) + M2.Origin.X) * Weight2;
            Vertex->Position.X = PositionX;
            FLOAT PositionY = P1.Y + ((P | M2.YAxis) + M2.Origin.Y) * Weight2;
            Vertex->Position.Y = PositionY;
            FLOAT PositionZ = P1.Z + ((P | M2.ZAxis) + M2.Origin.Z) * Weight2;
            Vertex->Position.Z = PositionZ;
            FLOAT NormalX = N1.X + (N.X * M2.XAxis.X + N.Y * M2.XAxis.Y
                    + N.Z * M2.XAxis.Z) * Weight2;
            Vertex->Normal.X = NormalX;
            FLOAT NormalY = N1.Y + (N.X * M2.YAxis.X + N.Y * M2.YAxis.Y
                    + N.Z * M2.YAxis.Z) * Weight2;
            Vertex->Normal.Y = NormalY;
            FLOAT NormalZ = N1.Z + (N.X * M2.ZAxis.X + N.Y * M2.ZAxis.Y
                    + N.Z * M2.ZAxis.Z) * Weight2;
            Vertex->Normal.Z = NormalZ;
            Vertex->U = *(FLOAT *)&Stream[2];
            Vertex->V = *(FLOAT *)&Stream[3];
            Point++;
            Vertex++;
            Stream += 4;
        } else if (Kind == 0x80000000) {
            const FCoords &M = BoneTransform(Transforms, Header);
            PackedNormal = Point->Normal;
            FVector N = UnpackNormal(PackedNormal);
            FLOAT PositionX = (Point->Point | M.XAxis) + M.Origin.X;
            SharedVertex->Position.X = PositionX;
            Vertex->Position.X = PositionX;
            FLOAT PositionY = (M.YAxis | Point->Point) + M.Origin.Y;
            SharedVertex->Position.Y = PositionY;
            Vertex->Position.Y = PositionY;
            FLOAT PositionZ = (Point->Point.X * M.ZAxis.X + Point->Point.Y * M.ZAxis.Y
                    + Point->Point.Z * M.ZAxis.Z) + M.Origin.Z;
            SharedVertex->Position.Z = PositionZ;
            Vertex->Position.Z = PositionZ;
            Vertex->Normal.X = SharedVertex->Normal.X = (N | M.XAxis);
            Vertex->Normal.Y = SharedVertex->Normal.Y = (N | M.YAxis);
            Vertex->Normal.Z = SharedVertex->Normal.Z = (N | M.ZAxis);
            SharedVertex++;
            Point++;
            Vertex->U = *(FLOAT *)&Stream[1];
            Vertex->V = *(FLOAT *)&Stream[2];
            Vertex++;
            Stream += 3;
        } else if (Kind == 0x90000000) {
            DWORD Header2 = Stream[1];
            const FCoords &M = BoneTransform(Transforms, Header);
            const FCoords &M2 = BoneTransform(Transforms, Header2);
            const FLOAT Weight = BoneWeight(Header);
            const FLOAT Weight2 = BoneWeight(Header2);
            PackedNormal = Point->Normal;
            FVector N((FLOAT)((INT)(PackedNormal & 0x3ff) - 0x1ff),
                      (FLOAT)((INT)((PackedNormal >> 10) & 0x3ff) - 0x1ff),
                      (FLOAT)((INT)((PackedNormal >> 20) & 0x3ff) - 0x1ff));
            FVector P1, N1;
            const FVector &P = Point->Point;
            P1.X = ((P | M.XAxis) + M.Origin.X) * Weight;
            P1.Y = ((P | M.YAxis) + M.Origin.Y) * Weight;
            P1.Z = ((P | M.ZAxis) + M.Origin.Z) * Weight;
            N1.Z = (N | M.ZAxis) * Weight;
            N1.X = (N | M.XAxis) * Weight;
            N1.Y = (N | M.YAxis) * Weight;
            P1.X += ((P | M2.XAxis) + M2.Origin.X) * Weight2;
            Vertex->Position.X = SharedVertex->Position.X = P1.X;
            P1.Y += ((P | M2.YAxis) + M2.Origin.Y) * Weight2;
            Vertex->Position.Y = SharedVertex->Position.Y = P1.Y;
            P1.Z += ((P | M2.ZAxis) + M2.Origin.Z) * Weight2;
            Vertex->Position.Z = SharedVertex->Position.Z = P1.Z;
            Vertex->Normal.X = SharedVertex->Normal.X = N1.X
                    + (N | M2.XAxis) * Weight2;
            Vertex->Normal.Y = SharedVertex->Normal.Y = N1.Y
                    + (N | M2.YAxis) * Weight2;
            Vertex->Normal.Z = SharedVertex->Normal.Z = N1.Z
                    + (N | M2.ZAxis) * Weight2;
            SharedVertex++;
            Point++;
            Vertex->U = *(FLOAT *)&Stream[2];
            Vertex->V = *(FLOAT *)&Stream[3];
            Vertex++;
            Stream += 4;
        } else if ((Header & 0x70000000) > 0x10000000) {
            INT NumBones = (INT)((Header >> 28) & 7) + 1;
            const FVector &P = Point->Point;
            const FCoords &M = BoneTransform(Transforms, Header);
            FLOAT Weight = (FLOAT)((FLOAT)(INT)(Header & 0xfffffff) * (1.f / (65535.f * 4096.f)));
            PackedNormal = Point->Normal;
            FVector N((FLOAT)((INT)(PackedNormal & 0x3ff) - 0x1ff),
                      (FLOAT)((INT)((PackedNormal >> 10) & 0x3ff) - 0x1ff),
                      (FLOAT)((INT)((PackedNormal >> 20) & 0x3ff) - 0x1ff));
            FVector Position, Normal;
            Normal.X = Weight * (M.XAxis | N);
            Position.X = Weight * ((P | M.XAxis) + M.Origin.X);
            Normal.Y = Weight * (M.YAxis | N);
            Position.Y = Weight * ((P | M.YAxis) + M.Origin.Y);
            Normal.Z = Weight * (M.ZAxis | N);
            Position.Z = Weight * ((P | M.ZAxis) + M.Origin.Z);
            for (INT Bone = 1; Bone < NumBones; Bone++) {
                DWORD Header2 = Stream[Bone];
                const FCoords &M2 = BoneTransform(Transforms, Header2);
                FLOAT Weight2 = (FLOAT)(INT)(Header2 & 0xfffffff);
                Weight2 *= 1.f / (65535.f * 4096.f);
                Position.X += Weight2 * ((P | M2.XAxis) + M2.Origin.X);
                Position.Y += Weight2 * ((P | M2.YAxis) + M2.Origin.Y);
                Position.Z += Weight2 * ((P | M2.ZAxis) + M2.Origin.Z);
                Normal.X += Weight2 * (N.X * M2.XAxis.X + N.Y * M2.XAxis.Y + N.Z * M2.XAxis.Z);
                Normal.Y += Weight2 * (N.X * M2.YAxis.X + N.Y * M2.YAxis.Y + N.Z * M2.YAxis.Z);
                Normal.Z += Weight2 * (N.X * M2.ZAxis.X + N.Y * M2.ZAxis.Y + N.Z * M2.ZAxis.Z);
            }
            Point++;
            if (Header & 0x80000000) {
                SharedVertex->Position = Position;
                Vertex->Position = Position;
                SharedVertex->Normal = Normal;
                Vertex->Normal = Normal;
                SharedVertex++;
            } else {
                Vertex->Position = Position;
                Vertex->Normal = Normal;
            }
            Vertex->U = *(FLOAT *)&Stream[NumBones];
            Vertex->V = *(FLOAT *)&Stream[NumBones + 1];
            Vertex++;
            Stream += NumBones + 2;
        }
    }
}
