// versus_vertex_mesh_archive_link.cpp -- the array serializers UVertMesh::Serialize calls
//
// Context for the link, never a unit of its own. The bodies follow the recorded units in
// versus_mesh_section_archive.cpp, versus_mesh_anim_seq_archive.cpp, versus_vd4_item_0313.cpp,
// versus_vector_array_archive.cpp, versus_vd3_item_0314.cpp and versus_vd3_item_0350.cpp.
#include "versus_vertex_mesh_archive_types.h"
#include "versus_compact_index.inl"

extern const TCHAR ArrayArchiveTag[];
extern unsigned __int64 GCacheIdCounter;

inline FArchive &operator<<(FArchive &Ar, FVector &V) { return Ar << V.X << V.Y << V.Z; }
inline FArchive &operator<<(FArchive &Ar, FMeshVert &V) { return Ar << V.Packed; }

// 0x869e0
FArchive &operator<<(FArchive &Ar, FSmoothSection &S)
{
    Ar << S.Fields[0];
    Ar << S.Fields[1];
    Ar << S.Fields[2];
    Ar << S.Fields[3];
    Ar << S.Fields[4];
    Ar << S.Fields[5];
    Ar << S.Fields[6];
    Ar << S.Fields[7];
    Ar << S.Fields[8];
    if (!Ar.IsPersistent())
        Ar << S.VertexStream << S.IndexBuffer;
    return Ar;
}
FMeshVertexStream::FMeshVertexStream() : unk_4(0)
{
    CacheId = GCacheIdCounter++ * 0x100 + 0xe1;
    Revision = 0;
    unk_20 = 0;
    unk_24 = 0;
}
FRawIndexBuffer::FRawIndexBuffer()
{
    CacheId = GCacheIdCounter++ * 0x100 + 0xe2;
    Revision = 0;
}
FSmoothSection::FSmoothSection() {}

FArchive &operator<<(FArchive &Ar, FStreamVertex &V)
{
    return Ar << V.Position << V.Normal << V.U << V.V;
}
FMeshAnimSeq::FMeshAnimSeq() : Name(NAME_None), StartFrame(0), NumFrames(0), Rate(30.f) {}
FMeshAnimSeq::~FMeshAnimSeq() {}
FArchive &operator<<(FArchive &Ar, TArray<FName> &Array);
FArchive &operator<<(FArchive &Ar, TArray<FMeshAnimNotify> &Array);
FArchive &operator<<(FArchive &Ar, FMeshAnimSeq &S)
{
    if (Ar.Ver() >= 115)
        Ar << S.unk_28;
    else
        S.unk_28 = 0;
    Ar << S.Name;
    Ar << S.Groups;
    Ar << S.StartFrame;
    Ar << S.NumFrames;
    Ar << S.Notifys;
    Ar << S.Rate;
    return Ar;
}

#include "versus_element_array_archive.inl"

template FArchive &operator<<(FArchive &Ar, TArray<FStreamVertex> &Array);
template FArchive &operator<<(FArchive &Ar, TArray<FMeshVert> &Array);
template FArchive &operator<<(FArchive &Ar, TArray<INT> &Array);
template FArchive &operator<<(FArchive &Ar, TArray<FMeshAnimSeq> &Array);
template FArchive &operator<<(FArchive &Ar, TArray<FBox> &Array);
template FArchive &operator<<(FArchive &Ar, TArray<FSphere> &Array);
template FArchive &operator<<(FArchive &Ar, TArray<FSmoothSection> &Array);

template <> FArchive &operator<<(FArchive &Ar, TArray<_WORD> &Array)
{
    Ar.CountBytes(Array.ArrayNum * sizeof(_WORD), Array.ArrayMax * sizeof(_WORD));
    Ar << AR_INDEX(Array.ArrayNum);
    if (Ar.IsLoading()) {
        Array.ArrayMax = Array.ArrayNum;
        if (!Array.Data) {
            if (!Array.ArrayMax)
                return Ar;
            Array.Data = GMalloc->Malloc(Array.ArrayMax * sizeof(_WORD), ArrayArchiveTag);
        } else if (Array.ArrayMax) {
            Array.Realloc(sizeof(_WORD));
        } else {
            Array.ArrayNum = 0;
            Array.ArrayMax = 0;
            GMalloc->Free(Array.Data);
            Array.Data = 0;
            return Ar;
        }
    }
    Ar.Serialize(Array.Data, Array.ArrayNum * sizeof(_WORD));
    return Ar;
}

// Retail serializes section arrays from other meshes too.
void Driver_Sections(FArchive &Ar, TArray<FSmoothSection> *Arrays)
{
    for (INT i = 0; i < 4; i++)
        Ar << Arrays[i];
}
