// depth_of_field.h -- what the two ways to make the far parts of a frame soft have in common
#ifndef CAMPAIGN_D3D_DEPTH_OF_FIELD_H
#define CAMPAIGN_D3D_DEPTH_OF_FIELD_H

#include "../actor/level_infos.h"
#include "d3d_render_device.h"
#include "../lib/d3dx/math_types.h"

// VIEW: part of FD3DRenderInterface, to be joined with d3d_render_interface.h. The names are
// invented.
class FD3DDepthOfField : public FD3DRenderInterface {
public:
    void ShrinkScene(UINT X, UINT Y, UINT Width, UINT Height, UINT TargetWidth, UINT TargetHeight,
                     IDirect3DTexture9 *Source, IDirect3DSurface9 *Target);         // 0x3957a0
    void DrawMask(UINT Size, IDirect3DTexture9 *Source);                            // 0x395c70
    void ShrinkScene3(UINT X, UINT Y, UINT Width, UINT Height, UINT TargetWidth,
                      UINT TargetHeight, IDirect3DTexture9 *Source,
                      IDirect3DSurface9 *Target);                                   // 0x3962d0
    void DrawMask3(UINT Size, IDirect3DTexture9 *Source);                           // 0x3967c0

    // Hands one constant to the shaders.
    __forceinline void SetVertexConstant(UINT Register, FLOAT X, FLOAT Y, FLOAT Z, FLOAT W)
    {
        D3DXVECTOR4 Value(X, Y, Z, W);
        RenDev->SetVertexShaderConstants(Register, &Value.x, 1);
    }
    __forceinline void SetPixelConstant(UINT Register, FLOAT X, FLOAT Y, FLOAT Z, FLOAT W)
    {
        D3DXVECTOR4 Value(X, Y, Z, W);
        RenDev->SetPixelShaderConstants(Register, &Value.x, 1);
    }

    // Draws a quad over the whole target with the states and shaders that are set.
    __forceinline void DrawQuad()
    {
        UD3DRenderDevice *Render = RenDev;
        Render->CommitStates();
        if (Render->PixelShaders && Render->PixelShaderChanged) {
            IDirect3DDevice9 *Device = Render->Device;
            Device->SetPixelShader(Render->PixelShaders->GetShader(
                Render->Device, PackOptions(Render->PixelShaderOptions, 16)));
            Render->PixelShaderChanged = 0;
        }
        Render->Device->DrawPrimitive(D3DPT_TRIANGLESTRIP, 0, 2);
    }
};

// Puts two points of a disk into one constant. The shader wants the second one in reverse order.
// The name is invented.
static __forceinline void SetPoints(FLOAT *Out, FLOAT Radius, FLOAT X0, FLOAT Y0, FLOAT X1,
                                    FLOAT Y1)
{
    Out[0] = X0 * Radius;
    Out[1] = Y0 * Radius;
    Out[3] = X1 * Radius;
    Out[2] = Y1 * Radius;
}

// How much a point of the disk counts: less the farther out it is. The name is invented.
static __forceinline FLOAT GetPointWeight(FLOAT X, FLOAT Y)
{
    return 1.f - X * X - Y * Y;
}

// Puts one point of a disk into the constants for the shader, with how much it counts: less the
// farther out it is. The name is invented.
static __forceinline void SetPoint(FLOAT *Points, FLOAT *Weights, INT Index, FLOAT Radius, FLOAT X,
                                   FLOAT Y)
{
    Weights[Index] = GetPointWeight(X, Y);
    Points[Index * 2] = X * Radius;
    Points[Index * 2 + 1] = Y * Radius;
}

#endif // CAMPAIGN_D3D_DEPTH_OF_FIELD_H
