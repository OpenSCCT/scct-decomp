// versus_d3d_setup_screen_texture.cpp -- the setup that draws with a picture of the screen
//
// Class and member names are invented unless a comment says otherwise.

#include "versus_core_math.h"

#include "versus_d3d_setup_classes.h"

/*
================
FD3DSetup64::Set

The texture is projected from the screen, with half a pixel added for the centers of the texels.
================
*/
void FD3DSetup64::Set(FD3DRenderInterface *RI)
{
    // Give up the passes of the current state. A state that nobody holds is free for reuse.
    for (INT i = 0; i < RI->CurrentState->NumPasses; i++) {
        RI->CurrentState->Passes[i]->RefCount--;
        FD3DMaterialState *Pass = RI->CurrentState->Passes[i];
        if (!Pass->RefCount) {
            RI->MaterialStates.AddItem(Pass);
        }
        RI->CurrentState->Passes[i] = 0;
    }
    RI->CurrentState->Passes[0] = RI->MaterialStates.Get(&RI->DefaultMaterialState);
    RI->CurrentState->NumPasses = 1;
    for (i = 0; i < 8; i++) {
        UD3DRenderDevice *RenDev = RI->RenDev;
        RenDev->DeferredState.LightEnabled[i] = 0;
        FRenderState *State = RI->CurrentState;
        State->LightEnabled[i] = 0;
    }

    FD3DMaterialState *Pass = RI->CurrentState->Passes[0];
    Pass->ZWrite = 0;
    Pass->TwoSided = 0;
    RI->RenDev->DeferredState.SetTexture(0, RI->RenDev->unk_30e5c);
    Pass->Stages[0].Texture = 0;
    Pass->Stages[0].AlphaOp = D3DTOP_SELECTARG1;
    Pass->Stages[0].AlphaArg1 = D3DTA_TEXTURE;
    Pass->Stages[0].ColorOp = D3DTOP_SELECTARG1;
    Pass->Stages[0].ColorArg1 = D3DTA_TEXTURE;
    Pass->Stages[0].AddressU = D3DTADDRESS_CLAMP;
    Pass->Stages[0].AddressV = D3DTADDRESS_CLAMP;

    FModifierInfo ModifierInfo;
    ModifierInfo.Matrix = RI->CurrentState->CameraToScreen * FMatrix(
        FPlane(0.5f, 0, 0, 0), FPlane(0, -0.5f, 0, 0), FPlane(0, 0, 1, 0),
        FPlane(0.5f / RI->RenDev->BackBufferWidth + 0.5f,
        0.5f / RI->RenDev->BackBufferHeight + 0.5f, 0, 1));
    ModifierInfo.ModifyTextureTransforms = 1;
    ModifierInfo.TexCoordProjected = 1;
    ModifierInfo.TexCoordSource = 9;
    ModifierInfo.TexCoordCount = 2;
    RI->SetStageTransform(&Pass->Stages[0], &ModifierInfo);
    RI->CurrentState->unk_558 = 0;
    Pass->StagesUsed = 1;
}

// Scaffolding for the link, not part of the unit.
void Escape(const void *Pointer);

void Driver_setup_screen_texture(FD3DMaterialSetup **Setups)
{
    Escape(&GMalloc);
    Setups[0] = new(L"D3DMaterialState") FD3DSetup64;
}
