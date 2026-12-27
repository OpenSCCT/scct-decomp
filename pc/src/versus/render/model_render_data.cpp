// model_render_data.cpp -- how a model's vertex stream describes and delivers its data
//
// The class name is invented. The slot names are those of render/render_streams.h.
#include "../static_mesh/static_mesh_arrays.h"
#include "render_streams.h"
#include "../math/core_math.h"
#include "bsp_vertex_stream.h"

void appMemcpy(void *Dest, const void *Src, INT Count);    // RVA 0x40a0

enum { CT_Float3 = 1, CT_Float2 = 2 };
enum { FVF_Position = 0, FVF_Normal = 1, FVF_TexCoord0 = 4, FVF_TexCoord1 = 5 };

#pragma pack(push, 4)
#pragma pack(pop)

// FBspVertexStream::GetComponents
INT FBspVertexStream::GetComponents(FVertexComponent *Components)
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

// FBspVertexStream::GetStreamData
void FBspVertexStream::GetStreamData(void *Dest)
{
    appMemcpy(Dest, &Vertices(0), Vertices.Num() * sizeof(FBspVertex));
}

// FBspVertexStream::GetRawStreamData
void FBspVertexStream::GetRawStreamData(void **Dest, INT FirstVertex)
{
    *Dest = &Vertices(FirstVertex);
}
