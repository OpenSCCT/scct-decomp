// versus_d3d_spotlight_setup.cpp -- the setup that adds one projected spotlight to the picture
//
// Class and member names are invented unless a comment says otherwise.

#define VERSUS_MATRIX_PLANES_CALLED   // retail calls the copy out of line
#include "versus_d3d_setup_classes.h"
#include "versus_app_memzero.h"

#define D3DLIGHT_DIRECTIONAL 3
#define TCS_WorldCoords 8

// guess: the four textures at 0x30e30 are shadow maps, and each light says which one it uses.
inline void *GetShadowMap(UD3DRenderDevice *&RenDev, INT Index)
{
    void *Texture;
    if (Index > 0) {
        Texture = RenDev->unk_30e30[Index];
    } else {
        Texture = RenDev->unk_30e30[0];
    }
    return Texture;
}

/*
================
FD3DSetup4c::Set

Gives the device the light and one pass: the shadow map, the texture that the light projects and the
attenuation over the distance. Game mode 0x15 adds a pixel shader and a second look at the shadow
map.
================
*/
void FD3DSetup4c::Set(FD3DRenderInterface *Interface)
{
    // FAKEMATCH: the original of these two aliases is not known. Retail keeps a second copy of the
    // parameter on the stack and reaches the device through its address in the interface.
    FD3DRenderInterface *RI = Interface;
    UD3DRenderDevice *&RenDev = RI->RenDev;

    RenDev->Direct3DDevice8->SetRenderState(D3DRS_EMISSIVEMATERIALSOURCE, 0);
    RenDev->Direct3DDevice8->SetRenderState(D3DRS_DIFFUSEMATERIALSOURCE, 0);
    RenDev->Direct3DDevice8->SetRenderState(D3DRS_STENCILENABLE, 0);
    RenDev->DeferredState.Lighting = 1;
    RI->CurrentState->UseDynamicLighting = 1;
    RI->CurrentState->NumPasses = 1;

    // The first light shines along the source's direction. The second shines back without ambient
    // light and starts switched off.
    AEffectSource *Source = RI->unk_18;
    D3DLIGHT8 *Front = &RI->CurrentState->Lights[0];
    appMemzero(Front, sizeof(D3DLIGHT8));
    Front->Type = D3DLIGHT_DIRECTIONAL;
    Front->Position.X = Source->unk_44.X;
    Front->Position.Y = Source->unk_44.Y;
    Front->Position.Z = Source->unk_44.Z;
    Front->Direction.X = Source->unk_24.X;
    Front->Direction.Y = Source->unk_24.Y;
    Front->Direction.Z = Source->unk_24.Z;
    Front->Attenuation0 = 1.f;
    Front->Attenuation1 = 0.f;
    Front->Attenuation2 = 0.f;
    Front->Diffuse.r = Source->unk_260.X;
    Front->Diffuse.g = Source->unk_260.Y;
    Front->Diffuse.b = Source->unk_260.Z;
    Front->Ambient.r = Source->unk_26c.X;
    Front->Ambient.g = Source->unk_26c.Y;
    Front->Ambient.b = Source->unk_26c.Z;
    appMemcpy(&RenDev->DeferredState.Lights[0], Front, sizeof(D3DLIGHT8));
    RenDev->DeferredState.LightEnabled[0] = 1;
    RI->CurrentState->LightEnabled[0] = 1;

    D3DLIGHT8 *Back = &RI->CurrentState->Lights[1];
    *Back = RI->CurrentState->Lights[0];
    Back->Direction.X = -Back->Direction.X;
    Back->Direction.Y = -Back->Direction.Y;
    Back->Direction.Z = -Back->Direction.Z;
    Back->Ambient.r = Back->Ambient.g = Back->Ambient.b = 0.f;
    appMemcpy(&RenDev->DeferredState.Lights[1], Back, sizeof(D3DLIGHT8));
    for (INT i = 1; i < 8; i++) {
        RenDev->DeferredState.LightEnabled[i] = 0;
        RI->CurrentState->LightEnabled[i] = 0;
    }
    RI->CurrentState->AmbientColor = 0;
    RenDev->DeferredState.Ambient = 0;

    // Give up the passes of the current state. A state that nobody holds is free for reuse.
    for (i = 0; i < RI->CurrentState->NumPasses; i++) {
        RI->CurrentState->Passes[i]->RefCount--;
        FD3DMaterialState *Pass = RI->CurrentState->Passes[i];
        if (!Pass->RefCount) {
            RI->MaterialStates.AddItem(Pass);
        }
        RI->CurrentState->Passes[i] = 0;
    }
    RI->CurrentState->NumPasses = 1;
    RI->CurrentState->Passes[0] = RI->MaterialStates.Get(&RI->DefaultMaterialState);

    FD3DMaterialState *Pass = RI->CurrentState->Passes[0];
    Pass->ZWrite = 0;
    Pass->ZTest = 2;
    Pass->AlphaTest = 1;
    Pass->AlphaRef = 1;
    Pass->AlphaBlending = 1;
    Pass->SrcBlend = D3DBLEND_ONE;
    Pass->DestBlend = D3DBLEND_ONE;

    // Stage 0: the shadow map.
    RenDev->DeferredState.SetTexture(0, GetShadowMap(RenDev, RI->unk_18->unk_40));
    Pass->Stages[0].Texture = 0;
    Pass->Stages[0].AlphaArg1 = D3DTA_TEXTURE;
    Pass->Stages[0].ColorArg1 = D3DTA_TEXTURE;
    RenDev->SetBorderColor(0, 0);
    Pass->Stages[0].AlphaOp = D3DTOP_SELECTARG1;
    Pass->Stages[0].ColorArg2 = D3DTA_CURRENT;
    Pass->Stages[0].ColorOp = D3DTOP_MODULATE;
    Pass->Stages[0].AddressU = D3DTADDRESS_BORDER;
    Pass->Stages[0].AddressV = D3DTADDRESS_BORDER;

    FModifierInfo ModifierInfo;
    ModifierInfo.Matrix = Source->unk_1e0;
    ModifierInfo.ModifyTextureTransforms = 1;
    ModifierInfo.TexCoordSource = TCS_WorldCoords;
    if (!(Source->unk_34 & 0xc)) {
        ModifierInfo.TexCoordCount = 2;
        ModifierInfo.TexCoordProjected = 1;
    } else {
        ModifierInfo.TexCoordCount = 1;
        ModifierInfo.TexCoordProjected = 0;
    }
    RI->SetStageTransform(&Pass->Stages[0], &ModifierInfo);

    // Stage 1: the texture that the light projects.
    UEchelonLightingMaterial *Material;
    if (!Source->unk_0->unk_144) {
        if (!RI->LockedViewport->Actor->Level->DefaultEchelonLightMaterial) {
            RI->LockedViewport->Actor->Level->DefaultEchelonLightMaterial =
                LoadObject<UEchelonLightingMaterial>(0, NAME_Echelon, NAME_None, NAME_DefaultEchelonLightingMaterial,
                    0, 0x2002, 0);
        }
        Material = RI->LockedViewport->Actor->Level->DefaultEchelonLightMaterial;
    } else {
        Material = Source->unk_0->unk_144;
    }

    Pass->Stages[1] = Pass->Stages[0];
    Pass->Stages[1].AlphaOp = D3DTOP_SELECTARG1;
    Pass->Stages[1].ColorArg1 = D3DTA_TEXTURE;
    Pass->Stages[1].AlphaArg1 = D3DTA_CURRENT;
    if (!Material->unk_50) {
        RI->SetStageTexture(RI->LockedViewport->Actor->Level->WhiteSquareTexture,
            &Pass->Stages[1]);
    } else {
        RI->SetStageTexture(Material->unk_50, &Pass->Stages[1]);
    }
    RenDev->SetBorderColor(1, 0);
    Pass->Stages[1].AddressU = D3DTADDRESS_BORDER;
    Pass->Stages[1].AddressV = D3DTADDRESS_BORDER;
    ModifierInfo.Matrix = Source->unk_1a0;
    if (!(Source->unk_34 & 0xc)) {
        ModifierInfo.TexCoordCount = 2;
        ModifierInfo.TexCoordProjected = 1;
    } else {
        ModifierInfo.TexCoordCount = 0;
        ModifierInfo.TexCoordProjected = 0;
    }
    RI->SetStageTransform(&Pass->Stages[1], &ModifierInfo);

    // Stage 2: the attenuation, looked up with the depth in the light.
    UBOOL HasAttenuation = Material->unk_4c != 0;
    if (GShadowMapFormat == 0x15 || HasAttenuation || Source->unk_34 & 0xc) {
        if (HasAttenuation) {
            RI->SetStageTexture(Material->unk_4c == 2 ?
                RI->LockedViewport->Actor->Level->pLateAttenuationTexture :
                RI->LockedViewport->Actor->Level->pLinearAttenuationTexture, &Pass->Stages[2]);
            Pass->Stages[2].AlphaOp = D3DTOP_SELECTARG2;
            Pass->Stages[2].ColorOp = D3DTOP_MODULATE;
            Pass->Stages[2].ColorArg1 = D3DTA_TEXTURE;
            Pass->Stages[2].ColorArg2 = D3DTA_CURRENT;
            Pass->Stages[2].AlphaArg2 = D3DTA_CURRENT;
        } else {
            Pass->Stages[2].Texture = RI->CacheTexture(
                RI->LockedViewport->Actor->Level->DefaultTexture->Get(
                    RI->LockedViewport->CurrentTime, RI->LockedViewport)->GetRenderInterface());
            Pass->Stages[2].ColorOp = D3DTOP_SELECTARG2;
            Pass->Stages[2].AlphaOp = D3DTOP_MODULATE;
            Pass->Stages[2].AlphaArg1 = D3DTA_TEXTURE;
            Pass->Stages[2].ColorArg2 = D3DTA_CURRENT;
            Pass->Stages[2].AlphaArg2 = D3DTA_CURRENT;
        }
        RenDev->SetBorderColor(2, 0);
        Pass->Stages[2].AddressU = D3DTADDRESS_BORDER;
        Pass->Stages[2].TextureTransformFlags = D3DTTFF_COUNT2;
        Pass->Stages[2].TexCoordIndex = D3DTSS_TCI_CAMERASPACEPOSITION;
        Pass->Stages[2].UseMatrix = 1;
        if (!(Source->unk_34 & 0xc)) {
            // The projection's depth terms give the distance of its far plane, which scales the
            // depth to the range from 0 to 1.
            FLOAT NearRatio = Source->unk_0->unk_148 > 0.f ? Source->unk_0->unk_148 : 0.f;
            FLOAT Near = NearRatio * Source->unk_0->unk_14c / (1.f - NearRatio);
            FLOAT Q = (Near + Source->unk_0->unk_14c) / Source->unk_0->unk_14c;
            FLOAT Far = Source->unk_0->unk_14c - Near * Q * (-1.f / Q);
            Pass->Stages[2].Matrix.M[0][0] = Pass->Stages[1].Matrix.M[0][2] / Far;
            Pass->Stages[2].Matrix.M[1][0] = Pass->Stages[1].Matrix.M[1][2] / Far;
            Pass->Stages[2].Matrix.M[2][0] = Pass->Stages[1].Matrix.M[2][2] / Far;
            Pass->Stages[2].Matrix.M[3][0] = Pass->Stages[1].Matrix.M[3][2] / Far;
        } else {
            Pass->Stages[2].Matrix.M[0][0] = Pass->Stages[1].Matrix.M[0][2];
            Pass->Stages[2].Matrix.M[1][0] = Pass->Stages[1].Matrix.M[1][2];
            Pass->Stages[2].Matrix.M[2][0] = Pass->Stages[1].Matrix.M[2][2];
            Pass->Stages[2].Matrix.M[3][0] = Pass->Stages[1].Matrix.M[3][2];
        }
        Pass->Stages[2].Matrix.M[0][1] = Pass->Stages[2].Matrix.M[1][1] =
            Pass->Stages[2].Matrix.M[2][1] = 0.f;
        Pass->Stages[2].Matrix.M[3][1] = 0.5f;
        Pass->StagesUsed = 3;
    } else {
        Pass->Stages[2].Texture = 0;
        Pass->StagesUsed = 2;
    }

    if (GShadowMapFormat == 0x15) {
        Pass->StagesUsed = 5;

        // Stage 3: a texture of the device, looked up with the depth in the shadow map.
        Pass->Stages[3].ColorOp = D3DTOP_SELECTARG1;
        Pass->Stages[3].ColorArg1 = D3DTA_TEXTURE;
        Pass->Stages[3].AlphaOp = D3DTOP_SELECTARG2;
        Pass->Stages[3].AlphaArg2 = D3DTA_CURRENT;
        Pass->Stages[3].Texture = 0;
        RenDev->DeferredState.SetTexture(3, RenDev->unk_30e40);
        Pass->Stages[3].AddressU = D3DTADDRESS_CLAMP;
        Pass->Stages[3].AddressV = D3DTADDRESS_CLAMP;
        Pass->Stages[3].TexCoordIndex = D3DTSS_TCI_CAMERASPACEPOSITION;
        Pass->Stages[3].TextureTransformFlags = D3DTTFF_COUNT4 | D3DTTFF_PROJECTED;
        Pass->Stages[3].UseMatrix = 1;
        FMatrix *Depth = &Pass->Stages[3].Matrix;
        FMatrix *Shadow = &Pass->Stages[0].Matrix;
        if (!(Source->unk_34 & 0xc)) {
            Pass->PixelShader = RenDev->unk_30e44;
            Pass->Stages[3].TextureTransformFlags = D3DTTFF_COUNT2;
            *Depth = FMatrix(0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0.5f, 0, 0);
            FLOAT WFromX = Shadow->M[0][3];
            Depth->M[0][0] = WFromX * RI->unk_18->unk_278;
            FLOAT WFromY = Shadow->M[1][3];
            Depth->M[1][0] = WFromY * RI->unk_18->unk_278;
            FLOAT WFromZ = Shadow->M[2][3];
            Depth->M[2][0] = WFromZ * RI->unk_18->unk_278;
            Depth->M[3][0] = Shadow->M[3][3] * RI->unk_18->unk_278 + RI->unk_18->unk_27c;
        } else {
            Pass->PixelShader = RenDev->unk_30e4c;
            Depth->M[0][0] = Shadow->M[0][2];
            Depth->M[1][0] = Shadow->M[1][2];
            Depth->M[2][0] = Shadow->M[2][2];
            Depth->M[3][0] = Shadow->M[3][2];
            Depth->M[0][1] = Shadow->M[0][2];
            Depth->M[1][1] = Shadow->M[1][2];
            Depth->M[2][1] = Shadow->M[2][2];
            Depth->M[3][1] = Shadow->M[3][2];
            Depth->M[0][2] = 0.f;
            Depth->M[1][2] = 0.f;
            Depth->M[2][2] = 1.f;
            Depth->M[3][2] = 0.f;
            Depth->M[0][3] = Shadow->M[0][3];
            Depth->M[1][3] = Shadow->M[1][3];
            Depth->M[2][3] = Shadow->M[2][3];
            Depth->M[3][3] = Shadow->M[3][3];
        }
        Pass->SrcBlend = D3DBLEND_SRCALPHA;
        RenDev->Direct3DDevice8->SetTextureStageState(0, D3DTSS_MINFILTER, 1);
        RenDev->Direct3DDevice8->SetTextureStageState(0, D3DTSS_MAGFILTER, 1);
        RenDev->Direct3DDevice8->SetTextureStageState(3, D3DTSS_MINFILTER, 1);
        RenDev->Direct3DDevice8->SetTextureStageState(3, D3DTSS_MAGFILTER, 1);
        if (GShadowDetail) {
            RenDev->Direct3DDevice8->SetTextureStageState(4, D3DTSS_MINFILTER, 1);
            RenDev->Direct3DDevice8->SetTextureStageState(4, D3DTSS_MAGFILTER, 1);
        }

        // Stage 4: the shadow map again, moved by one in both directions.
        RenDev->DeferredState.SetTexture(4, GetShadowMap(RenDev, RI->unk_18->unk_40));
        Pass->Stages[4].Texture = 0;
        Pass->Stages[4].AlphaArg1 = D3DTA_TEXTURE;
        Pass->Stages[4].ColorArg1 = D3DTA_TEXTURE;
        RenDev->SetBorderColor(4, 0);
        Pass->Stages[4].AlphaOp = D3DTOP_SELECTARG1;
        Pass->Stages[4].ColorArg2 = D3DTA_CURRENT;
        Pass->Stages[4].ColorOp = D3DTOP_MODULATE;
        Pass->Stages[4].AddressU = D3DTADDRESS_BORDER;
        Pass->Stages[4].AddressV = D3DTADDRESS_BORDER;

        FModifierInfo ShiftedInfo;
        ShiftedInfo.Matrix = Source->unk_1e0;
        ShiftedInfo.Matrix.M[3][0] += 1.f;
        ShiftedInfo.Matrix.M[3][1] += 1.f;
        ShiftedInfo.ModifyTextureTransforms = 1;
        ShiftedInfo.TexCoordSource = TCS_WorldCoords;
        if (!(Source->unk_34 & 0xc)) {
            ShiftedInfo.TexCoordCount = 2;
            ShiftedInfo.TexCoordProjected = 1;
        } else {
            ShiftedInfo.TexCoordCount = 1;
            ShiftedInfo.TexCoordProjected = 0;
        }
        RI->SetStageTransform(&Pass->Stages[4], &ShiftedInfo);
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(const void *Pointer);

void Driver_spotlight_setup(FD3DMaterialSetup **Setups)
{
    Escape(&GMalloc);
    Escape(&GShadowMapFormat);
    Escape(&GShadowDetail);
    Escape(&FMatrix::Identity);
    Setups[0] = new(L"D3DMaterialState") FD3DSetup4c;
}
