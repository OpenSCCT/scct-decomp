// versus_d3d_lit_setup_material.cpp -- the setup that draws a material's opacity together with its
// lighting takes a material
//
// Class and member names are invented unless a comment says otherwise.

#define VERSUS_MATRIX_PLANES_CALLED   // retail calls the copy out of line
#include "versus_d3d_lit_setup_material.h"

/*
================
FD3DLitOpacitySetup::SetMaterial

Fills the passes of the current state from the material under its modifiers. A material that does
not fit is marked for its fallback, or gives way to the default material, and is tried again.
================
*/
void FD3DLitOpacitySetup::SetMaterial(FD3DRenderInterface *RI, UMaterial *Material, INT *NumPasses)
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
    RI->CurrentState->NumPasses = 1;

    if (!Material || !RI->unk_2b354) {
        Material = Cast<UMaterial>(UMaterial::StaticClass()->GetDefaultObject())->DefaultMaterial;
    }

    RI->CurrentState->Passes[0] = RI->MaterialStates.Get(&RI->DefaultMaterialState);

    for (;;) {
        FModifierInfo ModifierInfo;
        UMaterial *Rendered;
        ULitSpecularMaterial *LitSpecular;
        UShader *Shader;
        UBOOL Result;

        Material->CheckFallback()->VirtualSlot25(RI->LockedViewport->Actor->Level->TimeSeconds);
        if ((Rendered = CheckMaterial<UBitmapMaterial>(RI, Material, &ModifierInfo, 1)) != 0) {
            Result = SetBitmapStages(RI, Rendered, ModifierInfo);
        } else if ((Rendered = LitSpecular =
                CheckMaterial<ULitSpecularMaterial>(RI, Material, &ModifierInfo, 1)) != 0) {
            Result = SetBitmapStages(RI, LitSpecular->Diffuse, ModifierInfo);
            RI->CurrentState->Passes[0]->TwoSided = LitSpecular->TwoSided;
        } else if ((Rendered = Shader =
                CheckMaterial<UShader>(RI, Material, &ModifierInfo, 1)) != 0) {
            Result = SetShaderStages(RI, Shader, ModifierInfo);
        } else if ((Rendered =
                CheckMaterial<UCombiner>(RI, Material, &ModifierInfo, 1)) != 0) {
            Result = SetBitmapStages(RI, Rendered, ModifierInfo);
        } else if ((Rendered =
                CheckMaterial<UConstantMaterial>(RI, Material, &ModifierInfo, 1)) != 0) {
            Result = SetBitmapStages(RI, Rendered, ModifierInfo);
        } else {
            break;
        }
        if (Result) {
            break;
        }

        if (ModifierInfo.UsedModifier) {
            ModifierInfo.UsedModifier->UseFallback = 1;
        } else if (Rendered->VirtualSlot34()) {
            Rendered->UseFallback = 1;
        } else {
            Material =
                Cast<UMaterial>(UMaterial::StaticClass()->GetDefaultObject())->DefaultMaterial;
        }

        for (INT i = 0; RI->CurrentState->Passes[i]; i++) {
            FD3DMaterialState *Pass = RI->CurrentState->Passes[i];
            RI->MaterialStates.AddItem(Pass);
            RI->CurrentState->Passes[i] = 0;
        }
        RI->CurrentState->Passes[0] = RI->MaterialStates.Get(&RI->DefaultMaterialState);
        RI->CurrentState->NumPasses = 1;
    }

    if (NumPasses) {
        *NumPasses = RI->CurrentState->NumPasses;
    }
    RI->CurrentState->unk_558 = 0;
}

// Scaffolding for the link, not part of the unit.
void Escape(const void *Pointer);

void Driver_lit_opacity_setup(FD3DMaterialSetup **Setups)
{
    Escape(&GMalloc);
    Setups[0] = new(L"D3DMaterialState") FD3DLitOpacitySetup;
}
