// versus_d3d_setup_sets.cpp -- Set() of six material setups: the state for the device
//
// Class and member names are invented unless a comment says otherwise.

#define VERSUS_MATRIX_PLANES_CALLED   // retail calls the copy out of line
#include "versus_d3d_setup_classes.h"
#include "versus_app_memzero.h"

/*
================
FD3DSetup2c::Set

One light at the camera, shining along the view, and one pass.
================
*/
void FD3DSetup2c::Set(FD3DRenderInterface *Interface)
{
    // FAKEMATCH: the original of these two aliases is not known. Retail keeps a second copy of the
    // parameter on the stack and reaches the device through its address in the interface.
    FD3DRenderInterface *RI = Interface;
    UD3DRenderDevice *&RenDev = RI->RenDev;
    RenDev->Direct3DDevice8->SetRenderState(D3DRS_EMISSIVEMATERIALSOURCE, 0);
    RenDev->Direct3DDevice8->SetRenderState(D3DRS_DIFFUSEMATERIALSOURCE, 0);
    RenDev->DeferredState.Lighting = 1;
    RI->CurrentState->UseDynamicLighting = 1;
    RI->CurrentState->AmbientColor = 0;

    D3DLIGHT8 *Light = &RI->CurrentState->Lights[0];
    appMemzero(Light, sizeof(D3DLIGHT8));
    Light->Type = 3;
    Light->Position = FVector(RI->CurrentState->WorldToCamera.M[3][0],
        RI->CurrentState->WorldToCamera.M[3][1], RI->CurrentState->WorldToCamera.M[3][2]);
    Light->Direction = FVector(RI->CurrentState->WorldToCamera.M[0][2],
        RI->CurrentState->WorldToCamera.M[1][2], RI->CurrentState->WorldToCamera.M[2][2]);
    Light->Attenuation0 = 1.f;
    Light->Attenuation1 = 0;
    Light->Attenuation2 = 0;
    for (INT i = 1; i < 8; i++) {
        RenDev->DeferredState.LightEnabled[i] = 0;
        RI->CurrentState->LightEnabled[i] = 0;
    }
    RenDev->DeferredState.Ambient = 0xff000000;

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
    InitPass(RI);
}

/*
================
FD3DSetup34::Set

No lights and one pass that writes only two of the color channels.
================
*/
void FD3DSetup34::Set(FD3DRenderInterface *RI)
{
    RI->RenDev->Direct3DDevice8->SetRenderState(D3DRS_EMISSIVEMATERIALSOURCE, 0);
    RI->RenDev->Direct3DDevice8->SetRenderState(D3DRS_DIFFUSEMATERIALSOURCE, 0);
    RI->RenDev->DeferredState.Lighting = 0;
    RI->CurrentState->UseDynamicLighting = 0;
    RI->CurrentState->AmbientColor = 0;
    for (INT i = 0; i < 8; i++) {
        UD3DRenderDevice *RenDev = RI->RenDev;
        RenDev->DeferredState.LightEnabled[i] = 0;
        FRenderState *State = RI->CurrentState;
        State->LightEnabled[i] = 0;
    }
    RI->RenDev->DeferredState.Ambient = 0xff000000;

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
    ResetStage(RI, 1);
    RI->EnableColorWrite(0, 0, 1, 1);
    RI->CurrentState->Passes[0]->Stages[0].ColorOp = D3DTOP_SELECTARG2;
    RI->CurrentState->Passes[0]->Stages[1].ColorOp = D3DTOP_SELECTARG2;
    RI->CurrentState->Passes[0]->Stages[2].ColorOp = D3DTOP_SELECTARG2;
}

