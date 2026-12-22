// versus_d3d_motion_tracking.cpp -- the screen effect of the motion tracking vision
//
// The names of the member functions and of the inline helpers are invented. The script class
// LevelInfo names MTVSlope, MTVOffset and the two textures.
//
// The parentheses around the whole of a returned value and around Offset / Slope change the code:
// the compiler keeps them as operations of their own.

#include "versus_build.h"
#include "versus_d3d_motion_tracking.h"

#include <math.h>

#define PI (3.1415926535897932f)

#define D3DTS_WORLD 256
#define D3DFVF_TEX3 0x300
#define D3DTOP_DISABLE 1

extern "C" __declspec(dllimport) int __cdecl rand(void);
extern const FLOAT InvRandMax;          // 1 / 32768, kept in a variable

// The size of the smallest blur textures. Names invented.
extern INT GBlurWidth;                  // 0x10c78bc0
extern INT GBlurHeight;                 // 0x10c78ba8

extern FLOAT NEAR_CLIPPING_PLANE;
extern FLOAT FAR_CLIPPING_PLANE;        // 0x10c73b0c

struct D3DXVECTOR2 {
    FLOAT x, y;

    D3DXVECTOR2() {}
    D3DXVECTOR2(FLOAT InX, FLOAT InY) { x = InX; y = InY; }
};

struct D3DXVECTOR4 {
    FLOAT x, y, z, w;

    D3DXVECTOR4() {}
    D3DXVECTOR4(FLOAT InX, FLOAT InY, FLOAT InZ, FLOAT InW)
    {
        x = InX;
        y = InY;
        z = InZ;
        w = InW;
    }
    D3DXVECTOR4 operator*(FLOAT Scale) const
    {
        return D3DXVECTOR4(x * Scale, y * Scale, z * Scale, w * Scale);
    }
};

extern "C" D3DXVECTOR4 *__stdcall D3DXVec2Transform(D3DXVECTOR4 *Out, const D3DXVECTOR2 *V,
    const FMatrix *M);

inline FLOAT appFrand()
{
    return rand() * InvRandMax;
}

inline FLOAT appSqrt(FLOAT Value)
{
    return ((FLOAT)sqrt(Value));
}

inline FLOAT appAbs(FLOAT Value)
{
    return ((FLOAT)fabs(Value));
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
    *Sin = appSqrt(1.f - *Cos * *Cos) * Side;
}

// A corner of a screen-filling quad with three sets of texture coordinates.
struct FMotionVertex {
    FLOAT X, Y, Z, RHW;
    FLOAT U0, V0;
    FLOAT U1, V1;
    FLOAT U2, V2;
};

