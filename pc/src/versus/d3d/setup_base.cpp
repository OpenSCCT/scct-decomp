// setup_base.cpp -- how a material setup hands matrices and vertex streams to the device
//
// The two base classes of the material setups: one for the fixed function pipeline, one for vertex
// shaders. Class and member names are invented unless a comment says otherwise.

#include "setup_classes.h"

/*
================
FD3DFixedFunctionSetup::SetTransform

The type is 0 for the world, 1 for the camera and 2 for the screen.
================
*/
void FD3DFixedFunctionSetup::SetTransform(FD3DRenderInterface *RI, INT Type, const FMatrix &Matrix)
{
    if (Type == 0) {
        RI->RenDev->DeferredState.SetWorldMatrix(&Matrix);
        RI->CurrentState->LocalToWorld = Matrix;
    } else if (Type == 1) {
        RI->CurrentState->WorldToCamera = Matrix;
        RI->RenDev->DeferredState.SetViewMatrix(&Matrix);
    } else if (Type == 2) {
        RI->CurrentState->CameraToScreen = Matrix;
        RI->RenDev->DeferredState.SetMatrix(9, &Matrix);
    }
}

/*
================
FD3DFixedFunctionSetup::SetVertexStreams

Returns the number of bytes that had to be sent to the device.
================
*/
INT FD3DFixedFunctionSetup::SetVertexStreams(FD3DRenderInterface *RI, INT Type,
    FVertexStream **Streams, INT NumStreams)
{
    for (INT i = NumStreams; i < RI->CurrentState->NumVertexStreams; i++) {
        if (RI->CurrentState->VertexStreams[i]) {
            RI->CurrentState->VertexStreams[i] = 0;
            RI->RenDev->DeferredState.SetStream(i, 0, 0);
        }
    }

    FShaderDeclaration Declaration;
    Declaration.NumStreams = NumStreams;
    for (INT i = 0; i < NumStreams; i++) {
        Declaration.Streams[i] = FStreamDeclaration(Streams[i]);
    }
    FD3DVertexShader *VertexShader = RI->RenDev->GetVertexShader(Type, Declaration);
    RI->CurrentState->VertexShader = VertexShader;
    RI->RenDev->DeferredState.VertexShader = VertexShader->Handle;

    INT TotalSize = 0;
    for (INT i = 0; i < NumStreams; i++) {
        QWORD CacheId = Streams[i]->GetCacheId();
        FD3DVertexStream *Stream = (FD3DVertexStream *)RI->RenDev->GetCachedResource(CacheId);
        if (!Stream) {
            Stream = new(L"FD3DVertexStream") FD3DVertexStream(RI->RenDev, CacheId);
        }
        if (Stream->CachedRevision != Streams[i]->GetRevision()) {
            TotalSize += Streams[i]->GetSize();
            Stream->Cache(Streams[i]);
        }
        Stream->LastFrameUsed = RI->RenDev->FrameCounter;
        INT Stride = Streams[i]->GetStride();
        RI->RenDev->DeferredState.SetStream(i, Stream->Direct3DVertexBuffer8, Stride);
        RI->CurrentState->VertexStreams[i] = Stream;
        RI->CurrentState->VertexStreamStrides[i] = Stride;
    }
    RI->CurrentState->NumVertexStreams = NumStreams;
    return TotalSize;
}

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
        RI->RenDev->DynamicVertexStream = new(L"new") FD3DDynamicVertexStream(RI->RenDev);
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

/*
================
FD3DVertexShaderSetup::SetTransform
================
*/
void FD3DVertexShaderSetup::SetTransform(FD3DRenderInterface *RI, INT Type, const FMatrix &Matrix)
{
    if (Type == 0) {
        RI->CurrentState->LocalToWorld = Matrix;
    } else if (Type == 1) {
        RI->CurrentState->WorldToCamera = Matrix;
    } else if (Type == 2) {
        RI->CurrentState->CameraToScreen = Matrix;
        RI->RenDev->DeferredState.SetMatrix(9, &RI->CurrentState->CameraToScreen);
        RI->RenDev->Direct3DDevice8->SetTransform(D3DTS_PROJECTION, (D3DMATRIX *)&RI->CurrentState->CameraToScreen);
    }
    SetTransformConstants(RI);
}

/*
================
FD3DSetup58::SetVertexStreams
================
*/
INT FD3DSetup58::SetVertexStreams(FD3DRenderInterface *RI, INT Type,
    FVertexStream **Streams, INT NumStreams)
{
    RI->RenDev->DeferredState.VertexShader = RI->RenDev->unk_30f2c;
    return FD3DVertexShaderSetup::SetVertexStreams(RI, Type, Streams, NumStreams);
}

/*
================
FD3DSetup58::SetDynamicStream
================
*/
INT FD3DSetup58::SetDynamicStream(FD3DRenderInterface *RI, INT Type,
    FVertexStream *Stream)
{
    RI->RenDev->DeferredState.VertexShader = RI->RenDev->unk_30f2c;
    return FD3DVertexShaderSetup::SetDynamicStream(RI, Type, Stream);
}

// Scaffolding for the link, not part of the unit.
void Escape(const void *Pointer);

void Driver_setup_base(FD3DMaterialSetup **Setups)
{
    Escape(&GMalloc);
    Setups[0] = new(L"D3DMaterialState") FD3DUnlitSetup;
    Setups[1] = new(L"D3DMaterialState") FD3DSetup58;
}
