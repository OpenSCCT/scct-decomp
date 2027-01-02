// depth_of_field.cpp -- makes the far parts of a finished frame soft, with shaders of model 2
#include "../actor/controllers.h"
#include "d3d_globals.h"
#include "depth_of_field.h"
#include "tone_mapping.h"

// FD3DDepthOfField::ShrinkScene: draws a part of the scene into a smaller target, from four points
// for each pixel. The start in Y has no effect. The name is invented.
void FD3DDepthOfField::ShrinkScene(UINT X, UINT Y, UINT Width, UINT Height, UINT TargetWidth,
                                   UINT TargetHeight, IDirect3DTexture9 *Source,
                                   IDirect3DSurface9 *Target)
{
    RenDev->SetQuadStreams();
    RenDev->SetVertexShader(47, 5);
    RenDev->SetPixelShaderFamily(2);
    RenDev->SetRenderState(D3DSI_CullMode, D3DCULL_NONE);
    RenDev->SetRenderState(D3DSI_ZEnable, 0);
    RenDev->SetRenderState(D3DSI_StencilEnable, 0);
    SetTargets(Target, 0);
    SetViewport(0, 0, TargetWidth, TargetHeight);
    RenDev->SetTexture(0, Source);
    RenDev->SetSamplerState(0, D3DSI_AddressU, D3DTADDRESS_CLAMP);
    RenDev->SetSamplerState(0, D3DSI_AddressV, D3DTADDRESS_CLAMP);

    FLOAT ScaleX = Width / (FLOAT)RenDev->TargetWidth;
    FLOAT ScaleY = -(Height / (FLOAT)RenDev->TargetHeight);
    FLOAT Left = (X / (FLOAT)RenDev->TargetWidth) + (0.5f * (1.f / (FLOAT)RenDev->TargetWidth));
    FLOAT Top = (Height / (FLOAT)RenDev->TargetHeight) +
                (0.5f * (1.f / (FLOAT)RenDev->TargetHeight));
    FLOAT X0 = (-1.f * (1.f / (FLOAT)RenDev->TargetWidth));
    FLOAT X1 = (1.f * (1.f / (FLOAT)RenDev->TargetWidth));
    FLOAT Y0 = (-1.f * (1.f / (FLOAT)RenDev->TargetHeight));
    FLOAT Y1 = (1.f * (1.f / (FLOAT)RenDev->TargetHeight));
    FLOAT Offsets[4][4] = {
        { ScaleX, ScaleY, X0 + Left, Y0 + Top },
        { ScaleX, ScaleY, X1 + Left, Y0 + Top },
        { ScaleX, ScaleY, X0 + Left, Y1 + Top },
        { ScaleX, ScaleY, X1 + Left, Y1 + Top }
    };
    RenDev->SetVertexShaderConstants(20, Offsets[0], 4);
    SetPixelConstant(0, 0.25f, 0.25f, 0.f, 0.25f);
    SetPixelConstant(1, 1.f, 1.f / 256.f, 0.f, 0.f);
    RenDev->DrawIndexedPrimitive(D3DPT_TRIANGLELIST, 0, 4, 0, 2);

    RenDev->SetTexture(0, 0);
    RenDev->SetRenderState(D3DSI_ZEnable, 1);
    RenDev->SetRenderState(D3DSI_StencilEnable, 1);
    RenDev->SetSamplerState(0, D3DSI_AddressU, D3DTADDRESS_WRAP);
    RenDev->SetSamplerState(0, D3DSI_AddressV, D3DTADDRESS_WRAP);
}

