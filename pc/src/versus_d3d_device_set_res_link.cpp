// versus_d3d_device_set_res_link.cpp -- UD3DRenderDevice::ReleaseResources, which SetRes calls
//
// Context for the link of versus_d3d_device_set_res.cpp. The body is that of retail 0x5ffe0, also
// recorded from versus_vd3_item_0255.cpp under a placeholder class name.
#include "versus_d3d_device_set_res.h"

#define SAFE_RELEASE(Resource) { if (Resource) { (Resource)->Release(); (Resource) = 0; } }

// UD3DRenderDevice::ReleaseResources: gives back every surface and texture that SetRes makes.
void UD3DRenderDevice::ReleaseResources()
{
    SAFE_RELEASE(BackBuffer);
    SAFE_RELEASE(DepthBuffer);
    for (INT i = 0; i < 4; i++)
        SAFE_RELEASE(ShadowMaps[i]);
    SAFE_RELEASE(ShadowDepthSurface);
    SAFE_RELEASE(ShadowColorTexture);
    SAFE_RELEASE(GlowTextures[0]);
    SAFE_RELEASE(GlowTextures[1]);
    SAFE_RELEASE(GlowTextures[2]);
    SAFE_RELEASE(GlowTextures[3]);
    SAFE_RELEASE(GlowTextures[4]);
    SAFE_RELEASE(GlowTextures[5]);
    SAFE_RELEASE(GlowTextures[6]);
    SAFE_RELEASE(GlowTextures[7]);
    SAFE_RELEASE(GlowTextures[8]);
    SAFE_RELEASE(ScreenSurface);
    SAFE_RELEASE(ScreenTexture);
    SAFE_RELEASE(ShadowDepthRamp);
    SAFE_RELEASE(HeatTexture);
    SAFE_RELEASE(HeatDepthSurface);
    SAFE_RELEASE(HeatBlurTexture);
    SAFE_RELEASE(ScratchSurface);
    SAFE_RELEASE(ScratchTexture);
    for (INT j = 0; j < 2; j++)
        SAFE_RELEASE(QuerySurfaces[j]);
}

// Scaffolding for the link, not part of the unit.
void Driver_5ffe0(UD3DRenderDevice *Device)
{
    Device->ReleaseResources();
    Device->ReleaseResources();
}
