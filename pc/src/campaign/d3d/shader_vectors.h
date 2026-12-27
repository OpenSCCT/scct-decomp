// shader_vectors.h -- vectors of four numbers for the shader constants
#ifndef CAMPAIGN_D3D_SHADER_VECTORS_H
#define CAMPAIGN_D3D_SHADER_VECTORS_H

#include "d3d_render_device.h"
#include "../lib/d3dx/math_functions.h"

// Sets a color and leaves the fourth number alone. The name is invented.
static inline void SetColor(D3DXVECTOR4 &Color, FLOAT Red, FLOAT Green, FLOAT Blue)
{
    FLOAT *Out = &Color.x;
    *Out++ = Red;
    *Out++ = Green;
    *Out++ = Blue;
}

// The same with the fourth number.
static inline void SetColor(D3DXVECTOR4 &Color, FLOAT Red, FLOAT Green, FLOAT Blue, FLOAT Rate)
{
    FLOAT *Out = &Color.x;
    *Out++ = Red;
    *Out++ = Green;
    *Out++ = Blue;
    *Out++ = Rate;
}

// Sets four numbers. The name is invented.
static inline void SetVector(D3DXVECTOR4 &Vector, FLOAT X, FLOAT Y, FLOAT Z, FLOAT W)
{
    Vector.x = X;
    Vector.y = Y;
    Vector.z = Z;
    Vector.w = W;
}

// Multiplies four numbers. The name is invented.
static __forceinline void ScaleVector(D3DXVECTOR4 &Vector, FLOAT Scale)
{
    Vector.x *= Scale;
    Vector.y *= Scale;
    Vector.z *= Scale;
    Vector.w *= Scale;
}

// The shader constants from one register on, addressed by the number of the register. The name is invented.
template <INT First, INT Count> struct TShaderConstants {
    FLOAT Values[Count][4];

    TShaderConstants() {}
    INT GetCount() { return Count; }
    D3DXVECTOR4 &operator[](INT Register) { return *(D3DXVECTOR4 *)Values[Register - First]; }
};

// Hands one constant of four numbers to the shaders. The names are invented.
static __forceinline void SetVertexVector(UD3DRenderDevice *RenDev, UINT Register, const D3DXVECTOR4 &Vector)
{
    RenDev->SetVertexShaderConstants(Register, &Vector.x, 1);
}
static __forceinline void SetPixelVector(UD3DRenderDevice *RenDev, UINT Register, const D3DXVECTOR4 &Vector)
{
    RenDev->SetPixelShaderConstants(Register, &Vector.x, 1);
}
static __forceinline void SetPixelColor(UD3DRenderDevice *RenDev, UINT Register, const FPlane &Color)
{
    RenDev->SetPixelShaderConstants(Register, &Color.X, 1);
}

#endif
