// versus_d3d_shadow_globals.h -- how the renderer keeps its shadow maps
#ifndef VERSUS_D3D_SHADOW_GLOBALS_H
#define VERSUS_D3D_SHADOW_GLOBALS_H

#include "versus_build.h"
#include "unreal_types.h"

// A D3DFORMAT: D3DFMT_D16, D3DFMT_D24X8 or D3DFMT_A8R8G8B8.
extern INT GShadowMapFormat;

extern INT GShadowMapSize;
extern INT GShadowMapPitch;
extern INT GShadowBlurSize;
extern FLOAT GShadowDepthScale;
extern INT GShadowDetail;
extern INT unk_10c78b54;
extern INT unk_10c78b58;
extern INT unk_10c78b5c;
extern INT unk_10c78b60;
extern INT unk_10c78b6c;
extern INT unk_10c78b70;
extern INT unk_10c78b78;
extern INT unk_10c78b7c;
extern INT unk_10c78b80;
extern INT unk_10c78b94;
extern INT unk_10c78b98;
extern INT unk_10c78ba0;
extern INT GBlurHeight;
extern INT GBlurWidth;

#endif // VERSUS_D3D_SHADOW_GLOBALS_H
