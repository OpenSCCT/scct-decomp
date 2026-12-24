// static_mesh.cpp -- UStaticMesh: its beginning, its end and what an edit changes
#include "../mesh/static_mesh.h"
#include "../materials/material.h"

// UStaticMesh::UStaticMesh
UStaticMesh::UStaticMesh()
{
    unk_1cc = 1;
    unk_1d0 = 1;
    unk_1dc = 1;
    ColorStream = 0;
    UseVertexColor = 0;
    bWritesDepth = 0;
    bTranslucent = 0;
    bSelfLit = 0;
    unk_1c8 = 0;
    unk_1b4 = 0;
    unk_1b8 = 0;
    unk_1bc = 0;
    unk_1d4 = 0x20ea;
    unk_1d8 = 3265.2515f;
}

// UStaticMesh::PostEditChange: the editor may have changed a material.
void UStaticMesh::PostEditChange()
{
    UObject::PostEditChange();
    UpdateMaterialFlags();
}

// UStaticMesh::Destroy: frees the vertex colors.
void UStaticMesh::Destroy()
{
    if (ColorStream) {
        delete ColorStream;
        ColorStream = 0;
    }
    UObject::Destroy();
}
