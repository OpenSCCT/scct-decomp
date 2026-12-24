// lit_setup_material.cpp -- the setup that draws a material's opacity together with its
// lighting takes a material
//
// Class and member names are invented unless a comment says otherwise.

#include "lit_setup_material.h"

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

        Material->CheckFallback()->PreSetMaterial(RI->LockedViewport->Actor->Level->TimeSeconds);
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
        } else if (Rendered->HasFallback()) {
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

// Never a unit of its own: d3d/lit_setup_bitmap.cpp has 0x7d4a0, and this is that function
// as a member.

// The link reads the functions below as context. Other sources record them.

/*
================
FD3DLitOpacitySetup::SetBitmapStages

The vertex lighting and the lightmap in the shape of the material's alpha. A texture that asks for
masking or alpha blending does so when no modifier decides it.
================
*/
UBOOL FD3DLitOpacitySetup::SetBitmapStages(FD3DRenderInterface *RI, UMaterial *Material,
    FModifierInfo ModifierInfo)
{
    UTexture *Texture = Cast<UTexture>(Material);
    UBOOL AlphaTest = 0;
    INT AlphaRef = 0x7f;

    if (ModifierInfo.ModifyFramebufferBlending) {
        if (ModifierInfo.AlphaTest) {
            AlphaTest = 1;
            AlphaRef = ModifierInfo.AlphaRef;
        } else if (ModifierInfo.FrameBufferBlending == FB_AlphaBlend) {
            AlphaTest = 1;
            AlphaRef = 0;
        }
    } else if (Texture) {
        if (Texture->bMasked || Texture->bAlphaTexture) {
            AlphaTest = 1;
            AlphaRef = Texture->bAlphaTexture ? 0 : 0x7f;
        }
        if (Texture->bMasked) {
            ModifierInfo.ModifyFramebufferBlending = 1;
            ModifierInfo.FrameBufferBlending = ModifierInfo.ModifyColor && ModifierInfo.AlphaBlend ?
                FB_AlphaBlend : FB_Overwrite;
            ModifierInfo.ZWrite = 1;
            ModifierInfo.ZTest = 1;
            ModifierInfo.AlphaTest = 1;
            ModifierInfo.AlphaRef = 0x7f;
            if (!ModifierInfo.ModifyColor) {
                ModifierInfo.TwoSided = Texture->bTwoSided;
            }
        } else if (Texture->bAlphaTexture) {
            ModifierInfo.ModifyFramebufferBlending = 1;
            ModifierInfo.FrameBufferBlending = FB_AlphaBlend;
            ModifierInfo.ZWrite = 1;
            ModifierInfo.ZTest = 1;
            ModifierInfo.AlphaTest = 1;
            ModifierInfo.AlphaRef = 0;
            if (!ModifierInfo.ModifyColor) {
                ModifierInfo.TwoSided = Texture->bTwoSided;
            }
        } else if (!ModifierInfo.ModifyColor) {
            ModifierInfo.TwoSided = Texture->bTwoSided;
        }
    }

    INT StageIndex = 0;
    INT PassIndex = 0;
    INT ExtraStages = 0;
    FRenderState *State = RI->CurrentState;
    UBOOL LightmapFirst = State->Lightmap && !ModifierInfo.ModifyFramebufferBlending &&
        RI->EffectAlpha;

    if (!RI->SetMaterialStages(Material, PassIndex, StageIndex, ExtraStages, ModifierInfo, 0, 0)) {
        return 0;
    }
    if (!AlphaTest && StageIndex == 1) {
        State->Passes[0]->Stages[0].Texture = 0;
        State->Passes[0]->TextureFactor = 0xff000000;
        State->Passes[0]->Stages[0].ColorOp = D3DTOP_SELECTARG1;
        State->Passes[0]->Stages[0].ColorArg1 = D3DTA_TFACTOR;
        State->Passes[0]->Stages[0].AlphaOp = D3DTOP_SELECTARG1;
        State->Passes[0]->Stages[0].AlphaArg1 = D3DTA_TFACTOR;
    }
    if (State->Lightmap) {
        SetStageLightmap(&State->Passes[PassIndex]->Stages[StageIndex++], State->Lightmap,
            LightmapFirst);
    }
    if (State->UseStaticLighting || State->UseDynamicLighting) {
        FD3DStageState *Stage = &State->Passes[PassIndex]->Stages[0];
        Stage->AlphaArg2 = D3DTA_DIFFUSE;
        Stage->ColorArg2 = D3DTA_DIFFUSE;
        Stage->ColorOp = D3DTOP_SELECTARG2;
    }
    State->Passes[0]->AlphaBlending = 0;
    State->Passes[0]->AlphaTest = AlphaTest;
    State->Passes[0]->AlphaRef = AlphaRef;
    State->Passes[0]->ZWrite = 1;
    State->Passes[0]->ZTest = 1;
    State->Passes[0]->TwoSided = ModifierInfo.TwoSided;
    if (PassIndex == 2) {
        State->Passes[1]->AlphaBlending = 0;
        State->Passes[1]->AlphaTest = 0;
        State->Passes[1]->ZWrite = 0;
        State->Passes[1]->ZTest = 2;
        State->Passes[1]->TwoSided = ModifierInfo.TwoSided;
    }
    State->Passes[PassIndex]->StagesUsed = StageIndex;
    PassIndex++;
    State->NumPasses = PassIndex;
    return 1;
}
