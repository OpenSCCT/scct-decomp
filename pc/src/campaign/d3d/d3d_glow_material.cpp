// d3d_glow_material.cpp -- how the Direct3D interface prepares and draws the glow material
#include "d3d_material_passes.h"
#include "d3d_render_device.h"

// FD3DRenderInterface::SetSecondPass: writes the depth of a glow material that wants it.
bool FD3DRenderInterface::SetSecondPass(USCX_glow_material *Material, FMaterialPass *Pass)
{
    if (Material->bRenderBase) {
        FD3DDepthPassOptions Options;
        if (PassIndex == 1) {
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
        DrawDepthPass(this, Pass, Options);
        return true;
    }
    return false;
}
