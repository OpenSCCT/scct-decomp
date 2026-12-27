// d3d_glass_material.cpp -- how the Direct3D interface prepares and draws the glass material
#include "../materials/shader_materials.h"
#include "d3d_material_passes.h"
#include "d3d_render_device.h"
#include "shader_vectors.h"

// Draws a glass material with shaders of model 1, 2 or 3. The names are invented.
void DrawGlassMaterial1(FD3DRenderInterface *RI, USCX_glass_material *Material, FMaterialPass *Pass);  // 0x3b15b0
void DrawGlassMaterial2(FD3DRenderInterface *RI, USCX_glass_material *Material, FMaterialPass *Pass,
                        bool HasModel2b);                                                              // 0x3b21e0
void DrawGlassMaterial3(FD3DRenderInterface *RI, USCX_glass_material *Material, FMaterialPass *Pass);  // 0x3b3080

// BlendStates: a state between two others, for glass that is getting wet or dry. The name is invented.
void BlendStates(FSCX_glass_material_state &Out, const FSCX_glass_material_state *First,
                 const FSCX_glass_material_state *Second, FLOAT Alpha)
{
    Out.Alpha = (BYTE)(First->Alpha * (1.f - Alpha) + Second->Alpha * Alpha);
    Out.SpecularExponentMapFactor = (BYTE)(First->SpecularExponentMapFactor * (1.f - Alpha) + Second->SpecularExponentMapFactor * Alpha);
    Out.SpecularExponentLevel = (BYTE)(First->SpecularExponentLevel * (1.f - Alpha) + Second->SpecularExponentLevel * Alpha);
    Out.SpecularMaskMapFactor = (BYTE)(First->SpecularMaskMapFactor * (1.f - Alpha) + Second->SpecularMaskMapFactor * Alpha);
    Out.SpecularMaskLevel = (BYTE)(First->SpecularMaskLevel * (1.f - Alpha) + Second->SpecularMaskLevel * Alpha);
    Out.SpecularFresnelTerm = (BYTE)(First->SpecularFresnelTerm * (1.f - Alpha) + Second->SpecularFresnelTerm * Alpha);
    Out.LightingTranslucency = (BYTE)(First->LightingTranslucency * (1.f - Alpha) + Second->LightingTranslucency * Alpha);
    Out.DiffuseBrightness = (BYTE)(First->DiffuseBrightness * (1.f - Alpha) + Second->DiffuseBrightness * Alpha);
    Out.DiffuseHue = (BYTE)(First->DiffuseHue * (1.f - Alpha) + Second->DiffuseHue * Alpha);
    Out.DiffuseSaturation = (BYTE)(First->DiffuseSaturation * (1.f - Alpha) + Second->DiffuseSaturation * Alpha);
    Out.EnvironmentBrightness = (BYTE)(First->EnvironmentBrightness * (1.f - Alpha) + Second->EnvironmentBrightness * Alpha);
    Out.EnvironmentHue = (BYTE)(First->EnvironmentHue * (1.f - Alpha) + Second->EnvironmentHue * Alpha);
    Out.EnvironmentSaturation = (BYTE)(First->EnvironmentSaturation * (1.f - Alpha) + Second->EnvironmentSaturation * Alpha);
    Out.WaterLevel = (BYTE)(First->WaterLevel * (1.f - Alpha) + Second->WaterLevel * Alpha);
}

// FD3DRenderInterface::SetSecondPass: writes the depth of a glass material that casts a shadow.
bool FD3DRenderInterface::SetSecondPass(USCX_glass_material *Material, FMaterialPass *Pass)
{
    if (Material->bCastShadow && PassIndex == 1) {
        FD3DDepthPassOptions Options;
        if (RenDev->HasShadowMaps) {
            Options.DepthBias = 4.f;
            Options.SlopeScale = 2.f;
            DrawDepthPass(this, Pass, Options);
        } else {
            FDynamicLight *Light = ShadowLight;
            ALight *Actor = Light->Actor;
            FLOAT Scale = 1.f / (Light->ShadowDistance + 1.1920929e-07f);
            Options.SlopeScale = Scale * Actor->ShadowBiasSlopeScale;
            Options.DepthBias = Actor->ShadowBiasOffset;
            DrawShadowMapPass(this, Pass, Options);
        }
        return true;
    }
    return false;
}

// FD3DRenderInterface::SetMaterial: the first pass of a glass material, by what the device can do.
void FD3DRenderInterface::SetMaterial(USCX_glass_material *Material, FMaterialPass *Pass)
{
    RenDev->SetChosenFilters(0);
    RenDev->SetChosenFilters(1);
    INT ShaderLevel = RenDev->ShaderLevel;
    if (ShaderLevel >= 4)
        DrawGlassMaterial3(this, Material, Pass);
    else if (ShaderLevel >= 2)
        DrawGlassMaterial2(this, Material, Pass, ShaderLevel == 3);
    else
        DrawGlassMaterial1(this, Material, Pass);
    RenDev->ResetFilters(0);
    RenDev->ResetFilters(1);
}
