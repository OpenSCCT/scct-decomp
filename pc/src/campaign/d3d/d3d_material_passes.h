// d3d_material_passes.h -- the passes that the materials of the Direct3D interface share
#ifndef CAMPAIGN_D3D_D3D_MATERIAL_PASSES_H
#define CAMPAIGN_D3D_D3D_MATERIAL_PASSES_H

#include "../materials/shader_materials.h"
#include "../render/dynamic_light.h"
#include "d3d_render_device.h"
#include "d3d_resources.h"

// The cull mode for the side of a pass, plain and while the view is mirrored. The names are invented.
extern const D3DCULL GCullModes[3];             // 0x111103c4
extern const D3DCULL GMirroredCullModes[3];     // 0x111103d0

// What a pass that only writes depth needs of a material. All names here are invented.
struct FD3DDepthPassOptions {
    IDirect3DBaseTexture9 *Mask;    // where the alpha comes from
    BYTE AlphaRef;                  // what is below it stays open
    FLOAT DepthBias;                // of the light
    FLOAT SlopeScale;

    FD3DDepthPassOptions() : Mask(0), AlphaRef(0), DepthBias(0.f), SlopeScale(0.f) {}
    FD3DDepthPassOptions(IDirect3DBaseTexture9 *InMask, BYTE InAlphaRef)
        : Mask(InMask), AlphaRef(InAlphaRef), DepthBias(0.f), SlopeScale(0.f)
    {
    }

    // The bias of the light that casts the shadow
    void SetBias(FLOAT InDepthBias, FLOAT InSlopeScale)
    {
        DepthBias = InDepthBias;
        SlopeScale = InSlopeScale;
    }
};

void DrawShadowMapPass(FD3DRenderInterface *RI, FMaterialPass *Pass, const FD3DDepthPassOptions &Options);  // 0x3bda90
void DrawDepthPass(FD3DRenderInterface *RI, FMaterialPass *Pass, const FD3DDepthPassOptions &Options);      // 0x3bd5b0
void DrawShadowCaster(FD3DRenderInterface *RI, FMaterialPass *Pass, UMaterial *Material);                   // 0x3bdd40
void DrawReflectedDepth(FD3DRenderInterface *RI, FMaterialPass *Pass, UMaterial *Material);                 // 0x3bde90
void DrawFogPass(FD3DRenderInterface *RI, FMaterialPass *Pass);                                             // 0x3c0420

#endif // CAMPAIGN_D3D_D3D_MATERIAL_PASSES_H
