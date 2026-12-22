// versus_d3d_setup_fade.cpp -- the setup with a strength that falls off with the distance
//
// Class and member names are invented unless a comment says otherwise.

#include "versus_d3d_setup_classes.h"

extern "C" double sqrt(double Value);
#pragma intrinsic(sqrt)
extern "C" FMatrix *__stdcall D3DXMatrixMultiply(FMatrix *Out, const FMatrix *A, const FMatrix *B);
extern "C" FMatrix *__stdcall D3DXMatrixTranspose(FMatrix *Out, const FMatrix *Matrix);

inline FPlane operator-(const FPlane &A, const FPlane &B)
{
    return FPlane(A.X - B.X, A.Y - B.Y, A.Z - B.Z, A.W - B.W);
}

inline FLOAT GetSize(FVector V)
{
    return (FLOAT)sqrt(V.X * V.X + V.Y * V.Y + V.Z * V.Z);
}

/*
================
FD3DSetup58::SetFade

The material's alpha, and the strength of the effect: full at the viewer and none from 1500
units on.
================
*/
void FD3DSetup58::SetFade(FD3DRenderInterface *RI, BYTE Alpha, const FPlane &Location,
    const FVector &ViewLocation)
{
    unk_4 = Alpha / 255.f;
    FLOAT Distance = GetSize(Location - FPlane(ViewLocation, 1));
    if (Distance >= 1500.f) {
        unk_8 = 0;
    } else {
        unk_8 = 1 - Distance / 1500.f;
    }
    RI->CurrentState->Passes[0]->TextureFactor = ((INT)(unk_4 * 255.f) << 24) | 0x7f997f;
    RI->CurrentState->unk_558 = 0;
}

/*
================
FD3DSetup58::SetTransformConstants

The vertex shader's matrices. The strength sets how far the texture moves, in pixels of a screen of
640 by 480.
================
*/
void FD3DSetup58::SetTransformConstants(FD3DRenderInterface *RI)
{
    FMatrix LocalToScreen;
    FMatrix LocalToScaled;
    D3DXMatrixMultiply(&LocalToScreen, &RI->CurrentState->LocalToWorld,
        &RI->CurrentState->WorldToCamera);
    FLOAT Scale = unk_8 * 10.f;
    FMatrix ScaleMatrix(Scale * (-1.f / 640.f), 0, 0, 0, 0, Scale * (1.f / 480.f), 0, 0, 0, 0, 1, 0,
        0, 0, 0, 1);
    D3DXMatrixMultiply(&LocalToScaled, &LocalToScreen, &ScaleMatrix);
    D3DXMatrixTranspose(&LocalToScaled, &LocalToScaled);
    RI->RenDev->Direct3DDevice8->SetVertexShaderConstant(16, &LocalToScaled, 2);
    D3DXMatrixMultiply(&LocalToScreen, &LocalToScreen, &RI->CurrentState->CameraToScreen);
    D3DXMatrixTranspose(&LocalToScreen, &LocalToScreen);
    RI->RenDev->Direct3DDevice8->SetVertexShaderConstant(4, &LocalToScreen, 4);
}

// Scaffolding for the link, not part of the unit. The class stands for the recorded caller at
// 0x621d0: the setup is a member of the interface.
void Escape(const void *Pointer);

class FD3DFadeInterface : public FD3DRenderInterface {
public:
    void CallFade(BYTE Alpha, const FPlane &Location, const FVector &ViewLocation)
    {
        ((FD3DSetup58 *)((BYTE *)this + 0x58))->SetFade(this, Alpha, Location, ViewLocation);
    }
};

void Driver_setup_fade(FD3DMaterialSetup **Setups)
{
    Escape(&GMalloc);
    Setups[0] = new(D3DMaterialStateTag) FD3DSetup58;
    void (FD3DFadeInterface::*Fade)(BYTE, const FPlane &, const FVector &) =
        &FD3DFadeInterface::CallFade;
    Escape(&Fade);
}