/*
================
FD3DSetup30::Set

Eight passes that all look a gradient up with the depth in the view and add it to one color channel.
================
*/
void FD3DSetup30::Set(FD3DRenderInterface *RI)
{
    RI->RenDev->DeferredState.Lighting = 0;
    RI->CurrentState->UseDynamicLighting = 0;
    RI->CurrentState->AmbientColor = 0;
    for (INT i = 0; i < 8; i++) {
        UD3DRenderDevice *RenDev = RI->RenDev;
        RenDev->DeferredState.LightEnabled[i] = 0;
        FRenderState *State = RI->CurrentState;
        State->LightEnabled[i] = 0;
    }
    RI->RenDev->DeferredState.Ambient = 0xff000000;

    for (i = 0; i < RI->CurrentState->NumPasses; i++) {
        FRenderState *State = RI->CurrentState;
        State->Passes[i]->RefCount--;
        FD3DMaterialState *Pass = RI->CurrentState->Passes[i];
        if (!Pass->RefCount) {
            RI->MaterialStates.AddItem(Pass);
        }
        RI->CurrentState->Passes[i] = 0;
    }
    RI->CurrentState->NumPasses = 1;
    RI->CurrentState->Passes[0] = RI->MaterialStates.Get(&RI->DefaultMaterialState);
    FD3DMaterialState *Pass = RI->CurrentState->Passes[0];

    Pass->Stages[0].Matrix = FMatrix(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 1, 1, 0, 1);
    Pass->Stages[0].TexCoordIndex = D3DTSS_TCI_CAMERASPACEPOSITION;
    Pass->Stages[0].UseMatrix = 1;
    Pass->Stages[0].TextureTransformFlags = 2;
    Pass->Stages[0].Texture = 0;
    RI->RenDev->SetBorderColor(0, 0xffffffff);
    Pass->Stages[0].AddressU = D3DTADDRESS_BORDER;
    Pass->Stages[0].AddressV = D3DTADDRESS_BORDER;

    Pass->Stages[1] = Pass->Stages[0];
    RI->RenDev->SetBorderColor(1, 0xffffffff);
    Pass->Stages[1].Matrix = FMatrix(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 1, 0.5f, 0, 1);

    Pass->AlphaBlending = 1;
    Pass->SrcBlend = D3DBLEND_ONE;
    Pass->DestBlend = D3DBLEND_ONE;
    Pass->ZWrite = 0;
    Pass->AlphaTest = 0;
    Pass->ZTest = 2;
    Pass->StagesUsed = 2;
    Pass->NumPixelShaderConstants = 1;
    Pass->PixelShader = RI->RenDev->unk_30f68;
    for (i = 1; i < 8; i++) {
        RI->CurrentState->Passes[i] = RI->MaterialStates.Get(RI->CurrentState->Passes[0]);
    }
    RI->EnableColorWrite(0, 0, 1, 0);
}

