// versus_d3d_texture_overlay_link.cpp -- two functions that the texture overlay calls, linked in as
// context
//
// Never a unit of its own. The caller's code depends on what these functions read, write and leave
// in the registers. The comment above each names the retail function.

#include "versus_build.h"
#include "versus_d3d_texture_overlay.h"

#define D3DTOP_DISABLE 1
#define D3DTOP_BLENDFACTORALPHA 14
#define D3DBLEND_SRCALPHA 5
#define D3DBLEND_INVSRCALPHA 6
#define D3DFVF_DIFFUSE 0x40
#define D3DFVF_TEX2 0x200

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

// A corner of a rectangle with a colour and two sets of texture coordinates.
struct FMixVertex {
    FLOAT X, Y, Z, RHW;
    DWORD Color;
    FLOAT U0, V0;
    FLOAT U1, V1;

    void SetPosition(FLOAT InX, FLOAT InY, FLOAT InZ, FLOAT InRHW)
    {
        X = InX;
        Y = InY;
        Z = InZ;
        RHW = InRHW;
    }
};

/*
================
FD3DRenderInterface::BlendTextures

0x67e30, as the recorded unit versus-vd-67e30 has it. Mixes two textures into Dest.
================
*/
__declspec(noinline) void FD3DRenderInterface::BlendTextures(const FScreenRect *Rect0,
    const FScreenRect *Rect1, IDirect3DTexture8 *Dest, IDirect3DTexture8 *Source0,
    IDirect3DTexture8 *Source1, BYTE Alpha, BYTE Factor, const FScreenRect *DestRect)
{
    IDirect3DSurface8 *Surface = 0;
    Dest->GetSurfaceLevel(0, &Surface);
    RenDev->Direct3DDevice8->SetRenderTarget(Surface, 0);
    Surface->Release();

    D3DSURFACE_DESC Desc0, Desc1, DestDesc;
    Source0->GetLevelDesc(0, &Desc0);
    Source1->GetLevelDesc(0, &Desc1);
    Dest->GetLevelDesc(0, &DestDesc);

    FScreenRect Full0(0, 0, Desc0.Width, Desc0.Height);
    if (!Rect0) {
        Rect0 = &Full0;
    }
    FScreenRect Full1(0, 0, Desc1.Width, Desc1.Height);
    if (!Rect1) {
        Rect1 = &Full1;
    }
    FScreenRect FullDest(0, 0, DestDesc.Width, DestDesc.Height);
    if (!DestRect) {
        DestRect = &FullDest;
    }

    FMixVertex Verts[4];
    Verts[0].SetPosition(DestRect->X1 - 0.5f, DestRect->Y1 - 0.5f, 0.f, 0.9f);
    Verts[1].SetPosition(DestRect->X2 - 0.5f, DestRect->Y1 - 0.5f, 0.f, 0.9f);
    Verts[2].SetPosition(DestRect->X1 - 0.5f, DestRect->Y2 - 0.5f, 0.f, 0.9f);
    Verts[3].SetPosition(DestRect->X2 - 0.5f, DestRect->Y2 - 0.5f, 0.f, 0.9f);
    Verts[0].Color = Verts[1].Color = Verts[2].Color = Verts[3].Color = (Alpha << 24) | 0xffffff;

    FLOAT TexelU = 1.f / Desc0.Width, TexelV = 1.f / Desc0.Height;
    FLOAT U1 = Rect0->X1 * TexelU, V1 = Rect0->Y1 * TexelV;
    FLOAT U2 = Rect0->X2 * TexelU, V2 = Rect0->Y2 * TexelV;
    Verts[0].U0 = U1; Verts[0].V0 = V1;
    Verts[1].U0 = U2; Verts[1].V0 = V1;
    Verts[2].U0 = U1; Verts[2].V0 = V2;
    Verts[3].U0 = U2; Verts[3].V0 = V2;

    TexelU = 1.f / Desc1.Width;
    TexelV = 1.f / Desc1.Height;
    U1 = Rect1->X1 * TexelU; V1 = Rect1->Y1 * TexelV;
    U2 = Rect1->X2 * TexelU; V2 = Rect1->Y2 * TexelV;
    Verts[0].U1 = U1; Verts[0].V1 = V1;
    Verts[1].U1 = U2; Verts[1].V1 = V1;
    Verts[2].U1 = U1; Verts[2].V1 = V2;
    Verts[3].U1 = U2; Verts[3].V1 = V2;

    RenDev->DeferredState.PixelShader = 0;
    RenDev->DeferredState.Textures[0] = Source0;
    RenDev->DeferredState.Stages[0].ColorOp = D3DTOP_SELECTARG1;
    RenDev->DeferredState.Stages[0].ColorArg1 = D3DTA_TEXTURE;
    RenDev->DeferredState.Stages[0].ColorArg2 = D3DTA_DIFFUSE;
    RenDev->DeferredState.Stages[0].AlphaOp = D3DTOP_SELECTARG1;
    RenDev->DeferredState.Stages[0].AlphaArg1 = D3DTA_TEXTURE;
    RenDev->DeferredState.Stages[0].AlphaArg2 = D3DTA_DIFFUSE;
    RenDev->DeferredState.Stages[0].AddressU = D3DTADDRESS_CLAMP;
    RenDev->DeferredState.Stages[0].AddressV = D3DTADDRESS_CLAMP;
    RenDev->Direct3DDevice8->SetTextureStageState(0, D3DTSS_MINFILTER, D3DTEXF_LINEAR);
    RenDev->Direct3DDevice8->SetTextureStageState(0, D3DTSS_MAGFILTER, D3DTEXF_LINEAR);
    RenDev->Direct3DDevice8->SetTextureStageState(0, D3DTSS_MIPFILTER, D3DTEXF_NONE);

    RenDev->DeferredState.Textures[1] = Source1;
    RenDev->DeferredState.Stages[1].ColorOp = D3DTOP_BLENDFACTORALPHA;
    RenDev->DeferredState.Stages[1].ColorArg1 = 1;
    RenDev->DeferredState.Stages[1].ColorArg2 = D3DTA_TEXTURE;
    RenDev->DeferredState.Stages[1].AlphaOp = 3;
    RenDev->DeferredState.Stages[1].AlphaArg1 = D3DTA_TEXTURE;
    RenDev->DeferredState.Stages[1].AlphaArg2 = D3DTA_DIFFUSE;
    RenDev->DeferredState.Stages[1].AddressU = D3DTADDRESS_CLAMP;
    RenDev->DeferredState.Stages[1].AddressV = D3DTADDRESS_CLAMP;
    RenDev->Direct3DDevice8->SetTextureStageState(1, D3DTSS_MINFILTER, D3DTEXF_LINEAR);
    RenDev->Direct3DDevice8->SetTextureStageState(1, D3DTSS_MAGFILTER, D3DTEXF_LINEAR);
    RenDev->Direct3DDevice8->SetTextureStageState(1, D3DTSS_MIPFILTER, D3DTEXF_NONE);

    RenDev->DeferredState.Stages[2].ColorOp = D3DTOP_DISABLE;
    RenDev->DeferredState.TextureFactor =
        (Factor << 24) | (Factor << 16) | (Factor << 8) | Factor;
    RenDev->Direct3DDevice8->SetRenderState(D3DRS_ZENABLE, 0);

    RenDev->DeferredState.AlphaTestEnable = 0;
    RenDev->DeferredState.AlphaBlendEnable = 1;
    RenDev->DeferredState.SrcBlend = D3DBLEND_SRCALPHA;
    RenDev->DeferredState.DestBlend = D3DBLEND_INVSRCALPHA;
    RenDev->DeferredState.VertexShader = D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_TEX2;
    RenDev->DeferredState.SetStream(0, 0, 0);
    RenDev->DeferredState.Commit();

    RenDev->Direct3DDevice8->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, Verts, sizeof(FMixVertex));
    RenDev->Direct3DDevice8->SetRenderState(D3DRS_ZENABLE, 1);
    RenDev->Direct3DDevice8->SetTextureStageState(0, D3DTSS_MIPFILTER,
        RenDev->unk_40d0 ? (RenDev->UseTrilinear ? D3DTEXF_LINEAR : D3DTEXF_POINT) : D3DTEXF_NONE);
    RenDev->Direct3DDevice8->SetTextureStageState(1, D3DTSS_MIPFILTER,
        RenDev->unk_40d0 ? (RenDev->UseTrilinear ? D3DTEXF_LINEAR : D3DTEXF_POINT) : D3DTEXF_NONE);
}

// Scaffolding for the link, not part of any unit.
void Escape(const void *Pointer);

void Driver_texture_overlay_link(FD3DRenderInterface *RI, IDirect3DTexture8 *A,
    IDirect3DTexture8 *B, IDirect3DTexture8 *C, const FScreenRect *Rects)
{
    Escape(&FMatrix_Identity);
    RI->BlendTextures(Rects, Rects + 1, A, B, C, 1, 2, Rects + 2);
}
