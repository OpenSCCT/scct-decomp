// versus_d3d_texture_overlay.cpp -- the screen effect that mixes a texture and noise into the
// picture
//
// The names of the member function and of the inline helpers are invented. The script class
// LevelInfo names the noise texture.

#include "versus_build.h"
#include "versus_d3d_texture_overlay.h"

#include <math.h>

#define PI (3.1415926535897932f)

#define D3DFVF_TEX3 0x300

extern "C" __declspec(dllimport) int __cdecl rand(void);
extern const FLOAT InvRandMax_41260;    // 1 / 32768, kept in a variable

// The width and the height of the first blur texture.
extern INT dat_10c78bc0;
extern INT dat_10c78ba8;

struct D3DXVECTOR2 {
    FLOAT x, y;

    D3DXVECTOR2(FLOAT InX, FLOAT InY) { x = InX; y = InY; }
};

struct D3DXVECTOR4 {
    FLOAT x, y, z, w;
};

extern "C" D3DXVECTOR4 *__stdcall D3DXVec2Transform(D3DXVECTOR4 *Out, const D3DXVECTOR2 *V,
    const FMatrix *M);

inline FLOAT appFrand()
{
    return rand() * InvRandMax_41260;
}

inline FLOAT appSqrt(FLOAT Value)
{
    return (FLOAT)sqrt(Value);
}

inline FLOAT appAbs(FLOAT Value)
{
    return (FLOAT)fabs(Value);
}

inline FLOAT Sign(FLOAT Value)
{
    return Value < 0.f ? -1.f : (Value > 0.f ? 1.f : 0.f);
}

// The sine from the cosine and the half of the circle that the angle is in.
__forceinline void SinCos(FLOAT Angle, FLOAT *Sin, FLOAT *Cos)
{
    FLOAT Reduced = Angle - (INT)(Angle * (1.f / (2.f * PI))) * (2.f * PI);
    *Cos = (FLOAT)cos(Angle);
    FLOAT Side = appAbs(Reduced) < PI ? Sign(Reduced) : -Sign(Reduced);
    FLOAT Size = appSqrt(1.f - *Cos * *Cos);
    *Sin = Size * Side;
}

// Turns, scales and moves one corner of the noise texture.
__forceinline void SetNoiseUV(FScreenVertex &Vertex, FLOAT U, FLOAT V, const FMatrix &Matrix)
{
    D3DXVECTOR4 Rotated;
    D3DXVec2Transform(&Rotated, &D3DXVECTOR2(U, V), &Matrix);
    Vertex.U1 = Rotated.x;
    Vertex.V1 = Rotated.y;
}

