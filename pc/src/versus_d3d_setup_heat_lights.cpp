// versus_d3d_setup_heat_lights.cpp -- the lights of the heat vision's setups
//
// Class and member names are invented unless a comment says otherwise.

#include "versus_d3d_setup_lights.h"

inline FVector operator*(const FVector &V, FLOAT Scale)
{
    return FVector(V.X * Scale, V.Y * Scale, V.Z * Scale);
}

inline FVector TransformFVector(const FMatrix &Matrix, const FVector &V)
{
    return Matrix.TransformFPlane(FPlane(V.X, V.Y, V.Z, 1.f));
}

// Hands the first light to the device and switches it on.
__forceinline void SetFirstLight(FD3DRenderInterface *RI, D3DLIGHT8 *Light)
{
    appMemcpy(&RI->RenDev->DeferredState.Lights[0], Light, sizeof(D3DLIGHT8));
    RI->RenDev->DeferredState.LightEnabled[0] = 1;
    RI->CurrentState->LightEnabled[0] = 1;
    RI->RenDev->DeferredState.Lighting = 1;
    RI->RenDev->Direct3DDevice8->SetRenderState(D3DRS_DIFFUSEMATERIALSOURCE, 0);
}

/*
================
SetHeatLight

A member of the setup in the original. The heat is the green of the first light. Mode 2 takes it
from the vertices instead.
================
*/
void __stdcall SetHeatLight(FD3DSetup2c *Setup, FD3DRenderInterface *RI, INT Mode, UBOOL Lit,
    FLOAT Heat)
{
    FD3DMaterialState *Pass = RI->CurrentState->Passes[0];
    if (Mode == 2) {
        Pass->Stages[3].TexCoordIndex = 1;
    } else {
        Pass->Stages[3].TexCoordIndex = 0;
    }
    D3DLIGHT8 *Light = &RI->CurrentState->Lights[0];

    if (Lit && Mode != 3 && Mode != 2) {
        Light->Diffuse.r = 0;
        Light->Diffuse.g = Heat * 0.7f;
        Light->Diffuse.b = 0;
        Light->Ambient.r = 0;
        Light->Ambient.g = Heat * 0.3f;
        Light->Ambient.b = 0;
        SetFirstLight(RI, Light);
    } else if (Mode == 2) {
        RI->RenDev->DeferredState.Lighting = 0;
        RI->RenDev->Direct3DDevice8->SetRenderState(D3DRS_DIFFUSEMATERIALSOURCE, 2);
    } else if (!Lit && Mode == 0) {
        Light->Diffuse.r = 0;
        Light->Diffuse.g = 0;
        Light->Diffuse.b = 0;
        Light->Ambient.r = 0;
        Light->Ambient.g = Heat;
        Light->Ambient.b = 0;
        SetFirstLight(RI, Light);
    } else {
        RI->RenDev->DeferredState.LightEnabled[0] = 0;
        RI->RenDev->DeferredState.Lighting = 1;
        RI->RenDev->Direct3DDevice8->SetRenderState(D3DRS_DIFFUSEMATERIALSOURCE, 0);
    }
}

/*
================
FD3DSetup30::SetHeatPasses

One pass for each source of heat, eight at most. Both stages look the distance up in the same
attenuation texture, which is centered on the source.
================
*/
void FD3DSetup30::SetHeatPasses(FD3DRenderInterface *RI, FDynamicLightList *Lights)
{
    FD3DTexture *Texture = RI->CurrentState->Passes[0]->Stages[0].Texture;
    if (!Texture) {
        Texture = RI->CacheTexture(Lights->Light->Actor->Level->pOmniAtten2D->Get(
            RI->LockedViewport->CurrentTime, RI->LockedViewport)->GetRenderInterface());
        RI->CurrentState->Passes[0]->Stages[0].Texture = Texture;
    }
    RI->CurrentState->NumPasses = 0;
    for (; Lights && RI->CurrentState->NumPasses < 8; Lights = Lights->Next) {
        FD3DMaterialState *Pass = RI->CurrentState->Passes[RI->CurrentState->NumPasses];
        FDynamicLight *Light = Lights->Light;
        FLOAT Scale = 0.5f / Light->Actor->HeatRadius;
        FVector Location = TransformFVector(RI->CurrentState->WorldToCamera,
            Light->Actor->Location) * Scale;
        Pass->Stages[1].Texture = Texture;
        Pass->Stages[0].Texture = Texture;
        Pass->Stages[0].Matrix.M[1][1] = Scale;
        Pass->Stages[0].Matrix.M[2][0] = Scale;
        Pass->Stages[1].Matrix.M[0][0] = Scale;
        FVector Offset = FVector(0.5f, 0.5f, 0.5f) - Location;
        Pass->Stages[0].Matrix.M[3][0] = Offset.Z;
        Pass->Stages[0].Matrix.M[3][1] = Offset.Y;
        Pass->Stages[1].Matrix.M[3][0] = Offset.X;
        Pass->PixelShaderConstants[0] = FPlane(0, Light->Actor->HeatIntensity, 0, 0);
        RI->CurrentState->NumPasses++;
    }
}

// Scaffolding for the link, not part of the unit. These stand for the recorded callers at 0x62180
// and 0x621b0: each setup is a member of the interface.
void Escape(const void *Pointer);

class FD3DHeatInterface : public FD3DRenderInterface {
public:
    void CallHeatLight(INT Mode, UBOOL Lit, FLOAT Heat)
    {
        SetHeatLight((FD3DSetup2c *)((BYTE *)this + 0x2c), this, Mode, Lit, Heat);
    }
    void CallHeatPasses(FDynamicLightList *Lights)
    {
        ((FD3DSetup30 *)((BYTE *)this + 0x30))->SetHeatPasses(this, Lights);
    }
};

void Driver_setup_heat_lights()
{
    Escape(&GMalloc);
    void (FD3DHeatInterface::*Light)(INT, UBOOL, FLOAT) = &FD3DHeatInterface::CallHeatLight;
    void (FD3DHeatInterface::*Passes)(FDynamicLightList *) = &FD3DHeatInterface::CallHeatPasses;
    Escape(&Light);
    Escape(&Passes);
}
