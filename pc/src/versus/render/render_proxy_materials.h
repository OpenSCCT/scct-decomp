// render_proxy_materials.h -- materials that the renderer builds once and fills in for each use
// (Versus)
#ifndef VERSUS_RENDER_RENDER_PROXY_MATERIALS_H
#define VERSUS_RENDER_RENDER_PROXY_MATERIALS_H

#include "../../unreal_types.h"

class UFinalBlend;
class UProxyBitmapMaterial;
class UShader;
class UConstantColor;
class UCombiner;

extern UFinalBlend *FilterMaterial;
extern UProxyBitmapMaterial *ShadowMaterial;
extern UShader *ShadowShader;
extern UConstantColor *ShadowColor;
extern UFinalBlend *StencilFillMaterial;
extern UProxyBitmapMaterial *StencilFillTexture;
extern UFinalBlend *Stencil_FinalBlend;
extern UProxyBitmapMaterial *Stencil_Proxy;
extern UCombiner *Light_Combiner;
extern UFinalBlend *Light_FinalBlend;
extern UFinalBlend *DepthBlend;   // of UScriptedTexture::execDrawPortal, writes depth only; invented name
extern UProxyBitmapMaterial *PortalProxy;  // invented name
extern UFinalBlend *FlashBlend;  // invented name
extern UProxyBitmapMaterial *FlashProxy;  // invented name
extern UProxyBitmapMaterial *WhiteMaterial;
extern UFinalBlend *WhiteLineMaterial;
extern UProxyBitmapMaterial *GreyMaterial;
extern UFinalBlend *GreyLineMaterial;

#endif
