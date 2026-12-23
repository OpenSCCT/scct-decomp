// versus_d3d_stage_setup.cpp -- the presets of one texture stage that the material setups of the
// Direct3D render interface share. The member names are invented.

#define VERSUS_MATRIX_PLANES_CALLED   // retail calls the copy out of line
#include "versus_d3d_material_stages.h"

/*
================
FD3DRenderInterface::SetStageLightmap

The stage multiplies what is below it by the lightmap.
================
*/
void FD3DRenderInterface::SetStageLightmap(FD3DStageState *Stage, FD3DTexture *Lightmap)
{
    Stage->ColorArg1 = D3DTA_TEXTURE;
    Stage->AlphaArg1 = D3DTA_CURRENT;
    Stage->ColorArg2 = D3DTA_CURRENT;
    Stage->AlphaOp = D3DTOP_SELECTARG1;
    Stage->ColorOp = CurrentState->LightingModulate2X ? D3DTOP_MODULATE2X : D3DTOP_MODULATE;
    Stage->Texture = Lightmap;
    Stage->AddressU = D3DTADDRESS_CLAMP;
    Stage->AddressV = D3DTADDRESS_CLAMP;
    Stage->TexCoordIndex = 1;
    Stage->UseMatrix = 0;
}

/*
================
FD3DRenderInterface::SetStageDiffuseModulate

The stage's texture is multiplied by the vertex color.
================
*/
void FD3DRenderInterface::SetStageDiffuseModulate(FD3DStageState *Stage, INT Unused)
{
    Stage->ColorArg2 = D3DTA_DIFFUSE;
    Stage->AlphaArg2 = D3DTA_DIFFUSE;
    Stage->ColorOp = CurrentState->LightingModulate2X ? D3DTOP_MODULATE2X : D3DTOP_MODULATE;
    Stage->AlphaOp = D3DTOP_MODULATE;
}

/*
================
FD3DRenderInterface::SetStageCurrentModulate

The vertex color multiplies what is below the stage.
================
*/
void FD3DRenderInterface::SetStageCurrentModulate(FD3DStageState *Stage, INT Unused)
{
    Stage->ColorArg1 = D3DTA_DIFFUSE;
    Stage->ColorArg2 = D3DTA_CURRENT;
    Stage->ColorOp = CurrentState->LightingModulate2X ? D3DTOP_MODULATE2X : D3DTOP_MODULATE;
    Stage->AlphaArg2 = D3DTA_CURRENT;
    Stage->AlphaOp = D3DTOP_SELECTARG2;
}

/*
================
FD3DRenderInterface::SetStageTextureFactor

The stage multiplies what is below it by the pass's texture factor.
================
*/
void FD3DRenderInterface::SetStageTextureFactor(FD3DStageState *Stage)
{
    Stage->AlphaArg1 = D3DTA_CURRENT;
    Stage->AlphaArg2 = D3DTA_TFACTOR;
    Stage->ColorArg1 = D3DTA_CURRENT;
    Stage->ColorArg2 = D3DTA_TFACTOR;
    Stage->AlphaOp = D3DTOP_MODULATE;
    Stage->ColorOp = CurrentState->LightingModulate2X ? D3DTOP_MODULATE2X : D3DTOP_MODULATE;
    Stage->Texture = 0;
}

/*
================
FD3DRenderInterface::SetStageLightmapAlone

The stage draws the lightmap alone, for a pass of its own.
================
*/
void FD3DRenderInterface::SetStageLightmapAlone(FD3DStageState *Stage, FD3DTexture *Lightmap,
    UBOOL StaticLighting)
{
    Stage->AlphaArg1 = D3DTA_DIFFUSE;
    Stage->ColorArg1 = D3DTA_TEXTURE;
    Stage->ColorArg2 = D3DTA_DIFFUSE;
    Stage->AlphaOp = D3DTOP_SELECTARG1;
    if (!Lightmap) {
        Stage->ColorOp = D3DTOP_SELECTARG2;
    } else if (!StaticLighting) {
        Stage->ColorOp = D3DTOP_SELECTARG1;
    } else {
        Stage->ColorOp = CurrentState->LightingModulate2X ? D3DTOP_MODULATE2X : D3DTOP_MODULATE;
    }
    Stage->Texture = Lightmap;
    Stage->AddressU = D3DTADDRESS_WRAP;
    Stage->AddressV = D3DTADDRESS_WRAP;
    Stage->TexCoordIndex = 1;
    Stage->UseMatrix = 0;
}

/*
================
FD3DRenderInterface::SetStageEnvironment
================
*/
void FD3DRenderInterface::SetStageEnvironment(UBitmapMaterial *Material, FD3DStageState *Stage)
{
    SetStageTexture(Material, Stage);
    Stage->AlphaArg1 = D3DTA_CURRENT;
    Stage->AlphaOp = D3DTOP_SELECTARG1;
    Stage->ColorArg1 = D3DTA_TEXTURE;
    Stage->ColorArg2 = D3DTA_CURRENT;
    Stage->ColorOp = D3DTOP_BLENDCURRENTALPHA;
}

/*
================
FD3DRenderInterface::SetStageSpecular

The stage adds the specular texture to what is below it.
================
*/
void FD3DRenderInterface::SetStageSpecular(UBitmapMaterial *Material, FD3DStageState *Stage,
    UBOOL Masked, UBOOL Unlit)
{
    SetStageTexture(Material, Stage);
    Stage->AlphaArg1 = D3DTA_CURRENT;
    Stage->AlphaOp = D3DTOP_SELECTARG1;
    if (!Masked) {
        Stage->ColorOp = D3DTOP_ADD;
        Stage->ColorArg1 = D3DTA_CURRENT;
        Stage->ColorArg2 = D3DTA_TEXTURE;
    } else if (Unlit) {
        Stage->ColorArg1 = D3DTA_TFACTOR;
        Stage->ColorArg0 = D3DTA_CURRENT;
        Stage->ColorOp = D3DTOP_MULTIPLYADD;
        Stage->ColorArg2 = D3DTA_TEXTURE;
    } else {
        Stage->ColorOp = D3DTOP_MODULATEALPHA_ADDCOLOR;
        Stage->ColorArg1 = D3DTA_CURRENT;
        Stage->ColorArg2 = D3DTA_TEXTURE;
    }
}

/*
================
FD3DRenderInterface::SetStageVertexColor

The stage takes its alpha from the vertex color and keeps the color below it.
================
*/
void FD3DRenderInterface::SetStageVertexColor(FD3DStageState *Stage, UVertexColor *Material)
{
    Stage->AlphaArg1 = D3DTA_DIFFUSE;
    Stage->AlphaOp = D3DTOP_SELECTARG1;
    Stage->ColorArg2 = D3DTA_CURRENT;
    Stage->ColorOp = D3DTOP_SELECTARG2;
}
