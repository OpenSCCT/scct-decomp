// forwarding_render_interface.cpp -- a render interface that passes its calls on to another one:
// the state, the buffers and the draw calls. The names of the functions are those of
// FRenderInterface.
#include "forwarding_render_interface.h"

// FForwardingRenderInterface::FForwardingRenderInterface: takes over the state of another render
// interface, which keeps its own until this one is gone
FForwardingRenderInterface::FForwardingRenderInterface(FRenderInterface *InRI)
    : FRenderInterface(*InRI), RI(InRI)
{
    RI->PushState();
}

// FForwardingRenderInterface::~FForwardingRenderInterface: gives the other interface its state back
FForwardingRenderInterface::~FForwardingRenderInterface() { RI->PopState(); }

// FForwardingRenderInterface::PushState: passes the call on
void FForwardingRenderInterface::PushState() { RI->PushState(); }

// FForwardingRenderInterface::PopState: passes the call on
void FForwardingRenderInterface::PopState() { RI->PopState(); }

// FForwardingRenderInterface::SetRenderTarget: passes the call on
void FForwardingRenderInterface::SetRenderTarget(FRenderTarget *RenderTarget)
{
    RI->SetRenderTarget(RenderTarget);
}

// FForwardingRenderInterface::SetViewport: passes the call on
void FForwardingRenderInterface::SetViewport(INT X, INT Y, INT Width, INT Height)
{
    RI->SetViewport(X, Y, Width, Height);
}

// FForwardingRenderInterface::GetViewport: passes the call on
void FForwardingRenderInterface::GetViewport(INT &X, INT &Y, INT &Width, INT &Height)
{
    RI->GetViewport(X, Y, Width, Height);
}

// FForwardingRenderInterface::Clear: passes the call on
void FForwardingRenderInterface::Clear(UBOOL UseColor, FColor Color, UBOOL UseDepth, FLOAT Depth,
    UBOOL UseStencil, DWORD Stencil)
{
    RI->Clear(UseColor, Color, UseDepth, Depth, UseStencil, Stencil);
}

// FForwardingRenderInterface::VirtualSlot6: passes the call on
void FForwardingRenderInterface::VirtualSlot6(INT Value1, INT Value2)
{
    RI->VirtualSlot6(Value1, Value2);
}

// FForwardingRenderInterface::VirtualSlot7: does nothing
void FForwardingRenderInterface::VirtualSlot7(INT Value1, INT Value2) {}

// FForwardingRenderInterface::VirtualSlot8: does nothing
void FForwardingRenderInterface::VirtualSlot8(INT Value1, INT Value2, INT Value3) {}

// FForwardingRenderInterface::VirtualSlot9: passes the call on
bool FForwardingRenderInterface::VirtualSlot9(DWORD &Value) { return RI->VirtualSlot9(Value); }

// FForwardingRenderInterface::SetCullMode: passes the call on
void FForwardingRenderInterface::SetCullMode(INT Mode) { RI->SetCullMode(Mode); }

// FForwardingRenderInterface::SetFog: passes the call on
void FForwardingRenderInterface::SetFog(UBOOL Enable, FLOAT Start, FLOAT End, BYTE unused_1,
    FColor Color, BYTE unused_2)
{
    RI->SetFog(Enable, Start, End, unused_1, Color, unused_2);
}

// FForwardingRenderInterface::GetFog: passes the call on
void FForwardingRenderInterface::GetFog(UBOOL &Enable, FLOAT &Start, FLOAT &End, BYTE &unused_1,
    FColor &Color, BYTE &unused_2)
{
    RI->GetFog(Enable, Start, End, unused_1, Color, unused_2);
}

// FForwardingRenderInterface::SetTransform: passes the call on
void FForwardingRenderInterface::SetTransform(INT Type, const FMatrix &Matrix, FLOAT Value3,
    FLOAT Value4)
{
    RI->SetTransform(Type, Matrix, Value3, Value4);
}

// FForwardingRenderInterface::SetVertexStreams: passes the call on
void FForwardingRenderInterface::SetVertexStreams(FVertexStream **Streams, DWORD Count,
    FIndexBuffer *IndexBuffer, INT BaseVertexIndex)
{
    RI->SetVertexStreams(Streams, Count, IndexBuffer, BaseVertexIndex);
}

// FForwardingRenderInterface::SetDynamicStream: passes the call on
INT FForwardingRenderInterface::SetDynamicStream(FVertexStream *Stream,
    FIndexBuffer *IndexBuffer, bool bDynamicIndices)
{
    return RI->SetDynamicStream(Stream, IndexBuffer, bDynamicIndices);
}

// FForwardingRenderInterface::DrawPrimitive: passes the call on
void FForwardingRenderInterface::DrawPrimitive(INT Type, INT FirstVertex, INT Count)
{
    RI->DrawPrimitive(Type, FirstVertex, Count);
}

// FForwardingRenderInterface::DrawIndexedPrimitive: passes the call on
void FForwardingRenderInterface::DrawIndexedPrimitive(INT Type, INT FirstIndex, INT Count,
    INT MinIndex, INT MaxIndex)
{
    RI->DrawIndexedPrimitive(Type, FirstIndex, Count, MinIndex, MaxIndex);
}