/*
================
FD3DRenderInterface::DrawTextureOverlay

Mixes blurred copies of the picture into it and draws it on the screen, with noise that turns at
random and the texture as the second and third textures of the pixel shader.
================
*/
void FD3DRenderInterface::DrawTextureOverlay(INT SizeX, INT SizeY, UBitmapMaterial *Texture)
{
    PushState();

    SizeX = (INT)(SizeX * Viewport->ScaleX);
    SizeY = (INT)(SizeY * Viewport->ScaleY);

    ReleasePasses();
    CurrentState->Passes[0] = MaterialStates.Get(&DefaultMaterialState);
    CurrentState->Passes[0]->TwoSided = 1;
    SetMaterialState(CurrentState->Passes[0], CurrentState->CullMode);
    CurrentState->NumPasses = 1;

    FScreenRect SmallRect(0, 0, dat_10c78bc0, dat_10c78ba8);
    Blur(RenDev->GlowTextures[1], RenDev->unk_30e24, RenDev->GlowTextures[2], 0, &SmallRect, 0);
    Blur(RenDev->GlowTextures[3], RenDev->GlowTextures[2], RenDev->GlowTextures[4], 0, 0, 0);
    BlendTextures(0, 0, RenDev->unk_30e24, RenDev->GlowTextures[2], RenDev->GlowTextures[4],
        200, 128, 0);

    FD3DMaterialState *Pass = CurrentState->Passes[0];
    Pass->TwoSided = 1;
    Pass->ZTest = 0;
    Pass->ZWrite = 0;
    Pass->AlphaBlending = 0;
    Pass->AlphaTest = 0;
    Pass->Stages[0].AddressU = D3DTADDRESS_CLAMP;
    Pass->Stages[0].AddressV = D3DTADDRESS_CLAMP;
    Pass->Stages[1].AddressU = D3DTADDRESS_WRAP;
    Pass->Stages[1].AddressV = D3DTADDRESS_WRAP;
    Pass->Stages[2].AddressU = D3DTADDRESS_CLAMP;
    Pass->Stages[2].AddressV = D3DTADDRESS_CLAMP;
    Pass->Stages[3].AddressU = D3DTADDRESS_CLAMP;
    Pass->Stages[3].AddressV = D3DTADDRESS_CLAMP;
    Pass->Stages[0].Texture = 0;
    Pass->Stages[1].Texture = 0;
    Pass->Stages[2].Texture = 0;
    Pass->Stages[3].Texture = 0;
    Pass->Stages[0].TexCoordIndex = 0;
    Pass->Stages[1].TexCoordIndex = 1;
    Pass->Stages[2].TexCoordIndex = 2;
    Pass->Stages[3].TexCoordIndex = 3;
    Pass->Stages[0].UseMatrix = 0;
    Pass->Stages[1].UseMatrix = 0;
    Pass->Stages[2].UseMatrix = 0;
    Pass->Stages[3].UseMatrix = 0;
    Pass->Stages[0].ColorOp = D3DTOP_MODULATE;
    Pass->Stages[0].ColorArg1 = D3DTA_TEXTURE;
    Pass->Stages[0].ColorArg2 = D3DTA_DIFFUSE;
    Pass->Stages[1].ColorOp = D3DTOP_MODULATE;
    Pass->Stages[1].ColorArg1 = D3DTA_TEXTURE;
    Pass->Stages[2].ColorOp = D3DTOP_MODULATE;
    Pass->Stages[2].ColorArg1 = D3DTA_TEXTURE;
    EnableLighting(0, 1, 0, 0, 0, FSphere(GMath_Zero, 0.f));
    Pass->StagesUsed = 3;

    CurrentState->NumPasses = 1;
    CurrentState->CommittedPass = 0;
    SetMaterialState(CurrentState->Passes[0], CurrentState->CullMode);

    UBitmapMaterial *Noise = Viewport->Actor->Level->pNoise0Gauss;
    RenDev->DeferredState.Textures[1] = CacheTexture(
        Noise->Get(Viewport->CurrentTime, Viewport)->GetRenderInterface())->Texture;
    RenDev->DeferredState.AlphaBlendEnable = 0;
    RenDev->DeferredState.Textures[0] = RenDev->unk_30e24;
    RenDev->DeferredState.Textures[2] = CacheTexture(
        Texture->Get(Viewport->CurrentTime, Viewport)->GetRenderInterface())->Texture;
    RenDev->DeferredState.PixelShader = RenDev->unk_30f30;
    RenDev->Direct3DDevice8->SetRenderTarget(RenDev->unk_30e1c, RenDev->unk_30e20);

    FLOAT NoiseScaleU = (FLOAT)SizeX / Noise->MaterialUSize();
    FLOAT NoiseScaleV = (FLOAT)SizeY / Noise->MaterialVSize();
    FLOAT Sin, Cos;
    SinCos(appFrand(), &Sin, &Cos);
    FLOAT OffsetV = appFrand();
    FLOAT OffsetU = appFrand();
    FMatrix NoiseMatrix(
        Cos * NoiseScaleU, Sin * NoiseScaleV, 0.f, 0.f,
        -Sin * NoiseScaleU, Cos * NoiseScaleV, 0.f, 0.f,
        0.f, 0.f, 1.f, 0.f,
        OffsetU, OffsetV, 0.f, 1.f);

    FScreenVertex Vertices[4];
    Vertices[0].Z = Vertices[1].Z = Vertices[2].Z = Vertices[3].Z = 0.f;
    Vertices[0].RHW = Vertices[1].RHW = Vertices[2].RHW = Vertices[3].RHW = 0.9f;
    Vertices[0].X = Vertices[2].X = 0.f;
    Vertices[1].X = Vertices[3].X = SizeX;
    Vertices[0].Y = Vertices[1].Y = 0.f;
    Vertices[2].Y = Vertices[3].Y = SizeY;
    Vertices[0].U0 = Vertices[2].U0 = 0.f;
    Vertices[1].U0 = Vertices[3].U0 = 1.f;
    Vertices[0].V0 = Vertices[1].V0 = 0.f;
    Vertices[2].V0 = Vertices[3].V0 = 1.f;


    SetNoiseUV(Vertices[0], 0.f, 0.f, NoiseMatrix);
    SetNoiseUV(Vertices[1], 1.f, 0.f, NoiseMatrix);
    SetNoiseUV(Vertices[2], 0.f, 1.f, NoiseMatrix);
    SetNoiseUV(Vertices[3], 1.f, 1.f, NoiseMatrix);

    INT i;
    Vertices[0].U2 = Vertices[0].U0;
    Vertices[0].V2 = Vertices[0].V0;
    Vertices[1].U2 = Vertices[1].U0;
    Vertices[1].V2 = Vertices[1].V0;
    Vertices[2].U2 = Vertices[2].U0;
    Vertices[2].V2 = Vertices[2].V0;
    Vertices[3].U2 = Vertices[3].U0;
    Vertices[3].V2 = Vertices[3].V0;

    RenDev->DeferredState.SetStream(0, 0, 0);
    RenDev->DeferredState.VertexShader = D3DFVF_XYZRHW | D3DFVF_TEX3;
    RenDev->DeferredState.Commit();
    for (i = 0; i < 4; i++) {
        RenDev->Direct3DDevice8->SetTextureStageState(i, D3DTSS_MAGFILTER, D3DTEXF_LINEAR);
        RenDev->Direct3DDevice8->SetTextureStageState(i, D3DTSS_MINFILTER, D3DTEXF_LINEAR);
    }
    RenDev->Direct3DDevice8->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, Vertices,
        sizeof(FScreenVertex));
    if (RenDev->LevelOfAnisotropy > 1) {
        for (i = 0; i < 4; i++) {
            RenDev->Direct3DDevice8->SetTextureStageState(i, D3DTSS_MAGFILTER,
                D3DTEXF_ANISOTROPIC);
            RenDev->Direct3DDevice8->SetTextureStageState(i, D3DTSS_MINFILTER,
                D3DTEXF_ANISOTROPIC);
        }
    }
    CurrentState->NumVertexStreams = 1;

    PopState();
}

// Scaffolding for the link, not part of the unit.
void Escape(const void *Pointer);
void Driver_DrawTextureOverlay(FD3DRenderInterface *RI, INT SizeX, INT SizeY,
    UBitmapMaterial *Texture)
{
    Escape(&GMalloc);
    RI->FD3DRenderInterface::DrawTextureOverlay(SizeX, SizeY, Texture);
}
