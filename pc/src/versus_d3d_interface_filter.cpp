// versus_d3d_interface_filter.cpp -- the function of the Direct3D render interface that draws a
// texture several times with small offsets into another texture, and so blurs it
#include "versus_build.h"
#include "versus_d3d_interface.h"

// A corner of the drawn rectangle. 0x30 bytes.
struct FFilterVertex {
    FLOAT X, Y, Z, RHW;                 // 0x00
    FFilterOffset UV[4];                // 0x10
};

// The setters of the stage states. The names are invented.
inline void SetStageColorOp(FD3DDeferredState &State, INT Stage, DWORD Value)
{
    State.Stages[Stage].ColorOp = Value;
}

inline void SetStageAlphaOp(FD3DDeferredState &State, INT Stage, DWORD Value)
{
    State.Stages[Stage].AlphaOp = Value;
}

inline void SetStageTextureTransformFlags(FD3DDeferredState &State, INT Stage, DWORD Value)
{
    State.Stages[Stage].TextureTransformFlags = Value;
}

inline void SetStageTexCoordIndex(FD3DDeferredState &State, INT Stage, DWORD Value)
{
    State.Stages[Stage].TexCoordIndex = Value;
}

inline void SetStageAddressU(FD3DDeferredState &State, INT Stage, DWORD Value)
{
    State.Stages[Stage].AddressU = Value;
}

inline void SetStageAddressV(FD3DDeferredState &State, INT Stage, DWORD Value)
{
    State.Stages[Stage].AddressV = Value;
}

inline void SetStageMipBias(FD3DDeferredState &State, INT Stage, FLOAT Value)
{
    State.Stages[Stage].MipBias = Value;
}

