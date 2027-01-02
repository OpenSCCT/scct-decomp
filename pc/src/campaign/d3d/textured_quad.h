// textured_quad.h -- passes that add up to four textures over the whole target
#ifndef CAMPAIGN_D3D_TEXTURED_QUAD_H
#define CAMPAIGN_D3D_TEXTURED_QUAD_H

#include "tone_mapping.h"

// VIEW: part of FD3DRenderInterface, to be joined with d3d/d3d_render_interface.h. The names are invented.
class FD3DQuadDrawer : public FD3DToneMapper {
public:
    void DrawTexturedQuad(IDirect3DTexture9 *const *Textures, const FLOAT *Transforms);     // 0x38f7f0
    void DrawBlurTextures();                                                                // 0x396c60
    void AddBlur(INT, INT);                                                                 // slot 86
    void BlurFrame();                                                                       // slot 110
    void BlurTo(INT Width, INT Height);                                                     // slot 124
};

#endif // CAMPAIGN_D3D_TEXTURED_QUAD_H
