// versus_d3d_screen_effects_link.cpp -- the constructor of the material state, linked in as context
// for the full screen effects
//
// Never a unit of its own. The caller's code depends on what the function reads, writes and leaves
// in the registers.

#include "versus_build.h"
#include "versus_d3d_screen_effects.h"

extern FMatrix FMatrix_Identity;

/*
================
FD3DMaterialState::FD3DMaterialState

0x6ce90, as the recorded unit versus-vd-6ce90 has it.
================
*/
__declspec(noinline) FD3DMaterialState::FD3DMaterialState()
{
    FD3DStageState *Stage = Stages;
    for (INT i = 8; i; i--, Stage++) {
        appMemcpy(&Stage->Matrix, &FMatrix_Identity, sizeof(FMatrix));
        Stage->AddressU = 3;
        Stage->AddressV = 3;
        Stage->AddressW = 3;
        Stage->ColorOp = 2;
        Stage->AlphaOp = 2;
        Stage->UseMatrix = 0;
        Stage->TexCoordIndex = 0;
        Stage->TextureTransformFlags = 0;
        Stage->MipBias = -1000.f;
        Stage->Texture = 0;
        Stage->ColorArg0 = 1;
        Stage->ColorArg1 = 1;
        Stage->ColorArg2 = 1;
        Stage->AlphaArg1 = 1;
        Stage->AlphaArg2 = 1;
    }
    ZTest = 1;
    ZWrite = 1;
    FillMode = 2;
    SrcBlend = 2;
    DestBlend = 1;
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
