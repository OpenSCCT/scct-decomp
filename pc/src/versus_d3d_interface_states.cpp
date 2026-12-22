// versus_d3d_interface_states.cpp -- the functions of the Direct3D render interface that change
// the current render state and pass the change on to the deferred device state
#include "versus_build.h"
#include "versus_d3d_interface.h"

// Sets the size of drawn points.
void FD3DRenderInterface::SetPointSize(FLOAT Size)
{
    RenDev->Direct3DDevice8->SetRenderState(D3DRS_POINTSIZE, *(DWORD *)&Size);
}

// Copies the current state to the next place of the stack and makes the copy current.
void FD3DRenderInterface::PushState()
{
    CurrentState = &States[CurrentStateIndex + 1];
    appMemcpy(CurrentState, &States[CurrentStateIndex], sizeof(FD3DRenderState));
    CurrentStateIndex++;
    for (INT i = 0; i < CurrentState->NumPasses; i++) {
        CurrentState->Passes[i]->RefCount++;
    }
}

// Sets the part of the render target that is drawn to.
void FD3DRenderInterface::SetViewport(INT X, INT Y, INT Width, INT Height)
{
    _D3DVIEWPORT8 D3DViewport;
    D3DViewport.X = X;
    D3DViewport.Y = Y;
    D3DViewport.Width = (INT)(Width * Viewport->ScaleX);
    D3DViewport.Height = (INT)(Height * Viewport->ScaleY);
    D3DViewport.MinZ = 0.0f;
    D3DViewport.MaxZ = 1.0f;
    RenDev->Direct3DDevice8->SetViewport(&D3DViewport);
    CurrentState->ViewportX = X;
    CurrentState->ViewportY = Y;
    CurrentState->ViewportWidth = Width;
    CurrentState->ViewportHeight = Height;
}

// Clears the colour, depth and stencil buffers.
void FD3DRenderInterface::Clear(UBOOL UseColor, FColor Color, UBOOL UseDepth, FLOAT Depth,
    UBOOL UseStencil, DWORD Stencil)
{
    RenDev->Direct3DDevice8->Clear(0, 0,
        (UseColor ? D3DCLEAR_TARGET : 0) | (UseDepth ? D3DCLEAR_ZBUFFER : 0) |
            ((UseStencil & RenDev->UseStencil) ? D3DCLEAR_STENCIL : 0),
        Color, Depth, Stencil & 0xff);
}

// Chooses which side of a triangle is not drawn.
void FD3DRenderInterface::SetCullMode(INT Mode)
{
    DWORD CullMode = D3DCULL_NONE;
    if (Mode == 0) {
        CullMode = D3DCULL_CW;
    } else if (Mode == 1) {
        CullMode = D3DCULL_CCW;
    } else if (Mode == 2) {
        CullMode = D3DCULL_NONE;
    }
    RenDev->DeferredState.CullMode = CullMode;
    CurrentState->CullMode = CullMode;
}

// Chooses the colour channels that are written.
void FD3DRenderInterface::EnableColorWrite(UBOOL Alpha, UBOOL Red, UBOOL Green, UBOOL Blue)
{
    RenDev->Direct3DDevice8->SetRenderState(D3DRS_COLORWRITEENABLE,
        (Alpha ? D3DCOLORWRITEENABLE_ALPHA : 0) | (Red ? D3DCOLORWRITEENABLE_RED : 0) |
            (Green ? D3DCOLORWRITEENABLE_GREEN : 0) | (Blue ? D3DCOLORWRITEENABLE_BLUE : 0));
}

// Sets the texture factor of the last pass.
void FD3DRenderInterface::SetGlobalColor(FColor Color)
{
    CurrentState->Passes[CurrentState->NumPasses - 1]->TextureFactor = Color;
    RenDev->DeferredState.TextureFactor = Color;
}

// Sets the fog that grows with the distance.
void FD3DRenderInterface::SetDistanceFog(UBOOL Enable, FLOAT FogStart, FLOAT FogEnd, FColor Color)
{
    if (Enable) {
        RenDev->DeferredState.FogEnable = 1;
        CurrentState->FogEnabled = Enable;
        RenDev->DeferredState.FogColor = Color;
        CurrentState->FogColor = Color;
        CurrentState->FogStart = FogStart;
        CurrentState->FogEnd = FogEnd;
        RenDev->DeferredState.FogStart = FogStart;
        RenDev->DeferredState.FogEnd = FogEnd;
    } else {
        RenDev->DeferredState.FogEnable = 0;
        CurrentState->FogEnabled = 0;
    }
}