/*
================
FD3DRenderInterface::DrawMotionTracking

Draws the screen in the colours of the motion tracking vision with noise over it. The rectangles
that move are drawn again with a brighter shader.
================
*/
void FD3DRenderInterface::DrawMotionTracking(INT SizeX, INT SizeY)
{
    PushState();

    SizeX = (INT)(SizeX * Viewport->ScaleX);
    SizeY = (INT)(SizeY * Viewport->ScaleY);

    ReleasePasses();
    CurrentState->Passes[0] = MaterialStates.Get(&DefaultMaterialState);
    CurrentState->NumPasses = 1;
    CurrentState->Passes[0]->TwoSided = 1;
    SetMaterialState(CurrentState->Passes[0], CurrentState->CullMode);

    FScreenRect SmallRect(0, 0, GBlurWidth, GBlurHeight);
    Blur(RenDev->GlowTextures[1], RenDev->unk_30e24, RenDev->GlowTextures[2], 0, &SmallRect, 0);
    Blur(RenDev->GlowTextures[3], RenDev->GlowTextures[2], RenDev->GlowTextures[4], 0, 0, 0);

    FLOAT Slope = Viewport->Actor->Level->MTVSlope * (3.f / 255.f) + 1.f;
    FLOAT Offset = Viewport->Actor->Level->MTVOffset * (0.5f / 255.f);

    FLOAT Brightness = 0.6375f;
    FLOAT Contrast = 0.5764706f;        // 147 / 255

    // The frame has room for a seventh, which is neither set nor sent.
    D3DXVECTOR4 Constants[7];
    Constants[0].x = Constants[0].y = Constants[0].z = (Offset / Slope);
    Constants[0].w = Brightness;
    Constants[1] = D3DXVECTOR4(0.3f, 0.59f, 0.11f, 0.f) * (Slope * 0.25f);
    Constants[2].x = Constants[2].y = Constants[2].z = 0.25f * Brightness;
    Constants[2].w = 0.25f / Contrast;
    Constants[3].x = 180.f / 255.f;
    Constants[3].y = 10.f / 255.f;
    Constants[3].z = 10.f / 255.f;
    Constants[3].w = Contrast;
    Constants[4] = Constants[3] * Brightness;
    Constants[4].w = 0.5764706f - 0.5f;     // the contrast as well, but not through the variable
    Constants[5].x = 0.f;
    Constants[5].y = 20.f / 255.f;
    Constants[5].z = 40.f / 255.f;

    FD3DMaterialState *Pass = CurrentState->Passes[0];
    CurrentState->Passes[0]->TwoSided = 1;
    Pass->TwoSided = 1;
    Pass->ZTest = 0;
    Pass->ZWrite = 0;
    Pass->AlphaBlending = 0;
    Pass->AlphaTest = 0;
    Pass->Stages[0].AddressU = D3DTADDRESS_CLAMP;
    Pass->Stages[0].AddressV = D3DTADDRESS_CLAMP;
    Pass->Stages[1].AddressU = D3DTADDRESS_WRAP;
    Pass->Stages[1].AddressV = D3DTADDRESS_WRAP;
    Pass->Stages[2].AddressU = D3DTADDRESS_WRAP;
    Pass->Stages[2].AddressV = D3DTADDRESS_WRAP;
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
    Setup->EnableLighting(this, 0, 1, 0, 0, FSphere(FPlane(*GMath_Zero, 0.f)));
    Pass->StagesUsed = 3;

    CurrentState->CommittedPass = 0;
    SetMaterialState(Pass, CurrentState->CullMode);

    RenDev->Direct3DDevice8->SetRenderTarget(RenDev->unk_30e1c, RenDev->unk_30e20);
    RenDev->DeferredState.AlphaBlendEnable = 0;
    if (Viewport->Actor->unk_520 != 0.f) {
        RenDev->DeferredState.Textures[0] = RenDev->unk_30e24;
    } else {
        RenDev->DeferredState.Textures[0] = RenDev->GlowTextures[4];
    }

    UBitmapMaterial *Noise = Viewport->Actor->Level->pNoise0Gauss;
    RenDev->DeferredState.Textures[1] = CacheTexture(
        Noise->Get(Viewport->CurrentTime, Viewport)->GetRenderInterface())->Texture;
    RenDev->DeferredState.Textures[2] = CacheTexture(
        Viewport->Actor->Level->pSoundVisionBackground->Get(
            Viewport->CurrentTime, Viewport)->GetRenderInterface())->Texture;

    RenDev->DeferredState.PixelShader = RenDev->MotionScreenShader;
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

    FMotionVertex Vertices[4];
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

    {
        D3DXVECTOR2 Corner;
        D3DXVECTOR4 Rotated;
        Corner.x = 0.f;
        Corner.y = 0.f;
        D3DXVec2Transform(&Rotated, &Corner, &NoiseMatrix);
        Vertices[0].U1 = Rotated.x;
        Vertices[0].V1 = Rotated.y;
        Corner.x = 1.f;
        Corner.y = 0.f;
        D3DXVec2Transform(&Rotated, &Corner, &NoiseMatrix);
        Vertices[1].U1 = Rotated.x;
        Vertices[1].V1 = Rotated.y;
        Corner.x = 0.f;
        Corner.y = 1.f;
        D3DXVec2Transform(&Rotated, &Corner, &NoiseMatrix);
        Vertices[2].U1 = Rotated.x;
        Vertices[2].V1 = Rotated.y;
        Corner.x = 1.f;
        Corner.y = 1.f;
        D3DXVec2Transform(&Rotated, &Corner, &NoiseMatrix);
        Vertices[3].U1 = Rotated.x;
        Vertices[3].V1 = Rotated.y;
    }

    Vertices[0].U2 = Vertices[2].U2 = 0.f;
    Vertices[1].U2 = Vertices[3].U2 = 80.f;
    Vertices[0].V2 = Vertices[1].V2 = 0.f;
    Vertices[2].V2 = Vertices[3].V2 = 60.f;

    RenDev->DeferredState.SetStream(0, 0, 0);
    RenDev->DeferredState.VertexShader = D3DFVF_XYZRHW | D3DFVF_TEX3;
    RenDev->Direct3DDevice8->SetRenderTarget(RenDev->unk_30e1c, RenDev->unk_30e20);
    RenDev->DeferredState.Commit();
    RenDev->Direct3DDevice8->SetPixelShaderConstant(0, Constants, 6);
    for (INT i = 0; i < 4; i++) {
        RenDev->Direct3DDevice8->SetTextureStageState(i, D3DTSS_MAGFILTER, D3DTEXF_LINEAR);
        RenDev->Direct3DDevice8->SetTextureStageState(i, D3DTSS_MINFILTER, D3DTEXF_LINEAR);
    }
    RenDev->Direct3DDevice8->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, Vertices,
        sizeof(FMotionVertex));

    CurrentState->NumVertexStreams = 1;

    if (Viewport->Actor->unk_520 != 0.f) {
        RenDev->Direct3DDevice8->SetRenderTarget(RenDev->unk_30e1c, RenDev->unk_30e20);
        RenDev->DeferredState.ZFunc = 4;
        RenDev->DeferredState.ZWriteEnable = 0;
        RenDev->DeferredState.Textures[0] = RenDev->GlowTextures[4];
        RenDev->DeferredState.Commit();
        RenDev->Direct3DDevice8->SetPixelShaderConstant(0, Constants, 6);
        Vertices[0].Z = Vertices[1].Z = Vertices[2].Z = Vertices[3].Z =
            (1.f - NEAR_CLIPPING_PLANE / Viewport->Actor->unk_520) *
            (FAR_CLIPPING_PLANE / (FAR_CLIPPING_PLANE - NEAR_CLIPPING_PLANE));
        Vertices[0].RHW = Vertices[1].RHW = Vertices[2].RHW = Vertices[3].RHW = 1.f;
        RenDev->Direct3DDevice8->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, Vertices,
            sizeof(FMotionVertex));
    }

    if (Viewport->MotionRects.Num()) {
        RenDev->DeferredState.PixelShader = RenDev->MotionRectShader;
        RenDev->DeferredState.Textures[0] = RenDev->unk_30e24;
        RenDev->DeferredState.Commit();

        for (INT i = 0; i < Viewport->MotionRects.Num(); i++) {
            FLOAT U0 = Viewport->MotionRects(i).X * Viewport->ScaleX / SizeX;
            FLOAT U1 = Viewport->MotionRects(i).Y * Viewport->ScaleX / SizeX;
            FLOAT V0 = Viewport->MotionRects(i).Z * Viewport->ScaleY / SizeY;
            FLOAT V1 = Viewport->MotionRects(i).W * Viewport->ScaleY / SizeY;

            Vertices[0].X = Vertices[2].X = Viewport->MotionRects(i).X * Viewport->ScaleX;
            Vertices[1].X = Vertices[3].X = Viewport->MotionRects(i).Y * Viewport->ScaleX;
            Vertices[0].Y = Vertices[1].Y = Viewport->MotionRects(i).Z * Viewport->ScaleY;
            Vertices[2].Y = Vertices[3].Y = Viewport->MotionRects(i).W * Viewport->ScaleY;
            Vertices[0].U0 = Vertices[2].U0 = U0;
            Vertices[1].U0 = Vertices[3].U0 = U1;
            Vertices[0].V0 = Vertices[1].V0 = V0;
            Vertices[2].V0 = Vertices[3].V0 = V1;

            D3DXVECTOR4 Rotated0, Rotated1, Rotated2, Rotated3;
            D3DXVec2Transform(&Rotated0, &D3DXVECTOR2(U0, V0), &NoiseMatrix);
            Vertices[0].U1 = Rotated0.x;
            Vertices[0].V1 = Rotated0.y;
            D3DXVec2Transform(&Rotated1, &D3DXVECTOR2(U1, V0), &NoiseMatrix);
            Vertices[1].U1 = Rotated1.x;
            Vertices[1].V1 = Rotated1.y;
            D3DXVec2Transform(&Rotated2, &D3DXVECTOR2(U0, V1), &NoiseMatrix);
            Vertices[2].U1 = Rotated2.x;
            Vertices[2].V1 = Rotated2.y;
            D3DXVec2Transform(&Rotated3, &D3DXVECTOR2(U1, V1), &NoiseMatrix);
            Vertices[3].U1 = Rotated3.x;
            Vertices[3].V1 = Rotated3.y;

            Vertices[0].U2 = Vertices[2].U2 = U0 * 80.f;
            Vertices[1].U2 = Vertices[3].U2 = U1 * 80.f;
            Vertices[0].V2 = Vertices[1].V2 = V0 * 60.f;
            Vertices[2].V2 = Vertices[3].V2 = V1 * 60.f;

            RenDev->Direct3DDevice8->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, Vertices,
                sizeof(FMotionVertex));
        }
        Viewport->MotionRects.Empty(4);
    }

    if (RenDev->LevelOfAnisotropy > 1) {
        for (INT i = 0; i < 4; i++) {
            RenDev->Direct3DDevice8->SetTextureStageState(i, D3DTSS_MAGFILTER,
                D3DTEXF_ANISOTROPIC);
            RenDev->Direct3DDevice8->SetTextureStageState(i, D3DTSS_MINFILTER,
                D3DTEXF_ANISOTROPIC);
        }
    }

    PopState();
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_DrawMotionTracking(FD3DRenderInterface *RI, INT SizeX, INT SizeY)
{
    Escape(&GMath_Zero);
    Escape(&GMalloc);
    RI->FD3DRenderInterface::DrawMotionTracking(SizeX, SizeY);
}
