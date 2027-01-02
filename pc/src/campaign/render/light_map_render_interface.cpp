// light_map_render_interface.cpp -- the render interface through which the shadows of a light map are drawn: it passes
// the calls on to another one. The names of the functions are those of FRenderInterface.
#include "light_map_render_interface.h"

// FLightMapRenderInterface::FLightMapRenderInterface: takes over the state of another render interface, which keeps
// its own until this one is gone
FLightMapRenderInterface::FLightMapRenderInterface(FRenderInterface *InRI)
    : FDeviceRenderInterface(*(FDeviceRenderInterface *)InRI), RI(InRI)
{
    RI->PushState();
}

// FLightMapRenderInterface::~FLightMapRenderInterface: gives the other interface its state back
FLightMapRenderInterface::~FLightMapRenderInterface() { RI->PopState(); }

// FLightMapRenderInterface::PushState: passes the call on
void FLightMapRenderInterface::PushState() { RI->PushState(); }

// FLightMapRenderInterface::PopState: passes the call on
void FLightMapRenderInterface::PopState() { RI->PopState(); }

// FLightMapRenderInterface::SetRenderTarget: passes the call on
void FLightMapRenderInterface::SetRenderTarget(FRenderTarget *RenderTarget)
{
    RI->SetRenderTarget(RenderTarget);
}

// FLightMapRenderInterface::SetViewport: passes the call on
void FLightMapRenderInterface::SetViewport(INT X, INT Y, INT Width, INT Height)
{
    RI->SetViewport(X, Y, Width, Height);
}

// FLightMapRenderInterface::GetViewport: passes the call on
void FLightMapRenderInterface::GetViewport(INT &X, INT &Y, INT &Width, INT &Height)
{
    RI->GetViewport(X, Y, Width, Height);
}

// FLightMapRenderInterface::Clear: passes the call on
void FLightMapRenderInterface::Clear(UBOOL UseColor, FColor Color, UBOOL UseDepth, FLOAT Depth,
    UBOOL UseStencil, DWORD Stencil)
{
    RI->Clear(UseColor, Color, UseDepth, Depth, UseStencil, Stencil);
}

// FLightMapRenderInterface::VirtualSlot6: passes the call on
void FLightMapRenderInterface::VirtualSlot6(INT Value1, INT Value2)
{
    RI->VirtualSlot6(Value1, Value2);
}

// FLightMapRenderInterface::VirtualSlot7: passes the call on
void FLightMapRenderInterface::VirtualSlot7(INT Value1, INT Value2)
{
    RI->VirtualSlot7(Value1, Value2);
}

// FLightMapRenderInterface::VirtualSlot8: passes the call on
void FLightMapRenderInterface::VirtualSlot8(INT Value1, INT Value2, INT Value3)
{
    RI->VirtualSlot8(Value1, Value2, Value3);
}

// FLightMapRenderInterface::VirtualSlot9: passes the call on
bool FLightMapRenderInterface::VirtualSlot9(DWORD &Value) { return RI->VirtualSlot9(Value); }

// FLightMapRenderInterface::SetCullMode: does nothing
void FLightMapRenderInterface::SetCullMode(INT Mode) {}

// FLightMapRenderInterface::SetFog: does nothing
void FLightMapRenderInterface::SetFog(UBOOL Enable, FLOAT Start, FLOAT End, BYTE unused_1,
    FColor Color, BYTE unused_2)
{
}

// FLightMapRenderInterface::GetFog: passes the call on
void FLightMapRenderInterface::GetFog(UBOOL &Enable, FLOAT &Start, FLOAT &End, BYTE &unused_1,
    FColor &Color, BYTE &unused_2)
{
    RI->GetFog(Enable, Start, End, unused_1, Color, unused_2);
}

// FLightMapRenderInterface::SetTransform: passes the call on
void FLightMapRenderInterface::SetTransform(INT Type, const FMatrix &Matrix, FLOAT Value3,
    FLOAT Value4)
{
    RI->SetTransform(Type, Matrix, Value3, Value4);
}

// FLightMapRenderInterface::SetVertexStreams: passes the call on
void FLightMapRenderInterface::SetVertexStreams(FVertexStream **Streams, DWORD Count,
    FIndexBuffer *IndexBuffer, INT BaseVertexIndex)
{
    RI->SetVertexStreams(Streams, Count, IndexBuffer, BaseVertexIndex);
}

// FLightMapRenderInterface::SetDynamicStream: passes the call on
INT FLightMapRenderInterface::SetDynamicStream(FVertexStream *Stream, FIndexBuffer *IndexBuffer,
    bool bDynamicIndices)
{
    return RI->SetDynamicStream(Stream, IndexBuffer, bDynamicIndices);
}

// FLightMapRenderInterface::DrawPrimitive: passes the call on
void FLightMapRenderInterface::DrawPrimitive(INT Type, INT FirstVertex, INT Count)
{
    RI->DrawPrimitive(Type, FirstVertex, Count);
}

// FLightMapRenderInterface::DrawIndexedPrimitive: passes the call on
void FLightMapRenderInterface::DrawIndexedPrimitive(INT Type, INT FirstIndex, INT Count,
    INT MinIndex, INT MaxIndex)
{
    RI->DrawIndexedPrimitive(Type, FirstIndex, Count, MinIndex, MaxIndex);
}

// FLightMapRenderInterface::SetMirroredView: passes the call on
void FLightMapRenderInterface::SetMirroredView(bool Mirrored) { RI->SetMirroredView(Mirrored); }

// FLightMapRenderInterface::SetStencilMode: passes the call on
void FLightMapRenderInterface::SetStencilMode(INT Mode) { RI->SetStencilMode(Mode); }
