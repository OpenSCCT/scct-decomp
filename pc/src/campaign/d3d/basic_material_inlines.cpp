// basic_material_inlines.cpp -- short helpers of the basic material that retail keeps as functions of their own
#include "../materials/shader_materials.h"
#include "../math/core_math.h"
#include "../render/surface_constants.h"
#include "d3d_render_device.h"
#include "d3d_render_interface.h"

// VIEW: part of FSurfaceConstants, to be joined with render/surface_constants.h
struct FSurfaceConstantsView : public FSurfaceConstants {
    UBOOL HasBoth35() const;                // 0x3a4230
    UBOOL HasBoth36() const;                // 0x3a4250
};

// VIEW: part of FPlane, to be joined with math/core_math.h
struct FPlaneView : public FPlane {
    UBOOL IsZero() const;                   // 0x3a4670
};

// VIEW: part of UD3DRenderDevice, to be joined with d3d_render_device.h
class UD3DTextureMover : public UD3DRenderDevice {
public:
    void ResetTextureTransform(INT Index, UBOOL Reset);             // 0x3a4a50
};

// VIEW: part of FRenderInterface, to be joined with render/render_interface.h
class FRenderRain : public FRenderInterface {
public:
    UBOOL GetRainFades(FLOAT &Fade, FLOAT &Fade2) const;            // 0x3a5270
};

// VIEW: part of D3DXMATRIX, to be joined with lib/d3dx/math_types.h
struct FShaderMatrix : public D3DXMATRIX {
    FLOAT Get(INT Row, INT Column) const;   // 0x3be8b0
};

// FSurfaceConstantsView::HasBoth35: whether unk_34 and unk_35 are both set. The name is invented, the meaning of the
// two is not known.
UBOOL FSurfaceConstantsView::HasBoth35() const
{
    return unk_34 && unk_35;
}

// FSurfaceConstantsView::HasBoth36: the same for unk_34 and unk_36. The name is invented.
UBOOL FSurfaceConstantsView::HasBoth36() const
{
    return unk_34 && unk_36;
}

// FD3DRenderInterface::SetMaterial: the variant of the basic material for the level. It hands the pass on to
// VirtualSlot50. The order of the overloads in the table of virtual functions tells the three variants apart.
void FD3DRenderInterface::SetMaterial(USCX_BSP_basic_material *Material, FMaterialPass *Pass)
{
    VirtualSlot50((INT)Pass, 0);
}

// FD3DRenderInterface::SetMaterial: the variant for characters, the same.
void FD3DRenderInterface::SetMaterial(USCX_CHR_basic_material *Material, FMaterialPass *Pass)
{
    VirtualSlot50((INT)Pass, 0);
}

// FD3DRenderInterface::SetMaterial: the variant for meshes, the same.
void FD3DRenderInterface::SetMaterial(USCX_STM_basic_material *Material, FMaterialPass *Pass)
{
    VirtualSlot50((INT)Pass, 0);
}

// FPlaneView::IsZero: whether all four parts are zero. The name follows FVector::IsZero.
UBOOL FPlaneView::IsZero() const
{
    return X == 0.f && Y == 0.f && Z == 0.f && W == 0.f;
}

// Exchange: swaps two numbers. The name follows the other exchanges of the engine.
void Exchange(FLOAT &First, FLOAT &Second)
{
    FLOAT Old = First;
    First = Second;
    Second = Old;
}

// UD3DTextureMover::ResetTextureTransform: puts the coordinates of a texture back where they were, if asked. The name
// is invented.
void UD3DTextureMover::ResetTextureTransform(INT Index, UBOOL Reset)
{
    if (Reset)
        SetTextureTransform(Index, GIdentityTransform);
}

// GetPunchThroughLevel: the alpha below which a basic material has holes, between its dry, wet and rain state. The
// name is invented.
INT GetPunchThroughLevel(const USCX_basic_material *Material, const FRenderInterface *RI)
{
    FLOAT Alpha = RI->unk_160.Alpha;
    BYTE Levels[3];
    Levels[0] = Material->PunchThroughLevel;
    Levels[1] = Material->StateWet.PunchThroughLevel;
    Levels[2] = Material->StateRain.PunchThroughLevel;
    return (INT)(Levels[RI->unk_160.First] * (1.f - Alpha) + Levels[RI->unk_160.Second] * Alpha);
}

// FRenderRain::GetRainFades: both distances at which the rain fades. The name is invented.
UBOOL FRenderRain::GetRainFades(FLOAT &Fade, FLOAT &Fade2) const
{
    Fade = GetRainFade();
    Fade2 = GetRainFade2();
    return Fade2 >= 0.f;
}

// FShaderMatrix::Get: one number of the matrix. The name is invented.
FLOAT FShaderMatrix::Get(INT Row, INT Column) const
{
    return m[Row][Column];
}
