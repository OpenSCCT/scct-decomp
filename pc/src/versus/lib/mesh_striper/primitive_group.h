// primitive_group.h -- what the mesh striper offers a program: strips of a triangle list
//
// The names are invented.
#ifndef VERSUS_LIB_MESH_STRIPER_PRIMITIVE_GROUP_H
#define VERSUS_LIB_MESH_STRIPER_PRIMITIVE_GROUP_H

enum MeshPrimitiveType { MESH_TriangleList, MESH_TriangleStrip };

// One draw call: its primitive type and its vertex indices.
struct MeshPrimitiveGroup {
    MeshPrimitiveGroup() : Type(MESH_TriangleStrip), IndexCount(0), Indices(0) {}
    ~MeshPrimitiveGroup()
    {
        if (Indices)
            delete[] Indices;
        Indices = 0;
    }

    MeshPrimitiveType Type;
    unsigned int IndexCount;
    unsigned short *Indices;
};

void SetMeshListsOnly(bool bListsOnly);
void GenerateMeshStrips(const unsigned short *InIndices, unsigned int IndexCount,
                        MeshPrimitiveGroup **OutGroups, unsigned short *OutGroupCount);

#endif
