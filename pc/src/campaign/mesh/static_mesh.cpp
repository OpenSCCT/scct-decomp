// static_mesh.cpp -- UStaticMesh: what a mesh without bones answers about itself, and its vertex buffer
#include "static_mesh.h"
#include "../materials/material.h"

// The size of the class as its registration states it.
typedef char UStaticMeshSize[sizeof(UStaticMesh) == 0x1e4 ? 1 : -1];

// operator<<: stores one triangle.
FArchive &operator<<(FArchive &Ar, FStaticMeshTriangle &Triangle)
{
    return Ar << Triangle.Vertices[0] << Triangle.Vertices[1] << Triangle.Vertices[2] << Triangle.Normal
              << *(UObject **)&Triangle.Material << Triangle.unk_7c << Triangle.unk_80;
}

// operator<<: stores one section. The material comes last.
FArchive &operator<<(FArchive &Ar, FStaticMeshSection &Section)
{
    if (Ar.GetPackageVer() >= 0x79)
        Ar << Section.unk_c;
    Ar << Section.unk_8;
    Ar << Section.FirstIndex << Section.MinVertexIndex << Section.MaxVertexIndex;
    Ar << Section.NumTriangles << Section.NumPrimitives;
    Ar << Section.unk_4;
    Ar << *(UObject **)&Section.Material;
    return Ar;
}

// UStaticMesh::GetRenderBoundingBox: the box of the mesh itself, whatever actor shows it.
FBox UStaticMesh::GetRenderBoundingBox(const AActor *Owner)
{
    return BoundingBox;
}

// UStaticMesh::RebuildLighting: a static mesh keeps no light maps.
void UStaticMesh::RebuildLighting(AActor *Owner, UBOOL bOption)
{
}

// UStaticMesh::UpdateMaterialFlags: notes what the materials do. A section without one counts as opaque.
void UStaticMesh::UpdateMaterialFlags()
{
    bWritesDepth = 0;
    bTranslucent = 0;
    bSelfLit = 0;
    for (INT i = 0; i < Materials.Num(); i++) {
        FStaticMeshSection &Section = Materials(i);
        if (Section.Material) {
            if (Section.Material->IsTranslucent())
                bTranslucent = 1;
            if (Section.Material->WritesDepth())
                bWritesDepth = 1;
            if (Section.Material->IsSelfLit())
                bSelfLit = 1;
        } else {
            bWritesDepth = 1;
        }
    }
}

// UStaticMesh::CollectTextures: adds the streamed textures of all materials. The name follows AActor::CollectTextures.
void UStaticMesh::CollectTextures(TArray<UTexture *> &Textures)
{
    for (INT i = 0; i < Materials.Num(); i++) {
        if (Materials(i).Material)
            Materials(i).Material->CollectStreamedTextures(Textures);
    }
}

// UStaticMesh::GetRenderBoundingSphere: the sphere of the mesh itself.
FSphere UStaticMesh::GetRenderBoundingSphere(const AActor *Owner)
{
    return BoundingSphere;
}

// UStaticMesh::GetEncroachExtent: half the size of the box that collides.
FVector UStaticMesh::GetEncroachExtent(AActor *Owner)
{
    return GetCollisionBoundingBox(Owner).GetExtent();
}

// UStaticMesh::GetEncroachCenter: the middle of the box that collides.
FVector UStaticMesh::GetEncroachCenter(AActor *Owner)
{
    return GetCollisionBoundingBox(Owner).GetCenter();
}

// UStaticMesh::GetCollisionBoundingBox: the box of the mesh, moved to where the actor stands.
FBox UStaticMesh::GetCollisionBoundingBox(const AActor *Owner)
{
    return BoundingBox.TransformBy(Owner->LocalToWorld());
}

// FStaticMeshVertexStream::GetRevision: grows with each change of the corners.
INT FStaticMeshVertexStream::GetRevision()
{
    return Revision;
}

// FStaticMeshVertexStream::GetStride: the size of one corner.
INT FStaticMeshVertexStream::GetStride()
{
    return sizeof(FStaticMeshVertex);
}

// FStaticMeshVertexStream::VirtualSlot1: answers the first value that VirtualSlot2 stored.
INT FStaticMeshVertexStream::VirtualSlot1()
{
    return unk_2c;
}

// FStaticMeshVertexStream::VirtualSlot2: stores the size of a buffer whose corners are not kept in memory.
void FStaticMeshVertexStream::VirtualSlot2(INT InSlot1, INT InSize)
{
    unk_2c = InSlot1;
    Size = InSize;
    NumVertices = (DWORD)Size / GetStride();
}

// FStaticMeshVertexStream::GetSize: the size in bytes.
INT FStaticMeshVertexStream::GetSize()
{
    if (Vertices.Num())
        return Vertices.Num() * sizeof(FStaticMeshVertex);
    return Size;
}

// FStaticMeshVertexStream::GetStreamData: copies some corners.
void FStaticMeshVertexStream::GetStreamData(void *Dest, INT First, INT Count)
{
    appMemcpy(Dest, &Vertices(First), Count * sizeof(FStaticMeshVertex));
}

// FStaticMeshVertexStream::GetRawStreamData: answers where a corner lies in memory.
void FStaticMeshVertexStream::GetRawStreamData(void **Dest, INT FirstVertex)
{
    *Dest = &Vertices(FirstVertex);
}

// operator<<: stores one node. Without triangles the numbers of the further nodes follow.
FArchive &operator<<(FArchive &Ar, FStaticMeshTreeNode &Node)
{
    Ar << Node.Triangles;
    if (Node.Triangles.Num())
        Ar << *(FBox *)&Node.Box;
    else
        Ar << Node.Children[0] << Node.Children[1] << Node.Children[2] << Node.Children[3];
    return Ar;
}

// operator<<: stores a group of triangles with its box.
FArchive &operator<<(FArchive &Ar, FStaticMeshTriangleGroup &Group)
{
    return Ar << Group.Triangles << Group.Box;
}

// FStaticMeshVertexStream::Serialize: stores the corners. Where the device alone needs them, GLoadToDevice tells the
// array to skip the memory.
void FStaticMeshVertexStream::Serialize(FArchive &Ar, UBOOL bKeepOnDevice)
{
    UBOOL OldLoadToDevice = GLoadToDevice;
    UBOOL bToDevice = 0;
    if (Ar.IsLoading() && bKeepOnDevice && GDeviceCanLoad)
        bToDevice = 1;
    if (GSaveCacheIds)
        Ar.Serialize(&CacheId, sizeof(CacheId));
    GLoadToDevice = bToDevice;
    Ar << Vertices;
    GLoadToDevice = OldLoadToDevice;
    Ar << Revision;
}
