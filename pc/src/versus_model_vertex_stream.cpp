// versus_model_vertex_stream.cpp -- how a model's vertex stream describes and delivers its data
//
// The class name is invented. The slot names are those of versus_render_streams.h.
#include "versus_static_mesh_arrays.h"
#include "versus_render_streams.h"

void appMemcpy(void *Dest, const void *Src, INT Count);    // RVA 0x40a0

struct FVector { FLOAT X, Y, Z; };

struct FModelVertex {
    FVector Position;
    FVector Normal;
    FLOAT U, V;
    FLOAT U2, V2;
};

enum { CT_Float3 = 1, CT_Float2 = 2 };
enum { FVF_Position = 0, FVF_Normal = 1, FVF_TexCoord0 = 4, FVF_TexCoord1 = 5 };

#pragma pack(push, 4)
class FModelVertexStream : public FVertexStream {
public:
    virtual INT GetComponents(FVertexComponent *Components);
    virtual void GetStreamData(void *Dest);
    virtual void GetRawStreamData(void **Dest, INT FirstVertex);

    TArray<FModelVertex> Vertices;
    unsigned __int64 CacheId;
    INT Revision;
};
#pragma pack(pop)

// FModelVertexStream::GetComponents
INT FModelVertexStream::GetComponents(FVertexComponent *Components)
{
    Components[0].Type = CT_Float3;
    Components[0].Function = FVF_Position;
    Components[1].Type = CT_Float3;
    Components[1].Function = FVF_Normal;
    Components[2].Type = CT_Float2;
    Components[2].Function = FVF_TexCoord0;
    Components[3].Type = CT_Float2;
    Components[3].Function = FVF_TexCoord1;
    return 4;
}

// FModelVertexStream::GetStreamData
void FModelVertexStream::GetStreamData(void *Dest)
{
    appMemcpy(Dest, &Vertices(0), Vertices.Num() * sizeof(FModelVertex));
}

// FModelVertexStream::GetRawStreamData
void FModelVertexStream::GetRawStreamData(void **Dest, INT FirstVertex)
{
    *Dest = &Vertices(FirstVertex);
}
