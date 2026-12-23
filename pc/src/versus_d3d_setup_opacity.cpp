// versus_d3d_setup_opacity.cpp -- how a setup that ignores the colors of a material still cuts out
// its transparent parts
//
// Class and member names are invented unless a comment says otherwise.

#define VERSUS_MATRIX_PLANES_CALLED   // retail calls the copy out of line
#include "versus_d3d_setup_classes.h"

/*
================
FD3DFixedFunctionSetup::SetOpacityStage

Reduces the material to the alpha test, the side test and the first stage of one pass.
================
*/
void FD3DFixedFunctionSetup::SetOpacityStage(FD3DRenderInterface *RI, UMaterial *Material,
    FD3DMaterialState *Pass)
{
    FModifierInfo ModifierInfo;
    char AlphaTest = 0;
    BYTE AlphaRef = 0;

    UShader *Shader = CheckMaterial<UShader>(RI, Material, &ModifierInfo, 1);
    if (Shader) {
        FModifierInfoCalled OpacityInfo;
        UBitmapMaterial *Opacity = 0;

        if (ModifierInfo.ModifyFramebufferBlending) {
            if (ModifierInfo.AlphaTest) {
                AlphaRef = ModifierInfo.AlphaRef;
                if (ModifierInfo.ModifyOpacity) {
                    Opacity = CheckMaterial<UBitmapMaterial>(RI, ModifierInfo.Opacity,
                        &OpacityInfo, 0);
                } else {
                    Opacity = CheckMaterial<UBitmapMaterial>(RI, Shader->Opacity, &OpacityInfo, 0);
                }
            }
        } else if (Shader->OutputBlending == OB_Normal && ModifierInfo.Opacity) {
            Opacity = CheckMaterial<UBitmapMaterial>(RI, ModifierInfo.Opacity, &OpacityInfo, 0);
            AlphaRef = 0;
        } else if (Shader->OutputBlending == OB_Masked) {
            if (ModifierInfo.ModifyOpacity) {
                Opacity = CheckMaterial<UBitmapMaterial>(RI, ModifierInfo.Opacity,
                    &OpacityInfo, 0);
            } else {
                Opacity = CheckMaterial<UBitmapMaterial>(RI, Shader->Opacity, &OpacityInfo, 0);
            }
            if (!Opacity) {
                Opacity = CheckMaterial<UBitmapMaterial>(RI, Shader->Diffuse, &OpacityInfo, 0);
            }
            AlphaRef = 0x7f;
        }
        if (Opacity) {
            AlphaTest = 1;
            RI->SetStageTexture(Opacity, &Pass->Stages[0]);
            RI->SetStageTransform(&Pass->Stages[0], &OpacityInfo);
        }

        if (ModifierInfo.ModifyColor) {
            Pass->TwoSided = ModifierInfo.TwoSided;
        } else if (ModifierInfo.ModifyFramebufferBlending) {
            Pass->TwoSided = Shader->TwoSided;
        } else {
            Pass->TwoSided = Shader->TwoSided;
        }
    } else {
        ULitSpecularMaterial *LitSpecular =
            CheckMaterial<ULitSpecularMaterial>(RI, Material, &ModifierInfo, 1);
        if (LitSpecular) {
            SetOpacityStage(RI, LitSpecular->Diffuse, Pass);
            Pass->TwoSided = LitSpecular->TwoSided;
        } else {
            UMaterial *Current = Material ? Material->CheckFallback() : 0;
            UModifier *Modifier = Cast<UModifier>(Current);
            UBOOL FirstTexModifier = 1;
            UBOOL FoundColorModifier = 0;
            Pass->TwoSided = 0;

            UFinalBlend *FinalBlend = Cast<UFinalBlend>(Modifier);
            while (Modifier) {
                UTexModifier *TexModifier = Cast<UTexModifier>(Modifier);
                if (TexModifier) {
                    FMatrix *Matrix =
                        TexModifier->GetMatrix(RI->LockedViewport->Actor->Level->TimeSeconds);
                    if (Matrix) {
                        ModifierInfo.ModifyTextureTransforms = 1;
                        ModifierInfo.Matrix *= *Matrix;
                    }
                    if (FirstTexModifier && TexModifier->TexCoordSource != 13) {
                        ModifierInfo.ModifyTextureTransforms = 1;
                        ModifierInfo.TexCoordSource = TexModifier->TexCoordSource;
                        ModifierInfo.TexCoordCount = TexModifier->TexCoordCount;
                        ModifierInfo.TexCoordProjected = TexModifier->TexCoordProjected;
                        FirstTexModifier = 0;
                    }
                }

                if (!FinalBlend) {
                    FinalBlend = Cast<UFinalBlend>(Modifier);
                    if (FinalBlend) {
                        Pass->TwoSided = FinalBlend->TwoSided;
                        AlphaTest = FinalBlend->AlphaTest;
                        AlphaRef = FinalBlend->AlphaRef;
                    }
                }

                UColorModifier *ColorModifier = Cast<UColorModifier>(Modifier);
                if (ColorModifier) {
                    Pass->TwoSided |= ColorModifier->RenderTwoSided;
                    FoundColorModifier = 1;
                }

                Current = Modifier->Material ? Modifier->Material->CheckFallback() : 0;
                Modifier = Cast<UModifier>(Current);
            }

            if (!FinalBlend) {
                UTexture *Texture = CastCalled<UTexture>(Current);
                if (Texture) {
                    if (Texture->bMasked) {
                        AlphaRef = 0x7f;
                        AlphaTest = 1;
                    } else if (Texture->bAlphaTexture) {
                        AlphaRef = 0;
                        AlphaTest = 1;
                    }
                    if (!FoundColorModifier) {
                        Pass->TwoSided = Texture->bTwoSided;
                    }
                    if (AlphaTest) {
                        RI->SetStageTexture(Texture, &Pass->Stages[0]);
                        RI->SetStageTransform(&Pass->Stages[0], &ModifierInfo);
                    }
                }
            }
        }
    }

    Pass->AlphaTest = AlphaTest;
    Pass->Stages[0].AlphaOp = D3DTOP_SELECTARG1;
    if (AlphaTest) {
        Pass->AlphaRef = AlphaRef;
    } else {
        Pass->Stages[0].Texture = 0;
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(const void *Pointer);

void Driver_setup_opacity(FD3DFixedFunctionSetup *Setup, FD3DRenderInterface *RI,
    UMaterial *Material, FD3DMaterialState *Pass)
{
    Escape(&GMalloc);
    Setup->SetOpacityStage(RI, Material, Pass);
}
