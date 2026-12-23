// versus_d3d_setup_emf_materials.cpp -- the materials of the EMF vision's setups
//
// Class and member names are invented unless a comment says otherwise.

#define VERSUS_MATRIX_PLANES_CALLED   // retail calls the copy out of line
#include "versus_d3d_vision_modifiers.h"

/*
================
FD3DSetup68::SetMaterial

A material that hides in the EMF vision only writes its depth.
================
*/
void FD3DSetup68::SetMaterial(FD3DRenderInterface *RI, UMaterial *Material, INT *NumPasses)
{
    FD3DMaterialState *Pass = RI->CurrentState->Passes[0];
    Pass->AlphaTest = 0;
    Pass->AlphaBlending = 0;
    Pass->Stages[0].TexCoordIndex = 0;
    Pass->Stages[0].TextureTransformFlags = D3DTTFF_COUNT2;
    Pass->Stages[0].UseMatrix = 0;
    Pass->Stages[0].Texture = 0;
    Pass->Stages[1].ColorOp = D3DTOP_MODULATE;
    Pass->Stages[2].UseMatrix = 0;
    if (Material) {
        if (Material->bHideInEMFVision) {
            Pass->AlphaTest = 1;
            Pass->Stages[0].AlphaArg1 = D3DTA_TFACTOR;
            Pass->StagesUsed = 2;
        } else {
            FModifierInfo ModifierInfo;
            Pass->Stages[0].AlphaArg1 = D3DTA_TEXTURE;
            UBOOL Invert = 0;
            UBitmapMaterial *Bitmap = 0;
            if (!unk_4) {
                UHeatTextureModifier *HeatModifier = Cast<UHeatTextureModifier>(Material);
                if (HeatModifier) {
                    Material = HeatModifier->Material;
                }
                UEMFTextureModifier *EMFModifier = Cast<UEMFTextureModifier>(Material);
                USpecialVisionTextureModifier *VisionModifier =
                    Cast<USpecialVisionTextureModifier>(Material);
                if (EMFModifier && EMFModifier->EMFIsOn) {
                    // one texture for each channel, or a single one for all
                    UEMFChannelTextures *Channels =
                        Cast<UEMFChannelTextures>(EMFModifier->EMFTexture);
                    if (Channels) {
                        if (Channels->EMFTextures.Num() > unk_5) {
                            Bitmap = CheckMaterial<UBitmapMaterial>(RI, Channels->EMFTextures(unk_5),
                                &ModifierInfo, 0);
                        } else {
                            Bitmap = 0;
                        }
                    } else {
                        Bitmap = CheckMaterial<UBitmapMaterial>(RI, EMFModifier->EMFTexture,
                            &ModifierInfo, 0);
                    }
                } else if (VisionModifier && VisionModifier->EMFIsOn) {
                    // one texture for each channel, or a single one for all
                    UEMFChannelTextures *Channels =
                        Cast<UEMFChannelTextures>(VisionModifier->EMFTexture);
                    if (Channels) {
                        if (Channels->EMFTextures.Num() > unk_5) {
                            Bitmap = CheckMaterial<UBitmapMaterial>(RI, Channels->EMFTextures(unk_5),
                                &ModifierInfo, 0);
                        } else {
                            Bitmap = 0;
                        }
                    } else {
                        Bitmap = CheckMaterial<UBitmapMaterial>(RI, VisionModifier->EMFTexture,
                            &ModifierInfo, 0);
                    }
                    Invert = VisionModifier->bInvertEMFTexture;
                }
            }
            if (Bitmap) {
                FD3DStageState *Stage = &Pass->Stages[2];
                RI->SetStageTexture(Bitmap, Stage);
                RI->SetStageTransform(Stage, &ModifierInfo);
                Pass->Stages[2].ColorOp = D3DTOP_MODULATE;
                Pass->Stages[2].ColorArg1 = D3DTA_CURRENT;
                Pass->Stages[2].ColorArg2 = D3DTA_TEXTURE;
                if (Invert) {
                    Pass->Stages[2].ColorArg2 = D3DTA_TEXTURE | D3DTA_COMPLEMENT;
                }
                Pass->Stages[2].AlphaOp = D3DTOP_SELECTARG1;
                Pass->Stages[2].AlphaArg1 = D3DTA_CURRENT;
                Pass->Stages[2].AlphaArg2 = D3DTA_TEXTURE;
                Pass->StagesUsed = 3;
                Pass->Stages[1].ColorOp = D3DTOP_SELECTARG1;
            } else {
                Pass->StagesUsed = 2;
                SetOpacityStage(RI, Material, Pass);
            }
        }
    }
    if (!Pass->Stages[0].Texture) {
        Pass->Stages[0].ColorOp = D3DTOP_SELECTARG1;
        Pass->Stages[0].Texture = RI->CacheTexture(
            RI->LockedViewport->Actor->Level->DefaultTexture->Get(RI->LockedViewport->CurrentTime,
            RI->LockedViewport)->GetRenderInterface());
    }
    if (NumPasses) {
        *NumPasses = RI->CurrentState->NumPasses;
    }
    RI->CurrentState->unk_558 = 0;
}

