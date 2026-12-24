// setup_heat.cpp -- the materials of the heat vision's setups
//
// Class and member names are invented unless a comment says otherwise.

#include "vision_modifiers.h"

// The script's names, from ParticleEmitter: the emitter's DrawStyle ends up in the material's
// ParticleBlending.
enum EParticleDrawStyle {
    PTDS_Regular,
    PTDS_AlphaBlend,
    PTDS_Modulated,
    PTDS_Translucent,
    PTDS_AlphaModulate_MightNotFogCorrectly,
    PTDS_Darken,
    PTDS_Brighten
};

/*
================
FD3DSetup2c::SetParticleStages

The blending of the pass and the stages of a particle material. Two textures and the vertex alpha
between them blend one frame of the particle into the next.
================
*/
void FD3DSetup2c::SetParticleStages(FD3DRenderInterface *RI,
    UParticleMaterial *ParticleMaterial, FModifierInfo ModifierInfo)
{
    FD3DMaterialState *Pass = RI->CurrentState->Passes[0];
    INT NumProjectors = ParticleMaterial->AcceptsProjectors ? ParticleMaterial->NumProjectors : 0;
    UBOOL Modulated = 0;
    INT StageIndex;

    if (ParticleMaterial->BlendBetweenSubdivisions && NumProjectors) {
        if (RI->RenDev->MaxSimultaneousTextures == 2) {
            ParticleMaterial->BlendBetweenSubdivisions = 0;
        }
    }

    switch (ParticleMaterial->ParticleBlending) {
    case PTDS_Regular:
        Pass->SrcBlend = D3DBLEND_ONE;
        Pass->DestBlend = D3DBLEND_ZERO;
        Pass->AlphaBlending = 0;
        break;
    case PTDS_AlphaBlend:
        Pass->SrcBlend = D3DBLEND_SRCALPHA;
        Pass->DestBlend = D3DBLEND_INVSRCALPHA;
        Pass->AlphaBlending = 1;
        break;
    case PTDS_AlphaModulate_MightNotFogCorrectly:
        Pass->SrcBlend = D3DBLEND_ONE;
        Pass->DestBlend = D3DBLEND_INVSRCALPHA;
        Pass->AlphaBlending = 1;
        Pass->OverrideFogColor = 1;
        Pass->FogColor = FColor(0, 0, 0, 0);
        break;
    case PTDS_Modulated:
        Pass->SrcBlend = D3DBLEND_DESTCOLOR;
        Pass->DestBlend = D3DBLEND_SRCCOLOR;
        Pass->AlphaBlending = 1;
        Modulated = 1;
        Pass->OverrideFogColor = 1;
        Pass->FogColor = FColor(0x7f, 0x7f, 0x7f, 0);
        break;
    case PTDS_Translucent:
        Pass->SrcBlend = D3DBLEND_ONE;
        Pass->DestBlend = D3DBLEND_ONE;
        Pass->AlphaBlending = 1;
        Pass->OverrideFogColor = 1;
        Pass->FogColor = FColor(0, 0, 0, 0);
        break;
    case PTDS_Darken:
        Pass->SrcBlend = D3DBLEND_ZERO;
        Pass->DestBlend = D3DBLEND_INVSRCCOLOR;
        Pass->AlphaBlending = 1;
        Pass->OverrideFogColor = 1;
        Pass->FogColor = FColor(0, 0, 0, 0);
        break;
    case PTDS_Brighten:
        Pass->SrcBlend = D3DBLEND_ONE;
        Pass->DestBlend = D3DBLEND_INVSRCCOLOR;
        Pass->AlphaBlending = 1;
        Pass->OverrideFogColor = 1;
        Pass->FogColor = FColor(0, 0, 0, 0);
        break;
    }

    UBitmapMaterial *BitmapMaterial = ParticleMaterial->BitmapMaterial;
    FD3DTexture *Texture = BitmapMaterial ?
        RI->CacheTexture(BitmapMaterial->Get(RI->LockedViewport->CurrentTime,
            RI->LockedViewport)->GetRenderInterface()) : 0;
    Pass->Stages[0].Texture = Texture;
    if (Texture && Texture->CubeTexture) {
        Pass->Stages[0].AddressU = RI->RenDev->DefaultTexAddress;
        Pass->Stages[0].AddressV = RI->RenDev->DefaultTexAddress;
    } else if (BitmapMaterial) {
        switch (BitmapMaterial->UClampMode) {
        case TC_Wrap:
            Pass->Stages[0].AddressU = D3DTADDRESS_WRAP;
            break;
        case TC_Clamp:
            Pass->Stages[0].AddressU = D3DTADDRESS_CLAMP;
            break;
        }
        switch (BitmapMaterial->VClampMode) {
        case TC_Wrap:
            Pass->Stages[0].AddressV = D3DTADDRESS_WRAP;
            break;
        case TC_Clamp:
            Pass->Stages[0].AddressV = D3DTADDRESS_CLAMP;
            break;
        }
    }
    Pass->Stages[0].AddressW = RI->RenDev->DefaultTexAddress;

    if (!ParticleMaterial->BlendBetweenSubdivisions) {
        Pass->Stages[0].ColorArg1 = D3DTA_TEXTURE;
        Pass->Stages[0].AlphaArg1 = D3DTA_TEXTURE;
        if (ParticleMaterial->UseTFactor) {
            Pass->Stages[0].ColorArg2 = D3DTA_TFACTOR;
            Pass->Stages[0].AlphaArg2 = D3DTA_TFACTOR;
        } else {
            Pass->Stages[0].ColorArg2 = D3DTA_DIFFUSE;
            Pass->Stages[0].AlphaArg2 = D3DTA_DIFFUSE;
        }
        if (!Modulated) {
            Pass->Stages[0].ColorOp = D3DTOP_MODULATE;
            Pass->Stages[0].AlphaOp = D3DTOP_MODULATE;
        } else {
            Pass->Stages[0].ColorOp = D3DTOP_BLENDDIFFUSEALPHA;
            Pass->Stages[0].AlphaOp = D3DTOP_BLENDDIFFUSEALPHA;
        }
        StageIndex = 1;
    } else {
        Pass->Stages[0].ColorArg1 = D3DTA_TEXTURE;
        Pass->Stages[0].AlphaArg1 = D3DTA_TEXTURE;
        Pass->Stages[0].ColorOp = D3DTOP_SELECTARG1;
        Pass->Stages[0].AlphaOp = D3DTOP_SELECTARG1;
        Pass->Stages[1].ColorArg1 = D3DTA_TEXTURE;
        Pass->Stages[1].ColorArg2 = D3DTA_CURRENT;
        Pass->Stages[1].AlphaArg1 = D3DTA_TEXTURE;
        Pass->Stages[1].AlphaArg2 = D3DTA_CURRENT;
        Pass->Stages[1].ColorOp = D3DTOP_BLENDDIFFUSEALPHA;
        Pass->Stages[1].AlphaOp = D3DTOP_BLENDDIFFUSEALPHA;
        Pass->Stages[2].ColorArg1 = D3DTA_DIFFUSE;
        Pass->Stages[2].ColorArg2 = D3DTA_CURRENT;
        Pass->Stages[2].ColorOp = D3DTOP_MODULATE;
        Pass->Stages[2].AlphaArg2 = D3DTA_CURRENT;
        Pass->Stages[2].AlphaOp = D3DTOP_SELECTARG2;
        Pass->Stages[1].Texture = Texture;
        Pass->Stages[1].TexCoordIndex = 1;
        if (Texture && Texture->CubeTexture) {
            Pass->Stages[1].AddressU = RI->RenDev->DefaultTexAddress;
            Pass->Stages[1].AddressV = RI->RenDev->DefaultTexAddress;
        } else if (BitmapMaterial) {
            switch (BitmapMaterial->UClampMode) {
            case TC_Wrap:
                Pass->Stages[1].AddressU = D3DTADDRESS_WRAP;
                break;
            case TC_Clamp:
                Pass->Stages[1].AddressU = D3DTADDRESS_CLAMP;
                break;
            }
            switch (BitmapMaterial->VClampMode) {
            case TC_Wrap:
                Pass->Stages[1].AddressV = D3DTADDRESS_WRAP;
                break;
            case TC_Clamp:
                Pass->Stages[1].AddressV = D3DTADDRESS_CLAMP;
                break;
            }
        }
        Pass->Stages[1].AddressW = RI->RenDev->DefaultTexAddress;
        StageIndex = 3;
    }

    Pass->ZWrite = ParticleMaterial->ZWrite;
    Pass->ZTest = ParticleMaterial->ZTest != 0;
    Pass->TwoSided = ParticleMaterial->RenderTwoSided;
    Pass->AlphaTest = ParticleMaterial->AlphaTest;
    Pass->AlphaRef = ParticleMaterial->AlphaRef;
    Pass->FillMode = ParticleMaterial->Wireframe ? FM_Wireframe : FM_Solid;
    RI->CurrentState->Passes[0]->StagesUsed = StageIndex;
    RI->CurrentState->NumPasses = 1;
}

