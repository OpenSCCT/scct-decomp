// uv_stream_members.cpp -- how the streams of a static mesh describe their data
//
// The slot names are those of render/render_streams.h. The class names are invented.
#include "static_mesh_arrays.h"
#include "../render/render_streams.h"
#include "../math/core_math.h"
#include "static_mesh_records.h"

void appMemcpy(void *Dest, const void *Src, INT Count);    // RVA 0x40a0

enum { CT_Float3 = 1, CT_Float2 = 2, CT_Color = 4 };
enum { FVF_Position = 0, FVF_Normal = 1, FVF_Diffuse = 3, FVF_TexCoord0 = 4 };

struct FStaticMeshUV {
    FLOAT U, V;
};

// Positions and normals (vtable slots 6 and 8: 0xcdac0, 0xcdae0).
class FStaticMeshVertexStream : public FVertexStream {
public:
    virtual QWORD GetCacheId();
    virtual INT GetRevision();
    virtual INT GetStride();
    virtual INT GetSize();
    virtual INT HintDynamic();
    virtual INT UseNPatches();
    virtual void GetStreamData(void *Dest);
    virtual INT GetComponents(FVertexComponent *Components);
    virtual void GetRawStreamData(void **Dest, INT FirstVertex);

    TArray<FStaticMeshVertex> Vertices;
};

// One colour for each vertex (vtable 0x10c048e4).
class FStaticMeshColorStream : public FVertexStream {
public:
    virtual QWORD GetCacheId();
    virtual INT GetRevision();
    virtual INT GetStride();
    virtual INT GetSize();
    virtual INT HintDynamic();
    virtual INT UseNPatches();
    virtual void GetStreamData(void *Dest);
    virtual void GetRawStreamData(void **Dest, INT FirstVertex);
    virtual INT GetComponents(FVertexComponent *Components);
};

// One set of texture coordinates (vtable 0x10c048cc).
class FStaticMeshUVStream : public FVertexStream {
public:
    virtual QWORD GetCacheId();
    virtual INT GetRevision();
    virtual INT GetStride();
    virtual INT GetSize();
    virtual INT HintDynamic();
    virtual INT UseNPatches();
    virtual INT GetComponents(FVertexComponent *Components);
    virtual void GetStreamData(void *Dest);
    virtual void GetRawStreamData(void **Dest, INT FirstVertex);

    TArray<FStaticMeshUV> UVs;
    INT                   CoordinateIndex;      // 0x10
};

// FStaticMeshColorStream::GetComponents
INT FStaticMeshColorStream::GetComponents(FVertexComponent *Components)
{
    Components[0].Type = CT_Color;
    Components[0].Function = FVF_Diffuse;
    return 1;
}

// FStaticMeshUVStream::GetComponents
INT FStaticMeshUVStream::GetComponents(FVertexComponent *Components)
{
    Components[0].Type = CT_Float2;
    Components[0].Function = FVF_TexCoord0 + CoordinateIndex;
    return 1;
}

// FStaticMeshUVStream::GetStreamData
void FStaticMeshUVStream::GetStreamData(void *Dest)
{
    appMemcpy(Dest, &UVs(0), UVs.Num() * sizeof(FStaticMeshUV));
}

// FStaticMeshUVStream::GetRawStreamData
void FStaticMeshUVStream::GetRawStreamData(void **Dest, INT FirstVertex)
{
    *Dest = &UVs(FirstVertex);
}

// FStaticMeshVertexStream::GetComponents
INT FStaticMeshVertexStream::GetComponents(FVertexComponent *Components)
{
    Components[0].Type = CT_Float3;
    Components[0].Function = FVF_Position;
    Components[1].Type = CT_Float3;
    Components[1].Function = FVF_Normal;
    return 2;
}

// FStaticMeshVertexStream::GetRawStreamData
void FStaticMeshVertexStream::GetRawStreamData(void **Dest, INT FirstVertex)
{
    *Dest = &Vertices(FirstVertex);
}
