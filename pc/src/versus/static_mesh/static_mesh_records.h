// static_mesh_records.h -- the vertices, sections and collision nodes of a static mesh
#ifndef VERSUS_STATIC_MESH_STATIC_MESH_RECORDS_H
#define VERSUS_STATIC_MESH_STATIC_MESH_RECORDS_H

#include "../math/core_math.h"

class AActor;
class UMaterial;

// 0x18 bytes
struct FStaticMeshVertex {
    FVector Position;                       // +0x00
    FVector Normal;                         // +0x0c
};

// The triangles of one material: 0x14 bytes
struct FStaticMeshSection {
    UMaterial *LegacyMaterial;              // +0x00
    UBOOL      IsStrip;                     // +0x04
    _WORD      FirstIndex;                  // +0x08
    _WORD      MinVertexIndex;              // +0x0a
    _WORD      MaxVertexIndex;              // +0x0c
    _WORD      NumTriangles;                // +0x0e
    _WORD      NumPrimitives;               // +0x10
    _WORD      LegacyFirstIndex;            // +0x12

    FStaticMeshSection()
    {
        LegacyMaterial = 0;
        IsStrip = 0;
        NumPrimitives = 0;
        NumTriangles = 0;
        FirstIndex = 0;
        MaxVertexIndex = 0xffff;
        MinVertexIndex = 0xffff;
    }
};

// 0xc bytes
struct FStaticMeshMaterial {
    UMaterial *Material;                    // +0x00
    UBOOL      EnableCollision;             // +0x04
    UBOOL      bEnableCollisionForShadow;   // +0x08

    FStaticMeshMaterial() {}
    FStaticMeshMaterial(UMaterial *InMaterial)
        : Material(InMaterial), EnableCollision(1), bEnableCollisionForShadow(1)
    {
    }
};

// 0xc bytes
struct FStaticMeshCollisionNode {
    short TriangleIndex;                    // +0x00
    short CoplanarNode;                     // +0x02
    short Children[2];                      // +0x04, behind and in front of the plane
    DWORD PackedBox;                        // +0x08
};

// What packages before version 166 hold for a collision triangle: 0x18 bytes. The name is invented.
struct FLegacyCollisionTriangle {
    FPlane Plane;                           // +0x00
    short  VertexIndices[3];                // +0x10
    short  MaterialIndex;                   // +0x16
};

// 8 bytes
struct FStaticMeshCollisionTriangle {
    short VertexIndices[3];                 // +0x00
    short MaterialIndex;                    // +0x06

    FStaticMeshCollisionTriangle() {}
    FStaticMeshCollisionTriangle(const FLegacyCollisionTriangle &Old)
    {
        VertexIndices[0] = Old.VertexIndices[0];
        VertexIndices[1] = Old.VertexIndices[1];
        VertexIndices[2] = Old.VertexIndices[2];
        MaterialIndex = Old.MaterialIndex;
    }
};

// One section of one actor's mesh: 0x14 bytes
struct FStaticMeshBatchElement {
    AActor *Actor;                          // +0x00
    INT     SectionIndex;                   // +0x04
    INT     FirstIndex;                     // +0x08
    INT     NumPrimitives;                  // +0x0c
    _WORD   MinVertexIndex;                 // +0x10
    _WORD   MaxVertexIndex;                 // +0x12
};

// 0x10 bytes
struct FStaticProjectorPoint {
    FVector Position;                       // +0x00
    FLOAT   Alpha;                          // +0x0c
};

#endif // VERSUS_STATIC_MESH_STATIC_MESH_RECORDS_H
