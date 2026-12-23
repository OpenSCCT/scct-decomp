// versus_d3d_setup_flat_materials.cpp -- a setup that draws a material with one texture
//
// Class and member names are invented unless a comment says otherwise.

#define VERSUS_MATRIX_PLANES_CALLED   // retail calls the copy out of line
#include "versus_d3d_setup_classes.h"
#include "versus_d3d_shadow_globals.h"

void __stdcall SetFlatStage(FD3DSetup50 *Setup, FD3DRenderInterface *RI, UMaterial *Material,
    FModifierInfo ModifierInfo);

/*
================
SetFlatBitmapStage

A member of the setup in the original. Fills one stage with a bitmap. A constant material is looked
up too, with no use of the result.
================
*/
UBOOL __stdcall SetFlatBitmapStage(FD3DSetup50 *Setup, FD3DRenderInterface *RI, UMaterial *Material,
    INT &PassIndex, INT &StageIndex, INT &ExtraStages, FModifierInfo ModifierInfo,
    UBOOL InvertAlpha)
{
    INT MaxTextures = RI->RenDev->MaxSimultaneousTextures;
    if (!Material) {
        return 0;
    }

    UBitmapMaterial *Bitmap = CheckMaterial<UBitmapMaterial>(RI, Material, &ModifierInfo, 0);
    if (Bitmap) {
        if (StageIndex >= MaxTextures + ExtraStages) {
            return 0;
        }
        RI->SetStageTexture(Bitmap, &RI->CurrentState->Passes[PassIndex]->Stages[StageIndex]);
        RI->CurrentState->Passes[PassIndex]->Stages[StageIndex].AlphaArg1 =
            InvertAlpha ? D3DTA_TEXTURE | D3DTA_COMPLEMENT : D3DTA_TEXTURE;
        RI->CurrentState->Passes[PassIndex]->Stages[StageIndex].AlphaOp = D3DTOP_SELECTARG1;
        RI->CurrentState->Passes[PassIndex]->Stages[StageIndex].ColorArg1 = D3DTA_TEXTURE;
        RI->CurrentState->Passes[PassIndex]->Stages[StageIndex].ColorOp = D3DTOP_SELECTARG1;
        RI->SetStageTransform(&RI->CurrentState->Passes[PassIndex]->Stages[StageIndex],
            &ModifierInfo);
        StageIndex++;
        return 1;
    }
    UConstantMaterial *Constant =   // NOTE: original looks for this and never uses it
        CheckMaterial<UConstantMaterial>(RI, Material, &ModifierInfo, 0);
    return 0;
}

/*
================
FD3DSetup50::SetMaterial

The bitmap of the material, or of a shader's diffuse color, in the stage after the light's.
================
*/
void FD3DSetup50::SetMaterial(FD3DRenderInterface *RI, UMaterial *Material, INT *NumPasses)
{
    if (NumPasses) {
        *NumPasses = RI->CurrentState->NumPasses;
    }
    if (!Material || !RI->unk_2b354) {
        Material = Cast<UMaterial>(UMaterial::StaticClass()->GetDefaultObject())->DefaultMaterial;
    }

    INT Stage = GShadowMapFormat == 0x15 ? 5 : 3;
    RI->CurrentState->Passes[0]->Stages[Stage].TextureTransformFlags = D3DTTFF_COUNT2;
    RI->CurrentState->Passes[0]->Stages[Stage].TexCoordIndex = 0;
    RI->CurrentState->Passes[0]->Stages[Stage].UseMatrix = 0;

    FModifierInfo ModifierInfo;
    Material->CheckFallback()->VirtualSlot25(RI->LockedViewport->Actor->Level->TimeSeconds);
    UBitmapMaterial *Bitmap = CheckMaterial<UBitmapMaterial>(RI, Material, &ModifierInfo, 1);
    if (Bitmap) {
        SetFlatStage(this, RI, Bitmap, ModifierInfo);
    } else {
        UShader *Shader = CheckMaterial<UShader>(RI, Material, &ModifierInfo, 1);
        if (Shader) {
            UBitmapMaterial *Diffuse =
                CheckMaterial<UBitmapMaterial>(RI, Shader->Diffuse, &ModifierInfo, 1);
            if (Diffuse) {
                SetFlatStage(this, RI, Diffuse, ModifierInfo);
            } else {
                RI->CurrentState->Passes[0]->Stages[Stage].Texture = RI->CacheTexture(
                    RI->LockedViewport->Actor->Level->DefaultTexture->Get(
                    RI->LockedViewport->CurrentTime, RI->LockedViewport)->GetRenderInterface());
                RI->CurrentState->Passes[0]->StagesUsed = Stage + 1;
            }
        } else {
            UConstantMaterial *Constant =
                CheckMaterial<UConstantMaterial>(RI, Material, &ModifierInfo, 1);
            if (Constant) {
                SetFlatStage(this, RI, Constant, ModifierInfo);
            }
        }
    }
    RI->CurrentState->unk_558 = 0;
    if (Material->bEchelonLightThrough) {
        RI->RenDev->DeferredState.LightEnabled[1] = 1;
        RI->CurrentState->LightEnabled[1] = 1;
        RI->CurrentState->Passes[0]->TwoSided = 1;
    } else {
        RI->RenDev->DeferredState.LightEnabled[1] = 0;
        RI->CurrentState->LightEnabled[1] = 0;
        RI->CurrentState->Passes[0]->TwoSided = 0;
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(const void *Pointer);

void Driver_setup_flat(FD3DMaterialSetup **Setups)
{
    Escape(&GMalloc);
    Setups[0] = new(L"D3DMaterialState") FD3DSetup50;
}