/*
================
FD3DSetup2c::SetMaterial

A material that has a heat texture draws with it. The type of heat selects the pixel shader.
================
*/
void FD3DSetup2c::SetMaterial(FD3DRenderInterface *RI, UMaterial *Material, INT *NumPasses)
{
    FD3DMaterialState *Pass = RI->CurrentState->Passes[0];
    Pass->Stages[0].Texture = 0;
    Pass->Stages[0].TexCoordIndex = 0;
    Pass->Stages[0].TextureTransformFlags = D3DTTFF_COUNT2;
    Pass->Stages[0].UseMatrix = 0;
    Pass->Stages[0].ColorOp = D3DTOP_SELECTARG2;
    Pass->Stages[0].ColorArg1 = D3DTA_TEXTURE;
    Pass->Stages[0].ColorArg2 = D3DTA_DIFFUSE;
    Pass->Stages[1].TextureTransformFlags = D3DTTFF_COUNT2;
    Pass->AlphaTest = 0;
    Pass->AlphaBlending = 0;
    Pass->TwoSided = 0;
    Pass->NumPixelShaderConstants = 0;
    if (Material) {
        FModifierInfo ModifierInfo;
        UParticleMaterial *ParticleMaterial =
            CheckMaterial<UParticleMaterial>(RI, Material, &ModifierInfo, 0);
        if (ParticleMaterial) {
            SetParticleStages(RI, ParticleMaterial, ModifierInfo);
            if (ParticleMaterial->ParticleBlending == PTDS_Regular) {
                Pass->ZWrite = 1;
                Pass->ZTest = 1;
            }
            if (ParticleMaterial->BlendBetweenSubdivisions) {
                Pass->PixelShader = RI->RenDev->unk_30f44;
            } else {
                Pass->Stages[1] = Pass->Stages[0];
                Pass->PixelShader = RI->RenDev->unk_30f48;
            }
            InitPass(RI);
            Pass->AlphaTest = 1;
            Pass->AlphaRef = 1;
        } else {
            UEMFTextureModifier *EMFModifier = Cast<UEMFTextureModifier>(Material);
            if (EMFModifier) {
                Material = EMFModifier->Material;
            }
            UHeatTextureModifier *HeatModifier = Cast<UHeatTextureModifier>(Material);
            USpecialVisionTextureModifier *VisionModifier =
                Cast<USpecialVisionTextureModifier>(Material);
            UTexture *Texture;
            if (HeatModifier && HeatModifier->bUseTextureAsHeat && (Texture =
                CheckMaterial<UTexture>(RI, HeatModifier->HeatTexture, &ModifierInfo, 0)) != 0) {
                RI->SetBitmapMaterial(Texture, ModifierInfo);
                Pass->AlphaBlending = 0;
                Pass->AlphaTest = 1;
                Pass->AlphaRef = 0;
                if (HeatModifier->HeatTextureType == HEATTEX_Cool) {
                    Pass->PixelShader = RI->RenDev->unk_30f4c;
                } else {
                    Pass->PixelShader = RI->RenDev->unk_30f50;
                }
                Pass->TwoSided =
                    ModifierInfo.ModifyFramebufferBlending || ModifierInfo.ModifyColor ?
                    ModifierInfo.TwoSided : Texture->bTwoSided;
                InitPass(RI);
            } else if (VisionModifier && VisionModifier->bUseTextureAsHeat && (Texture =
                CheckMaterial<UTexture>(RI, VisionModifier->HeatTexture, &ModifierInfo, 0)) != 0) {
                RI->SetBitmapMaterial(Texture, ModifierInfo);
                Pass->AlphaBlending = 0;
                Pass->AlphaTest = 1;
                Pass->AlphaRef = 0;
                if (VisionModifier->HeatTextureType == HEATBEH_Cool) {
                    Pass->PixelShader = RI->RenDev->unk_30f4c;
                } else {
                    Pass->PixelShader = RI->RenDev->unk_30f50;
                }
                Pass->TwoSided =
                    ModifierInfo.ModifyFramebufferBlending || ModifierInfo.ModifyColor ?
                    ModifierInfo.TwoSided : Texture->bTwoSided;
                InitPass(RI);
            } else {
                SetOpacityStage(RI, Material, Pass);
                Pass->PixelShader = RI->RenDev->unk_30f40;
            }
            Pass->ZWrite = 1;
            Pass->ZTest = 1;
            Pass->Stages[1].TexCoordIndex = Pass->Stages[3].TexCoordIndex;
        }
    } else {
        Pass->ZWrite = 1;
        Pass->ZTest = 1;
        Pass->PixelShader = RI->RenDev->unk_30f40;
    }
    if (NumPasses) {
        *NumPasses = RI->CurrentState->NumPasses;
    }
    RI->CurrentState->unk_558 = 0;
}

