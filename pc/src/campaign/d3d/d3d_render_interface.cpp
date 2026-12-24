// d3d_render_interface.cpp -- the small functions of FD3DRenderInterface: state, targets, streams and drawing
#include "../actor/controllers.h"
#include "../engine/viewport.h"
#include "../materials/shader_materials.h"
#include "../materials/textures.h"
#include "d3d_globals.h"
#include "d3d_resources.h"

// The primitive types of Direct3D for those of the engine, 0 for none. The name is invented.
extern INT GD3DPrimitiveTypes[8];           // 0x111c2e3c

// FD3DRenderInterface::SetPointSize: the size waits in the state cache. The name is from Versus.
void FD3DRenderInterface::SetPointSize(FLOAT Size)
{
    RenDev->SetRenderState(D3DSI_PointSize, *(DWORD *)&Size);
}

// FD3DRenderInterface::VirtualSlot70: keeps a value for the device; what it means is open.
void FD3DRenderInterface::VirtualSlot70(INT Value)
{
    RenDev->unk_4d34 = Value;
}

// FD3DRenderInterface::VirtualSlot71: returns the value that slot 70 keeps.
INT FD3DRenderInterface::VirtualSlot71()
{
    return RenDev->unk_4d34;
}

// FD3DRenderInterface::Unlocked: ends the frame and lets go of the targets. The name is from Versus.
void FD3DRenderInterface::Unlocked()
{
    PopState();
    if (State.RenderTarget)
        State.RenderTarget->Release();
    State.RenderTarget = 0;
    if (State.DepthBuffer)
        State.DepthBuffer->Release();
    State.DepthBuffer = 0;
}

// FD3DRenderInterface::GetViewport: hands out the rectangle that is drawn to. The name is invented.
void FD3DRenderInterface::GetViewport(INT &X, INT &Y, INT &Width, INT &Height)
{
    X = State.ViewportX;
    Y = State.ViewportY;
    Width = State.ViewportWidth;
    Height = State.ViewportHeight;
}

// FD3DRenderInterface::VirtualSlot9: whether the device compares shadow depths, and their scale.
bool FD3DRenderInterface::VirtualSlot9(DWORD &Value)
{
    Value = *(DWORD *)&RenDev->ShadowDepthScale;
    return RenDev->HasShadowMaps;
}

// FD3DRenderInterface::SetFog: keeps the fog for the next material. The name is from Versus.
void FD3DRenderInterface::SetFog(UBOOL Enable, FLOAT Start, FLOAT End, BYTE unused_1, FColor Color, BYTE unused_2)
{
    State.FogEnabled = Enable;
    State.FogStart = Start;
    State.FogEnd = End;
    State.unk_16c = unused_1;
    State.FogColor = Color;
    State.unk_174 = unused_2;
}

// FD3DRenderInterface::GetFog: hands out the fog. The name is invented.
void FD3DRenderInterface::GetFog(UBOOL &Enable, FLOAT &Start, FLOAT &End, BYTE &unused_1, FColor &Color, BYTE &unused_2)
{
    Enable = State.FogEnabled;
    Start = State.FogStart;
    End = State.FogEnd;
    unused_1 = State.unk_16c;
    Color = State.FogColor;
    unused_2 = State.unk_174;
}

// Whether the view shows the large textures: always in the game, in some modes of the editor. Invented name.
bool ShowsHiResTextures(INT RendMap)
{
    if (GIsEditor) {
        switch (RendMap) {
        case 0x10:
        case 0x11:
        case 0x20:
        case 0x21:
        case 0x22:
        case 0x23:
            return false;
        }
    }
    return true;
}

// FD3DRenderInterface::VirtualSlot52: does nothing.
void FD3DRenderInterface::VirtualSlot52(INT)
{
}

// FD3DRenderInterface::VirtualSlot63: hands the work to the device.
void FD3DRenderInterface::VirtualSlot63()
{
    RenDev->ResetStates();
}

// FD3DRenderInterface::VirtualSlot108: draws the copy of the scene over the screen.
void FD3DRenderInterface::VirtualSlot108(INT Width, INT Height)
{
    VirtualSlot122(RenDev->SceneCopy, Width, Height, FD3DDrawOptions(), 1, 1);
}

// FD3DRenderInterface::VirtualSlot90: hands the work to the device.
void FD3DRenderInterface::VirtualSlot90()
{
    RenDev->Unk_386c20();
}

// FD3DRenderInterface::VirtualSlot91: hands the work to the device.
void FD3DRenderInterface::VirtualSlot91()
{
    RenDev->Unk_382ed0();
}

