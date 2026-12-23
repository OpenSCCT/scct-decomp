// serialize_link.cpp -- the serializers UStaticMesh::Serialize calls
//
// Never a unit of its own, only ltcg_context: the caller takes its register conventions from
// these bodies. They follow the recorded units in mesh/mesh_archives_empty.cpp,
// render/render_resource_archives.cpp, mesh/skeletal_archives_archive_4.cpp,
// static_mesh/static_mesh_destroy.cpp to static_mesh/static_mesh_arrays_remove_2.cpp,
// materials/texture_lazy_arrays.cpp and static_mesh/triangle_copy.cpp.
#include "archive_types.h"
#include "../core/compact_index.inl"

// Plain element arrays are serialized as one block, allocated under this label.

inline FArchive &operator<<(FArchive &Ar, FVector &V) { return Ar << V.X << V.Y << V.Z; }
inline FArchive &operator<<(FArchive &Ar, FPlane &P) { return Ar << P.X << P.Y << P.Z << P.W; }
inline FArchive &operator<<(FArchive &Ar, FColor &C) { return Ar << C.R << C.G << C.B << C.A; }
inline FArchive &operator<<(FArchive &Ar, FStaticMeshUV &UV) { return Ar << UV.U << UV.V; }

// 0x860d0
__declspec(noinline) FArchive &operator<<(FArchive &Ar, FBox &Box)
{
    BYTE bIsValid = (Box.Min.X - Box.Max.X != 1.f);
    Ar << Box.Min << Box.Max << bIsValid;
    if (Ar.IsLoading() && !bIsValid) {
        Box.Max.X = 0.f;
        Box.Min.X = 1.f;
    }
    return Ar;
}

// 0x86060
__declspec(noinline) FArchive &operator<<(FArchive &Ar, FSphere &Sphere)
{
    if (Ar.Ver() <= 61)
        return Ar << Sphere.X << Sphere.Y << Sphere.Z;
    else
        return Ar << Sphere.X << Sphere.Y << Sphere.Z << Sphere.W;
}

// 0xc2d50
__declspec(noinline) FArchive &operator<<(FArchive &Ar, FCoords &Coords)
{
    return Ar << Coords.Origin << Coords.XAxis << Coords.YAxis << Coords.ZAxis;
}

template <> FArchive &operator<<(FArchive &Ar, TArray<BYTE> &Array);                // 0xa8ea0

// 0xcd1b0
__declspec(noinline) FArchive &operator<<(FArchive &Ar, FStaticMeshSection &Section)
{
    if (Ar.Ver() < 0x5c) {
        if (Ar.Ver() >= 0x4a)
            Ar << Section.IsStrip;
        else if (Ar.IsLoading())
            Section.IsStrip = 0;
        Ar << *(UObject **)&Section.LegacyMaterial;
        INT Unused;
        Ar << Unused;
        Ar << Section.LegacyFirstIndex << Section.NumTriangles;
        _WORD UnusedA, UnusedB;
        Ar << UnusedA << UnusedB;
    } else if (Ar.Ver() < 0x70) {
        // These packages keep render data per section, which is dropped.
        FStaticMeshVertexStream OldVertices;
        FRawIndexBuffer OldIndicesA, OldIndicesB;
        TArray<FStaticMeshUVStream> OldUVStreams;
        INT Unused;
        Ar << Section.IsStrip << Section.NumTriangles << Section.NumPrimitives;
        Ar << *(UObject **)&Section.LegacyMaterial << Unused << OldVertices << OldIndicesA << OldIndicesB;
        if (Ar.Ver() >= 0x6f)
            Ar << OldUVStreams;
    } else {
        Ar << Section.IsStrip << Section.FirstIndex << Section.MinVertexIndex
           << Section.MaxVertexIndex << Section.NumTriangles << Section.NumPrimitives;
    }
    return Ar;
}

// 0xcd0e0
__declspec(noinline) FStaticMeshLightInfo::FStaticMeshLightInfo() {}

// 0xa4770
__declspec(noinline) FStaticMeshLightInfo::~FStaticMeshLightInfo() {}

// The build settings; the console targets are 1 to 3.
struct FBuildSettings {
    BYTE unk_0[0x80];
    INT TargetPlatform;
};
extern FBuildSettings *GBuildSettings;                          // 0x10c946cc

inline UBOOL IsConsoleTarget()
{
    INT Target = GBuildSettings->TargetPlatform;
    return Target == 1 || Target == 2 || Target == 3;
}