/*
================
FD3DSetup34::SetMaterial

The same choice of texture as FD3DSetup2c, drawn over the scene with a constant alpha.
================
*/
void FD3DSetup34::SetMaterial(FD3DRenderInterface *RI, UMaterial *Material, INT *NumPasses)
{
    FD3DMaterialState *Pass = RI->CurrentState->Passes[0];
    Pass->Stages[0].TexCoordIndex = 0;
    Pass->Stages[0].TextureTransformFlags = D3DTTFF_COUNT2;
    Pass->Stages[0].UseMatrix = 0;
    Pass->Stages[0].Texture = 0;
    Pass->Stages[0].ColorOp = D3DTOP_SELECTARG2;
    Pass->Stages[0].ColorArg1 = D3DTA_TEXTURE;
    Pass->Stages[0].ColorArg2 = D3DTA_DIFFUSE;
    Pass->TwoSided = 0;

    FModifierInfo ModifierInfo;
    UParticleMaterial *ParticleMaterial =
        CheckMaterial<UParticleMaterial>(RI, Material, &ModifierInfo, 0);
    if (ParticleMaterial) {
        SetParticleStages(RI, ParticleMaterial, ModifierInfo);
        if (ParticleMaterial->BlendBetweenSubdivisions) {
            Pass->PixelShader = RI->RenDev->unk_30f64;
            ResetStage(RI, 1);
        } else {
            Pass->PixelShader = RI->RenDev->unk_30f60;
            ResetStage(RI, 2);
        }
        Pass->AlphaTest = 1;
        Pass->AlphaRef = 1;
    } else {
        UEMFTextureModifier *EMFModifier = Cast<UEMFTextureModifier>(Material);
        if (EMFModifier) {
            Material = EMFModifier->Material;
        }
        UHeatTextureModifier *HeatModifier = Cast<UHeatTextureModifier>(Material);
        USpecialVisionTextureModifier *VisionModifier =
            Cast<USpecialVisionTextureModifier>(Material);
        UTexture *Texture;
        if (HeatModifier && (Texture =
            CheckMaterial<UTexture>(RI, HeatModifier->HeatTexture, &ModifierInfo, 0)) != 0) {
            RI->SetBitmapMaterial(Texture, ModifierInfo);
            Pass->AlphaTest = 1;
            Pass->AlphaRef = 0;
            Pass->TwoSided = ModifierInfo.ModifyFramebufferBlending || ModifierInfo.ModifyColor ?
                ModifierInfo.TwoSided : Texture->bTwoSided;
            ResetStage(RI, 1);
            Pass->PixelShader = RI->RenDev->unk_30f54;
        } else if (VisionModifier && (Texture =
            CheckMaterial<UTexture>(RI, VisionModifier->HeatTexture, &ModifierInfo, 0)) != 0) {
            RI->SetBitmapMaterial(Texture, ModifierInfo);
            Pass->AlphaTest = 1;
            Pass->AlphaRef = 0;
            Pass->TwoSided = ModifierInfo.ModifyFramebufferBlending || ModifierInfo.ModifyColor ?
                ModifierInfo.TwoSided : Texture->bTwoSided;
            ResetStage(RI, 1);
            Pass->PixelShader = RI->RenDev->unk_30f54;
        } else {
            Pass->AlphaTest = 0;
            Pass->Stages[0].Texture = 0;
            if (Material) {
                SetOpacityStage(RI, Material, Pass);
            } else {
                Pass->TwoSided = 1;
            }
            if (Pass->AlphaTest) {
                Pass->PixelShader = RI->RenDev->unk_30f58;
            } else {
                Pass->PixelShader = RI->RenDev->unk_30f5c;
            }
        }
    }
    Pass->PixelShaderConstants[0] = FPlane(0, 0, 0, unk_4);
    Pass->NumPixelShaderConstants = 1;
    Pass->ZTest = 1;
    Pass->ZWrite = 0;
    Pass->AlphaBlending = 1;
    Pass->SrcBlend = D3DBLEND_SRCALPHA;
    Pass->DestBlend = D3DBLEND_INVSRCALPHA;
    if (NumPasses) {
        *NumPasses = RI->CurrentState->NumPasses;
    }
    RI->CurrentState->unk_558 = 0;
}

