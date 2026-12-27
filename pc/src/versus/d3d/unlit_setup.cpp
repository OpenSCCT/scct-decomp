// unlit_setup.cpp -- the material setup without lights: a material becomes passes that
// blend over what is already drawn
//
// The names of the functions and of the locals are invented.

#include "unlit_setup.h"
#include "../math/identity_matrix.h"

/*
================
UnnamedMaterialSetup_10c0bec8::SetMaterial

Turns the material into passes. When its class cannot be drawn on this card, the material falls back
to a simpler one and the setup starts again. Fog that was suspended becomes a last pass that blends
the fog's color in by the distance from the camera.
================
*/
void UnnamedMaterialSetup_10c0bec8::SetMaterial(FD3DRenderInterface *RI, UMaterial *Material,
    INT *NumPasses)
{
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
        Material = GetDefault<UMaterial>()->DefaultMaterial;
    }

    RI->CurrentState->Passes[0] = RI->MaterialStates.Get(&RI->DefaultMaterialState);

    UBOOL UsedShader = 0;
    // The shipped editor reads this from the viewport here. It is constant in the retail program,
    // where only the alignment behind the loop is left of the second way out below.
    UBOOL UseFallback = 1;
    FModifierInfo ModifierInfo;

    for (;;) {
        // The material behind the modifiers, whatever its class.
        UMaterial *Rendered;
        UBOOL Result;

        if ((Rendered = CheckMaterial<UBitmapMaterial>(RI, Material, &ModifierInfo, UseFallback)) != 0) {
            Result = RI->SetBitmapMaterial(Rendered, ModifierInfo);
        } else if ((Rendered = CheckMaterial<ULitSpecularMaterial>(RI, Material, &ModifierInfo,
                    UseFallback)) != 0) {
            ULitSpecularMaterial *LitSpecular = (ULitSpecularMaterial *)Rendered;
            Result = SetLitSpecularMaterial(RI, LitSpecular, ModifierInfo);
            if (LitSpecular->SelfIllumination) {
                FModifierInfo StageInfo = ModifierInfo;
                UBitmapMaterial *Light = CheckMaterial<UBitmapMaterial>(RI,
                    LitSpecular->SelfIllumination, &StageInfo, 0);
                if (Light) {
                    RI->CurrentState->NumPasses = 2;
                    RI->CurrentState->Passes[1] =
                        RI->MaterialStates.Get(&RI->DefaultMaterialState);
                    RI->CurrentState->Passes[1]->ZWrite = 0;
                    // The byte in all four channels of the texture factor.
                    RI->CurrentState->Passes[1]->TextureFactor =
                        (((((RI->unk_104 << 8) | RI->unk_104) << 8) | RI->unk_104) << 8) |
                        RI->unk_104;
                    RI->SetStageTexture(Light, &RI->CurrentState->Passes[1]->Stages[0]);
                    RI->CurrentState->Passes[1]->Stages[0].AlphaArg1 = D3DTA_TEXTURE;
                    RI->CurrentState->Passes[1]->Stages[0].AlphaOp = D3DTOP_SELECTARG1;
                    RI->CurrentState->Passes[1]->Stages[0].ColorArg1 = D3DTA_TEXTURE;
                    RI->CurrentState->Passes[1]->Stages[0].ColorArg2 = D3DTA_TFACTOR;
                    RI->CurrentState->Passes[1]->Stages[0].ColorOp = D3DTOP_MODULATE;
                    RI->SetStageTransform(&RI->CurrentState->Passes[1]->Stages[0], &StageInfo);
                    RI->CurrentState->Passes[1]->TwoSided = RI->CurrentState->Passes[0]->TwoSided;
                    RI->CurrentState->Passes[1]->SrcBlend = D3DBLEND_SRCALPHA;
                    RI->CurrentState->Passes[1]->DestBlend = D3DBLEND_INVSRCALPHA;
                    RI->CurrentState->Passes[1]->AlphaBlending = 1;
                    RI->CurrentState->Passes[1]->StagesUsed = 1;
                    if (LitSpecular->SelfIlluminationMask != LitSpecular->SelfIllumination) {
                        StageInfo = ModifierInfo;
                        UBitmapMaterial *Mask = CheckMaterial<UBitmapMaterial>(RI,
                            LitSpecular->SelfIlluminationMask, &StageInfo, 0);
                        if (Mask) {
                            FD3DStageState *Stage = &RI->CurrentState->Passes[1]->Stages[1];
                            RI->SetStageTexture(Mask, Stage);
                            Stage->AlphaArg1 = D3DTA_TEXTURE;
                            Stage->AlphaArg2 = D3DTA_CURRENT;
                            Stage->AlphaOp = D3DTOP_SELECTARG1;
                            Stage->ColorArg2 = D3DTA_CURRENT;
                            Stage->ColorOp = D3DTOP_SELECTARG2;
                            RI->SetStageTransform(&RI->CurrentState->Passes[1]->Stages[1],
                                &StageInfo);
                            RI->CurrentState->Passes[1]->StagesUsed = 2;
                        }
                    }
                }
            }
        } else if ((Rendered = CheckMaterial<UShader>(RI, Material, &ModifierInfo, UseFallback)) != 0) {
            Result = SetShaderMaterial(RI, (UShader *)Rendered, ModifierInfo);
            UsedShader = 1;
        } else if ((Rendered = CheckMaterial<UCombiner>(RI, Material, &ModifierInfo, UseFallback)) != 0) {
            Result = RI->SetBitmapMaterial(Rendered, ModifierInfo);
        } else if ((Rendered = CheckMaterial<UParticleMaterial>(RI, Material, &ModifierInfo,
                    UseFallback)) != 0) {
            Result = RI->SetParticleMaterial((UParticleMaterial *)Rendered, ModifierInfo);
        } else if ((Rendered = CheckMaterial<UProjectorMaterial>(RI, Material, &ModifierInfo,
                    UseFallback)) != 0) {
            Result = RI->SetProjectorMaterial((UProjectorMaterial *)Rendered, ModifierInfo);
        } else if ((Rendered = CheckMaterial<UConstantMaterial>(RI, Material, &ModifierInfo,
                    UseFallback)) != 0) {
            Result = RI->SetBitmapMaterial(Rendered, ModifierInfo);
        } else {
            break;
        }
        if (UseFallback) {
            if (Result) {
                break;
            }

            if (ModifierInfo.UsedModifier) {
                ModifierInfo.UsedModifier->UseFallback = 1;
            } else if (Rendered->HasFallback()) {
                Rendered->UseFallback = 1;
            } else {
                Material = GetDefault<UMaterial>()->DefaultMaterial;
            }

            for (INT i = 0; RI->CurrentState->Passes[i]; i++) {
                FD3DMaterialState *Pass = RI->CurrentState->Passes[i];
                RI->MaterialStates.AddItem(Pass);
                RI->CurrentState->Passes[i] = 0;
            }
            RI->CurrentState->Passes[0] = RI->MaterialStates.Get(&RI->DefaultMaterialState);
            RI->CurrentState->NumPasses = 1;
        } else {
            if (!Result) {
                for (INT i = 0; RI->CurrentState->Passes[i]; i++) {
                    FD3DMaterialState *Pass = RI->CurrentState->Passes[i];
                    RI->MaterialStates.AddItem(Pass);
                    RI->CurrentState->Passes[i] = 0;
                }
                RI->CurrentState->Passes[0] = RI->MaterialStates.Get(&RI->DefaultMaterialState);
                RI->CurrentState->NumPasses = 1;
            }
            break;
        }
    }

    if (!UsedShader) {
        RI->CurrentState->Passes[0]->AlphaBlending = 1;
        RI->CurrentState->Passes[0]->SrcBlend = D3DBLEND_DESTCOLOR;
        if (RI->CurrentState->LightingModulate2X) {
            RI->CurrentState->Passes[0]->DestBlend = D3DBLEND_SRCCOLOR;
        } else {
            RI->CurrentState->Passes[0]->DestBlend = D3DBLEND_ZERO;
        }
        RI->CurrentState->Passes[0]->ZWrite = 0;
        RI->CurrentState->Passes[0]->ZTest = 2;
    }

    if (RI->CurrentState->SavedFogEnabled && RI->CurrentState->NumPasses < 8) {
        INT PassIndex = RI->CurrentState->NumPasses++;
        RI->CurrentState->Passes[PassIndex] =
            RI->MaterialStates.Get(&RI->DefaultMaterialState);
        FD3DMaterialState *Pass = RI->CurrentState->Passes[PassIndex];
        Pass->ZWrite = 0;
        Pass->AlphaTest = 0;
        Pass->AlphaBlending = 1;
        Pass->SrcBlend = D3DBLEND_SRCALPHA;
        Pass->DestBlend = D3DBLEND_INVSRCALPHA;
        Pass->ZTest = 2;
        Pass->PixelShader = RI->RenDev->FogShader;
        Pass->PixelShaderConstants[0] = FPlane(RI->CurrentState->SavedFogColor.R / 255.f,
            RI->CurrentState->SavedFogColor.G / 255.f, RI->CurrentState->SavedFogColor.B / 255.f,
            255.f);
        Pass->NumPixelShaderConstants = 1;
        Pass->StagesUsed = 1;
        FLOAT Scale = 1.f / (RI->CurrentState->FogEnd - RI->CurrentState->FogStart);
        Pass->Stages[0].Matrix = FMatrix(1, 0, 0, 0, 0, 1, 0, 0, 0, 0, Scale, 0,
            0, 0, -RI->CurrentState->FogStart * Scale, 1);
        Pass->Stages[0].UseMatrix = 1;
        Pass->Stages[0].TexCoordIndex = D3DTSS_TCI_CAMERASPACEPOSITION;
        Pass->Stages[0].TextureTransformFlags = D3DTTFF_COUNT3;
        Pass->Stages[0].Texture = 0;
    }

    if (NumPasses) {
        *NumPasses = RI->CurrentState->NumPasses;
    }
    RI->CurrentState->unk_558 = 0;
}

// Scaffolding for the link, not part of the unit.
void Escape(const void *Pointer);

void Driver_unlit_setup(UnnamedMaterialSetup_10c0bec8 **Setups)
{
    Escape(&GMalloc);
    Escape(&GIdentityMatrix);
    Setups[0] = new(L"D3DMaterialState") UnnamedMaterialSetup_10c0bec8;
}
