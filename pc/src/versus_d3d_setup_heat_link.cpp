// versus_d3d_setup_heat_link.cpp -- a function that FD3DSetup34::SetMaterial calls, for the link
//
// Linked as context of versus_d3d_setup_heat_materials.cpp. The recorded copy is elsewhere.

#define VERSUS_MATRIX_PLANES_CALLED   // retail calls the copy out of line
#include "versus_d3d_vision_modifiers.h"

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