/*
================
FD3DSetup58::Set

A pass through a vertex shader that takes its texture coordinates from the position on the screen.
================
*/
void FD3DSetup58::Set(FD3DRenderInterface *RI)
{
    SetShaderTransforms(RI);
    // Give up the passes of the current state. A state that nobody holds is free for reuse.
    for (INT i = 0; i < RI->CurrentState->NumPasses; i++) {
        RI->CurrentState->Passes[i]->RefCount--;
        FD3DMaterialState *Pass = RI->CurrentState->Passes[i];
        if (!Pass->RefCount) {
            RI->MaterialStates.AddItem(Pass);
        }
        RI->CurrentState->Passes[i] = 0;
    }
    RI->CurrentState->Passes[0] = RI->MaterialStates.Get(&RI->DefaultMaterialState);
    RI->CurrentState->NumPasses = 1;
    for (i = 0; i < 8; i++) {
        UD3DRenderDevice *RenDev = RI->RenDev;
        RenDev->DeferredState.LightEnabled[i] = 0;
        FRenderState *State = RI->CurrentState;
        State->LightEnabled[i] = 0;
    }

    FD3DMaterialState *Pass = RI->CurrentState->Passes[0];
    RI->SetZBias(1);
    RI->RenDev->DeferredState.SetTexture(0, RI->RenDev->unk_30e24);
    Pass->Stages[0].Texture = 0;
    Pass->Stages[0].AlphaOp = D3DTOP_SELECTARG2;
    Pass->Stages[0].AlphaArg2 = D3DTA_TFACTOR;
    Pass->Stages[0].ColorOp = D3DTOP_SELECTARG1;
    Pass->Stages[0].ColorArg1 = D3DTA_TEXTURE;
    Pass->Stages[0].AddressU = D3DTADDRESS_CLAMP;
    Pass->Stages[0].AddressV = D3DTADDRESS_CLAMP;
    Pass->Stages[0].TextureTransformFlags = 0x100;
    FMatrix ScreenToTexture(0.5f, 0, 0, 0.5f / RI->RenDev->BackBufferWidth + 0.5f, 0, -0.5f, 0,
        0.5f / RI->RenDev->BackBufferHeight + 0.5f, 0, 0, 1, 0, 0, 0, 0, 1);
    RI->RenDev->Direct3DDevice8->SetVertexShaderConstant(12, &ScreenToTexture, 4);
    Pass->ZWrite = 0;
    Pass->StagesUsed = 1;
    Pass->AlphaBlending = 1;
    Pass->SrcBlend = D3DBLEND_SRCALPHA;
    Pass->DestBlend = D3DBLEND_INVSRCALPHA;
    RI->CurrentState->unk_558 = 0;
}

/*
================
FD3DSetup68::Set

One pass with an environment texture over the material, tinted by the texture factor.
================
*/
void FD3DSetup68::Set(FD3DRenderInterface *RI)
{
    RI->RenDev->DeferredState.Lighting = 0;
    RI->CurrentState->UseDynamicLighting = 0;
    RI->CurrentState->AmbientColor = 0;
    for (INT i = 0; i < 8; i++) {
        UD3DRenderDevice *RenDev = RI->RenDev;
        RenDev->DeferredState.LightEnabled[i] = 0;
        FRenderState *State = RI->CurrentState;
        State->LightEnabled[i] = 0;
    }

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

    Pass->Stages[0].Texture = 0;
    Pass->Stages[0].TexCoordIndex = 0;
    Pass->Stages[0].TextureTransformFlags = 2;
    Pass->Stages[0].ColorOp = D3DTOP_SELECTARG1;
    Pass->Stages[0].ColorArg1 = D3DTA_TEXTURE;
    Pass->Stages[0].AlphaOp = D3DTOP_SELECTARG1;
    Pass->Stages[0].AlphaArg1 = D3DTA_TEXTURE;

    if (!RI->LockedViewport->Actor->Level->unk_354) {
        RI->LockedViewport->Actor->Level->unk_354 = LoadObject<UTexture>(0,
            NAME_Echelon, NAME_None, NAME_EMFInvDarkBlue, 0, 0x2002, 0);
    }
    Pass->Stages[1].Texture = RI->CacheTexture(
        RI->LockedViewport->Actor->Level->unk_354->Get(
            RI->LockedViewport->CurrentTime, RI->LockedViewport)->GetRenderInterface());
    Pass->Stages[1].TexCoordIndex = D3DTSS_TCI_CAMERASPACEREFLECTIONVECTOR | 1;
    Pass->Stages[1].TextureTransformFlags = 2;
    Pass->Stages[1].ColorOp = D3DTOP_MODULATE;
    Pass->Stages[1].ColorArg1 = D3DTA_TEXTURE;
    Pass->Stages[1].ColorArg2 = D3DTA_TFACTOR;
    Pass->Stages[1].AlphaOp = D3DTOP_SELECTARG2;
    Pass->Stages[1].AlphaArg1 = D3DTA_TEXTURE;
    Pass->Stages[1].AlphaArg2 = D3DTA_CURRENT;
    Pass->Stages[1].UseMatrix = 1;
    Pass->Stages[1].Matrix = FMatrix(0.25f, 0, 0, 0, 0.25f, 0.5f, 0, 0,
        0, 0, 1, 0, 0.5f, 0.5f, 0, 1);
    Pass->StagesUsed = 2;
    Pass->ZWrite = 1;
    Pass->ZTest = 1;
    Pass->TextureFactor = 0xffffff;
}

