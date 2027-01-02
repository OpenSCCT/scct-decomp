// interface_helpers.cpp -- small functions of the Direct3D render interface and the vectors that it hands to shaders
#include "../core/app_memory.h"
#include "../lib/d3dx/matrix_identity.h"
#include "../math/crt_sqrt.h"
#include "d3d_globals.h"
#include "d3d_resources.h"
#include "tone_mapping.h"

extern "C" int __cdecl memcmp(const void *First, const void *Second, unsigned int Count);
#pragma intrinsic(memcmp)

// VIEW: part of FD3DRenderInterface, to be joined with d3d/d3d_render_interface.h. The names are invented.
class FD3DInterfaceHelpers : public FD3DRenderInterface {
public:
    void *GetElement(INT Index);
    UBOOL GetRainFades(FLOAT &First, FLOAT &Second);
};

// VIEW: part of FMatrix, to be joined with math/core_math.h. The names are invented.
struct FMatrixOperators : public FMatrix {
    UBOOL operator!=(const FMatrixOperators &Other) const;
    FLOAT operator()(INT Row, INT Column) const;
};

// VIEW: part of FPlane, to be joined with math/core_math.h. The names are invented.
struct FPlaneOperators : public FPlane {
    UBOOL IsZero() const;
};

// VIEW: part of UD3DRenderDevice, to be joined with d3d/d3d_render_device.h. The names are invented.
class UD3DRenderDeviceTransforms : public UD3DRenderDevice {
public:
    void ResetTextureTransform(INT Index, UBOOL IsUsed);
};

// FMatrix::operator!=: whether any bit of two matrices differs.
UBOOL FMatrixOperators::operator!=(const FMatrixOperators &Other) const
{
    return 0 != memcmp(this, &Other, sizeof(FMatrix));
}

// FMatrix::operator(): one number of a matrix.
FLOAT FMatrixOperators::operator()(INT Row, INT Column) const
{
    return M[Row][Column];
}

// FPlane::IsZero: whether all four numbers are zero. The name is invented.
UBOOL FPlaneOperators::IsZero() const
{
    return X == 0.f && Y == 0.f && Z == 0.f && W == 0.f;
}

// Exchange: swaps two numbers, the instance for FLOAT.
template void Exchange<FLOAT>(FLOAT &A, FLOAT &B);

// SetIdentity: the unit matrix, and gives it back. The name is invented.
D3DXMATRIX *SetIdentity(D3DXMATRIX *Matrix)
{
    MatrixIdentity(Matrix);
    return Matrix;
}

// UD3DRenderDevice::ResetTextureTransform: gives one texture the unit matrix. The name is invented.
void UD3DRenderDeviceTransforms::ResetTextureTransform(INT Index, UBOOL IsUsed)
{
    if (IsUsed) {
        SetVertexShaderConstants(Index * 2 + 12, GIdentityTransform.M[0], 2);
        TextureTransforms[Index] = GIdentityTransform.M[0];
    }
}

// FD3DRenderInterface::SetMaterial: a basic material on level geometry has no passes of its own.
void FD3DRenderInterface::SetMaterial(USCX_BSP_basic_material *, FMaterialPass *Pass)
{
    VirtualSlot50((INT)Pass, 0);
}

// FD3DRenderInterface::SetMaterial: a basic material on a character has no passes of its own.
void FD3DRenderInterface::SetMaterial(USCX_CHR_basic_material *, FMaterialPass *Pass)
{
    VirtualSlot50((INT)Pass, 0);
}

// FD3DRenderInterface::SetMaterial: a basic material on a static mesh has no passes of its own.
void FD3DRenderInterface::SetMaterial(USCX_STM_basic_material *, FMaterialPass *Pass)
{
    VirtualSlot50((INT)Pass, 0);
}

// FD3DRenderState::FD3DRenderState: no viewport, no fog and unit matrices.
FD3DRenderState::FD3DRenderState()
{
    ViewportX = 0;
    ViewportY = 0;
    ViewportWidth = 0;
    ViewportHeight = 0;
    FogEnabled = 0;
    FogStart = 0.f;
    FogEnd = 0.f;
    unk_16c = 255;
    FogColor = FColor(0, 0, 0, 0);
    unk_174 = 255;
    MatrixIdentity((D3DXMATRIX *)&Transforms[0]);
    MatrixIdentity((D3DXMATRIX *)&Transforms[1]);
    MatrixIdentity((D3DXMATRIX *)&Transforms[2]);
    MatrixIdentity((D3DXMATRIX *)&Transforms[3]);
    MatrixIdentity((D3DXMATRIX *)&Transforms[4]);
    unk_158 = 0.f;
    unk_15c = 1.f;
}

