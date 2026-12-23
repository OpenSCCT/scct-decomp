// batch_sorted.cpp -- indices of the translucent elements of a static mesh batch
// (Versus 0x14b360, 0x14b3e0).
#include "batch_streams.h"
#include "../math/app_round_to_int.h"

extern "C" __declspec(dllimport) void __cdecl qsort(
    void *Base, unsigned Count, unsigned Width, int(__cdecl *Compare)(const void *, const void *));

// A triangle and the squared distance of its farthest corner (invented name).
struct FBatchSortedTriangle {
    INT Distance;
    INT Index[3];
};

// CompareBatchTriangles (invented name): orders triangles from the farthest to the nearest.
int __cdecl CompareBatchTriangles(const FBatchSortedTriangle *A, const FBatchSortedTriangle *B)
{
    return B->Distance - A->Distance;
}

// FAKEMATCH: the original is FPlane::operator-. Retail builds the difference part by part here, from
// a copy of the second plane, and through the constructor in the static mesh renderer.
inline FPlane SubtractParts(const FPlane &A, FPlane B)
{
    FPlane Result;
    Result.X = A.X - B.X;
    Result.Y = A.Y - B.Y;
    Result.Z = A.Z - B.Z;
    Result.W = A.W - B.W;
    return Result;
}

// FStaticMeshBatchSortedIndexBuffer::GetContents
void FStaticMeshBatchSortedIndexBuffer::GetContents(void *Data)
{
    _WORD *Dest = (_WORD *)Data;
    for (INT i = 0; i < NumElements; i++) {
        FStaticMeshBatchElement &Element = Batch->Elements(ElementIndices[i]);
        FDynamicActor *RenderData = Element.Actor->GetActorRenderData();
        FStaticMeshSection &Section = Element.Actor->StaticMesh->Sections(Element.SectionIndex);
        if (SubtractParts(RenderData->BoundingSphere, ViewOrigin).SizeSquared() < 8192.f * 8192.f) {
            FMemMark Mark(GSceneMem);
            FVector LocalOrigin = RenderData->WorldToLocal.TransformFVector(ViewOrigin);
            _WORD *Indices = &Element.Actor->StaticMesh->IndexBuffer.Indices(Section.FirstIndex);
            FStaticMeshVertex *Vertices = &Element.Actor->StaticMesh->VertexStream.Vertices(0);
            FBatchSortedTriangle *Triangles =
                (FBatchSortedTriangle *)GSceneMem.PushBytes(
                    Section.NumPrimitives * sizeof(FBatchSortedTriangle), 8);
            for (INT j = 0; j < Section.NumPrimitives; j++) {
                Triangles[j].Index[0] = Indices[j * 3];
                Triangles[j].Index[1] = Indices[j * 3 + 1];
                Triangles[j].Index[2] = Indices[j * 3 + 2];
                INT DistanceA, DistanceB, DistanceC;
                RoundToInt(&DistanceA,
                           (Vertices[Indices[j * 3]].Position - LocalOrigin).SizeSquared());
                RoundToInt(&DistanceB,
                           (Vertices[Indices[j * 3 + 1]].Position - LocalOrigin).SizeSquared());
                RoundToInt(&DistanceC,
                           (Vertices[Indices[j * 3 + 2]].Position - LocalOrigin).SizeSquared());
                Triangles[j].Distance = Max(DistanceA, Max(DistanceB, DistanceC));
            }
            qsort(Triangles, Section.NumPrimitives, sizeof(FBatchSortedTriangle),
                  (int(__cdecl *)(const void *, const void *))CompareBatchTriangles);
            for (INT j = 0; j < Section.NumPrimitives; j++) {
                if (RenderData->Determinant < 0.f) {
                    *Dest++ = Triangles[j].Index[2] - Section.MinVertexIndex + Element.MinVertexIndex;
                    *Dest++ = Triangles[j].Index[1] - Section.MinVertexIndex + Element.MinVertexIndex;
                    *Dest++ = Triangles[j].Index[0] - Section.MinVertexIndex + Element.MinVertexIndex;
                } else {
                    *Dest++ = Triangles[j].Index[0] - Section.MinVertexIndex + Element.MinVertexIndex;
                    *Dest++ = Triangles[j].Index[1] - Section.MinVertexIndex + Element.MinVertexIndex;
                    *Dest++ = Triangles[j].Index[2] - Section.MinVertexIndex + Element.MinVertexIndex;
                }
            }
            Mark.Pop();
        } else {
            _WORD *Indices = &Element.Actor->StaticMesh->IndexBuffer.Indices(Section.FirstIndex);
            if (RenderData->Determinant < 0.f) {
                for (INT j = 0; j < Section.NumPrimitives; j++) {
                    _WORD A = *Indices++;
                    _WORD B = *Indices++;
                    _WORD C = *Indices++;
                    *Dest++ = C - Section.MinVertexIndex + Element.MinVertexIndex;
                    *Dest++ = B - Section.MinVertexIndex + Element.MinVertexIndex;
                    *Dest++ = A - Section.MinVertexIndex + Element.MinVertexIndex;
                }
            } else {
                for (INT j = 0; j < Section.NumPrimitives; j++) {
                    *Dest++ = Element.MinVertexIndex - Section.MinVertexIndex + *Indices++;
                    *Dest++ = Element.MinVertexIndex - Section.MinVertexIndex + *Indices++;
                    *Dest++ = Element.MinVertexIndex - Section.MinVertexIndex + *Indices++;
                }
            }
        }
    }
}

// Scaffolding for the link, not part of the units.
void Escape(void *);
void *operator new(unsigned Size, void *Place) { return Place; }
unsigned __int64 FStaticMeshBatchSortedIndexBuffer::GetCacheId() { return CacheId; }
INT FStaticMeshBatchSortedIndexBuffer::GetRevision() { return 1; }
INT FStaticMeshBatchSortedIndexBuffer::GetSize() { return Size; }
void Driver_14b3e0(void *Place)
{
    Escape(new (Place) FStaticMeshBatchSortedIndexBuffer);
    Escape(CompareBatchTriangles);
}
