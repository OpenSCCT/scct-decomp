// versus_d3d_setup_flat_link.cpp -- a function that FD3DSetup50 calls
//
// Linked as context of versus_d3d_setup_flat_materials.cpp. The recorded copy is elsewhere.

#define VERSUS_MATRIX_PLANES_CALLED   // retail calls the copy out of line
#include "versus_d3d_setup_classes.h"
#include "versus_d3d_shadow_globals.h"

UBOOL __stdcall SetFlatBitmapStage(FD3DSetup50 *Setup, FD3DRenderInterface *RI, UMaterial *Material,
    INT &PassIndex, INT &StageIndex, INT &ExtraStages, FModifierInfo ModifierInfo,
    UBOOL InvertAlpha);

// FAKEMATCH: the original is recorded at 0x7ed70.
void __stdcall SetFlatStage(FD3DSetup50 *Setup, FD3DRenderInterface *RI, UMaterial *Material,
    FModifierInfo ModifierInfo)
{
    INT Stage = GShadowMapFormat == 0x15 ? 5 : 3;
    INT PassIndex = 0;
    INT StageIndex = Stage;
    INT ExtraStages = 0;
    if (SetFlatBitmapStage(Setup, RI, Material, PassIndex, StageIndex, ExtraStages, ModifierInfo,
            0)) {
        RI->CurrentState->Passes[0]->Stages[Stage].ColorArg2 = D3DTA_CURRENT;
        RI->CurrentState->Passes[0]->Stages[Stage].ColorOp =
            RI->CurrentState->LightingModulate2X ? D3DTOP_MODULATE2X : D3DTOP_MODULATE;
        RI->CurrentState->Passes[0]->Stages[Stage].AlphaArg2 = D3DTA_CURRENT;
        RI->CurrentState->Passes[0]->Stages[Stage].AlphaOp = D3DTOP_SELECTARG2;
    } else {
        RI->CurrentState->Passes[0]->Stages[Stage].Texture = RI->CacheTexture(
            RI->LockedViewport->Actor->Level->DefaultTexture->Get(RI->LockedViewport->CurrentTime,
            RI->LockedViewport)->GetRenderInterface());
    }
    RI->CurrentState->Passes[0]->StagesUsed = Stage + 1;
}