// FD3DDepthOfField::DrawMask: finds the parts of the small scene that must be soft and spreads them
// a little. The result is the second of the second set of blur textures. The name is invented.
void FD3DDepthOfField::DrawMask(UINT Size, IDirect3DTexture9 *Source)
{
    RenDev->SetQuadStreams();
    RenDev->SetVertexShader(47, 5);
    RenDev->SetRenderState(D3DSI_CullMode, D3DCULL_NONE);
    RenDev->SetRenderState(D3DSI_ZEnable, 0);
    RenDev->SetRenderState(D3DSI_StencilEnable, 0);
    RenDev->SetSamplerState(0, D3DSI_AddressU, D3DTADDRESS_CLAMP);
    RenDev->SetSamplerState(0, D3DSI_AddressV, D3DTADDRESS_CLAMP);
    SetPixelConstant(1, 0.2f / 255.f, 254.8f / 255.f, 0.f, 0.f);
    SetViewport(0, 0, 128, 128);
    RenDev->SetPlainPixelShader(1);
    SetTargets(RenDev->BlurSurfaces[1], 0);
    RenDev->SetTexture(0, Source);
    RenDev->SetTexture(1, Source);
    RenDev->SetTexture(2, Source);
    RenDev->SetTexture(3, Source);
    {
        FLOAT Offsets[4][4] = {
            { 1.f, -1.f, (1.f / Size) * -1.f, 1.f - 1.f / Size },
            { 1.f, -1.f, 1.f / Size, 1.f - 1.f / Size },
            { 1.f, -1.f, (1.f / Size) * -1.f, 1.f + 1.f / Size },
            { 1.f, -1.f, 1.f / Size, 1.f + 1.f / Size }
        };
        RenDev->SetVertexShaderConstants(20, Offsets[0], 4);
    }
    RenDev->DrawIndexedPrimitive(D3DPT_TRIANGLELIST, 0, 4, 0, 2);
    RenDev->SetTexture(1, 0);
    RenDev->SetTexture(2, 0);
    RenDev->SetTexture(3, 0);

    RenDev->SetPixelShaderFamily(1);
    SetTargets(RenDev->BlurSurfaces2[1], 0);
    RenDev->SetTexture(0, RenDev->BlurTextures[1]);
    {
        FLOAT Offsets[4][4] = {
            { 1.f, -1.f, 0.f, 1.f },
            { 1.f, -1.f, 1.f / 128.f, 1.f },
            { 1.f, -1.f, 0.f, 1.f + 1.f / 128.f },
            { 1.f, -1.f, 1.f / 128.f, 1.f + 1.f / 128.f }
        };
        RenDev->SetVertexShaderConstants(20, Offsets[0], 4);
    }
    RenDev->DrawIndexedPrimitive(D3DPT_TRIANGLELIST, 0, 4, 0, 2);
    RenDev->SetTexture(0, 0);
    RenDev->SetRenderState(D3DSI_ZEnable, 1);
    RenDev->SetRenderState(D3DSI_StencilEnable, 1);
    RenDev->SetSamplerState(0, D3DSI_AddressU, D3DTADDRESS_WRAP);
    RenDev->SetSamplerState(0, D3DSI_AddressV, D3DTADDRESS_WRAP);
}