/*
================
FD3DSetup30::SetMaterial

Only the sides that the material draws matter here.
================
*/
void FD3DSetup30::SetMaterial(FD3DRenderInterface *RI, UMaterial *Material, INT *NumPasses)
{
    FModifierInfo ModifierInfo;
    UBOOL TwoSided;
    UEMFTextureModifier *EMFModifier = Cast<UEMFTextureModifier>(Material);
    if (EMFModifier) {
        Material = EMFModifier->Material;
    }
    UHeatTextureModifier *HeatModifier = Cast<UHeatTextureModifier>(Material);
    USpecialVisionTextureModifier *VisionModifier = Cast<USpecialVisionTextureModifier>(Material);
    UTexture *Texture;
    if ((HeatModifier && (Texture =
        CheckMaterial<UTexture>(RI, HeatModifier->HeatTexture, &ModifierInfo, 0)) != 0) ||
        (VisionModifier && (Texture =
        CheckMaterial<UTexture>(RI, VisionModifier->HeatTexture, &ModifierInfo, 0)) != 0)) {
        TwoSided = ModifierInfo.ModifyFramebufferBlending || ModifierInfo.ModifyColor ?
            ModifierInfo.TwoSided : Texture->bTwoSided;
    } else {
        TwoSided = 1;
    }
    if (RI->CurrentState->Passes[0]->TwoSided != TwoSided) {
        for (INT i = 0; i < RI->CurrentState->NumPasses; i++) {
            RI->CurrentState->Passes[i]->TwoSided = TwoSided;
        }
    }
    if (NumPasses) {
        *NumPasses = RI->CurrentState->NumPasses;
    }
    RI->CurrentState->unk_558 = 0;
}