class AActor : public UObject {
public:
    BYTE unk_28[0x174 - 0x28];
    FLOAT unk_174;
    FLOAT unk_178;
    BYTE unk_17c[0x2d2 - 0x17c];
    BYTE unk_2d2;
    BYTE unk_2d3[0x2e8 - 0x2d3];
    DWORD unk_2e8;
    DWORD unk_2ec;
};

// 0xcd0f0
__declspec(noinline) FArchive &operator<<(FArchive &Ar, FStaticMeshLightInfo &Light)
{
    AActor *SavedActor = Light.LightActor;
    if (Ar.IsSaving() && IsConsoleTarget() && SavedActor && !(SavedActor->unk_2ec & 0x800000)
        && !(SavedActor->unk_2e8 & 0x20000) && SavedActor->unk_2d2 != 0x16
        && (SavedActor->unk_174 == 0.f || SavedActor->unk_178 == 0.f))
        Light.LightActor = 0;
    Ar << (UObject *&)Light.LightActor << Light.VisibilityBits << Light.Applied;
    if (Ar.IsSaving() && IsConsoleTarget())
        Light.LightActor = SavedActor;
    return Ar;
}

// 0xcda60
__declspec(noinline) FStaticMeshVertexStream::FStaticMeshVertexStream()
{
    CacheId = MakeCacheId(0xe1);
    Revision = 0;
}

// 0xcd6a0
__declspec(noinline) FStaticMeshUVStream::FStaticMeshUVStream()
{
    CacheId = MakeCacheId(0xe1);
    unk_10 = 0;
    Revision = 0;
}

// 0xcd430
__declspec(noinline) FStaticMeshUVStream::~FStaticMeshUVStream() {}

// 0xccea0
__declspec(noinline) FArchive &operator<<(FArchive &Ar, FStaticMeshCollisionNode &Node)
{
    INT Index;
    Index = Node.TriangleIndex;
    Ar << AR_INDEX(Index);
    Node.TriangleIndex = (SWORD)Index;
    Index = Node.CoplanarNode;
    Ar << AR_INDEX(Index);
    Node.CoplanarNode = (SWORD)Index;
    Index = Node.Children[0];
    Ar << AR_INDEX(Index);
    Node.Children[0] = (SWORD)Index;
    Index = Node.Children[1];
    Ar << AR_INDEX(Index);
    Node.Children[1] = (SWORD)Index;
    if (Ar.Ver() < 0x9d || Ar.Ver() == 0x9e)
        return Ar << *new (GLegacyNodeBoxes) FBox;
    return Ar << Node.PackedBox;
}

// 0xccf80
__declspec(noinline) FArchive &operator<<(FArchive &Ar, FLegacyCollisionTriangle &Triangle)
{
    Ar << Triangle.Plane;
    if (Ar.Ver() < 0x99) {
        FPlane Unused;
        Ar << Unused << Unused << Unused;
    }
    INT Index;
    Index = Triangle.VertexIndices[0];
    Ar << AR_INDEX(Index);
    Triangle.VertexIndices[0] = (SWORD)Index;
    Index = Triangle.VertexIndices[1];
    Ar << AR_INDEX(Index);
    Triangle.VertexIndices[1] = (SWORD)Index;
    Index = Triangle.VertexIndices[2];
    Ar << AR_INDEX(Index);
    Triangle.VertexIndices[2] = (SWORD)Index;
    Index = Triangle.MaterialIndex;
    Ar << AR_INDEX(Index);
    Triangle.MaterialIndex = (SWORD)Index;
    return Ar;
}

// A triangle corner in packages before version 111.
struct FLegacyMeshVertex {
    FVector Position;
    FVector Normal;
    FStaticMeshUV UV;
};

// 0x86b40
__declspec(noinline) FArchive &operator<<(FArchive &Ar, FLegacyMeshVertex &Vertex)
{
    return Ar << Vertex.Position << Vertex.Normal << Vertex.UV;
}

inline FColor MeshColor(BYTE R, BYTE G, BYTE B, BYTE A)
{
    return FColor(R, G, B, A);
}

