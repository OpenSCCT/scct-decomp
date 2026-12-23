// versus_d3d_lit_setup.cpp -- how a material setup hands the lights to the device
//
// Class and member names are invented unless a comment says otherwise.

#include "versus_d3d_setup_classes.h"

/*
================
FD3DLitSetup::EnableLighting
================
*/
void FD3DLitSetup::EnableLighting(FD3DRenderInterface *RI, UBOOL UseDynamic, UBOOL UseStatic,
    FBaseTexture *Lightmap, UBOOL LightingOnly, FSphere LitSphere)
{
    FD3DTexture *Texture = 0;
    if (Lightmap) {
        Texture = RI->CacheTexture(Lightmap);
    }
    RI->CurrentState->Lightmap = Texture;
    RI->CurrentState->LightingOnly = LightingOnly;
    if (Texture && !UseStatic && RI->EffectAlpha) {
        RI->RenDev->DeferredState.Lighting = 1;
        RI->CurrentState->UseDynamicLighting = 0;
        for (INT i = 0; i < 8; i++) {
            if (RI->CurrentState->LightEnabled[i]) {
                RI->RenDev->DeferredState.LightEnabled[i] = 0;
                RI->CurrentState->LightEnabled[i] = 0;
            }
        }
        DWORD Ambient = RI->EffectAlpha / 2;
        RI->CurrentState->AmbientColor =
            FColor(Ambient, Ambient, Ambient, 0);
        RI->RenDev->DeferredState.Ambient = RI->CurrentState->AmbientColor;
    } else {
        RI->RenDev->DeferredState.Lighting = UseDynamic;
        RI->CurrentState->UseDynamicLighting = UseDynamic;
    }
    RI->RenDev->DeferredState.ColorVertex = UseStatic;
    RI->CurrentState->UseStaticLighting = UseStatic;
    RI->CurrentState->LightingModulate2X = 1;
    RI->CurrentState->LitSphere = LitSphere;
}

/*
================
FD3DUnlitSetup::EnableLighting
================
*/
void FD3DUnlitSetup::EnableLighting(FD3DRenderInterface *RI, UBOOL UseDynamic, UBOOL UseStatic,
    FBaseTexture *Lightmap, UBOOL LightingOnly, FSphere LitSphere)
{
    FD3DLitSetup::EnableLighting(RI, 0, 0, 0, 0, FSphere(GMath_Zero, 0.f));
}

// Scaffolding for the link, not part of the unit.
void Escape(const void *Pointer);

void Driver_lit_setup(FD3DMaterialSetup **Setups)
{
    Escape(&GMalloc);
    Escape((void *)&GMath_Zero);
    Setups[0] = new(L"D3DMaterialState") FD3DUnlitSetup;
}
