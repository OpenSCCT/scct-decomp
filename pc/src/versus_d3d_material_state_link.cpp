// versus_d3d_material_state_link.cpp -- the constructor of a material state, linked in as context
//
// Never a unit of its own. The body follows the recorded unit versus-vd-6ce90, so that the linker
// gives the call retail's register convention.

#define VERSUS_MATRIX_PLANES_CALLED   // retail calls the copy out of line
#include "versus_d3d_setup_classes.h"

/*
================
FD3DMaterialState::FD3DMaterialState
================
*/
FD3DMaterialState::FD3DMaterialState()
{
    FD3DStageState *Stage = Stages;
    for (INT i = 8; i; i--, Stage++) {
        appMemcpy(&Stage->Matrix, &FMatrix::Identity, sizeof(FMatrix));
        Stage->AddressU = D3DTADDRESS_CLAMP;
        Stage->AddressV = D3DTADDRESS_CLAMP;
        Stage->AddressW = D3DTADDRESS_CLAMP;
        Stage->ColorOp = D3DTOP_SELECTARG1;
        Stage->AlphaOp = D3DTOP_SELECTARG1;
        Stage->UseMatrix = 0;
        Stage->TexCoordIndex = 0;
        Stage->TextureTransformFlags = 0;
        Stage->MipBias = -1000.f;
        Stage->Texture = 0;
        Stage->ColorArg0 = D3DTA_CURRENT;
        Stage->ColorArg1 = D3DTA_CURRENT;
        Stage->ColorArg2 = D3DTA_CURRENT;
        Stage->AlphaArg1 = D3DTA_CURRENT;
        Stage->AlphaArg2 = D3DTA_CURRENT;
    }
    ZTest = 1;
    ZWrite = 1;
    FillMode = FM_Solid;
    SrcBlend = D3DBLEND_ONE;
    DestBlend = D3DBLEND_ZERO;
    AlphaBlending = 0;
    AlphaTest = 0;
    AlphaRef = 0;
    TwoSided = 0;
    TextureFactor = 0;
    StagesUsed = 0;
    OverrideFogColor = 0;
    PixelShader = 0;
    NumPixelShaderConstants = 0;
}
