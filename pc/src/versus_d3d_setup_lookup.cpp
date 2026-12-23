// versus_d3d_setup_lookup.cpp -- finds the material of a class behind its modifiers, for the
// material setups
//
// The template of versus_d3d_material_lookup.cpp, for the three classes whose copies the linker
// placed among the material setups. The function's name is invented.

#define VERSUS_MATRIX_PLANES_CALLED   // retail calls the copy out of line
#include "versus_d3d_material_types.h"

/*
================
CheckMaterial

Returns the material as a T, looking through modifiers. When ModifierInfo is given, every modifier
of the chain adds its changes to it.
================
*/
template<class T> __declspec(noinline) T *CheckMaterial(FD3DRenderInterface *RI,
    UMaterial *Material, FModifierInfo *ModifierInfo, UBOOL UseFallback)
{
    T *Result = Cast<T>(UseFallback && Material ? Material->CheckFallback() : Material);
    if (Result) {
        return Result;
    }

    UModifier *Modifier =
        Cast<UModifier>(UseFallback && Material ? Material->CheckFallback() : Material);
    while (Modifier) {
        Result = Cast<T>(UseFallback && Modifier->Material ?
            Modifier->Material->CheckFallback() : Modifier->Material);
        Modifier = Cast<UModifier>(UseFallback && Modifier->Material ?
            Modifier->Material->CheckFallback() : Modifier->Material);
    }

    if (Result && ModifierInfo) {
        UBOOL FirstTexModifier = 1;

        Modifier =
            CastCalled<UModifier>(UseFallback && Material ? Material->CheckFallback() : Material);
        while (Modifier) {
            if (Modifier->VirtualSlot34() && UseFallback) {
                ModifierInfo->UsedModifier = Modifier;
            }

            UTexModifier *TexModifier = Cast<UTexModifier>(Modifier);
            if (TexModifier) {
                FMatrix *Matrix =
                    TexModifier->GetMatrix(RI->LockedViewport->Actor->Level->TimeSeconds);
                if (Matrix) {
                    ModifierInfo->ModifyTextureTransforms = 1;
                    ModifierInfo->Matrix *= *Matrix;
                }
                if (FirstTexModifier && TexModifier->TexCoordSource != 13) {
                    ModifierInfo->ModifyTextureTransforms = 1;
                    ModifierInfo->TexCoordSource = TexModifier->TexCoordSource;
                    ModifierInfo->TexCoordCount = TexModifier->TexCoordCount;
                    ModifierInfo->TexCoordProjected = TexModifier->TexCoordProjected;
                    FirstTexModifier = 0;
                }
            }

            UFinalBlend *FinalBlend = Cast<UFinalBlend>(Modifier);
            if (FinalBlend) {
                ModifierInfo->ModifyFramebufferBlending = 1;
                ModifierInfo->FrameBufferBlending = FinalBlend->FrameBufferBlending;
                ModifierInfo->ZWrite = FinalBlend->ZWrite;
                ModifierInfo->ZTest = FinalBlend->ZTest;
                ModifierInfo->AlphaTest = FinalBlend->AlphaTest;
                ModifierInfo->TwoSided = FinalBlend->TwoSided;
                ModifierInfo->AlphaRef = FinalBlend->AlphaRef;
            }

            UColorModifier *ColorModifier = Cast<UColorModifier>(Modifier);
            if (ColorModifier) {
                ModifierInfo->ModifyColor = 1;
                ModifierInfo->AlphaBlend |= ColorModifier->AlphaBlend;
                ModifierInfo->TwoSided |= ColorModifier->RenderTwoSided;
                ModifierInfo->Color = ColorModifier->Color;
            }

            UOpacityModifier *OpacityModifier = Cast<UOpacityModifier>(Modifier);
            if (OpacityModifier) {
                ModifierInfo->ModifyOpacity = 1;
                ModifierInfo->Opacity = OpacityModifier->Opacity;
                ModifierInfo->OpacityOverrideTexModifier = OpacityModifier->bOverrideTexModifier;
            }

            Modifier = Cast<UModifier>(UseFallback && Modifier->Material ?
            Modifier->Material->CheckFallback() : Modifier->Material);
        }
    }
    return Result;
}

// Scaffolding for the link, not part of the unit.
UMaterial *Driver_CheckSetupMaterial(FD3DRenderInterface *RI, UMaterial *Material,
    FModifierInfo *Info)
{
    UMaterial *Result = CheckMaterial<UShader>(RI, Material, Info, 1);
    if (!Result) {
        Result = CheckMaterial<ULitSpecularMaterial>(RI, Material, Info, 1);
    }
    if (!Result) {
        Result = CheckMaterial<UProjectorMaterial>(RI, Material, Info, 1);
    }
    if (!Result) {
        Result = CheckMaterial<UShader>(RI, Material, Info, 0);
    }
    if (!Result) {
        Result = CheckMaterial<ULitSpecularMaterial>(RI, Material, Info, 0);
    }
    if (!Result) {
        Result = CheckMaterial<UProjectorMaterial>(RI, Material, Info, 0);
    }
    return Result;
}
