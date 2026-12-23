// lod_mesh_records.h -- the vertices, corners and materials of the meshes with levels of detail
#ifndef VERSUS_MESH_LOD_MESH_RECORDS_H
#define VERSUS_MESH_LOD_MESH_RECORDS_H

#include "../core/archive.h"
#include "../math/core_math.h"

// A packed position: 4 bytes
struct FMeshVert {
    INT X : 11;
    INT Y : 11;
    INT Z : 10;

    FMeshVert() {}
    FVector Vector() const { return FVector(X, Y, Z); }
};

// A packed normal: 4 bytes
struct FMeshNorm {
    DWORD X : 10;
    DWORD Y : 10;
    DWORD Z : 10;
};

// 8 bytes
struct FMeshUV {
    FLOAT U;
    FLOAT V;

    friend FArchive &operator<<(FArchive &Ar, FMeshUV &UV) { return Ar << UV.U << UV.V; }
};

// The corner of a face: 0xc bytes
struct FMeshWedge {
    _WORD   iVertex;                        // +0x00
    FMeshUV TexUV;                          // +0x04

    FMeshWedge &operator=(const FMeshWedge &Other)
    {
        iVertex = Other.iVertex;
        TexUV = Other.TexUV;
        return *this;
    }
    friend FArchive &operator<<(FArchive &Ar, FMeshWedge &Wedge)
    {
        return Ar << Wedge.iVertex << Wedge.TexUV;
    }
};

// 8 bytes
struct FMeshMaterial {
    DWORD PolyFlags;                        // +0x00
    INT   TextureIndex;                     // +0x04
};

#endif // VERSUS_MESH_LOD_MESH_RECORDS_H
