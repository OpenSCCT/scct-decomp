// versus_d3d_particle_material.cpp -- the Direct3D render interface's setup of a particle material.

#include "versus_d3d_material_stages.h"

extern "C" FMatrix *__stdcall D3DXMatrixInverse(FMatrix *Out, FLOAT *Determinant, const FMatrix *M);
extern "C" FMatrix *__stdcall D3DXMatrixMultiply(FMatrix *Out, const FMatrix *A, const FMatrix *B);

// How a particle mixes with what is behind it. The names are invented.
enum EParticleBlending {
    PB_Regular,
    PB_AlphaBlend,
    PB_Modulated,
    PB_Translucent,
    PB_AlphaModulate,
    PB_Darken,
    PB_Brighten
};

// How a projector mixes with the particle. The names are invented.
enum EProjectorBlending {
    PRB_AlphaBlend = 2,
    PRB_Modulate2X = 3
};

/*
================
SetParticleMaterial

One pass: the particle's texture (twice when it blends between subdivisions), then one stage for
each projector that falls on it.
================
*/
UBOOL FD3DRenderInterface::SetParticleMaterial(UParticleMaterial *ParticleMaterial,
    FModifierInfo ModifierInfo)
{
    INT NumProjectors = ParticleMaterial->AcceptsProjectors ? ParticleMaterial->NumProjectors : 0;
    UBOOL Modulated = 0;
    INT StageIndex;

    if (ParticleMaterial->BlendBetweenSubdivisions && NumProjectors &&
        RenDev->MaxSimultaneousTextures == 2) {
        ParticleMaterial->BlendBetweenSubdivisions = 0;
    }

    switch (ParticleMaterial->ParticleBlending) {
    case PB_Regular:
        CurrentState->Passes[0]->SrcBlend = D3DBLEND_ONE;
        CurrentState->Passes[0]->DestBlend = D3DBLEND_ZERO;
        CurrentState->Passes[0]->AlphaBlending = 0;
        break;
    case PB_AlphaBlend:
        CurrentState->Passes[0]->SrcBlend = D3DBLEND_SRCALPHA;
        CurrentState->Passes[0]->DestBlend = D3DBLEND_INVSRCALPHA;
        CurrentState->Passes[0]->AlphaBlending = 1;
        break;
    case PB_AlphaModulate:
        CurrentState->Passes[0]->SrcBlend = D3DBLEND_ONE;
        CurrentState->Passes[0]->DestBlend = D3DBLEND_INVSRCALPHA;
        CurrentState->Passes[0]->AlphaBlending = 1;
        CurrentState->Passes[0]->OverrideFogColor = 1;
        CurrentState->Passes[0]->FogColor = FColor(0, 0, 0, 0);
        break;
    case PB_Modulated:
        CurrentState->Passes[0]->SrcBlend = D3DBLEND_DESTCOLOR;
        CurrentState->Passes[0]->DestBlend = D3DBLEND_SRCCOLOR;
        CurrentState->Passes[0]->AlphaBlending = 1;
        CurrentState->Passes[0]->OverrideFogColor = 1;
        Modulated = 1;
        CurrentState->Passes[0]->FogColor = FColor(0x7f, 0x7f, 0x7f, 0);
        break;
    case PB_Translucent:
        CurrentState->Passes[0]->SrcBlend = D3DBLEND_ONE;
        CurrentState->Passes[0]->DestBlend = D3DBLEND_ONE;
        CurrentState->Passes[0]->AlphaBlending = 1;
        CurrentState->Passes[0]->OverrideFogColor = 1;
        CurrentState->Passes[0]->FogColor = FColor(0, 0, 0, 0);
        break;
    case PB_Darken:
        CurrentState->Passes[0]->SrcBlend = D3DBLEND_ZERO;
        CurrentState->Passes[0]->DestBlend = D3DBLEND_INVSRCCOLOR;
        CurrentState->Passes[0]->AlphaBlending = 1;
        CurrentState->Passes[0]->OverrideFogColor = 1;
        CurrentState->Passes[0]->FogColor = FColor(0, 0, 0, 0);
        break;
    case PB_Brighten:
        CurrentState->Passes[0]->SrcBlend = D3DBLEND_ONE;
        CurrentState->Passes[0]->DestBlend = D3DBLEND_INVSRCCOLOR;
        CurrentState->Passes[0]->AlphaBlending = 1;
        CurrentState->Passes[0]->OverrideFogColor = 1;
        CurrentState->Passes[0]->FogColor = FColor(0, 0, 0, 0);
        break;
    }

    UBitmapMaterial *BitmapMaterial = ParticleMaterial->BitmapMaterial;
    FD3DTexture *Texture = BitmapMaterial ?
        CacheTexture(BitmapMaterial->Get(LockedViewport->CurrentTime,
            LockedViewport)->GetRenderInterface()) : 0;
    CurrentState->Passes[0]->Stages[0].Texture = Texture;
    if (Texture && Texture->CubeTexture) {
        CurrentState->Passes[0]->Stages[0].AddressU = RenDev->DefaultTexAddress;
        CurrentState->Passes[0]->Stages[0].AddressV = RenDev->DefaultTexAddress;
    } else if (BitmapMaterial) {
        switch (BitmapMaterial->UClampMode) {
        case TC_Wrap:
            CurrentState->Passes[0]->Stages[0].AddressU = D3DTADDRESS_WRAP;
            break;
        case TC_Clamp:
            CurrentState->Passes[0]->Stages[0].AddressU = D3DTADDRESS_CLAMP;
            break;
        }
        switch (BitmapMaterial->VClampMode) {
        case TC_Wrap:
            CurrentState->Passes[0]->Stages[0].AddressV = D3DTADDRESS_WRAP;
            break;
        case TC_Clamp:
            CurrentState->Passes[0]->Stages[0].AddressV = D3DTADDRESS_CLAMP;
            break;
        }
    }
    CurrentState->Passes[0]->Stages[0].AddressW = RenDev->DefaultTexAddress;

    if (!ParticleMaterial->BlendBetweenSubdivisions) {
        CurrentState->Passes[0]->Stages[0].ColorArg1 = D3DTA_TEXTURE;
        CurrentState->Passes[0]->Stages[0].AlphaArg1 = D3DTA_TEXTURE;
        if (ParticleMaterial->UseTFactor) {
            CurrentState->Passes[0]->Stages[0].ColorArg2 = D3DTA_TFACTOR;
            CurrentState->Passes[0]->Stages[0].AlphaArg2 = D3DTA_TFACTOR;
        } else {
            CurrentState->Passes[0]->Stages[0].ColorArg2 = D3DTA_DIFFUSE;
            CurrentState->Passes[0]->Stages[0].AlphaArg2 = D3DTA_DIFFUSE;
        }
        if (!Modulated) {
            CurrentState->Passes[0]->Stages[0].ColorOp = D3DTOP_MODULATE;
            CurrentState->Passes[0]->Stages[0].AlphaOp = D3DTOP_MODULATE;
        } else {
            CurrentState->Passes[0]->Stages[0].ColorOp = D3DTOP_BLENDDIFFUSEALPHA;
            CurrentState->Passes[0]->Stages[0].AlphaOp = D3DTOP_BLENDDIFFUSEALPHA;
        }
        StageIndex = 1;
    } else {
        CurrentState->Passes[0]->Stages[0].ColorArg1 = D3DTA_TEXTURE;
        CurrentState->Passes[0]->Stages[0].AlphaArg1 = D3DTA_TEXTURE;
        CurrentState->Passes[0]->Stages[0].ColorOp = D3DTOP_SELECTARG1;
        CurrentState->Passes[0]->Stages[0].AlphaOp = D3DTOP_SELECTARG1;
        CurrentState->Passes[0]->Stages[1].ColorArg1 = D3DTA_TEXTURE;
        CurrentState->Passes[0]->Stages[1].ColorArg2 = D3DTA_CURRENT;
        CurrentState->Passes[0]->Stages[1].AlphaArg1 = D3DTA_TEXTURE;
        CurrentState->Passes[0]->Stages[1].AlphaArg2 = D3DTA_CURRENT;
        CurrentState->Passes[0]->Stages[1].ColorOp = D3DTOP_BLENDDIFFUSEALPHA;
        CurrentState->Passes[0]->Stages[1].AlphaOp = D3DTOP_BLENDDIFFUSEALPHA;
        CurrentState->Passes[0]->Stages[2].ColorArg1 = D3DTA_DIFFUSE;
        CurrentState->Passes[0]->Stages[2].ColorArg2 = D3DTA_CURRENT;
        CurrentState->Passes[0]->Stages[2].ColorOp = D3DTOP_MODULATE;
        CurrentState->Passes[0]->Stages[2].AlphaArg2 = D3DTA_CURRENT;
        CurrentState->Passes[0]->Stages[2].AlphaOp = D3DTOP_SELECTARG2;
        CurrentState->Passes[0]->Stages[1].Texture = Texture;
        CurrentState->Passes[0]->Stages[1].TexCoordIndex = 1;
        if (Texture && Texture->CubeTexture) {
            CurrentState->Passes[0]->Stages[1].AddressU = RenDev->DefaultTexAddress;
            CurrentState->Passes[0]->Stages[1].AddressV = RenDev->DefaultTexAddress;
        } else if (BitmapMaterial) {
            switch (BitmapMaterial->UClampMode) {
            case TC_Wrap:
                CurrentState->Passes[0]->Stages[1].AddressU = D3DTADDRESS_WRAP;
                break;
            case TC_Clamp:
                CurrentState->Passes[0]->Stages[1].AddressU = D3DTADDRESS_CLAMP;
                break;
            }
            switch (BitmapMaterial->VClampMode) {
            case TC_Wrap:
                CurrentState->Passes[0]->Stages[1].AddressV = D3DTADDRESS_WRAP;
                break;
            case TC_Clamp:
                CurrentState->Passes[0]->Stages[1].AddressV = D3DTADDRESS_CLAMP;
                break;
            }
        }
        CurrentState->Passes[0]->Stages[1].AddressW = RenDev->DefaultTexAddress;
        StageIndex = 3;
    }

    if (StageIndex == 1) {
        NumProjectors = Clamp<INT>(NumProjectors, 0, RenDev->MaxSimultaneousTextures - 1);
    } else {
        NumProjectors = Clamp<INT>(NumProjectors, 0, Min(RenDev->MaxTextureBlendStages - 3,
            RenDev->MaxSimultaneousTextures - 2));
    }

    for (INT i = 0; i < NumProjectors; i++) {
        UBitmapMaterial *ProjectorMaterial = ParticleMaterial->Projectors[i].BitmapMaterial;
        FD3DTexture *ProjectorTexture = ProjectorMaterial ?
            CacheTexture(ProjectorMaterial->Get(LockedViewport->CurrentTime,
                LockedViewport)->GetRenderInterface()) : 0;

        if (ProjectorMaterial) {
            // The projector's clamping always lands on stage one.
            switch (ProjectorMaterial->UClampMode) {
            case TC_Wrap:
                CurrentState->Passes[0]->Stages[1].AddressU = D3DTADDRESS_WRAP;
                break;
            case TC_Clamp:
                CurrentState->Passes[0]->Stages[1].AddressU = D3DTADDRESS_CLAMP;
                break;
            }
            switch (ProjectorMaterial->VClampMode) {
            case TC_Wrap:
                CurrentState->Passes[0]->Stages[1].AddressV = D3DTADDRESS_WRAP;
                break;
            case TC_Clamp:
                CurrentState->Passes[0]->Stages[1].AddressV = D3DTADDRESS_CLAMP;
                break;
            }
        }
        CurrentState->Passes[0]->Stages[StageIndex].ColorArg1 = D3DTA_TEXTURE;
        CurrentState->Passes[0]->Stages[StageIndex].AlphaArg1 = D3DTA_TEXTURE;
        CurrentState->Passes[0]->Stages[StageIndex].ColorArg2 = D3DTA_CURRENT;
        CurrentState->Passes[0]->Stages[StageIndex].AlphaArg2 = D3DTA_CURRENT;
        CurrentState->Passes[0]->Stages[StageIndex].AlphaOp = D3DTOP_SELECTARG2;
        CurrentState->Passes[0]->Stages[StageIndex].Texture = ProjectorTexture;
        switch (ParticleMaterial->Projectors[i].BlendMode) {
        case PRB_AlphaBlend:
            CurrentState->Passes[0]->Stages[StageIndex].ColorOp = D3DTOP_BLENDTEXTUREALPHA;
            break;
        case PRB_Modulate2X:
            CurrentState->Passes[0]->Stages[StageIndex].ColorOp = D3DTOP_MODULATE2X;
            break;
        default:
            CurrentState->Passes[0]->Stages[StageIndex].ColorOp = D3DTOP_MODULATE;
            break;
        }

        FMatrix CameraToWorld;
        D3DXMatrixInverse(&CameraToWorld, 0, &CurrentState->WorldToCamera);
        FMatrix CameraToTexture;
        D3DXMatrixMultiply(&CameraToTexture, &CameraToWorld, &ParticleMaterial->Projectors[i].Matrix);
        CurrentState->Passes[0]->Stages[StageIndex].Matrix = CameraToTexture;
        CurrentState->Passes[0]->Stages[StageIndex].UseMatrix = 1;
        CurrentState->Passes[0]->Stages[StageIndex].TexCoordIndex = D3DTSS_TCI_CAMERASPACEPOSITION;
        CurrentState->Passes[0]->Stages[StageIndex].TextureTransformFlags = D3DTTFF_COUNT3;
        if (ParticleMaterial->Projectors[i].Projected) {
            CurrentState->Passes[0]->Stages[StageIndex].TextureTransformFlags |= D3DTTFF_PROJECTED;
        }
        StageIndex++;
    }

    CurrentState->Passes[0]->ZWrite = ParticleMaterial->ZWrite;
    CurrentState->Passes[0]->ZTest = ParticleMaterial->ZTest != 0;
    CurrentState->Passes[0]->TwoSided = ParticleMaterial->RenderTwoSided;
    CurrentState->Passes[0]->AlphaTest = ParticleMaterial->AlphaTest;
    CurrentState->Passes[0]->AlphaRef = ParticleMaterial->AlphaRef;
    CurrentState->Passes[0]->FillMode = ParticleMaterial->Wireframe ? FM_Wireframe : FM_Solid;
    CurrentState->Passes[0]->StagesUsed = StageIndex;
    CurrentState->NumPasses = 1;
    return 1;
}

// Scaffolding for the link, not part of the unit.
UBOOL Driver_SetParticleMaterial(FD3DRenderInterface *RI, UParticleMaterial *ParticleMaterial,
    const FModifierInfo &ModifierInfo)
{
    return RI->SetParticleMaterial(ParticleMaterial, ModifierInfo);
}