// 0xcb070
__declspec(noinline) FArchive &operator<<(FArchive &Ar, FStaticMeshTriangle &Triangle)
{
    if (Ar.Ver() < 111) {
        FLegacyMeshVertex Old[3];
        Ar << Old[0] << Old[1] << Old[2];
        Triangle.Vertices[0] = Old[0].Position;
        Triangle.UVs[0][0] = Old[0].UV;
        Triangle.Colors[0] = MeshColor(255, 255, 255, 255);
        Triangle.Vertices[1] = Old[1].Position;
        Triangle.UVs[1][0] = Old[1].UV;
        Triangle.Colors[1] = MeshColor(255, 255, 255, 255);
        Triangle.Vertices[2] = Old[2].Position;
        Triangle.UVs[2][0] = Old[2].UV;
        Triangle.Colors[2] = MeshColor(255, 255, 255, 255);
        Triangle.NumUVs = 1;
    } else {
        Ar << Triangle.Vertices[0] << Triangle.Vertices[1] << Triangle.Vertices[2];
        Ar << Triangle.NumUVs;
        for (INT i = 0; i < Triangle.NumUVs; i++)
            Ar << Triangle.UVs[0][i] << Triangle.UVs[1][i] << Triangle.UVs[2][i];
        Ar << Triangle.Colors[0] << Triangle.Colors[1] << Triangle.Colors[2];
    }
    if (Ar.Ver() < 112) {
        FVector Unused;
        Ar << Unused;
        Ar << (UObject *&)Triangle.LegacyMaterial << Triangle.LegacyPolyFlags;
    } else {
        Ar << Triangle.MaterialIndex;
    }
    Ar << Triangle.SmoothingMask;
    return Ar;
}

inline FArchive &operator<<(FArchive &Ar, FStaticMeshUVStream &Stream)
{
    return Ar << Stream.UVs << Stream.unk_10 << Stream.Revision;
}

// 0xcc570
template <> __declspec(noinline) void TArray<FStaticMeshLightInfo>::Empty(INT Slack)
{
    for (INT i = 0; i < ArrayNum; i++)
        (&(*this)(i))->~FStaticMeshLightInfo();
    FArray::Empty(sizeof(FStaticMeshLightInfo), Slack);
}

// 0xcc430
template <> __declspec(noinline) void TArray<FStaticMeshUVStream>::Empty(INT Slack)
{
    for (INT i = 0; i < ArrayNum; i++)
        (&(*this)(i))->~FStaticMeshUVStream();
    FArray::Empty(sizeof(FStaticMeshUVStream), Slack);
}

template <class T> FArchive &operator<<(FArchive &Ar, TArray<T> &Array)
{
    Ar.CountBytes(Array.ArrayNum * sizeof(T), Array.ArrayMax * sizeof(T));
    if (Ar.IsLoading()) {
        INT Count;
        Ar << AR_INDEX(Count);
        Array.Empty(Count);
        for (INT i = 0; i < Count; i++)
            Ar << *new (Array) T;
    } else {
        Ar << AR_INDEX(Array.ArrayNum);
        for (INT i = 0; i < Array.ArrayNum; i++)
            Ar << Array(i);
    }
    return Ar;
}

// The colors' serializer is specialized because the compiler emits no instance of it.
template <> FArchive &operator<<(FArchive &Ar, TArray<FColor> &Array)
{
    Ar.CountBytes(Array.ArrayNum * sizeof(FColor), Array.ArrayMax * sizeof(FColor));
    if (Ar.IsLoading()) {
        INT Count;
        Ar << AR_INDEX(Count);
        Array.Empty(Count);
        for (INT i = 0; i < Count; i++)
            Ar << *new (Array) FColor;
    } else {
        Ar << AR_INDEX(Array.ArrayNum);
        for (INT i = 0; i < Array.ArrayNum; i++)
            Ar << Array(i);
    }
    return Ar;
}

template FArchive &operator<<(FArchive &Ar, TArray<FStaticMeshSection> &Array);
template FArchive &operator<<(FArchive &Ar, TArray<FStaticMeshLightInfo> &Array);
template FArchive &operator<<(FArchive &Ar, TArray<FStaticMeshUVStream> &Array);
template FArchive &operator<<(FArchive &Ar, TArray<FLegacyCollisionTriangle> &Array);
template FArchive &operator<<(FArchive &Ar, TArray<FStaticMeshCollisionNode> &Array);
template FArchive &operator<<(FArchive &Ar, TArray<FStaticMeshTriangle> &Array);

template <class T> __forceinline FArchive &SerializeBlock(FArchive &Ar, TArray<T> &Array)
{
    Ar.CountBytes(Array.ArrayNum * sizeof(T), Array.ArrayMax * sizeof(T));
    Ar << AR_INDEX(Array.ArrayNum);
    if (Ar.IsLoading()) {
        Array.ArrayMax = Array.ArrayNum;
        if (!Array.Data) {
            if (!Array.ArrayMax)
                return Ar;
            Array.Data = GMalloc->Malloc(Array.ArrayMax * sizeof(T), L"operator<<(TArray)");
        } else if (Array.ArrayMax) {
            Array.Realloc(sizeof(T));
        } else {
            Array.ArrayNum = 0;
            Array.ArrayMax = 0;
            GMalloc->Free(Array.Data);
            Array.Data = 0;
            return Ar;
        }
    }
    Ar.Serialize(Array.Data, Array.ArrayNum * sizeof(T));
    return Ar;
}