// FD3DRenderInterface::Unk_3974b0: makes the far parts of the frame soft. It marks them in the
// stencil buffer with the help of a small mask. Then a shader mixes eight points around each pixel
// there and another one draws the rest.
void FD3DRenderInterface::Unk_3974b0()
{
    FD3DDepthOfField *This = (FD3DDepthOfField *)this;
    IDirect3DTexture9 *Scene = RenDev->SceneCopy;
    IDirect3DTexture9 *SmallScene = RenDev->unk_4c04;
    IDirect3DSurface9 *SmallSurface = RenDev->unk_4c08;
    UINT X = GUnk_11230370;
    UINT Y = GUnk_1123036c;
    UINT Width = Viewport->SizeX;
    UINT Height = Viewport->SizeY;
    VirtualSlot75(Width, Height);
    This->ShrinkScene(X, Y, Width, Height, 256, 256, Scene, SmallSurface);
    This->DrawMask(256, SmallScene);
    VirtualSlot79(Width, Height);

    // The mask goes to the stencil buffer.
    RenDev->SetRenderState(D3DSI_CullMode, D3DCULL_NONE);
    RenDev->SetRenderState(D3DSI_ZEnable, 0);
    RenDev->SetQuadStreams();
    RenDev->SetVertexShader(47, 5);
    This->SetVertexConstant(20, Width / (FLOAT)RenDev->TargetWidth,
                            -(Height / (FLOAT)RenDev->TargetHeight),
                            X / (FLOAT)RenDev->TargetWidth + 0.5f / (FLOAT)RenDev->TargetWidth,
                            Height / (FLOAT)RenDev->TargetHeight +
                                0.5f / (FLOAT)RenDev->TargetHeight);
    D3DXVECTOR4 Small;
    RenDev->SetVertexShaderConstants(21, &GetQuadTransform(&Small, 256, 256, 0, 0)->x, 1);
    This->SetPixelConstant(0, 1.f, 1.f, 1.f, 1.f);
    RenDev->SetPlainPixelShader(46);
    RenDev->SetRenderState(D3DSI_StencilEnable, 1);
    RenDev->SetRenderState(D3DSI_StencilFunc, D3DCMP_ALWAYS);
    RenDev->SetRenderState(D3DSI_StencilFail, D3DSTENCILOP_REPLACE);
    RenDev->SetRenderState(D3DSI_StencilZFail, D3DSTENCILOP_REPLACE);
    RenDev->SetRenderState(D3DSI_StencilPass, D3DSTENCILOP_REPLACE);
    RenDev->SetRenderState(D3DSI_StencilMask, 0xff);
    RenDev->SetRenderState(D3DSI_StencilRef, 0);
    RenDev->SetRenderState(D3DSI_StencilWriteMask, ~0x10);
    This->DrawQuad();
    RenDev->SetRenderState(D3DSI_StencilRef, 0x10);
    RenDev->SetRenderState(D3DSI_StencilWriteMask, 0x10);
    RenDev->SetRenderState(D3DSI_AlphaTestEnable, 1);
    RenDev->SetRenderState(D3DSI_AlphaFunc, D3DCMP_GREATER);
    RenDev->SetRenderState(D3DSI_AlphaRef, 0x80);
    RenDev->SetRenderState(D3DSI_ColorWriteEnable, 0);
    RenDev->SetTexture(0, RenDev->BlurTextures2[1]);
    This->DrawQuad();
    RenDev->SetTexture(0, 0);
    RenDev->SetRenderState(D3DSI_AlphaTestEnable, 0);
    RenDev->SetRenderState(D3DSI_ColorWriteEnable, 0xf);
    RenDev->SetRenderState(D3DSI_StencilEnable, 0);

    // The points around a pixel, on a disk, and how much each of them counts
    ALevelInfo *Level = Viewport->Actor->Level;
    FLOAT Radius = Level->SM3S_DiskRadius * (1.f / 256.f);
    FLOAT DiskDepthScale = Level->SM3S_DiskDepthScale;
    FLOAT DiskDepthBias = Level->SM3S_DiskDepthBias;
    FLOAT Points[4][4];
    SetPoints(Points[0], Radius, 0.f, 0.f, 0.527837f, -0.085868f);
    SetPoints(Points[1], Radius, -0.040088f, 0.536087f, -0.670445f, -0.179949f);
    SetPoints(Points[2], Radius, -0.419418f, -0.616039f, 0.440453f, -0.639399f);
    SetPoints(Points[3], Radius, -0.757088f, 0.349334f, 0.574619f, 0.685879f);
    FLOAT Weights[2][4] = {
        { GetPointWeight(0.f, 0.f), GetPointWeight(0.527837f, -0.085868f),
          GetPointWeight(-0.040088f, 0.536087f), GetPointWeight(-0.670445f, -0.179949f) },
        { GetPointWeight(-0.419418f, -0.616039f), GetPointWeight(0.440453f, -0.639399f),
          GetPointWeight(-0.757088f, 0.349334f), GetPointWeight(0.574619f, 0.685879f) }
    };
    RenDev->SetPixelShaderConstants(0, Points[0], 4);
    RenDev->SetPixelShaderConstants(4, Weights[0], 2);
    This->SetPixelConstant(6, 0.001f, 0.f, 0.f, 0.f);
    This->SetPixelConstant(7, 1.f, 0.1f, 1.f / Level->SM3S_DepthRadius, 0.f);
    This->SetPixelConstant(8, DiskDepthScale, Level->SM3S_BlendDepthScale,
                           Level->SM3S_BlendDepthBias, DiskDepthBias);
    This->SetPixelConstant(9, 1.f, 1.f / 256.f, 0.f, 0.f);
    RenDev->SetTexture(0, Scene);
    RenDev->SetTexture(1, SmallScene);
    RenDev->SetSamplerState(0, D3DSI_MinFilter, D3DTEXF_POINT);
    RenDev->SetSamplerState(0, D3DSI_MagFilter, D3DTEXF_POINT);
    RenDev->SetSamplerState(0, D3DSI_AddressU, D3DTADDRESS_CLAMP);
    RenDev->SetSamplerState(0, D3DSI_AddressV, D3DTADDRESS_CLAMP);
    RenDev->SetSamplerState(1, D3DSI_AddressU, D3DTADDRESS_CLAMP);
    RenDev->SetSamplerState(1, D3DSI_AddressV, D3DTADDRESS_CLAMP);

    // First where the mask is, then the rest
    RenDev->SetRenderState(D3DSI_StencilEnable, 1);
    RenDev->SetRenderState(D3DSI_StencilFail, D3DSTENCILOP_KEEP);
    RenDev->SetRenderState(D3DSI_StencilZFail, D3DSTENCILOP_KEEP);
    RenDev->SetRenderState(D3DSI_StencilPass, D3DSTENCILOP_KEEP);
    RenDev->SetRenderState(D3DSI_StencilMask, 0x10);
    RenDev->SetRenderState(D3DSI_StencilRef, 0x10);
    RenDev->SetRenderState(D3DSI_StencilRef, 0x10);
    RenDev->SetRenderState(D3DSI_StencilFunc, D3DCMP_EQUAL);
    RenDev->SetPixelShaderFamily(34);
    This->DrawQuad();
    RenDev->SetRenderState(D3DSI_StencilFunc, D3DCMP_NOTEQUAL);
    RenDev->SetPixelShaderFamily(35);
    This->DrawQuad();

    RenDev->SetRenderState(D3DSI_ZEnable, 1);
    RenDev->SetRenderState(D3DSI_StencilEnable, 1);
    RenDev->SetRenderState(D3DSI_StencilFunc, D3DCMP_ALWAYS);
    RenDev->SetRenderState(D3DSI_StencilFail, D3DSTENCILOP_KEEP);
    RenDev->SetRenderState(D3DSI_StencilZFail, D3DSTENCILOP_KEEP);
    RenDev->SetRenderState(D3DSI_StencilPass, D3DSTENCILOP_KEEP);
    RenDev->SetRenderState(D3DSI_StencilMask, 0xffffffff);
    RenDev->SetRenderState(D3DSI_StencilRef, 0);
    RenDev->SetRenderState(D3DSI_ColorWriteEnable, 0xf);
    RenDev->SetSamplerState(0, D3DSI_MinFilter, D3DTEXF_LINEAR);
    RenDev->SetSamplerState(0, D3DSI_MagFilter, D3DTEXF_LINEAR);
    RenDev->SetSamplerState(0, D3DSI_AddressU, D3DTADDRESS_WRAP);
    RenDev->SetSamplerState(0, D3DSI_AddressV, D3DTADDRESS_WRAP);
    RenDev->SetSamplerState(1, D3DSI_AddressU, D3DTADDRESS_WRAP);
    RenDev->SetSamplerState(1, D3DSI_AddressV, D3DTADDRESS_WRAP);
}
