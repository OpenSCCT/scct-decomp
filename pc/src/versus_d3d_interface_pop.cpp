// versus_d3d_interface_pop.cpp -- the function of the Direct3D render interface that goes back to
// the render state that PushState saved
#include "versus_build.h"
#include "versus_d3d_interface.h"

inline DWORD GetD3DStencilValue(INT Value);

// Makes the previous state current and gives the device everything that it holds.
void FD3DRenderInterface::PopState()
{
    FD3DRenderState *OldState = &States[CurrentStateIndex];
    CurrentStateIndex--;
    FD3DRenderState *NewState = CurrentState = &States[CurrentStateIndex];

    RenDev->DeferredState.Lighting = NewState->UseDynamicLighting != 0;
    RenDev->DeferredState.ColorVertex = NewState->UseStaticLighting != 0;

    if (OldState->RenderTarget == NewState->RenderTarget &&
            OldState->DepthStencilSurface == NewState->DepthStencilSurface) {
        if (OldState->ViewportX != NewState->ViewportX ||
                OldState->ViewportY != NewState->ViewportY ||
                OldState->ViewportWidth != NewState->ViewportWidth ||
                OldState->ViewportHeight != NewState->ViewportHeight) {
            SetViewport(NewState->ViewportX, NewState->ViewportY, NewState->ViewportWidth,
                NewState->ViewportHeight);
        }
    } else {
        RenDev->Direct3DDevice8->SetRenderTarget(NewState->RenderTarget,
            NewState->DepthStencilSurface);
        SetViewport(NewState->ViewportX, NewState->ViewportY, NewState->ViewportWidth,
            NewState->ViewportHeight);
    }

    RenDev->DeferredState.ZBias = NewState->ZBias;
    RenDev->DeferredState.StencilFunc = GetD3DStencilValue(NewState->StencilCompare);
    RenDev->DeferredState.StencilRef = NewState->StencilRef & 0xff;
    RenDev->DeferredState.StencilMask = NewState->StencilMask & 0xff;
    RenDev->DeferredState.StencilFail = GetD3DStencilValue(NewState->StencilFailOp);
    RenDev->DeferredState.StencilZFail = GetD3DStencilValue(NewState->StencilZFailOp);
    RenDev->DeferredState.StencilPass = GetD3DStencilValue(NewState->StencilPassOp);
    RenDev->DeferredState.StencilWriteMask = NewState->StencilWriteMask & 0xff;

    RenDev->DeferredState.SetMatrix(10, &NewState->LocalToWorld);
    RenDev->DeferredState.SetMatrix(8, &NewState->WorldToCamera);
    RenDev->DeferredState.SetMatrix(9, &NewState->CameraToScreen);

    if (NewState->VertexShader) {
        RenDev->DeferredState.VertexShader = NewState->VertexShader->Handle;
    } else {
        RenDev->DeferredState.VertexShader = D3DFVF_XYZ;
    }
    CurrentState->VertexShader = NewState->VertexShader;

    INT i;
    for (i = 0; i < NewState->NumVertexStreams; i++) {
        RenDev->DeferredState.SetStream(i, NewState->VertexStreams[i]->Direct3DVertexBuffer8,
            NewState->VertexStreamStrides[i]);
    }
    for (i = NewState->NumVertexStreams; i < OldState->NumVertexStreams; i++) {
        RenDev->DeferredState.SetStream(i, 0, 0);
    }
    CurrentState->NumVertexStreams = NewState->NumVertexStreams;

    if (NewState->IndexBuffer) {
        RenDev->DeferredState.SetIndices(NewState->IndexBuffer->Direct3DIndexBuffer8,
            NewState->BaseVertexIndex);
    } else {
        RenDev->DeferredState.SetIndices(0, 0);
    }

    RenDev->DeferredState.CullMode = NewState->CullMode;
    RenDev->DeferredState.Ambient = NewState->AmbientColor;
    for (i = 0; i < 8; i++) {
        RenDev->DeferredState.LightEnabled[i] = NewState->LightEnabled[i];
        appMemcpy(&RenDev->DeferredState.Lights[i], &NewState->Lights[i], sizeof(_D3DLIGHT8));
    }

    RenDev->DeferredState.FogEnable = NewState->FogEnabled != 0;
    RenDev->DeferredState.FogColor = NewState->FogColor;
    RenDev->DeferredState.FogStart = NewState->FogStart;
    RenDev->DeferredState.FogEnd = NewState->FogEnd;

    for (i = 0; i < OldState->NumPasses; i++) {
        OldState->Passes[i]->RefCount--;
        FD3DMaterialState *Pass = OldState->Passes[i];
        if (Pass->RefCount == 0) {
            MaterialStates.AddItem(Pass);
        }
        OldState->Passes[i] = 0;
    }
    CurrentState->CommittedPass = 0;
}

// The device's number for a stencil comparison or operation.
inline DWORD GetD3DStencilValue(INT Value)
{
    switch (Value) {
    case 1:
        return 1;
    case 2:
        return 2;
    case 3:
        return 3;
    case 4:
        return 4;
    case 5:
        return 5;
    case 6:
        return 6;
    case 7:
        return 7;
    case 8:
        return 8;
    default:
        return 1;
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
inline void *operator new(unsigned int, void *Place) { return Place; }
void Driver_60c40(FD3DRenderInterface *RI, void *Memory)
{
    Escape(&GMalloc);
    Escape(new(Memory) FD3DRenderInterface);
}