// The class of 0x10ca4230 is not known: a switch and two that count only with it. All names are invented.
struct FLinkedSwitches {
    BYTE unk_0[0x34];
    bool IsOn;                  // 0x34
    bool UsesFirst;             // 0x35
    bool UsesSecond;            // 0x36

    UBOOL HasFirst() const;
    UBOOL HasSecond() const;
};

// FLinkedSwitches::HasFirst: whether the first of the two counts.
UBOOL FLinkedSwitches::HasFirst() const
{
    return IsOn && UsesFirst;
}

// FLinkedSwitches::HasSecond: whether the second of the two counts.
UBOOL FLinkedSwitches::HasSecond() const
{
    return IsOn && UsesSecond;
}

// VIEW: what GetBlendedValue reads of its material. The names are invented.
struct FBlendSource {
    BYTE unk_0[0x86];
    BYTE First;                 // 0x86
    BYTE unk_87[0xb7 - 0x87];
    BYTE Second;                // 0xb7
    BYTE unk_b8[0xcf - 0xb8];
    BYTE Third;                 // 0xcf
};

// GetBlendedValue: one of three values of a material that changes into another one. The name is invented.
INT GetBlendedValue(const FBlendSource *Source, const FRenderInterface *RI)
{
    FLOAT Alpha = RI->unk_160.Alpha;
    BYTE Values[3];
    Values[0] = Source->First;
    Values[1] = Source->Second;
    Values[2] = Source->Third;
    return (INT)(Values[RI->unk_160.First] * (1.f - Alpha) + Values[RI->unk_160.Second] * Alpha);
}

// SetPassMaterial: hands a particle material and its pass to the render interface. The name is invented.
void SetPassMaterial(USCX_particle_material *Material, FMaterialPass *Pass, FD3DRenderInterface *RI)
{
    RI->SetMaterial(Material, Pass);
}

// GetInverseScale: one over the largest scale that a matrix has along its three axes. The name is invented.
FLOAT GetInverseScale(const FMatrix &Matrix)
{
    FLOAT Sizes[3];
    Sizes[0] = ((const FVector *)Matrix.M[0])->SizeSquared();
    Sizes[1] = ((const FVector *)Matrix.M[1])->SizeSquared();
    Sizes[2] = ((const FVector *)Matrix.M[2])->SizeSquared();
    FLOAT Largest = Sizes[0] > Sizes[1] ? Sizes[0] : Sizes[1];
    if (Sizes[2] > Largest)
        Largest = Sizes[2];
    return 1.f / (FLOAT)sqrt(Largest);
}

// GetScaledColor: a color as four numbers, the alpha with a scale of its own. The name is invented.
D3DXVECTOR4 GetScaledColor(const FColor &Color, BYTE Alpha, FLOAT Scale, FLOAT AlphaScale)
{
    return GetScaled(D3DXVECTOR4(Color.R * Scale, Color.G * Scale, Color.B * Scale, Alpha * AlphaScale), 1.f / 255.f);
}

// GetColumnTransform: where the vertex shader finds one column of a texture for a quad over the whole target. The name
// is invented.
void GetColumnTransform(D3DXVECTOR4 *Out, UINT Width, UINT Height, UINT X)
{
    SetVector(*Out, 1.f, -1.f, (X + 0.5f) / Width, 1.f + 0.5f / Height);
}

// FD3DRenderInterface::GetElement: a record of twelve bytes in the array at 0x574. The name is invented.
void *FD3DInterfaceHelpers::GetElement(INT Index)
{
    struct FElement {
        INT unk_0, unk_4, unk_8;
    };
    return &(*(FElement **)((BYTE *)this + 0x574))[Index];
}

// FD3DRenderInterface::GetRainFades: how far the rain has come in, and whether the second number counts. The name is
// invented.
UBOOL FD3DInterfaceHelpers::GetRainFades(FLOAT &First, FLOAT &Second)
{
    First = GetRainFade();
    Second = GetRainFade2();
    return Second >= 0.f;
}
