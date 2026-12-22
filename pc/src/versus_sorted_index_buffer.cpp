// versus_sorted_index_buffer.cpp -- the triangles of a static mesh section, sorted back to front
// (Versus 0x14c4d0, 0x14c500, 0x14c520).
#include "versus_static_mesh_render_types.h"
#include "versus_mem_mark.h"
#include "versus_app_round_to_int.h"

extern "C" __declspec(dllimport) void __cdecl qsort(
    void *Base, unsigned Count, unsigned Width, int(__cdecl *Compare)(const void *, const void *));

template <class T> inline T Max(const T A, const T B) { return A >= B ? A : B; }

template <class T> inline T *New(FMemStack &Mem, INT Count)
{
    return (T *)Mem.PushBytes(Count * sizeof(T), 8);
}

// A triangle and the squared distance of its farthest corner (invented name).
struct FSortedTriangle {
    FLOAT Distance;
    INT Index[3];
};

// CompareSortedTriangles (invented name): orders triangles from the farthest to the nearest.
int __cdecl CompareSortedTriangles(const FSortedTriangle *A, const FSortedTriangle *B)
{
    return (INT)(B->Distance - A->Distance);
}

// FSortedIndexBuffer::GetSize
INT FSortedIndexBuffer::GetSize()
{
    return StaticMesh->Sections(SectionIndex).NumPrimitives * 3 * sizeof(_WORD);
}

// FSortedIndexBuffer::GetContents
void FSortedIndexBuffer::GetContents(void *Data)
{
    FMemMark Mark(GSceneMem);
    _WORD *Dest = (_WORD *)Data;
    FStaticMeshSection &Section = StaticMesh->Sections(SectionIndex);
    _WORD *Indices = &StaticMesh->IndexBuffer.Indices(Section.FirstIndex);
    FStaticMeshVertex *Vertices = &StaticMesh->VertexStream.Vertices(0);
    FSortedTriangle *Triangles = New<FSortedTriangle>(GSceneMem, Section.NumPrimitives);

    if (Section.IsStrip) {
        FSortedTriangle *Triangle = Triangles;
        for (INT i = 0; i < Section.NumPrimitives; i++) {
            _WORD A = Indices[i];
            _WORD B = Indices[i + 1];
            _WORD C = Indices[i + 2];
            if (A != B && A != C && B != C) {
                if (i & 1) {
                    _WORD Swap = A;
                    A = B;
                    B = Swap;
                }
                Triangle->Index[0] = A;
                Triangle->Index[1] = B;
                Triangle->Index[2] = C;
                INT DistanceA, DistanceB, DistanceC;
                RoundToInt(&DistanceA, (Vertices[A].Position - ViewOrigin).SizeSquared());
                RoundToInt(&DistanceB, (Vertices[B].Position - ViewOrigin).SizeSquared());
                RoundToInt(&DistanceC, (Vertices[C].Position - ViewOrigin).SizeSquared());
                Triangle->Distance = Max(DistanceA, Max(DistanceB, DistanceC));
                Triangle++;
            }
        }
    } else {
        for (INT i = 0; i < Section.NumPrimitives; i++) {
            Triangles[i].Index[0] = Indices[i * 3];
            Triangles[i].Index[1] = Indices[i * 3 + 1];
            Triangles[i].Index[2] = Indices[i * 3 + 2];
            INT DistanceA, DistanceB, DistanceC;
            RoundToInt(&DistanceA,
                       (Vertices[Indices[i * 3]].Position - ViewOrigin).SizeSquared());
            RoundToInt(&DistanceB,
                       (Vertices[Indices[i * 3 + 1]].Position - ViewOrigin).SizeSquared());
            RoundToInt(&DistanceC,
                       (Vertices[Indices[i * 3 + 2]].Position - ViewOrigin).SizeSquared());
            Triangles[i].Distance = Max(DistanceA, Max(DistanceB, DistanceC));
        }
    }

    qsort(Triangles, Section.NumPrimitives, sizeof(FSortedTriangle),
          (int(__cdecl *)(const void *, const void *))CompareSortedTriangles);

    if (ReverseOrder) {
        for (INT i = 0; i < Section.NumPrimitives; i++) {
            *Dest++ = Triangles[i].Index[2] + BaseVertexIndex - Section.MinVertexIndex;
            *Dest++ = Triangles[i].Index[1] + BaseVertexIndex - Section.MinVertexIndex;
            *Dest++ = Triangles[i].Index[0] + BaseVertexIndex - Section.MinVertexIndex;
        }
    } else {
        for (INT i = 0; i < Section.NumPrimitives; i++) {
            *Dest++ = Triangles[i].Index[0] + BaseVertexIndex - Section.MinVertexIndex;
            *Dest++ = Triangles[i].Index[1] + BaseVertexIndex - Section.MinVertexIndex;
            *Dest++ = Triangles[i].Index[2] + BaseVertexIndex - Section.MinVertexIndex;
        }
    }
    Mark.Pop();
}

// Scaffolding for the link, not part of the units.
QWORD FSortedIndexBuffer::GetCacheId() { return CacheId; }
INT FSortedIndexBuffer::GetRevision() { return 1; }
void Escape(void *);
void Driver_14c520(UStaticMesh *Mesh, INT Section, _WORD Base, UBOOL Reverse, const FVector &View)
{
    FSortedIndexBuffer Buffer(Mesh, Section, View, Base, Reverse);
    Escape(&Buffer);
    Escape(CompareSortedTriangles);
}