// FForwardingRenderInterface::SetMirroredView: passes the call on
void FForwardingRenderInterface::SetMirroredView(bool Mirrored) { RI->SetMirroredView(Mirrored); }

// FForwardingRenderInterface::SetStencilMode: passes the call on
void FForwardingRenderInterface::SetStencilMode(INT Mode) { RI->SetStencilMode(Mode); }

// FForwardingRenderInterface::VirtualSlot49: passes the call on
void FForwardingRenderInterface::VirtualSlot49(INT Value1, INT Value2)
{
    RI->VirtualSlot49(Value1, Value2);
}

// FForwardingRenderInterface::VirtualSlot50: passes the call on
void FForwardingRenderInterface::VirtualSlot50(INT Value1, INT Value2)
{
    RI->VirtualSlot50(Value1, Value2);
}

// FForwardingRenderInterface::VirtualSlot51: passes the call on
void FForwardingRenderInterface::VirtualSlot51(INT Value1, INT Value2)
{
    RI->VirtualSlot51(Value1, Value2);
}

// FForwardingRenderInterface::VirtualSlot52: passes the call on
void FForwardingRenderInterface::VirtualSlot52(INT Value1) { RI->VirtualSlot52(Value1); }

// FForwardingRenderInterface::VirtualSlot54: passes the call on
void FForwardingRenderInterface::VirtualSlot54(INT Value1, INT Value2)
{
    RI->VirtualSlot54(Value1, Value2);
}

// FForwardingRenderInterface::VirtualSlot55: passes the call on
void FForwardingRenderInterface::VirtualSlot55(INT Value1, INT Value2, INT Value3, INT Value4)
{
    RI->VirtualSlot55(Value1, Value2, Value3, Value4);
}

// FForwardingRenderInterface::SetVertexShaderMatrices: passes the call on
void FForwardingRenderInterface::SetVertexShaderMatrices(const FLOAT *Values, INT Count)
{
    RI->SetVertexShaderMatrices(Values, Count);
}

// FForwardingRenderInterface::VirtualSlot57: passes the call on
INT FForwardingRenderInterface::VirtualSlot57(INT Value1) { return RI->VirtualSlot57(Value1); }

// FForwardingRenderInterface::SetPassIndex: takes the value over and passes it on
void FForwardingRenderInterface::SetPassIndex(INT Index)
{
    PassIndex = Index;
    RI->SetPassIndex(Index);
}

// FForwardingRenderInterface::VirtualSlot59: takes the value over and passes it on
void FForwardingRenderInterface::VirtualSlot59(const FMatrix &Matrix)
{
    unk_58 = Matrix;
    RI->VirtualSlot59(Matrix);
}

// FForwardingRenderInterface::VirtualSlot60: takes the value over and passes it on
void FForwardingRenderInterface::VirtualSlot60(const FMatrix &Matrix)
{
    unk_d8 = Matrix;
    RI->VirtualSlot60(Matrix);
}

// FForwardingRenderInterface::VirtualSlot61: takes the value over and passes it on
void FForwardingRenderInterface::VirtualSlot61(const FMatrix &Matrix)
{
    unk_98 = Matrix;
    RI->VirtualSlot61(Matrix);
}

// FForwardingRenderInterface::SetShadowLight: takes the value over and passes it on
void FForwardingRenderInterface::SetShadowLight(FDynamicLight *Light)
{
    ShadowLight = Light;
    RI->SetShadowLight(Light);
}

// FForwardingRenderInterface::VirtualSlot63: passes the call on
void FForwardingRenderInterface::VirtualSlot63() { RI->VirtualSlot63(); }

// FForwardingRenderInterface::VirtualSlot64: takes the value over and passes it on
void FForwardingRenderInterface::VirtualSlot64(const FFourNumbers &Value)
{
    unk_11c = Value;
    RI->VirtualSlot64(Value);
}

// FForwardingRenderInterface::VirtualSlot66: passes the call on
void FForwardingRenderInterface::VirtualSlot66(INT Value1) { RI->VirtualSlot66(Value1); }

// FForwardingRenderInterface::VirtualSlot67: passes the call on
void FForwardingRenderInterface::VirtualSlot67() { RI->VirtualSlot67(); }

// FForwardingRenderInterface::SetPassKind: takes the value over and passes it on
void FForwardingRenderInterface::SetPassKind(INT Kind)
{
    PassKind = Kind;
    RI->SetPassKind(Kind);
}

// FForwardingRenderInterface::SetPointSize: passes the call on
void FForwardingRenderInterface::SetPointSize(FLOAT Size) { RI->SetPointSize(Size); }

// FForwardingRenderInterface::VirtualSlot70: passes the call on
void FForwardingRenderInterface::VirtualSlot70(INT Value) { RI->VirtualSlot70(Value); }

// FForwardingRenderInterface::VirtualSlot71: passes the call on
INT FForwardingRenderInterface::VirtualSlot71() { return RI->VirtualSlot71(); }