// FD3DRenderInterface::VirtualSlot76: runs slot 75 for each of the device's passes.
void FD3DRenderInterface::VirtualSlot76(INT Width, INT Height)
{
    for (INT i = 0; i < RenDev->NumTargetSets; i++) {
        VirtualSlot75(Width, Height);
        RenDev->NextPass();
    }
}

// FD3DRenderInterface::VirtualSlot118: asks slot 83 of the device.
INT FD3DRenderInterface::VirtualSlot118()
{
    return RenDev->VirtualSlot83();
}

// FD3DRenderInterface::VirtualSlot119: asks slot 84 of the device.
INT FD3DRenderInterface::VirtualSlot119()
{
    return RenDev->VirtualSlot84();
}

// FD3DRenderInterface::SetViewport: sets the rectangle to draw to. The name is from Versus.
void FD3DRenderInterface::SetViewport(INT X, INT Y, INT Width, INT Height)
{
    D3DVIEWPORT9 View;
    View.X = X;
    View.Y = Y;
    View.Width = Width;
    View.Height = Height;
    View.MinZ = 0.f;
    View.MaxZ = 1.f;
    RenDev->SetViewport(View);
    State.ViewportX = X;
    State.ViewportY = Y;
    State.ViewportWidth = Width;
    State.ViewportHeight = Height;
}

// FD3DRenderInterface::Clear: empties the target. The name is from Versus.
void FD3DRenderInterface::Clear(UBOOL UseColor, FColor Color, UBOOL UseDepth, FLOAT Depth, UBOOL UseStencil,
                                DWORD Stencil)
{
    if (!RenDev->DepthBuffer) {
        UseStencil = 0;
        UseDepth = 0;
    }
    RenDev->Clear((UseColor ? D3DCLEAR_TARGET : 0) | (UseDepth ? D3DCLEAR_ZBUFFER : 0) |
                          (UseStencil ? D3DCLEAR_STENCIL : 0), Color, Depth, Stencil & 0xff);
}

// FD3DRenderInterface::SetCullMode: 0 hides the one side, 1 the other, else none. The name is from Versus.
void FD3DRenderInterface::SetCullMode(INT Mode)
{
    D3DCULL Cull = D3DCULL_NONE;
    if (Mode == 0)
        Cull = D3DCULL_CW;
    else if (Mode == 1)
        Cull = D3DCULL_CCW;
    RenDev->SetRenderState(D3DSI_CullMode, Cull);
}

// FD3DRenderInterface::CacheTexture: finds or makes the device's copy and brings it up to date. From Versus.
FD3DTexture *FD3DRenderInterface::CacheTexture(FBaseTexture *Texture)
{
    QWORD CacheId = Texture->CacheId;
    FD3DTexture *Resource = (FD3DTexture *)RenDev->GetCachedResource(CacheId);
    if (!Resource)
        Resource = new (L"FD3DTexture") FD3DTexture(RenDev, CacheId);
    if (Resource->CachedRevision != Texture->GetRevision())
        Resource->Cache(Texture);
    Resource->LastFrameUsed = RenDev->FrameCounter;
    return Resource;
}

// FD3DRenderInterface::CacheTexture: the same for a bitmap, by way of its large version and the picture that
// it shows now. The name is from Versus.
FD3DTexture *FD3DRenderInterface::CacheTexture(UBitmapMaterial *Texture)
{
    UBitmapMaterial *Bitmap = Texture;
    if (RenDev->unk_4c5c && Texture->LinkedHiResTexture && ShowsHiResTextures(Viewport->Actor->RendMap))
        Bitmap = Texture->LinkedHiResTexture;
    FD3DTexture *Resource = CacheTexture(Bitmap->Get(Viewport->LevelTime, Viewport, 0)->GetRenderInterface());
    Texture->Resource = (INT)Resource;
    Texture->LastCachedFrame = ResourceRevision;
    return Resource;
}

// FD3DRenderInterface::VirtualSlot111: makes the device's copy of a texture ready.
void FD3DRenderInterface::VirtualSlot111(FBaseTexture *Texture)
{
    CacheTexture(Texture);
}

// FD3DRenderInterface::VirtualSlot113: the device makes its copy of a buffer again.
void FD3DRenderInterface::VirtualSlot113(FRenderResource *Resource)
{
    RenDev->FlushCachedResource(Resource->CacheId);
}

// FD3DRenderInterface::VirtualSlot112: the device makes its copy of a texture again.
void FD3DRenderInterface::VirtualSlot112(FBaseTexture *Texture)
{
    RenDev->FlushCachedResource(Texture->CacheId);
}

