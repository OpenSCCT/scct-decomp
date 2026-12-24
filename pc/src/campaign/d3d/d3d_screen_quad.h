// d3d_screen_quad.h -- a rectangle on the screen that a pixel shader fills
#ifndef CAMPAIGN_D3D_D3D_SCREEN_QUAD_H
#define CAMPAIGN_D3D_D3D_SCREEN_QUAD_H

#include "d3d_render_device.h"

// The vertex shader takes the corners from six constants. All names are invented.
class FD3DScreenQuad {
public:
    UD3DRenderDevice *RenDev;               // 0x0
    FPlane Position;                        // 0x4: the first corner, from -1 to 1
    FPlane Size;                            // 0x14
    FPlane HalfTexel;                       // 0x24: half a pixel of the target
    FPlane TexturePosition;                 // 0x34: the texture's place at the first corner
    FPlane TextureSize;                     // 0x44
    FPlane TextureSize2;                    // 0x54: the same again

    // The corners are pixels of the target.
    FD3DScreenQuad(UD3DRenderDevice *InRenDev, FLOAT X0, FLOAT Y0, FLOAT X1, FLOAT Y1, FLOAT U0, FLOAT V0, FLOAT U1,
                   FLOAT V1);                                                               // 0x381660

    void Draw(INT PixelShader, FLOAT A, FLOAT R, FLOAT G, FLOAT B);                         // 0x383a00
    void DrawColor(FLOAT A, bool Textured, FLOAT R, FLOAT G, FLOAT B);                      // 0x385cb0
};

#endif // CAMPAIGN_D3D_D3D_SCREEN_QUAD_H
