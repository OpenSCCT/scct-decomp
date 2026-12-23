// versus_d3d_setup_small.cpp -- the short functions of the material setups
//
// Class and member names are invented unless a comment says otherwise.

#define VERSUS_MATRIX_PLANES_CALLED   // retail calls the copy out of line
#include "versus_d3d_setup_classes.h"

/*
================
FD3DSetup58::Restore
================
*/
void FD3DSetup58::Restore(FD3DRenderInterface *RI)
{
    RI->RenDev->DeferredState.SetTexture(0, 0);
    RI->SetZBias(0);
    RI->RenDev->DeferredState.InvalidateMatrix(10);
}

/*
================
FD3DSetup64::SetMaterial

Every material is drawn the same way.
================
*/
void FD3DSetup64::SetMaterial(FD3DRenderInterface *RI, UMaterial *Material, INT *NumPasses)
{
    if (NumPasses) {
        *NumPasses = RI->CurrentState->NumPasses;
    }
}

/*
================
FD3DSetup64::Restore
================
*/
void FD3DSetup64::Restore(FD3DRenderInterface *RI)
{
    RI->RenDev->DeferredState.SetTexture(0, 0);
}

/*
================
FD3DSetup7c::Set
================
*/
void FD3DSetup7c::Set(FD3DRenderInterface *RI)
{
    RI->RenDev->SetBorderColor(0, 0);
    RI->RenDev->SetBorderColor(1, 0);
    RI->RenDev->SetBorderColor(2, 0);
    RI->RenDev->SetBorderColor(3, 0);
}

/*
================
FD3DSetup4c::Restore

Gives the device back its usual material sources, stencil switch and texture filters.
================
*/
void FD3DSetup4c::Restore(FD3DRenderInterface *RI)
{
    RI->RenDev->DeferredState.SetTexture(0, 0);
    RI->RenDev->Direct3DDevice8->SetRenderState(D3DRS_EMISSIVEMATERIALSOURCE, 1);
    RI->RenDev->Direct3DDevice8->SetRenderState(D3DRS_DIFFUSEMATERIALSOURCE, 2);
    RI->RenDev->Direct3DDevice8->SetRenderState(D3DRS_STENCILENABLE, RI->RenDev->UseStencil);
    RI->RenDev->DeferredState.LightEnabled[0] = 0;
    RI->CurrentState->LightEnabled[0] = 0;
    if (GShadowMapFormat == 0x15) {
        RI->RenDev->DeferredState.SetTexture(3, 0);
        DWORD Filter = RI->RenDev->LevelOfAnisotropy > 1 ? 3 : 2;
        RI->RenDev->Direct3DDevice8->SetTextureStageState(0, D3DTSS_MINFILTER, Filter);
        RI->RenDev->Direct3DDevice8->SetTextureStageState(0, D3DTSS_MAGFILTER, Filter);
        RI->RenDev->Direct3DDevice8->SetTextureStageState(3, D3DTSS_MINFILTER, Filter);
        RI->RenDev->Direct3DDevice8->SetTextureStageState(3, D3DTSS_MAGFILTER, Filter);
        if (GShadowDetail) {
            RI->RenDev->Direct3DDevice8->SetTextureStageState(4, D3DTSS_MINFILTER, Filter);
            RI->RenDev->Direct3DDevice8->SetTextureStageState(4, D3DTSS_MAGFILTER, Filter);
        }
    }
}

/*
================
FD3DSetup4c::VirtualSlot10

Turns the light around.
================
*/
void FD3DSetup4c::VirtualSlot10(FD3DRenderInterface *RI)
{
    D3DLIGHT8 *Light = &RI->CurrentState->Lights[0];
    Light->Direction.X = -Light->Direction.X;
    Light->Direction.Y = -Light->Direction.Y;
    Light->Direction.Z = -Light->Direction.Z;
}

/*
================
FD3DSetup4c::EnableLighting

The setup keeps its own light.
================
*/
void FD3DSetup4c::EnableLighting(FD3DRenderInterface *RI, UBOOL UseDynamic, UBOOL UseStatic,
        FBaseTexture *Lightmap, UBOOL LightingOnly, FSphere LitSphere)
{
    RI->CurrentState->LightingModulate2X = 1;
}

/*
================
FD3DSetup4c::SetMaterial
================
*/
void FD3DSetup4c::SetMaterial(FD3DRenderInterface *RI, UMaterial *Material, INT *NumPasses)
{
    if (NumPasses) {
        *NumPasses = RI->CurrentState->NumPasses;
    }
    if (Material && Material->bEchelonLightThrough) {
        RI->RenDev->DeferredState.LightEnabled[1] = 1;
        RI->CurrentState->LightEnabled[1] = 1;
        RI->CurrentState->Passes[0]->TwoSided = 1;
    } else {
        RI->RenDev->DeferredState.LightEnabled[1] = 0;
        RI->CurrentState->LightEnabled[1] = 0;
        RI->CurrentState->Passes[0]->TwoSided = 0;
    }
}

/*
================
FD3DSetup50::Set

The spotlight with a pixel shader that depends on the kind of light.
================
*/
void FD3DSetup50::Set(FD3DRenderInterface *RI)
{
    FD3DSetup4c::Set(RI);
    if (GShadowMapFormat == 0x15) {
        if (!(RI->unk_18->unk_34 & 0xc)) {
            RI->CurrentState->Passes[0]->PixelShader = RI->RenDev->unk_30e48;
        } else {
            RI->CurrentState->Passes[0]->PixelShader = RI->RenDev->unk_30e50;
        }
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(const void *Pointer);

void Driver_setup_small(FD3DMaterialSetup **Setups)
{
    Escape(&GMalloc);
    Setups[0] = new(L"D3DMaterialState") FD3DSetup58;
    Setups[1] = new(L"D3DMaterialState") FD3DSetup64;
    Setups[2] = new(L"D3DMaterialState") FD3DSetup7c;
    Setups[3] = new(L"D3DMaterialState") FD3DSetup4c;
    Setups[4] = new(L"D3DMaterialState") FD3DSetup50;
}
