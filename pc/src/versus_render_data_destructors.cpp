// versus_render_data_destructors.cpp -- destructors of render data that holds one array
//
// The class names are invented. The two streams declare no destructor: the compiler writes one that
// leaves the vtable alone, and only the unwinding of their owners calls it. The link gives each
// destructor its object in eax.
#include "versus_stats_arrays.h"

#pragma pack(push, 4)

struct FMeshStreamVertex {
    FLOAT Position[3];
    FLOAT Normal[3];
    FLOAT U, V;
};

// The vertices of a vertex mesh (vtable 0x10c0bd48).
class FMeshVertexStream {
public:
    virtual unsigned __int64 GetCacheId();

    INT unk_4;
    TArray<FMeshStreamVertex> Vertices;             // +0x08
    unsigned __int64 CacheId;
    INT Revision;
};

struct FStaticMeshVertex {
    FLOAT Position[3];
    FLOAT Normal[3];
};

// The vertices of a static mesh (vtable 0x10c04898).
class FStaticMeshVertexStream {
public:
    virtual unsigned __int64 GetCacheId();

    TArray<FStaticMeshVertex> Vertices;             // +0x04
    unsigned __int64 CacheId;
    INT Revision;
};

struct FElement_c {
    INT unk_0[3];
};

// What a static mesh keeps at +0xbc.
struct FStaticMeshOwnedData {
    ~FStaticMeshOwnedData();

    INT unk_0;
    TArray<FElement_c> Elements;                    // +0x04
};

#pragma pack(pop)

// FStaticMeshOwnedData::~FStaticMeshOwnedData
__declspec(noinline) FStaticMeshOwnedData::~FStaticMeshOwnedData()
{
}

// Scaffolding for the link, not part of the units.
void Escape(void *);
void Driver_RenderData(FStaticMeshOwnedData *Data)
{
    Escape(&GMalloc);
    Data->~FStaticMeshOwnedData();
    Data[1].~FStaticMeshOwnedData();
}
void Driver_Streams()
{
    FMeshVertexStream MeshVertices;
    FStaticMeshVertexStream StaticMeshVertices;
    Escape(&MeshVertices);
    Escape(&StaticMeshVertices);
}
