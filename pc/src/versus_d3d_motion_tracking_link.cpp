// versus_d3d_motion_tracking_link.cpp -- the functions that the motion tracking vision calls, linked
// in as context
//
// Never a unit of its own. The caller's code depends on what these functions read, write and leave
// in the registers. The comment above each names the retail function.

#include "versus_build.h"
#include "versus_d3d_motion_tracking.h"

extern FMatrix FMatrix_Identity;

/*
================
FD3DMaterialState::FD3DMaterialState

0x6ce90, as the recorded unit versus-vd-6ce90 has it.
================
*/
__declspec(noinline) FD3DMaterialState::FD3DMaterialState()
{
    FD3DStageState *Stage = Stages;
    for (INT i = 8; i; i--, Stage++) {
        appMemcpy(&Stage->Matrix, &FMatrix_Identity, sizeof(FMatrix));
        Stage->AddressU = 3;
        Stage->AddressV = 3;
        Stage->AddressW = 3;
        Stage->ColorOp = 2;
        Stage->AlphaOp = 2;
        Stage->UseMatrix = 0;
        Stage->TexCoordIndex = 0;
        Stage->TextureTransformFlags = 0;
        Stage->MipBias = -1000.f;
        Stage->Texture = 0;
        Stage->ColorArg0 = 1;
        Stage->ColorArg1 = 1;
        Stage->ColorArg2 = 1;
        Stage->AlphaArg1 = 1;
        Stage->AlphaArg2 = 1;
    }
    ZTest = 1;
    ZWrite = 1;
    FillMode = 2;
    SrcBlend = 2;
    DestBlend = 1;
    AlphaBlending = 0;
    AlphaTest = 0;
    AlphaRef = 0;
    TwoSided = 0;
    TextureFactor = 0;
    StagesUsed = 0;
    OverrideFogColor = 0;
    PixelShader = 0;
    NumPixelShaderConstants = 0;
}
// Fills the target through the wanted number of samples (called by 0x66bb0, which retail expands).
void DrawTaps(UD3DRenderDevice *RenDev, FScreenRect DestRect, FScreenRect SourceRect, INT NumTaps,
    const FLOAT *Offsets);

// FAKEMATCH: the original is the texture filter at 0x66bb0, not matched yet. The state changes follow
// the retail code; the vertices are left to DrawTaps.
__declspec(noinline) void FD3DRenderInterface::BlurPass(IDirect3DTexture8 *Dest,
    IDirect3DTexture8 *Source, INT NumTaps, const FLOAT *Offsets, INT DivideX, INT DivideY,
    FScreenRect *DestRect, FScreenRect *SourceRect)
{
    IDirect3DSurface8 *Surface = 0;
    Dest->GetSurfaceLevel(0, &Surface);
    RenDev->Direct3DDevice8->SetRenderTarget(Surface, 0);
    Surface->Release();
    D3DSURFACE_DESC SourceDesc, DestDesc;
    Source->GetLevelDesc(0, &SourceDesc);
    Dest->GetLevelDesc(0, &DestDesc);
    FScreenRect FullSource(0, 0, SourceDesc.Width, SourceDesc.Height);
    if (!SourceRect) {
        SourceRect = &FullSource;
    }
    FScreenRect FullDest(0, 0, DestDesc.Width, DestDesc.Height);
    if (!DestRect) {
        FullDest.X2 = (DWORD)(SourceRect->X2 - SourceRect->X1) / DivideX;
        FullDest.Y2 = (DWORD)(SourceRect->Y2 - SourceRect->Y1) / DivideY;
        DestRect = &FullDest;
    }
    RenDev->DeferredState.Lighting = 0;
    RenDev->DeferredState.FillMode = 3;
    RenDev->DeferredState.AlphaTestEnable = 0;
    RenDev->Direct3DDevice8->SetRenderState(D3DRS_ZENABLE, 0);
    RenDev->Direct3DDevice8->SetRenderState(D3DRS_STENCILENABLE, 0);
    RenDev->DeferredState.FogEnable = 0;
    RenDev->DeferredState.AlphaBlendEnable = 0;
    RenDev->DeferredState.SrcBlend = 2;
    RenDev->DeferredState.DestBlend = 2;
    for (INT i = 0; i < NumTaps; i++) {
        RenDev->DeferredState.Textures[i] = Source;
        RenDev->DeferredState.Stages[i].ColorOp = D3DTOP_SELECTARG1;
        RenDev->DeferredState.Stages[i].AlphaOp = 1;
        RenDev->DeferredState.Stages[i].TextureTransformFlags = 0;
        RenDev->DeferredState.Stages[i].TexCoordIndex = i;
        RenDev->DeferredState.Stages[i].AddressU = D3DTADDRESS_CLAMP;
        RenDev->DeferredState.Stages[i].AddressV = D3DTADDRESS_CLAMP;
        RenDev->Direct3DDevice8->SetTextureStageState(i, D3DTSS_MIPFILTER, D3DTEXF_NONE);
        RenDev->Direct3DDevice8->SetTextureStageState(i, D3DTSS_MINFILTER, D3DTEXF_LINEAR);
        RenDev->Direct3DDevice8->SetTextureStageState(i, D3DTSS_MAGFILTER, D3DTEXF_LINEAR);
    }
    DrawTaps(RenDev, *DestRect, *SourceRect, NumTaps, Offsets);
}

/*
================
FD3DRenderInterface::Blur

0x67d70, as the recorded unit versus-vd-67d70 has it.
================
*/
__declspec(noinline) void FD3DRenderInterface::Blur(IDirect3DTexture8 *Temp,
    IDirect3DTexture8 *Source, IDirect3DTexture8 *Dest, FScreenRect *DestRect,
    FScreenRect *TempRect, FScreenRect *SourceRect)
{
    FLOAT Vertical[8] = { 0.f, 1.f, 0.f, 3.f, 0.f, -1.f, 0.f, -3.f };
    FLOAT Horizontal[8] = { 1.f, 0.f, 3.f, 0.f, -1.f, 0.f, -3.f, 0.f };
    BlurPass(Temp, Source, 4, Vertical, 1, 2, TempRect, SourceRect);
    BlurPass(Dest, Temp, 4, Horizontal, 2, 1, DestRect, TempRect);
}
// Scaffolding for the link, not part of any unit.
void Escape(const void *Pointer);

void Driver_motion_tracking_link(FD3DRenderInterface *RI, IDirect3DTexture8 *A,
    IDirect3DTexture8 *B, IDirect3DTexture8 *C, FScreenRect *Rects)
{
    Escape(&FMatrix_Identity);
    RI->Blur(A, B, C, Rects, Rects + 1, Rects + 2);
    RI->Blur(B, C, A, Rects + 1, Rects + 2, Rects);
}