// FD3DRenderInterface::VirtualSlot114: asks the device's copy of a texture, which always answers 0.
INT FD3DRenderInterface::VirtualSlot114(FBaseTexture *Texture, INT Value1, INT Value2)
{
    QWORD CacheId = Texture->CacheId;
    FD3DTexture *Resource = (FD3DTexture *)RenDev->GetCachedResource(CacheId);
    return Resource->Unk_38c650(Texture, Value1, Value2);
}

// FD3DRenderInterface::VirtualSlot115: always 0.
INT FD3DRenderInterface::VirtualSlot115()
{
    return 0;
}

// FD3DRenderInterface::VirtualSlot116: always 0.
INT FD3DRenderInterface::VirtualSlot116(INT)
{
    return 0;
}

// FD3DRenderInterface::VirtualSlot117: does nothing.
void FD3DRenderInterface::VirtualSlot117(INT)
{
}

// FD3DRenderInterface::SetVertexStreams: hands the buffers to the state cache. The name is from Versus.
void FD3DRenderInterface::SetVertexStreams(FVertexStream **Streams, DWORD Count, FIndexBuffer *IndexBuffer,
                                           INT BaseVertexIndex)
{
    static FD3DStreamSource Sources[8];
    for (DWORD i = 0; i < Count; i++) {
        Sources[i].Buffer = RenDev->GetVertexStream(Streams[i])->VertexBuffer;
        Sources[i].Stride = Streams[i]->GetStride();
    }
    IDirect3DIndexBuffer9 *Indices = 0;
    if (IndexBuffer)
        Indices = RenDev->GetIndexBuffer(IndexBuffer)->IndexBuffer;
    RenDev->SetStreams(Sources, Count, Indices, BaseVertexIndex);
}

// FD3DRenderInterface::SetDynamicStream: copies vertices, on request indices too, to the device's own buffers
// and returns the first index, without an index buffer the first vertex. The name is from Versus.
INT FD3DRenderInterface::SetDynamicStream(FVertexStream *Stream, FIndexBuffer *IndexBuffer, bool bDynamicIndices)
{
    if (!RenDev->DynamicVertexStream)
        RenDev->DynamicVertexStream = new (L"FD3DDynamicVertexStream") FD3DDynamicVertexStream(RenDev);
    INT FirstVertex = RenDev->DynamicVertexStream->AddVertices(Stream);
    INT FirstIndex = 0;
    IDirect3DIndexBuffer9 *Indices = 0;
    if (IndexBuffer) {
        if (bDynamicIndices) {
            if (!RenDev->DynamicIndexBuffer)
                RenDev->DynamicIndexBuffer = new (L"FD3DDynamicIndexBuffer") FD3DDynamicIndexBuffer(RenDev);
            FirstIndex = RenDev->DynamicIndexBuffer->AddIndices(IndexBuffer);
            Indices = RenDev->DynamicIndexBuffer->IndexBuffer;
        } else {
            Indices = RenDev->GetIndexBuffer(IndexBuffer)->IndexBuffer;
        }
    }
    FD3DStreamSource Source;
    Source.Stride = Stream->GetStride();
    Source.Buffer = RenDev->DynamicVertexStream->VertexBuffer;
    RenDev->SetStreams(&Source, 1, Indices, FirstVertex);
    return IndexBuffer ? FirstIndex : FirstVertex;
}

// FD3DRenderInterface::DrawPrimitive: draws from the vertex buffers. The name is from Versus.
void FD3DRenderInterface::DrawPrimitive(INT Type, INT FirstVertex, INT Count)
{
    INT PrimitiveType = GD3DPrimitiveTypes[Type];
    if (PrimitiveType)
        RenDev->DrawPrimitive((D3DPRIMITIVETYPE)PrimitiveType, FirstVertex, Count);
}

// FD3DRenderInterface::DrawIndexedPrimitive: draws by way of the index buffer. The name is from Versus.
void FD3DRenderInterface::DrawIndexedPrimitive(INT Type, INT FirstIndex, INT Count, INT MinIndex, INT MaxIndex)
{
    INT PrimitiveType = GD3DPrimitiveTypes[Type];
    if (PrimitiveType)
        RenDev->DrawIndexedPrimitive((D3DPRIMITIVETYPE)PrimitiveType, MinIndex, MaxIndex - MinIndex + 1, FirstIndex, Count);
}

// FD3DRenderInterface::SetMirroredView: a mirrored view shows the other side of each face. Invented name.
void FD3DRenderInterface::SetMirroredView(bool Mirrored)
{
    SetMirrored(Mirrored);
    if (Mirrored)
        RenDev->SetCullMode(D3DCULL_CCW, D3DCULL_CW);
    else
        RenDev->SetCullMode(D3DCULL_CW, D3DCULL_CCW);
}

