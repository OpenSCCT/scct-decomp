// versus_d3d_setup_sets_link.cpp -- functions that the setups' Set() call, for the link
//
// Linked as context of versus_d3d_setup_sets.cpp. The recorded copies are elsewhere.

#define VERSUS_MATRIX_PLANES_CALLED   // retail calls the copy out of line
#include "versus_d3d_setup_classes.h"

void Escape(const void *Pointer);

// FAKEMATCH: the original is FMatrix::operator* in the engine library, called here and not expanded.
__declspec(noinline) FMatrix FMatrix::operator*(const FMatrix &Other) const
{
    FMatrix Result;
    Result.M[0][0] = M[0][0] * Other.M[0][0] + M[0][1] * Other.M[1][0] +
        M[0][2] * Other.M[2][0] + M[0][3] * Other.M[3][0];
    Result.M[0][1] = M[0][0] * Other.M[0][1] + M[0][1] * Other.M[1][1] +
        M[0][2] * Other.M[2][1] + M[0][3] * Other.M[3][1];
    Result.M[0][2] = M[0][0] * Other.M[0][2] + M[0][1] * Other.M[1][2] +
        M[0][2] * Other.M[2][2] + M[0][3] * Other.M[3][2];
    Result.M[0][3] = M[0][0] * Other.M[0][3] + M[0][1] * Other.M[1][3] +
        M[0][2] * Other.M[2][3] + M[0][3] * Other.M[3][3];
    Result.M[1][0] = M[1][0] * Other.M[0][0] + M[1][1] * Other.M[1][0] +
        M[1][2] * Other.M[2][0] + M[1][3] * Other.M[3][0];
    Result.M[1][1] = M[1][0] * Other.M[0][1] + M[1][1] * Other.M[1][1] +
        M[1][2] * Other.M[2][1] + M[1][3] * Other.M[3][1];
    Result.M[1][2] = M[1][0] * Other.M[0][2] + M[1][1] * Other.M[1][2] +
        M[1][2] * Other.M[2][2] + M[1][3] * Other.M[3][2];
    Result.M[1][3] = M[1][0] * Other.M[0][3] + M[1][1] * Other.M[1][3] +
        M[1][2] * Other.M[2][3] + M[1][3] * Other.M[3][3];
    Result.M[2][0] = M[2][0] * Other.M[0][0] + M[2][1] * Other.M[1][0] +
        M[2][2] * Other.M[2][0] + M[2][3] * Other.M[3][0];
    Result.M[2][1] = M[2][0] * Other.M[0][1] + M[2][1] * Other.M[1][1] +
        M[2][2] * Other.M[2][1] + M[2][3] * Other.M[3][1];
    Result.M[2][2] = M[2][0] * Other.M[0][2] + M[2][1] * Other.M[1][2] +
        M[2][2] * Other.M[2][2] + M[2][3] * Other.M[3][2];
    Result.M[2][3] = M[2][0] * Other.M[0][3] + M[2][1] * Other.M[1][3] +
        M[2][2] * Other.M[2][3] + M[2][3] * Other.M[3][3];
    Result.M[3][0] = M[3][0] * Other.M[0][0] + M[3][1] * Other.M[1][0] +
        M[3][2] * Other.M[2][0] + M[3][3] * Other.M[3][0];
    Result.M[3][1] = M[3][0] * Other.M[0][1] + M[3][1] * Other.M[1][1] +
        M[3][2] * Other.M[2][1] + M[3][3] * Other.M[3][1];
    Result.M[3][2] = M[3][0] * Other.M[0][2] + M[3][1] * Other.M[1][2] +
        M[3][2] * Other.M[2][2] + M[3][3] * Other.M[3][2];
    Result.M[3][3] = M[3][0] * Other.M[0][3] + M[3][1] * Other.M[1][3] +
        M[3][2] * Other.M[2][3] + M[3][3] * Other.M[3][3];
    return Result;
}

// FAKEMATCH: the original is recorded at 0x78220. This body only has its size and its calls.
__declspec(noinline) void FD3DVertexShaderSetup::SetShaderTransforms(FD3DRenderInterface *RI)
{
    appMemcpy(RI, &RI->CurrentState->CameraToScreen, sizeof(FMatrix));
    RI->RenDev->Direct3DDevice8->SetTransform(3, &RI->CurrentState->CameraToScreen);
    RI->RenDev->DeferredState.InvalidateMatrix(10);
    SetTransformConstants(RI);
}

// FAKEMATCH: the original is recorded at 0x74bf0.
void FD3DSetup2c::InitPass(FD3DRenderInterface *RI)
{
    FD3DMaterialState *Pass = RI->CurrentState->Passes[0];
    FD3DStageState *Stage = &Pass->Stages[2];
    Stage->Matrix = FMatrix(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    Stage->Matrix.M[2][0] = Stage->Matrix.M[2][1] = Stage->Matrix.M[2][2] = 0.0002f;
    Stage->UseMatrix = 1;
    Stage->TexCoordIndex = 0x20000;
    Stage->TextureTransformFlags = 3;
    Stage->Texture = 0;
    Pass->StagesUsed = 3;
}

// FAKEMATCH: the original is recorded at 0x75ce0.
void FD3DSetup34::ResetStage(FD3DRenderInterface *RI, INT Index)
{
    FD3DMaterialState *Pass = RI->CurrentState->Passes[0];
    Pass->Stages[Index].Matrix = FMatrix(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    Pass->Stages[Index].UseMatrix = 1;
    Pass->Stages[Index].Matrix.M[2][0] = Pass->Stages[Index].Matrix.M[2][1] =
        Pass->Stages[Index].Matrix.M[2][2] = 0.0002f;
    Pass->Stages[Index].TexCoordIndex = 0x20000;
    Pass->Stages[Index].TextureTransformFlags = 3;
    Pass->Stages[Index].Texture = 0;
    Pass->StagesUsed = Index + 1;
}

void EscapeMembers()
{
    void (FD3DVertexShaderSetup::*Pointer)(FD3DRenderInterface *) =
        &FD3DVertexShaderSetup::SetShaderTransforms;
    Escape(&Pointer);
}

void Driver_setup_sets_link(FD3DSetup34 *Setup34, FD3DSetup2c *Setup2c, FD3DRenderInterface *RI,
    INT Index)
{
    Setup34->ResetStage(RI, Index);
    Setup2c->InitPass(RI + 1);
}
