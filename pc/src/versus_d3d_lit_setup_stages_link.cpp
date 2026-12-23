// versus_d3d_lit_setup_stages_link.cpp -- the stages that the lit opacity setup shares between its
// materials, linked in as context
//
// Never units of their own: versus_vd3_item_0303.cpp has 0x7cd50, 0x7cda0 and 0x7cdc0 recorded, and
// these are the same bodies as members.

#define VERSUS_MATRIX_PLANES_CALLED   // retail calls the copy out of line
#include "versus_d3d_lit_setup_stages.h"

/*
================
FD3DLitOpacitySetup::SetStageLightmap
================
*/
void FD3DLitOpacitySetup::SetStageLightmap(FD3DStageState *Stage, FD3DTexture *Lightmap,
    UBOOL Unlit)
{
    Stage->AlphaArg1 = D3DTA_CURRENT;
    Stage->AlphaOp = D3DTOP_SELECTARG1;
    if (Unlit) {
        Stage->ColorArg1 = D3DTA_DIFFUSE;
        Stage->ColorArg2 = D3DTA_TEXTURE;
        Stage->ColorOp = D3DTOP_ADD;
    } else {
        Stage->ColorArg1 = D3DTA_TEXTURE;
        Stage->ColorOp = D3DTOP_SELECTARG1;
    }
    Stage->Texture = Lightmap;
    Stage->AddressU = D3DTADDRESS_CLAMP;
    Stage->AddressV = D3DTADDRESS_CLAMP;
    Stage->TexCoordIndex = 1;
    Stage->UseMatrix = 0;
}

/*
================
FD3DLitOpacitySetup::SetStageDiffuse
================
*/
void FD3DLitOpacitySetup::SetStageDiffuse(FD3DStageState *Stage)
{
    Stage->AlphaArg2 = D3DTA_CURRENT;
    Stage->AlphaOp = D3DTOP_SELECTARG2;
    Stage->ColorArg1 = D3DTA_DIFFUSE;
    Stage->ColorOp = D3DTOP_SELECTARG1;
}

/*
================
FD3DLitOpacitySetup::SetStageLighting
================
*/
void FD3DLitOpacitySetup::SetStageLighting(FD3DStageState *Stage, UBOOL Unlit,
    FD3DTexture *Lightmap, UBOOL Lit)
{
    Stage->AlphaArg1 = D3DTA_DIFFUSE;
    Stage->ColorArg2 = D3DTA_DIFFUSE;
    Stage->ColorArg1 = D3DTA_TEXTURE;
    Stage->AlphaOp = D3DTOP_SELECTARG1;
    if (Unlit) {
        Stage->ColorOp = D3DTOP_ADD;
    } else if (!Lightmap) {
        Stage->ColorOp = D3DTOP_SELECTARG2;
    } else {
        Stage->ColorOp = Lit ? D3DTOP_MODULATE : D3DTOP_SELECTARG1;
    }
    Stage->Texture = Lightmap;
    Stage->AddressU = D3DTADDRESS_CLAMP;
    Stage->AddressV = D3DTADDRESS_CLAMP;
    Stage->UseMatrix = 0;
    if (Lightmap) {
        Stage->TexCoordIndex = 1;
    }
}