// FD3DRenderInterface::SetVertexShaderMatrices: sets matrices of three rows from constant 0x24 on. The name
// is invented.
void FD3DRenderInterface::SetVertexShaderMatrices(const FLOAT *Values, INT Count)
{
    RenDev->SetVertexShaderConstants(0x24, Values, Count * 3);
}

// FD3DRenderInterface::VirtualSlot100: whether the frame goes to targets with a larger range of values.
UBOOL FD3DRenderInterface::VirtualSlot100()
{
    if (RenDev->ShaderLevel >= 4 && !Viewport->bHitTesting && RenDev->unk_4d4c && RenDev->VirtualSlot38())
        return 1;
    if (RenDev->ShaderLevel >= 2 && RenDev->ShaderLevel < 4 && !Viewport->bHitTesting && RenDev->unk_4d4c &&
        RenDev->VirtualSlot36())
        return 1;
    return 0;
}

// FD3DRenderInterface::VirtualSlot120: keeps a copy of the screen as the second target and draws to both.
void FD3DRenderInterface::VirtualSlot120()
{
    if (VirtualSlot100() && RenDev->ShaderLevel >= 2 && RenDev->ShaderLevel < 4 && RenDev->SceneSurface &&
        RenDev->SceneSurface2) {
        RenDev->Device->StretchRect(RenDev->BackBuffer, 0, RenDev->SceneSurface2, 0, D3DTEXF_NONE);
        RenDev->Device->SetRenderTarget(1, RenDev->SceneSurface2);
        unk_4b0 = true;
    }
}

// FD3DRenderInterface::VirtualSlot104: draws to the surface of a texture.
void FD3DRenderInterface::VirtualSlot104(UBitmapMaterial *Texture)
{
    if (Texture) {
        SetTargets(GetTexture(Texture)->RenderTarget, 0);
        SetViewport(0, 0, Texture->USize, Texture->VSize);
    }
}

// FD3DRenderInterface::SetRenderTarget: draws to a render target. The name is from Versus.
void FD3DRenderInterface::SetRenderTarget(FRenderTarget *RenderTarget)
{
    QWORD CacheId = RenderTarget->CacheId;
    FD3DTexture *Resource = (FD3DTexture *)RenDev->GetCachedResource(CacheId);
    if (!Resource)
        Resource = new (L"FD3DTexture") FD3DTexture(RenDev, CacheId);
    if (Resource->CachedRevision != RenderTarget->GetRevision())
        Resource->Cache(RenderTarget);
    if (State.RenderTarget != Resource->RenderTarget || State.DepthBuffer != Resource->DepthBuffer) {
        SetTargets(Resource->RenderTarget, Resource->DepthBuffer);
        if (State.RenderTarget)
            State.RenderTarget->Release();
        if (State.DepthBuffer)
            State.DepthBuffer->Release();
        State.RenderTarget = Resource->RenderTarget;
        State.DepthBuffer = Resource->DepthBuffer;
        State.ViewportX = 0;
        State.ViewportY = 0;
        State.ViewportWidth = Resource->USize;
        State.ViewportHeight = Resource->VSize;
        if (State.RenderTarget)
            State.RenderTarget->AddRef();
        if (State.DepthBuffer)
            State.DepthBuffer->AddRef();
    }
}

// FD3DRenderInterface::VirtualSlot125: draws a texture over the whole of a surface.
void FD3DRenderInterface::VirtualSlot125(IDirect3DTexture9 *Texture, IDirect3DSurface9 *Target, INT Width, INT Height)
{
    if (Texture && Target) {
        SetTargets(Target, 0);
        SetViewport(0, 0, Width, Height);
        RenDev->SetTexture(0, Texture);
        RenDev->SetTexture(1, Texture);
        RenDev->SetTexture(2, Texture);
        RenDev->SetTexture(3, Texture);
        RenDev->DrawPrimitive(D3DPT_TRIANGLESTRIP, 0, 2);
    }
}

// FD3DRenderInterface::VirtualSlot105: draws to the first of the small targets for blurring.
void FD3DRenderInterface::VirtualSlot105(UBOOL ClearTarget)
{
    SetTargets(RenDev->BlurSurfaces[0], RenDev->EffectDepth);
    SetViewport(GUnk_11230370, GUnk_1123036c, 256, 256);
    if (ClearTarget)
        RenDev->Device->Clear(0, 0, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER | D3DCLEAR_STENCIL, 0xff000000, 1.f, 0);
    RenDev->SetTexture(0, 0);
    RenDev->SetTexture(1, 0);
    RenDev->SetTexture(2, 0);
    RenDev->SetTexture(3, 0);
}