// Scaffolding for the link, not part of the unit.
void Escape(const void *Pointer);

void Driver_setup_heat(FD3DMaterialSetup **Setups)
{
    Escape(&GMalloc);
    Setups[0] = new(L"D3DMaterialState") FD3DSetup2c;
    Setups[1] = new(L"D3DMaterialState") FD3DSetup30;
    Setups[2] = new(L"D3DMaterialState") FD3DSetup34;
}

// Linked as context of d3d/setup_heat.cpp. The recorded copy is elsewhere.

// The link reads the functions below as context. Other sources record them.

// The way the texture repeats, from the bitmap's clamp modes.
static __forceinline void SetAddressModes(FD3DRenderInterface *RI, FD3DStageState &Stage,
    FD3DTexture *Texture, UBitmapMaterial *Bitmap)
{
    if (Texture && Texture->CubeTexture) {
        Stage.AddressU = RI->RenDev->DefaultTexAddress;
        Stage.AddressV = RI->RenDev->DefaultTexAddress;
    } else if (Bitmap) {
        switch (Bitmap->UClampMode) {
        case TC_Wrap:
            Stage.AddressU = D3DTADDRESS_WRAP;
            break;
        case TC_Clamp:
            Stage.AddressU = D3DTADDRESS_CLAMP;
            break;
        }
        switch (Bitmap->VClampMode) {
        case TC_Wrap:
            Stage.AddressV = D3DTADDRESS_WRAP;
            break;
        case TC_Clamp:
            Stage.AddressV = D3DTADDRESS_CLAMP;
            break;
        }
    }
    Stage.AddressW = RI->RenDev->DefaultTexAddress;
}

// FAKEMATCH: the original is recorded at 0x75e20.
void FD3DSetup34::SetParticleStages(FD3DRenderInterface *RI, UParticleMaterial *ParticleMaterial,
    FModifierInfo ModifierInfo)
{
    FD3DMaterialState *Pass = RI->CurrentState->Passes[0];
    UBitmapMaterial *Bitmap = ParticleMaterial->BitmapMaterial;
    FD3DTexture *Texture = Bitmap ? RI->CacheTexture(Bitmap->Get(RI->LockedViewport->CurrentTime,
        RI->LockedViewport)->GetRenderInterface()) : 0;
    INT NumStages;
    Pass->Stages[0].Texture = Texture;
    SetAddressModes(RI, Pass->Stages[0], Texture, Bitmap);
    if (!ParticleMaterial->BlendBetweenSubdivisions) {
        NumStages = 1;
    } else {
        Pass->Stages[1].Texture = Texture;
        Pass->Stages[1].TexCoordIndex = 1;
        SetAddressModes(RI, Pass->Stages[1], Texture, Bitmap);
        NumStages = 2;
    }
    Pass->TwoSided = ParticleMaterial->RenderTwoSided;
    RI->CurrentState->Passes[0]->StagesUsed = NumStages;
}