// FD3DRenderInterface::FilterTexture
// Draws Source into Dest once for each group of four samples. The pixel shader averages the four.
void FD3DRenderInterface::FilterTexture(IDirect3DTexture8 *Dest, IDirect3DTexture8 *Source,
    DWORD NumSamples, const FFilterOffset *Offsets, DWORD DivideX, DWORD DivideY,
    const FScreenRect *DestRect, const FScreenRect *SourceRect)
{
    IDirect3DSurface8 *Surface = 0;
    Dest->GetSurfaceLevel(0, &Surface);
    RenDev->Direct3DDevice8->SetRenderTarget(Surface, 0);
    Surface->Release();

    D3DSURFACE_DESC SourceDesc;
    Source->GetLevelDesc(0, &SourceDesc);
    D3DSURFACE_DESC DestDesc;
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
    RenDev->DeferredState.FillMode = D3DFILL_SOLID;
    RenDev->DeferredState.AlphaTestEnable = 0;
    RenDev->Direct3DDevice8->SetRenderState(D3DRS_ZENABLE, 0);
    RenDev->Direct3DDevice8->SetRenderState(D3DRS_STENCILENABLE, 0);
    RenDev->DeferredState.FogEnable = 0;
    RenDev->DeferredState.AlphaBlendEnable = 0;
    RenDev->DeferredState.SrcBlend = D3DBLEND_ONE;
    RenDev->DeferredState.DestBlend = D3DBLEND_ONE;

    DWORD i;
    for (i = 0; i < 4; i++) {
        RenDev->DeferredState.Textures[i] = Source;
        SetStageColorOp(RenDev->DeferredState, i, D3DTOP_SELECTARG1);
        SetStageAlphaOp(RenDev->DeferredState, i, D3DTOP_DISABLE);
        SetStageTextureTransformFlags(RenDev->DeferredState, i, 0);
        SetStageTexCoordIndex(RenDev->DeferredState, i, i);
        SetStageAddressU(RenDev->DeferredState, i, D3DTADDRESS_CLAMP);
        SetStageAddressV(RenDev->DeferredState, i, D3DTADDRESS_CLAMP);
        RenDev->Direct3DDevice8->SetTextureStageState(i, D3DTSS_MIPFILTER, D3DTEXF_NONE);
        RenDev->Direct3DDevice8->SetTextureStageState(i, D3DTSS_MINFILTER, D3DTEXF_LINEAR);
        RenDev->Direct3DDevice8->SetTextureStageState(i, D3DTSS_MAGFILTER, D3DTEXF_LINEAR);
    }
    SetStageColorOp(RenDev->DeferredState, 5, D3DTOP_DISABLE);
    RenDev->DeferredState.PixelShader = RenDev->unk_30f78;
    RenDev->DeferredState.VertexShader = D3DFVF_XYZRHW | D3DFVF_TEX4;

    FLOAT Left = DestRect->X1;
    FLOAT Top = DestRect->Y1;
    FLOAT Right = DestRect->X2;
    FLOAT Bottom = DestRect->Y2;
    FFilterVertex Vertices[4] = {
        { Left - 0.5f, Top - 0.5f, 0.0f, 0.9f },
        { Right - 0.5f, Top - 0.5f, 0.0f, 0.9f },
        { Left - 0.5f, Bottom - 0.5f, 0.0f, 0.9f },
        { Right - 0.5f, Bottom - 0.5f, 0.0f, 0.9f }
    };

    FLOAT TexelU = 1.0f / SourceDesc.Width;
    FLOAT TexelV = 1.0f / SourceDesc.Height;
    FLOAT U0 = SourceRect->X1 * TexelU;
    FLOAT V0 = SourceRect->Y1 * TexelV;
    FLOAT U1 = SourceRect->X2 * TexelU;
    FLOAT V1 = SourceRect->Y2 * TexelV;

    DWORD Stage = 0;
    for (DWORD Sample = 0; Sample < NumSamples; Sample++) {
        FLOAT OffsetU = Offsets[Sample].X * TexelU;
        FLOAT OffsetV = Offsets[Sample].Y * TexelV;
        Vertices[0].UV[Stage].X = U0 + OffsetU;
        Vertices[0].UV[Stage].Y = V0 + OffsetV;
        Vertices[1].UV[Stage].X = U1 + OffsetU;
        Vertices[1].UV[Stage].Y = V0 + OffsetV;
        Vertices[2].UV[Stage].X = U0 + OffsetU;
        Vertices[2].UV[Stage].Y = V1 + OffsetV;
        Vertices[3].UV[Stage].X = U1 + OffsetU;
        Vertices[3].UV[Stage].Y = V1 + OffsetV;
        Stage++;
        if (Stage == 4 || Sample == NumSamples - 1) {
            RenDev->DeferredState.SetStream(0, 0, 0);
            RenDev->DeferredState.Commit();
            RenDev->Direct3DDevice8->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, Vertices,
                sizeof(FFilterVertex));
            RenDev->DeferredState.AlphaBlendEnable = 1;
            Stage = 0;
        }
    }

    for (i = 0; i < 4; i++) {
        RenDev->DeferredState.Textures[i] = 0;
        SetStageColorOp(RenDev->DeferredState, i, D3DTOP_SELECTARG1);
        SetStageAlphaOp(RenDev->DeferredState, i, D3DTOP_DISABLE);
        SetStageMipBias(RenDev->DeferredState, i, 0.0f);
    }
    RenDev->Direct3DDevice8->SetRenderState(D3DRS_ZENABLE, 1);
    RenDev->Direct3DDevice8->SetRenderState(D3DRS_STENCILENABLE,
        RenDev->UseStencil != 0);
    for (i = 0; i < 4; i++) {
        RenDev->Direct3DDevice8->SetTextureStageState(i, D3DTSS_MIPFILTER,
            RenDev->unk_40d0 ? (RenDev->UseTrilinear ? D3DTEXF_LINEAR : D3DTEXF_POINT) :
                D3DTEXF_NONE);
    }
}

// Blurs Source down the columns into Temp, and Temp along the rows into Dest.
void FD3DRenderInterface::Blur(IDirect3DTexture8 *Temp, IDirect3DTexture8 *Source,
    IDirect3DTexture8 *Dest, const FScreenRect *DestRect, const FScreenRect *TempRect,
    const FScreenRect *SourceRect)
{
    FFilterOffset Vertical[4] = { { 0.0f, 1.0f }, { 0.0f, 3.0f }, { 0.0f, -1.0f },
        { 0.0f, -3.0f } };
    FFilterOffset Horizontal[4] = { { 1.0f, 0.0f }, { 3.0f, 0.0f }, { -1.0f, 0.0f },
        { -3.0f, 0.0f } };
    FilterTexture(Temp, Source, 4, Vertical, 1, 2, TempRect, SourceRect);
    FilterTexture(Dest, Temp, 4, Horizontal, 2, 1, DestRect, TempRect);
}

// Scaffolding for the link, not part of the unit.
void Driver_66bb0(FD3DRenderInterface *RI, IDirect3DTexture8 *A, IDirect3DTexture8 *B,
    IDirect3DTexture8 *C, const FScreenRect *Rects)
{
    RI->Blur(A, B, C, Rects, Rects + 1, Rects + 2);
    RI->Blur(B, A, C, Rects + 1, Rects, Rects + 2);
}