// FD3DRenderInterface::VirtualSlot78: draws to the copy of the scene, after making it black.
void FD3DRenderInterface::VirtualSlot78()
{
    D3DSURFACE_DESC Desc;
    RenDev->SceneCopySurface->GetDesc(&Desc);
    SetTargets(RenDev->SceneCopySurface, 0);
    SetViewport(0, 0, Desc.Width, Desc.Height);
    Clear(1, FColor(0, 0, 0), 0, 0.f, 0, 0);
}

// FD3DRenderInterface::VirtualSlot79: draws to the screen again.
void FD3DRenderInterface::VirtualSlot79(INT Width, INT Height)
{
    SetTargets(RenDev->BackBuffer, RenDev->DepthBuffer);
    SetViewport(GUnk_11230370, GUnk_1123036c, Width, Height);
}

// FD3DRenderInterface::VirtualSlot89: chooses the function by what the shaders can do.
void FD3DRenderInterface::VirtualSlot89()
{
    if (RenDev->ShaderLevel >= 4) {
        if (RenDev->unk_4d4e)
            Unk_398e50();
        else
            Unk_398460();
    } else {
        Unk_3974b0();
    }
}

// FD3DRenderInterface::VirtualSlot97: keeps a value; what it means is open.
void FD3DRenderInterface::VirtualSlot97(INT Value)
{
    unk_484 = Value;
}

// FD3DRenderInterface::VirtualSlot98: keeps a value; what it means is open.
void FD3DRenderInterface::VirtualSlot98(INT Value)
{
    unk_488 = Value;
}

// FD3DRenderInterface::VirtualSlot101: hands out a value; what it means is open.
INT FD3DRenderInterface::VirtualSlot101()
{
    return unk_48c;
}

// FD3DRenderInterface::VirtualSlot84: hands out what slot 85 keeps.
bool FD3DRenderInterface::VirtualSlot84()
{
    return unk_4a0;
}

// FD3DRenderInterface::VirtualSlot85: keeps a flag; what it means is open.
void FD3DRenderInterface::VirtualSlot85(bool Value)
{
    unk_4a0 = Value;
}

// FD3DRenderInterface::VirtualSlot95: keeps a flag; what it means is open.
void FD3DRenderInterface::VirtualSlot95(bool Value)
{
    unk_494 = Value;
}

// FD3DRenderInterface::PushState: keeps the targets, transforms and fog. The name is from Versus.
void FD3DRenderInterface::PushState()
{
    StateStack.AddItem(State);
}

// FD3DRenderInterface::UsesSecondTarget: whether the second render target is in use. The name is invented.
bool FD3DRenderInterface::UsesSecondTarget()
{
    if (RenDev->ShaderLevel >= 2 && RenDev->ShaderLevel < 4)
        return unk_4b0;
    return false;
}

// Tells the vertex shader which side of a surface it sees. The name is invented.
__forceinline void FD3DRenderInterface::SetSideConstant(FLOAT Side, FLOAT Back, FLOAT Offset)
{
    FLOAT Values[4] = { Side, Back, Offset, 0.f };
    RenDev->SetVertexShaderConstants(5, Values, 1);
}

// FD3DRenderInterface::DrawSides: draws a pass and tells the vertex shader which side of a surface it sees. Where both
// sides show and the back differs it draws one after the other. The name is invented.
void FD3DRenderInterface::DrawSides(FMaterialPass *Pass, FLOAT Back, FLOAT Offset)
{
    if (Pass->unk_10 == 0 && Back != 0.f) {
        SetSideConstant(-unk_4a4, Back, Offset);
        RenDev->SetCullMode(D3DCULL_CCW, D3DCULL_CW);
        Pass->Draw(this);
        SetSideConstant(unk_4a4, Back, Offset);
        RenDev->SetCullMode(D3DCULL_CW, D3DCULL_CCW);
        Pass->Draw(this);
        RenDev->SetRenderState(D3DSI_CullMode, D3DCULL_NONE);
        unk_4a8 = unk_4a4;
        unk_4ac = Back;
        return;
    }
    FLOAT Side = Pass->unk_10 == 2 ? -unk_4a4 : unk_4a4;
    if (unk_4a8 != Side || (Back != 0.f && unk_4ac != Back)) {
        SetSideConstant(Side, Back, Offset);
        unk_4a8 = Side;
        unk_4ac = Back;
    }
    Pass->Draw(this);
}
