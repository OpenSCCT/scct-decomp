// versus_d3d_setup_emf_materials.cpp -- the materials of the EMF vision's setups
//
// Class and member names are invented unless a comment says otherwise.

#define VERSUS_MATRIX_PLANES_CALLED   // retail calls the copy out of line
#include "versus_d3d_vision_modifiers.h"

// The bitmap of one channel: a material can have a list of textures or a single one for all.
__forceinline UBitmapMaterial *GetEMFBitmap(FD3DRenderInterface *RI, UMaterial *EMFTexture,
    BYTE Channel, FModifierInfo &ModifierInfo)
{
    UEMFChannelTextures *Channels = CastCalled<UEMFChannelTextures>(EMFTexture);
    if (Channels) {
        if (Channels->EMFTextures.Num() > Channel) {
            return CheckMaterial<UBitmapMaterial>(RI, Channels->EMFTextures(Channel),
                &ModifierInfo, 0);
        } else {
            return 0;
        }
    } else {
        return CheckMaterial<UBitmapMaterial>(RI, EMFTexture, &ModifierInfo, 0);
    }
}

// The third stage takes the material's EMF texture, if it has one: the color is multiplied with it.
__forceinline UBOOL SetEMFStage(FD3DSetup68 *Setup, FD3DRenderInterface *RI, UMaterial *&Material,
    FD3DMaterialState *Pass, FModifierInfo &ModifierInfo)
{
    UBOOL Invert = 0;
    if (Setup->unk_4) {
        return 0;
    }
    UHeatTextureModifier *HeatModifier = CastCalled<UHeatTextureModifier>(Material);
    if (HeatModifier) {
        Material = HeatModifier->Material;
    }
    UEMFTextureModifier *EMFModifier = CastCalled<UEMFTextureModifier>(Material);
    USpecialVisionTextureModifier *VisionModifier =
        CastCalled<USpecialVisionTextureModifier>(Material);
    UBitmapMaterial *Bitmap;
    if (EMFModifier && EMFModifier->EMFIsOn) {
        Bitmap = GetEMFBitmap(RI, EMFModifier->EMFTexture, Setup->unk_5, ModifierInfo);
    } else if (VisionModifier && VisionModifier->EMFIsOn) {
        Bitmap = GetEMFBitmap(RI, VisionModifier->EMFTexture, Setup->unk_5, ModifierInfo);
        Invert = VisionModifier->bInvertEMFTexture;
    } else {
        Bitmap = 0;
    }
    if (!Bitmap) {
        return 0;
    }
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
    return 1;
}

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
            FModifierInfoCalled ModifierInfo;
            Pass->Stages[0].AlphaArg1 = D3DTA_TEXTURE;
            if (!SetEMFStage(this, RI, Material, Pass, ModifierInfo)) {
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

// The same with the alpha multiplied and the color kept.
__forceinline UBOOL SetEMFStage(FD3DSetup70 *Setup, FD3DRenderInterface *RI, UMaterial *&Material,
    FD3DMaterialState *Pass, FModifierInfo &ModifierInfo)
{
    UBOOL Invert = 0;
    if (Setup->unk_4) {
        return 0;
    }
    UHeatTextureModifier *HeatModifier = Cast<UHeatTextureModifier>(Material);
    if (HeatModifier) {
        Material = HeatModifier->Material;
    }
    UEMFTextureModifier *EMFModifier = Cast<UEMFTextureModifier>(Material);
    USpecialVisionTextureModifier *VisionModifier =
        Cast<USpecialVisionTextureModifier>(Material);
    UBitmapMaterial *Bitmap;
    if (EMFModifier && EMFModifier->EMFIsOn) {
        Bitmap = GetEMFBitmap(RI, EMFModifier->EMFTexture, Setup->unk_5, ModifierInfo);
    } else if (VisionModifier && VisionModifier->EMFIsOn) {
        Bitmap = GetEMFBitmap(RI, VisionModifier->EMFTexture, Setup->unk_5, ModifierInfo);
        Invert = VisionModifier->bInvertEMFTexture;
    } else {
        Bitmap = 0;
    }
    if (!Bitmap) {
        return 0;
    }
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
    return 1;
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
        FModifierInfoCalled ModifierInfo;
        if (!SetEMFStage(this, RI, Material, Pass, ModifierInfo)) {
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
