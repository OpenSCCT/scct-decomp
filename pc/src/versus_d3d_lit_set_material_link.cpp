// versus_d3d_lit_set_material_link.cpp -- what the lit setup calls, linked in as context
//
// Never a unit of its own. The bodies follow the recorded units that the comments name.

#define VERSUS_MATRIX_PLANES_CALLED   // retail calls the copy out of line
#include "versus_d3d_lit_set_material.h"

// 0x6d210. The name is invented.
__declspec(noinline) void SetStageDiffuseAlone(FD3DStageState *Stage, FD3DRenderInterface *RI)
{
    Stage->ColorArg1 = D3DTA_DIFFUSE;
    Stage->ColorArg2 = RI->CurrentState->LightingModulate2X ? D3DTA_DIFFUSE : Stage->ColorArg2;
    Stage->ColorOp = RI->CurrentState->LightingModulate2X ? D3DTOP_ADD : D3DTOP_SELECTARG1;
    Stage->AlphaArg1 = D3DTA_DIFFUSE;
    Stage->AlphaOp = D3DTOP_SELECTARG1;
}

/*
================
FD3DRenderInterface::SetLightingOnly

The name is invented. The statements are those of the recorded unit versus-vd-71b00. Retail calls
SetStageLightmap, 0x6d180, where this link expands it.
================
*/
void FD3DRenderInterface::SetLightingOnly()
{
    SetStageDiffuseAlone(&CurrentState->Passes[0]->Stages[0], this);
    INT NumStages = 1;
    if (CurrentState->Lightmap) {
        SetStageLightmap(&CurrentState->Passes[0]->Stages[1], CurrentState->Lightmap);
        NumStages = 2;
    }
    CurrentState->Passes[0]->StagesUsed = NumStages;
    CurrentState->NumPasses = 1;
}
