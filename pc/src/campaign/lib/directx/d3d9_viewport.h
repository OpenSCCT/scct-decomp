// d3d9_viewport.h -- the viewport structure of Direct3D 9
#ifndef CAMPAIGN_LIB_DIRECTX_D3D9_VIEWPORT_H
#define CAMPAIGN_LIB_DIRECTX_D3D9_VIEWPORT_H

struct _D3DVIEWPORT9 {
    unsigned long X, Y, Width, Height;
    float MinZ, MaxZ;
};
typedef struct _D3DVIEWPORT9 D3DVIEWPORT9;

#endif // CAMPAIGN_LIB_DIRECTX_D3D9_VIEWPORT_H