// Remembers the fog, then turns it off or makes it black.
void FD3DRenderInterface::SuspendFog(UBOOL KeepBlack)
{
    CurrentState->SavedFogColor = CurrentState->FogColor;
    CurrentState->SavedFogEnabled = CurrentState->FogEnabled;
    if (CurrentState->FogEnabled) {
        if (KeepBlack) {
            CurrentState->FogColor = FColor(0);
            RenDev->DeferredState.FogColor = CurrentState->FogColor;
        } else {
            RenDev->DeferredState.FogEnable = 0;
            CurrentState->FogEnabled = 0;
        }
    }
}

// Brings back the fog that SuspendFog remembered.
void FD3DRenderInterface::ResumeFog()
{
    if (CurrentState->SavedFogEnabled != CurrentState->FogEnabled) {
        RenDev->DeferredState.FogEnable = CurrentState->SavedFogEnabled != 0;
        CurrentState->FogEnabled = CurrentState->SavedFogEnabled;
    }
    if (CurrentState->SavedFogEnabled) {
        if (CurrentState->SavedFogColor != CurrentState->FogColor) {
            RenDev->DeferredState.FogColor = CurrentState->SavedFogColor;
            CurrentState->FogColor = CurrentState->SavedFogColor;
        }
    }
}

template<class T> inline T Clamp(const T X, const T Min, const T Max)
{
    return X < Min ? Min : X < Max ? X : Max;
}

// Moves drawn triangles towards the viewer. The device takes 0 to 15.
void FD3DRenderInterface::SetZBias(INT ZBias)
{
    INT ClampedZBias = Clamp(ZBias * 5, 0, 15);
    if (CurrentState->ZBias != ClampedZBias) {
        RenDev->DeferredState.ZBias = ClampedZBias;
    }
    CurrentState->ZBias = ClampedZBias;
}

// The device's number for a stencil comparison or operation.
inline DWORD GetD3DStencilValue(INT Value)
{
    switch (Value) {
    case 1:
        return 1;
    case 2:
        return 2;
    case 3:
        return 3;
    case 4:
        return 4;
    case 5:
        return 5;
    case 6:
        return 6;
    case 7:
        return 7;
    case 8:
        return 8;
    default:
        return 1;
    }
}

// Sets how the stencil buffer is tested and changed.
void FD3DRenderInterface::SetStencilOp(INT Compare, INT Ref, INT Mask, INT FailOp, INT ZFailOp,
    INT PassOp, INT WriteMask)
{
    RenDev->DeferredState.StencilFunc = GetD3DStencilValue(Compare);
    CurrentState->StencilCompare = Compare;
    RenDev->DeferredState.StencilRef = Ref & 0xff;
    CurrentState->StencilRef = Ref;
    RenDev->DeferredState.StencilMask = Mask & 0xff;
    CurrentState->StencilMask = Mask;
    RenDev->DeferredState.StencilFail = GetD3DStencilValue(FailOp);
    CurrentState->StencilFailOp = FailOp;
    RenDev->DeferredState.StencilZFail = GetD3DStencilValue(ZFailOp);
    CurrentState->StencilZFailOp = ZFailOp;
    RenDev->DeferredState.StencilPass = GetD3DStencilValue(PassOp);
    CurrentState->StencilPassOp = PassOp;
    RenDev->DeferredState.StencilWriteMask = WriteMask & 0xff;
    CurrentState->StencilWriteMask = WriteMask;
}

// Draws to a surface of the device that the effects use.
void FD3DRenderInterface::Slot7c(INT SizeX, INT SizeY)
{
    IDirect3DSurface8 *DepthStencil = RenDev->unk_30e20;
    RenDev->Direct3DDevice8->SetRenderTarget(RenDev->unk_30e1c, DepthStencil);
    SetViewport(0, 0, SizeX, SizeY);
}

// Takes every texture off the device. (An unnamed slot of the vtable, as Slot7c is.)
void FD3DRenderInterface::Slota8()
{
    for (INT i = 0; i < RenDev->MaxTextureBlendStages; i++) {
        RenDev->DeferredState.Textures[i] = 0;
    }
    RenDev->DeferredState.Commit();
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
inline void *operator new(unsigned int, void *Place) { return Place; }
void Driver_60b80(FD3DRenderInterface *RI, void *Memory)
{
    Escape(new(Memory) FD3DRenderInterface);
}
