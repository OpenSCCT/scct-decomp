// versus_d3d_unlit_setup_link.cpp -- a function that the unlit material setup calls, linked in as
// context
//
// Never a unit of its own.

#define VERSUS_MATRIX_PLANES_CALLED   // retail calls the copy out of line
#include "versus_d3d_material_stages.h"

// FAKEMATCH: the original is FD3DRenderInterface::SetParticleMaterial, 0x71100. This body only
// gives the call retail's convention, with every argument on the stack.
__declspec(noinline) UBOOL FD3DRenderInterface::SetParticleMaterial(
    UParticleMaterial *ParticleMaterial, FModifierInfo ModifierInfo)
{
    UBOOL Result = SetBitmapMaterial(ParticleMaterial->BitmapMaterial, ModifierInfo);
    for (INT i = 0; i < CurrentState->NumPasses; i++) {
        CurrentState->Passes[i]->ZTest = ParticleMaterial->ZTest;
        CurrentState->Passes[i]->ZWrite = ParticleMaterial->ZWrite;
        CurrentState->Passes[i]->AlphaTest = ParticleMaterial->AlphaTest;
        CurrentState->Passes[i]->TwoSided |= ModifierInfo.TwoSided;
        SetStageTransform(&CurrentState->Passes[i]->Stages[0], &ModifierInfo);
    }
    return Result;
}
