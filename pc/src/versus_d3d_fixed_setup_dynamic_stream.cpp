// versus_d3d_fixed_setup_dynamic_stream.cpp -- a fixed function setup copies a vertex stream into
// the device's shared buffer
//
// Class and member names are those of versus_d3d_setup_classes.h.
#include "versus_d3d_setup_classes.h"

inline void *operator new(unsigned int Size) { return GMalloc->Malloc(Size, L"new"); }

/*
================
FD3DFixedFunctionSetup::SetDynamicStream

Returns the first vertex of the stream in the device's shared buffer.
================
*/
INT FD3DFixedFunctionSetup::SetDynamicStream(FD3DRenderInterface *RI, INT Type,
    FVertexStream *Stream)
{
    if (!RI->RenDev->DynamicVertexStream) {
        RI->RenDev->DynamicVertexStream = new FD3DDynamicVertexStream(RI->RenDev);
    }
    INT FirstVertex = RI->RenDev->DynamicVertexStream->AddVertices(Stream);
    INT Stride = Stream->GetStride();
    RI->RenDev->DeferredState.SetStream(0,
        RI->RenDev->DynamicVertexStream->Direct3DVertexBuffer8, Stride);
    RI->CurrentState->VertexStreams[0] = RI->RenDev->DynamicVertexStream;
    RI->CurrentState->VertexStreamStrides[0] = Stride;
    for (INT i = 1; i < RI->CurrentState->NumVertexStreams; i++) {
        RI->CurrentState->VertexStreams[i] = 0;
        RI->RenDev->DeferredState.SetStream(i, 0, 0);
    }
    RI->CurrentState->NumVertexStreams = 1;

    FShaderDeclaration Declaration;
    Declaration.NumStreams = 1;
    Declaration.Streams[0] = FStreamDeclaration(Stream);
    FD3DVertexShader *VertexShader = RI->RenDev->GetVertexShader(Type, Declaration);
    RI->CurrentState->VertexShader = VertexShader;
    RI->RenDev->DeferredState.VertexShader = VertexShader->Handle;
    return FirstVertex;
}

// Scaffolding for the link, not part of the unit.
void Escape(const void *Pointer);

void Driver_FixedSetup(FD3DFixedFunctionSetup *Setup, FD3DRenderInterface *RI, INT Type,
    FVertexStream *Stream)
{
    Escape(&GMalloc);
    Setup->FD3DFixedFunctionSetup::SetDynamicStream(RI, Type, Stream);
}
