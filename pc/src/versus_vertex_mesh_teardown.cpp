// versus_vertex_mesh_teardown.cpp -- the destructor of Engine.VertMesh
//
// The class registration at RVA 0xa2214 names the class. The vertex stream is a member with a
// destructor of its own, which the unwind code calls.
#include "versus_member_array_types.h"

// One vertex of a vertex stream.
struct FStreamVertex {
    FVector Position;
    FVector Normal;
    FLOAT U;
    FLOAT V;
};

// A list of vertices with a cache identifier. The compiler writes its destructor.
class FMeshVertexStream {
public:
    virtual void VirtualSlot0();

    INT                   unk_4;
    TArray<FStreamVertex> Vertices;
    BYTE                  unk_14[0x18];
};

// A record of a mesh's sections: an array of 32-byte elements and an array of words.
struct FMeshRecord_5c {
    BYTE                unk_0[0x1c];
    TArray<FElement_20> unk_1c;
    BYTE                unk_28[0x1c];
    TArray<_WORD>       unk_44;
    BYTE                unk_50[0xc];
};

// A mesh section: a list of words and a list of records.
struct FMeshSection_2c {
    BYTE                   unk_0[0x8];
    TArray<_WORD>          unk_8;
    BYTE                   unk_14[0xc];
    TArray<FMeshRecord_5c> unk_20;
};

// An animation sequence of a mesh; its destructor is at RVA 0x86010.
struct FMeshAnimSequence {
    ~FMeshAnimSequence();
    BYTE unk_0[0x2c];
};

// Engine.VertMesh
class UVertMesh : public ULodMesh {
public:
    virtual ~UVertMesh();

    TArray<FElement_4>        unk_f4;
    TArray<FElement_4>        unk_100;
    TArray<FElement_4>        unk_10c;
    TArray<FMeshAnimSequence> unk_118;
    TArray<FElement_18>       BoundingBoxes;
    TArray<FElement_10>       BoundingSpheres;
    INT                       FrameVerts;
    INT                       AnimFrames;
    FMeshVertexStream         VertexStream;
    FMeshSection_2c           unk_170[4];
};

// UVertMesh::~UVertMesh
UVertMesh::~UVertMesh()
{
    ConditionalDestroy();
}

// Scaffolding for the link, not part of the unit.
void Driver_VertexMesh(UVertMesh *Mesh, UVertMesh *Other)
{
    Mesh->UVertMesh::~UVertMesh();
    Other->UVertMesh::~UVertMesh();
}
