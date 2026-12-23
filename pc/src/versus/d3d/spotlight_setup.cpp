// spotlight_setup.cpp -- the setup that lights a material with one projected light
//
// Class and member names are invented unless a comment says otherwise.

#include "setup_lights.h"
#include "../core/app_memzero.h"

/*
================
FD3DSetup7c::EnableLighting

Keeps the light map and switches the device's own lights off.
================
*/
void FD3DSetup7c::EnableLighting(FD3DRenderInterface *RI, UBOOL UseDynamic, UBOOL UseStatic,
    FBaseTexture *Lightmap, UBOOL LightingOnly, FSphere LitSphere)
{
    FD3DTexture *Texture = 0;
    if (Lightmap) {
        Texture = RI->CacheTexture(Lightmap);
    }
    RI->CurrentState->Lightmap = Texture;
    RI->CurrentState->LightingOnly = LightingOnly;
    RI->RenDev->DeferredState.Lighting = 1;
    RI->CurrentState->UseDynamicLighting = 0;
    for (INT i = 0; i < 8; i++) {
        if (RI->CurrentState->LightEnabled[i]) {
            RI->RenDev->DeferredState.LightEnabled[i] = 0;
            RI->CurrentState->LightEnabled[i] = 0;
        }
    }
    RI->CurrentState->AmbientColor = FColor(0, 0, 0, 0);
    RI->RenDev->DeferredState.Ambient = RI->CurrentState->AmbientColor;
    RI->RenDev->DeferredState.ColorVertex = 0;
    RI->CurrentState->UseStaticLighting = 0;
    RI->CurrentState->LightingModulate2X = 1;
    RI->CurrentState->LitSphere = LitSphere;
}

/*
================
FD3DSetup7c::SetMaterial

The light's texture projected on the material, its falloff along the light's direction and a
directional light that shares the color between the diffuse and the ambient part.
================
*/
void FD3DSetup7c::SetMaterial(FD3DRenderInterface *Interface, UMaterial *Material, INT *NumPasses)
{
    // FAKEMATCH: the original of this alias is not known. Retail keeps a second copy of the
    // parameter on the stack.
    FD3DRenderInterface *RI = Interface;
    FD3DMaterialPassSetup::SetMaterial(RI, Material, NumPasses);

    FD3DMaterialState *Pass = RI->CurrentState->Passes[0];
    INT Index = Pass->PixelShader == RI->RenDev->LitSpecularDynamicShader ?
        0 : Pass->StagesUsed - 1;
    FD3DStageState *Stage = &Pass->Stages[Index];
    Stage->Matrix = WorldToLight;
    Stage->UseMatrix = 1;
    Stage->TexCoordIndex = D3DTSS_TCI_CAMERASPACEPOSITION;
    Stage->TextureTransformFlags = D3DTTFF_COUNT3 | D3DTTFF_PROJECTED;

    if (Pass->StagesUsed < 7) {
        FD3DStageState *Attenuation = &Pass->Stages[Pass->StagesUsed];
        RI->SetStageTexture(RI->LockedViewport->Actor->Level->pLinearAttenuationTexture,
            Attenuation);
        Attenuation->AlphaOp = D3DTOP_SELECTARG2;
        Attenuation->AlphaArg2 = D3DTA_CURRENT;
        Attenuation->ColorOp = D3DTOP_MODULATE;
        Attenuation->ColorArg1 = D3DTA_TEXTURE;
        Attenuation->ColorArg2 = D3DTA_CURRENT;
        Attenuation->TexCoordIndex = D3DTSS_TCI_CAMERASPACEPOSITION;
        Attenuation->TextureTransformFlags = D3DTTFF_COUNT2;
        Attenuation->UseMatrix = 1;
        Attenuation->AddressU = D3DTADDRESS_BORDER;
        // FAKEMATCH: the original has no unary plus. It makes a copy of each of the four parts before
        // the matrix is written, as retail does.
        Attenuation->Matrix = FMatrix(+WorldToLight.M[0][3], 0, 0, 0, +WorldToLight.M[1][3], 0, 0, 0,
            +WorldToLight.M[2][3], 0, 1, 0, +WorldToLight.M[3][3], 0.5f, 0, 1);
        Pass->StagesUsed++;
    }

    D3DLIGHT8 *DeviceLight = &RI->CurrentState->Lights[0];
    appMemzero(DeviceLight, sizeof(D3DLIGHT8));
    DeviceLight->Type = D3DLIGHT_DIRECTIONAL;
    DeviceLight->Position.x = Light->Position.X;
    DeviceLight->Position.y = Light->Position.Y;
    DeviceLight->Position.z = Light->Position.Z;
    DeviceLight->Direction.x = Light->Direction.X;
    DeviceLight->Direction.y = Light->Direction.Y;
    DeviceLight->Direction.z = Light->Direction.Z;
    DeviceLight->Attenuation0 = 1;
    FPlane Diffuse = Light->Color * Light->Actor->EchelonNormalInfluence;
    FPlane Ambient = Light->Color * (1.f - Light->Actor->EchelonNormalInfluence);
    DeviceLight->Diffuse.r = Diffuse.X;
    DeviceLight->Diffuse.g = Diffuse.Y;
    DeviceLight->Diffuse.b = Diffuse.Z;
    DeviceLight->Ambient.r = Ambient.X;
    DeviceLight->Ambient.g = Ambient.Y;
    DeviceLight->Ambient.b = Ambient.Z;
    appMemcpy(&RI->RenDev->DeferredState.Lights[0], DeviceLight, sizeof(D3DLIGHT8));
    RI->RenDev->DeferredState.LightEnabled[0] = 1;
    RI->CurrentState->LightEnabled[0] = 1;
    Pass->Stages[0].ColorArg1 = D3DTA_TEXTURE;
    Pass->Stages[0].ColorArg2 = D3DTA_DIFFUSE;
    Pass->Stages[0].ColorOp = D3DTOP_MODULATE2X;
}

// Scaffolding for the link, not part of the unit.
void Escape(const void *Pointer);

void Driver_setup_projected_light(FD3DMaterialSetup **Setups)
{
    Escape(&GMalloc);
    Setups[0] = new(L"D3DMaterialState") FD3DSetup7c;
}
