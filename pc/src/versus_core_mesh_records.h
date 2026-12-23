// versus_core_mesh_records.h -- the faces and vertex weights of a mesh model (Versus)
#ifndef VERSUS_CORE_MESH_RECORDS_H
#define VERSUS_CORE_MESH_RECORDS_H

// The members follow the archive functions at 0xa6230 and 0xa5df0.

struct FMeshFace {
    _WORD iWedge[3];
    _WORD MaterialIndex;

    FMeshFace() {}
    FMeshFace &operator=(const FMeshFace &Other)
    {
        iWedge[0] = Other.iWedge[0];
        iWedge[1] = Other.iWedge[1];
        iWedge[2] = Other.iWedge[2];
        MaterialIndex = Other.MaterialIndex;
        return *this;
    }
};

// The skinning loop reads Weight and indexes the vertex and the reference skeleton.
struct FSkeletalVertexInfluence {
    FLOAT Weight;
    _WORD VertexIndex;
    _WORD BoneIndex;
};

#endif
