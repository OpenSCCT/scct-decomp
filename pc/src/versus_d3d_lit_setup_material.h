// versus_d3d_lit_setup_material.h -- the setup that draws a material's opacity together with its
// lighting, with the members that take a whole material
//
// The class and member names are invented.

#ifndef VERSUS_D3D_LIT_SETUP_MATERIAL_H
#define VERSUS_D3D_LIT_SETUP_MATERIAL_H

#include "versus_d3d_setup_classes.h"

// The class of vtable 0x30bf54. versus_d3d_lit_setup_stages.h declares it without SetBitmapStages.
class FD3DLitOpacitySetup : public FD3DLitSetup {
public:
    virtual void SetMaterial(FD3DRenderInterface *RI, UMaterial *Material, INT *NumPasses);

    void SetStageLightmap(FD3DStageState *Stage, FD3DTexture *Lightmap, UBOOL Unlit);
    UBOOL SetBitmapStages(FD3DRenderInterface *RI, UMaterial *Material,
        FModifierInfo ModifierInfo);
    UBOOL SetShaderStages(FD3DRenderInterface *RI, UShader *Shader, FModifierInfo ModifierInfo);
};

#endif