/*
================
FD3DSetup70::SetMaterial

As FD3DSetup68, for the setup that draws with the alpha.
================
*/
void FD3DSetup70::SetMaterial(FD3DRenderInterface *RI, UMaterial *Material, INT *NumPasses)
{
    FD3DMaterialState *Pass = RI->CurrentState->Passes[0];
    Pass->AlphaTest = 0;
    Pass->Stages[0].Texture = 0;
    Pass->Stages[0].TexCoordIndex = 0;
    Pass->Stages[0].TextureTransformFlags = D3DTTFF_COUNT2;
    Pass->Stages[0].UseMatrix = 0;
    if (Material) {
        FModifierInfo ModifierInfo;
        UBOOL Invert = 0;
        UBitmapMaterial *Bitmap = 0;
        if (!unk_4) {
            UHeatTextureModifier *HeatModifier = Cast<UHeatTextureModifier>(Material);
            if (HeatModifier) {
                Material = HeatModifier->Material;
            }
            UEMFTextureModifier *EMFModifier = Cast<UEMFTextureModifier>(Material);
            USpecialVisionTextureModifier *VisionModifier =
                Cast<USpecialVisionTextureModifier>(Material);
            if (EMFModifier && EMFModifier->EMFIsOn) {
                // one texture for each channel, or a single one for all
                UEMFChannelTextures *Channels =
                    Cast<UEMFChannelTextures>(EMFModifier->EMFTexture);
                if (Channels) {
                    if (Channels->EMFTextures.Num() > unk_5) {
                        Bitmap = CheckMaterial<UBitmapMaterial>(RI, Channels->EMFTextures(unk_5),
                            &ModifierInfo, 0);
                    } else {
                        Bitmap = 0;
                    }
                } else {
                    Bitmap = CheckMaterial<UBitmapMaterial>(RI, EMFModifier->EMFTexture,
                        &ModifierInfo, 0);
                }
            } else if (VisionModifier && VisionModifier->EMFIsOn) {
                // one texture for each channel, or a single one for all
                UEMFChannelTextures *Channels =
                    Cast<UEMFChannelTextures>(VisionModifier->EMFTexture);
                if (Channels) {
                    if (Channels->EMFTextures.Num() > unk_5) {
                        Bitmap = CheckMaterial<UBitmapMaterial>(RI, Channels->EMFTextures(unk_5),
                            &ModifierInfo, 0);
                    } else {
                        Bitmap = 0;
                    }
                } else {
                    Bitmap = CheckMaterial<UBitmapMaterial>(RI, VisionModifier->EMFTexture,
                        &ModifierInfo, 0);
                }
                Invert = VisionModifier->bInvertEMFTexture;
            }
        }
        if (Bitmap) {
            FD3DStageState *Stage = &Pass->Stages[2];
            RI->SetStageTexture(Bitmap, Stage);
            RI->SetStageTransform(Stage, &ModifierInfo);
            Pass->Stages[2].ColorOp = D3DTOP_SELECTARG1;
            Pass->Stages[2].ColorArg1 = D3DTA_CURRENT;
            Pass->Stages[2].ColorArg2 = D3DTA_TEXTURE;
            if (Invert) {
                Pass->Stages[2].ColorArg2 = D3DTA_TEXTURE | D3DTA_COMPLEMENT;
            }
            Pass->Stages[2].AlphaOp = D3DTOP_MODULATE;
            Pass->Stages[2].AlphaArg1 = D3DTA_CURRENT;
            Pass->Stages[2].AlphaArg2 = D3DTA_TEXTURE;
            Pass->StagesUsed = 3;
            Pass->Stages[1].ColorOp = D3DTOP_SELECTARG1;
            Pass->Stages[1].AlphaOp = D3DTOP_SELECTARG2;
        } else {
            Pass->StagesUsed = 2;
            SetOpacityStage(RI, Material, Pass);
            Pass->Stages[0].AlphaOp = D3DTOP_SELECTARG1;
            Pass->Stages[0].AlphaArg1 = D3DTA_TEXTURE;
            Pass->Stages[1].AlphaOp = Pass->AlphaTest ? D3DTOP_MODULATE : D3DTOP_SELECTARG2;
        }
    }
    if (!Pass->Stages[0].Texture) {
        Pass->Stages[0].ColorOp = D3DTOP_SELECTARG1;
        Pass->Stages[0].Texture = RI->CacheTexture(
            RI->LockedViewport->Actor->Level->DefaultTexture->Get(RI->LockedViewport->CurrentTime,
            RI->LockedViewport)->GetRenderInterface());
    }
    if (NumPasses) {
        *NumPasses = RI->CurrentState->NumPasses;
    }
    RI->CurrentState->unk_558 = 0;
}

// Scaffolding for the link, not part of the unit.
void Escape(const void *Pointer);

void Driver_setup_emf(FD3DMaterialSetup **Setups)
{
    Escape(&GMalloc);
    Setups[0] = new(L"D3DMaterialState") FD3DSetup68;
    Setups[1] = new(L"D3DMaterialState") FD3DSetup70;
}
