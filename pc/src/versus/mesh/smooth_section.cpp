// smooth_section.cpp -- FSmoothSection, the triangles of one material of an animated mesh
#include "skin_streams.h"
#include "lod_mesh_records.h"
#include "../core/lazy_archive.h"
#include "../core/array_destroy.h"
#include "../core/array_free.h"
#include "../core/element_array_archive.inl"

// Not inline: the destructor of a list of sections calls it.
template<class T> void TArray<T>::Remove(INT Index, INT Count)
{
    for (INT i = Index; i < Index + Count; i++)
        (&(*this)(i))->~T();
    FArray::Remove(Index, Count, sizeof(T));
}

inline FArchive &operator<<(FArchive &Ar, FVector &V)
{
    return Ar << V.X << V.Y << V.Z;
}

inline FArchive &operator<<(FArchive &Ar, FMeshVert &Vertex)
{
    return Ar << *(DWORD *)&Vertex;
}

FArchive &operator<<(FArchive &Ar, TArray<_WORD> &Array);

// FAKEMATCH: the original is the plain TArray<T>::Empty. These two specializations drop its loop
// over the empty destructor, which the program does not have here.
template <> inline void TArray<FMeshVert>::Empty(INT Slack)
{
    FArray::Empty(sizeof(FMeshVert), Slack);
}

template <> inline void TArray<FStreamVertex>::Empty(INT Slack)
{
    FArray::Empty(sizeof(FStreamVertex), Slack);
}

FSmoothSection::FSmoothSection() {}

FSmoothSection::~FSmoothSection() {}

FSmoothSectionList::FSmoothSectionList() {}

FArchive &operator<<(FArchive &Ar, FStreamVertex &Vertex)
{
    return Ar << Vertex.Position << Vertex.Normal << Vertex.U << Vertex.V;
}

// The streams are built from the mesh. Only an archive that does not persist keeps them.
FArchive &operator<<(FArchive &Ar, FSmoothSection &Section)
{
    Ar << Section.MaterialIndex;
    Ar << Section.FirstIndex;
    Ar << Section.MinIndex;
    Ar << Section.MaxIndex;
    Ar << Section.unk_8;
    Ar << Section.unk_a;
    Ar << Section.unk_c;
    Ar << Section.FirstFace;
    Ar << Section.NumFaces;
    if (!Ar.IsPersistent())
        Ar << Section.VertexStream.Vertices << Section.VertexStream.Revision
           << Section.IndexBuffer.Indices << Section.IndexBuffer.Revision;
    return Ar;
}

template void TArray<FSmoothSection>::Remove(INT Index, INT Count);
template TArray<FSmoothSection>::~TArray();
template void TArray<FSmoothSection>::Empty(INT Slack);
template FArchive &operator<<(FArchive &Ar, TArray<FSmoothSection> &Array);
template FArchive &operator<<(FArchive &Ar, TArray<FMeshVert> &Array);
template FArchive &operator<<(FArchive &Ar, TArray<FStreamVertex> &Array);

// Scaffolding for the link, not part of the units.
void Escape(void *);
inline void *operator new(unsigned int, void *Mem) { return Mem; }

struct FDriverSectionLists {
    FSmoothSectionList Lists[4];

    FDriverSectionLists() {}
};

FArchive &Driver_SmoothSections(FArchive &Ar, TArray<FSmoothSection> *Sections, void **Storage,
                                INT Index)
{
    Escape(&GMalloc);
    for (INT i = 0; i < 4; i++)
        Ar << Sections[i];
    Sections[0].Empty(1);
    Sections[1].~TArray();
    Sections[2].~TArray();
    Sections[3].Remove(Index, 1);
    Sections[4].Remove(0, Index);
    new (Storage[0]) FSmoothSection;
    new (Storage[1]) FSmoothSection;
    new (Storage[2]) FDriverSectionLists;
    ((FSmoothSection *)Storage[3])->~FSmoothSection();
    return Ar;
}

FArchive &Driver_MeshVertices(FArchive &Ar, TArray<FMeshVert> *Verts, TArray<FStreamVertex> *Vertices)
{
    return Ar << Verts[0] << Verts[1] << Vertices[0] << Vertices[1];
}