template <> FArchive &operator<<(FArchive &Ar, TArray<BYTE> &Array)
{
    return SerializeBlock(Ar, Array);
}

template <> FArchive &operator<<(FArchive &Ar, TArray<_WORD> &Array)
{
    return SerializeBlock(Ar, Array);
}

template <> FArchive &operator<<(FArchive &Ar, TArray<FStaticMeshVertex> &Array)
{
    return SerializeBlock(Ar, Array);
}

template <> FArchive &operator<<(FArchive &Ar, TArray<FStaticMeshUV> &Array)
{
    return SerializeBlock(Ar, Array);
}

template <class T> FArchive &operator<<(FArchive &Ar, TSArray<T> &Array)
{
    Ar.CountBytes(Array.ArrayNum * sizeof(T), Array.ArrayNum * sizeof(T));
    Ar << AR_INDEX(Array.ArrayNum);
    if (Array.ArrayNum > 0) {
        if (Ar.IsLoading()) {
            if (!Array.Data)
                Array.Data = GMalloc->Malloc(Array.ArrayNum * sizeof(T), L"operator<<(TArray)");
            else
                Array.Realloc(sizeof(T));
        }
        Ar.Serialize(Array.Data, Array.ArrayNum * sizeof(T));
    }
    return Ar;
}

template FArchive &operator<<(FArchive &Ar, TSArray<FPlane> &Array);
template FArchive &operator<<(FArchive &Ar, TSArray<FStaticMeshCollisionTriangle> &Array);

// 0x207ec0 for the planes, 0xcc470 for the triangles
template <class T> INT TSArray<T>::Add(INT Count)
{
    return FSArray::Add(Count, sizeof(T));
}
template INT TSArray<FPlane>::Add(INT Count);
template INT TSArray<FStaticMeshCollisionTriangle>::Add(INT Count);

// 0xccb60. Deferred loads remember the archive position.
template <class T> FArchive &operator<<(FArchive &Ar, TLazyArray<T> &Array)
{
    if (Ar.IsLoading()) {
        INT SeekPos = 0;
        if (Ar.Ver() <= 61) {
            Ar.AttachLazyLoader(&Array);
            INT SkipCount;
            Ar << AR_INDEX(SkipCount);
            // The old archive path reads the current position and returns.
            Ar.Tell();
            return Ar;
        }
        if (Ar.Ver() >= 0xaf) {
            INT Skip;
            Ar << Skip << (TArray<T> &)Array;
            return Ar;
        }
        Ar << SeekPos;
        if (GUglyHackFlags & 8)
            Ar << (TArray<T> &)Array;
        else
            Ar.AttachLazyLoader(&Array);
        if (!GLazyLoad)
            Array.Load();
        Ar.Seek(SeekPos);
    } else if (Ar.IsSaving() && Ar.Ver() > 61) {
        if (Ar.Ver() >= 0xaf) {
            INT Skip = 0;
            Ar << Skip << (TArray<T> &)Array;
        } else {
            // Backpatch the end position so a reader can skip the data.
            INT CountPos = Ar.Tell();
            Ar << CountPos << (TArray<T> &)Array;
            INT EndPos = Ar.Tell();
            Ar.Seek(CountPos);
            Ar << EndPos;
            Ar.Seek(EndPos);
        }
    } else {
        Ar << (TArray<T> &)Array;
    }
    return Ar;
}

template FArchive &operator<<(FArchive &Ar, TLazyArray<FStaticMeshTriangle> &Array);

// 0xcc4c0
template <class T> TArray<T>::TArray(const TArray &Other) : FArray(Other.ArrayNum, sizeof(T))
{
    ArrayNum = 0;
    for (INT i = 0; i < Other.ArrayNum; i++)
        new (*this) T(Other(i));
}
template TArray<FStaticMeshTriangle>::TArray(const TArray &Other);

// 0x11a70
__declspec(noinline) void FSArray::Realloc(INT ElementSize)
{
    Data = GMalloc->Realloc(Data, ArrayNum * ElementSize, SimpleArrayTag);
}
