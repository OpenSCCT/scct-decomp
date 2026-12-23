// versus_static_mesh_triangle.h -- static-mesh triangle archive layout
#ifndef VERSUS_STATIC_MESH_TRIANGLE_H
#define VERSUS_STATIC_MESH_TRIANGLE_H

#include "versus_core_math.h"
#include "versus_core_names.h"

class UMaterial;

struct FStaticMeshUV {
    FLOAT U, V;
};

// Legacy packages store a material reference and flags in the final eight bytes of each triangle.
struct FStaticMeshTriangle {
    FStaticMeshTriangle() {}

    FVector Vertices[3];          // 0x00
    FStaticMeshUV UVs[3][8];      // 0x24
    FColor Colors[3];             // 0xe4
    INT MaterialIndex;            // 0xf0
    INT SmoothingMask;            // 0xf4
    INT NumUVs;                   // 0xf8
    UMaterial *LegacyMaterial;    // 0xfc
    DWORD LegacyPolyFlags;        // 0x100
};

#endif
