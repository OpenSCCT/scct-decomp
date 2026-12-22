// versus_d3d_lit_setup_stages.h -- the setup that draws a material's opacity together with its
// lighting
//
// The class and member names are invented.

#ifndef VERSUS_D3D_LIT_SETUP_STAGES_H
#define VERSUS_D3D_LIT_SETUP_STAGES_H

#include "versus_d3d_setup_classes.h"

// The class of vtable 0x30bf54, with the members that versus_d3d_setup_classes.h leaves out of
// FD3DLitSetupB.
class FD3DLitOpacitySetup : public FD3DLitSetup {
public:
    virtual void SetMaterial(FD3DRenderInterface *RI, UMaterial *Material, INT *NumPasses);

    void SetStageLightmap(FD3DStageState *Stage, FD3DTexture *Lightmap, UBOOL Unlit);
    void SetStageDiffuse(FD3DStageState *Stage);
    void SetStageLighting(FD3DStageState *Stage, UBOOL Unlit, FD3DTexture *Lightmap, UBOOL Lit);
    UBOOL SetShaderStages(FD3DRenderInterface *RI, UShader *Shader, FModifierInfo ModifierInfo);
};

#endif