/*
================
FD3DSetup70::Set

The same blended over the picture, with the texture factor in the alpha channel.
================
*/
void FD3DSetup70::Set(FD3DRenderInterface *RI)
{
    RI->RenDev->DeferredState.Lighting = 0;
    RI->CurrentState->UseDynamicLighting = 0;
    RI->CurrentState->AmbientColor = 0;
    for (INT i = 0; i < 8; i++) {
        UD3DRenderDevice *RenDev = RI->RenDev;
        RenDev->DeferredState.LightEnabled[i] = 0;
        FRenderState *State = RI->CurrentState;
        State->LightEnabled[i] = 0;
    }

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

    Pass->Stages[0].Texture = 0;
    Pass->Stages[0].TexCoordIndex = 0;
    Pass->Stages[0].TextureTransformFlags = 2;
    Pass->Stages[0].ColorOp = D3DTOP_SELECTARG1;
    Pass->Stages[0].ColorArg1 = D3DTA_TEXTURE;
    Pass->Stages[0].AlphaOp = D3DTOP_SELECTARG1;
    Pass->Stages[0].AlphaArg1 = D3DTA_TEXTURE;

    if (!RI->LockedViewport->Actor->Level->unk_354) {
        RI->LockedViewport->Actor->Level->unk_354 = LoadObject<UTexture>(0,
            NAME_Echelon, NAME_None, NAME_EMFInvDarkBlue, 0, 0x2002, 0);
    }
    Pass->Stages[1].Texture = RI->CacheTexture(
        RI->LockedViewport->Actor->Level->unk_354->Get(
            RI->LockedViewport->CurrentTime, RI->LockedViewport)->GetRenderInterface());
    Pass->Stages[1].TexCoordIndex = D3DTSS_TCI_CAMERASPACEREFLECTIONVECTOR | 1;
    Pass->Stages[1].TextureTransformFlags = 2;
    Pass->Stages[1].ColorOp = D3DTOP_SELECTARG1;
    Pass->Stages[1].ColorArg1 = D3DTA_TEXTURE;
    Pass->Stages[1].ColorArg2 = D3DTA_TFACTOR;
    Pass->Stages[1].AlphaOp = D3DTOP_MODULATE;
    Pass->Stages[1].AlphaArg1 = D3DTA_CURRENT;
    Pass->Stages[1].AlphaArg2 = D3DTA_TFACTOR;
    Pass->Stages[1].UseMatrix = 1;
    Pass->Stages[1].Matrix = FMatrix(0.25f, 0, 0, 0, 0.25f, 0.5f, 0, 0,
        0, 0, 1, 0, 0.5f, 0.5f, 0, 1);
    Pass->StagesUsed = 2;
    Pass->AlphaBlending = 1;
    Pass->SrcBlend = D3DBLEND_SRCALPHA;
    Pass->DestBlend = D3DBLEND_INVSRCALPHA;
    Pass->ZWrite = 0;
    Pass->ZTest = 1;
    Pass->TextureFactor = 0xffffffff;
}

// Scaffolding for the link, not part of the unit.
void Escape(const void *Pointer);

void Driver_setup_sets(FD3DMaterialSetup **Setups)
{
    Escape(&GMalloc);
    Setups[0] = new(L"D3DMaterialState") FD3DSetup58;
    Setups[1] = new(L"D3DMaterialState") FD3DSetup30;
    Setups[2] = new(L"D3DMaterialState") FD3DSetup68;
    Setups[3] = new(L"D3DMaterialState") FD3DSetup70;
    Setups[4] = new(L"D3DMaterialState") FD3DSetup2c;
    Setups[5] = new(L"D3DMaterialState") FD3DSetup34;
}
