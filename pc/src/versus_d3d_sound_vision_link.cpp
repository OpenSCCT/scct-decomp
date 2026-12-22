// versus_d3d_sound_vision_link.cpp -- functions of the Direct3D render interface that the sound
// vision effect calls, linked in as context
//
// Never a unit of its own. The bodies follow the retail functions that the comments name, so that
// the linker sees what each call reads and writes.
#include "versus_build.h"
#include "versus_d3d_sound_vision.h"

extern const FMatrix IdentityMatrix;

// The state of a new material.
// FAKEMATCH: the original is the constructor at 0x6ce90, recorded as versus-vd-6ce90.
FD3DMaterialState::FD3DMaterialState()
{
    FD3DStageState *Stage = Stages;
    for (INT i = 8; i; i--, Stage++) {
        appMemcpy(&Stage->Matrix, &IdentityMatrix, sizeof(FMatrix));
        Stage->AddressU = 3;
        Stage->AddressV = 3;
        Stage->AddressW = 3;
        Stage->ColorOp = 2;
        Stage->AlphaOp = 2;
        Stage->UseMatrix = 0;
        Stage->TexCoordIndex = 0;
        Stage->TextureTransformFlags = 0;
        Stage->MipBias = -1000.0f;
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
struct FBlendVertex2 {
    FPlane Position;                    // X, Y, Z and RHW
    DWORD Color;
    FLOAT U0, V0;
    FLOAT U1, V1;
};

// FAKEMATCH: the original is the function at 0x67e30, recorded as versus-vd-67e30. This body only
// stands for it: 82% of its bytes agree.
// Mixes two textures into Dest. Factor is the share of the second.
void FD3DRenderInterface::BlendTextures(const FScreenRect *Rect0, const FScreenRect *Rect1,
    IDirect3DTexture8 *Dest, IDirect3DTexture8 *Source0, IDirect3DTexture8 *Source1, BYTE Alpha,
    BYTE Factor, const FScreenRect *DestRect)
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

    FBlendVertex2 Verts[4];
    Verts[0].Position = FPlane(DestRect->X1 - 0.5f, DestRect->Y1 - 0.5f, 0.0f, 0.9f);
    Verts[1].Position = FPlane(DestRect->X2 - 0.5f, DestRect->Y1 - 0.5f, 0.0f, 0.9f);
    Verts[2].Position = FPlane(DestRect->X1 - 0.5f, DestRect->Y2 - 0.5f, 0.0f, 0.9f);
    Verts[3].Position = FPlane(DestRect->X2 - 0.5f, DestRect->Y2 - 0.5f, 0.0f, 0.9f);
    Verts[0].Color = Verts[1].Color = Verts[2].Color = Verts[3].Color = (Alpha << 24) | 0xffffff;

    FLOAT SU = 1.0f / Desc0.Width, SV = 1.0f / Desc0.Height;
    FLOAT U1 = Rect0->X1 * SU, V1 = Rect0->Y1 * SV, U2 = Rect0->X2 * SU, V2 = Rect0->Y2 * SV;
    Verts[0].U0 = U1; Verts[0].V0 = V1;
    Verts[1].U0 = U2; Verts[1].V0 = V1;
    Verts[2].U0 = U1; Verts[2].V0 = V2;
    Verts[3].U0 = U2; Verts[3].V0 = V2;

    SU = 1.0f / Desc1.Width;
    SV = 1.0f / Desc1.Height;
    U1 = Rect1->X1 * SU; V1 = Rect1->Y1 * SV; U2 = Rect1->X2 * SU; V2 = Rect1->Y2 * SV;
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
    RenDev->DeferredState.Stages[1].ColorOp = 14;       // D3DTOP_BLENDFACTORALPHA
    RenDev->DeferredState.Stages[1].ColorArg1 = 1;      // D3DTA_CURRENT
    RenDev->DeferredState.Stages[1].ColorArg2 = D3DTA_TEXTURE;
    RenDev->DeferredState.Stages[1].AlphaOp = D3DTOP_SELECTARG2;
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
    RenDev->DeferredState.VertexShader = D3DFVF_XYZRHW | D3DFVF_DIFFUSE | 0x200;
    RenDev->DeferredState.SetStream(0, 0, 0);
    RenDev->DeferredState.Commit();

    RenDev->Direct3DDevice8->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, Verts, sizeof(FBlendVertex2));
    RenDev->Direct3DDevice8->SetRenderState(D3DRS_ZENABLE, 1);
    RenDev->Direct3DDevice8->SetTextureStageState(0, D3DTSS_MIPFILTER,
        RenDev->unk_40d0 ? (RenDev->UseTrilinear ? D3DTEXF_LINEAR : D3DTEXF_POINT) : D3DTEXF_NONE);
    RenDev->Direct3DDevice8->SetTextureStageState(1, D3DTSS_MIPFILTER,
        RenDev->unk_40d0 ? (RenDev->UseTrilinear ? D3DTEXF_LINEAR : D3DTEXF_POINT) : D3DTEXF_NONE);
}

// Scaffolding for the link, not part of any unit.
void Driver_sound_vision_link(FD3DRenderInterface *RI, IDirect3DTexture8 *A, IDirect3DTexture8 *B,
    IDirect3DTexture8 *C, const FScreenRect *Rects)
{
    RI->BlendTextures(Rects, Rects + 1, A, B, C, 1, 2, Rects + 2);
}
