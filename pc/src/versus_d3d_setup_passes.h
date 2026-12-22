#ifndef VERSUS_D3D_SETUP_PASSES_H
#define VERSUS_D3D_SETUP_PASSES_H

// versus_d3d_setup_passes.h -- the first steps that the setups' Set() functions have in common
//
// All names are invented: retail expands both functions in every setup.

#include "versus_d3d_setup_classes.h"

// Switches the device's eight lights off, for the device and in the interface's copy.
__forceinline void SwitchLightsOff(FD3DRenderInterface *RI)
{
    for (INT i = 0; i < 8; i++) {
        UD3DRenderDevice *RenDev = RI->RenDev;
        RenDev->DeferredState.LightEnabled[i] = 0;
        FRenderState *State = RI->CurrentState;
        State->LightEnabled[i] = 0;
    }
}

// ReleasePassesExpanded with the state in a local variable.
__forceinline void ReleaseStatePasses(FD3DRenderInterface *RI)
{
    for (INT i = 0; i < RI->CurrentState->NumPasses; i++) {
        FRenderState *State = RI->CurrentState;
        State->Passes[i]->RefCount--;
        FD3DMaterialState *Pass = RI->CurrentState->Passes[i];
        if (!Pass->RefCount) {
            INT Index = AddPointerExpanded(RI->MaterialStates);
            ((FD3DMaterialState **)RI->MaterialStates.Data)[Index] = Pass;
        }
        RI->CurrentState->Passes[i] = 0;
    }
}

#endif
