// versus_corona_vertex_stream.cpp -- the four corners of a corona as the render interface reads them
//
// The methods fill slots 6, 7 and 8 of the vtable at 0x10c03560.
#include "versus_corona_render.h"

void appMemcpy(void *Dest, const void *Src, INT Count);

struct FVertexComponent {
    DWORD Type;
    DWORD Function;
};

// FCoronaVertexStream::GetComponents
INT FCoronaVertexStream::GetComponents(FVertexComponent *Components)
{
    Components[0].Type = 1;
    Components[0].Function = 0;
    Components[1].Type = 4;
    Components[1].Function = 2;
    Components[2].Type = 2;
    Components[2].Function = 4;
    return 3;
}

// FCoronaVertexStream::GetStreamData
void FCoronaVertexStream::GetStreamData(void *Dest)
{
    appMemcpy(Dest, Vertices, sizeof(Vertices));
}

// FCoronaVertexStream::GetRawStreamData
void FCoronaVertexStream::GetRawStreamData(void **Dest, INT FirstVertex)
{
    *Dest = &Vertices[FirstVertex];
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_117f30()
{
    static FCoronaVertexStream First;
    FCoronaVertexStream Second;
    FCoronaVertexStream Third;
    Escape(&First);
    Escape(&Second);
    Escape(&Third);
}
