// Work item 0299: Versus RVA 0x7b110 and 0x7b350 (VC7.0 /GL, linked /LTCG).
// 0x7b110 is the UE2 FMatrix product returning by value (result pointer in
// EAX, this in EDX, Other in ECX). 0x7b350 is a D3D render-interface helper
// that unbinds every texture stage (IDirect3DDevice8 slot 0xf4 = SetTexture)
// and clears the deferred state's cached textures; names other than the UE2
// ones (FMatrix, UD3DRenderDevice, FD3DDeferredState) are neutral.

#include "../math/core_math.h"
#include "../lib/directx/d3d8_device.h"

// RVA 0x7b110
FMatrix FMatrix::operator*(const FMatrix &Other) const
{
    FMatrix Result;
    Result.M[0][0] = M[0][0] * Other.M[0][0] + M[0][1] * Other.M[1][0] + M[0][2] * Other.M[2][0] + M[0][3] * Other.M[3][0];
    Result.M[0][1] = M[0][0] * Other.M[0][1] + M[0][1] * Other.M[1][1] + M[0][2] * Other.M[2][1] + M[0][3] * Other.M[3][1];
    Result.M[0][2] = M[0][0] * Other.M[0][2] + M[0][1] * Other.M[1][2] + M[0][2] * Other.M[2][2] + M[0][3] * Other.M[3][2];
    Result.M[0][3] = M[0][0] * Other.M[0][3] + M[0][1] * Other.M[1][3] + M[0][2] * Other.M[2][3] + M[0][3] * Other.M[3][3];
    Result.M[1][0] = M[1][0] * Other.M[0][0] + M[1][1] * Other.M[1][0] + M[1][2] * Other.M[2][0] + M[1][3] * Other.M[3][0];
    Result.M[1][1] = M[1][0] * Other.M[0][1] + M[1][1] * Other.M[1][1] + M[1][2] * Other.M[2][1] + M[1][3] * Other.M[3][1];
    Result.M[1][2] = M[1][0] * Other.M[0][2] + M[1][1] * Other.M[1][2] + M[1][2] * Other.M[2][2] + M[1][3] * Other.M[3][2];
    Result.M[1][3] = M[1][0] * Other.M[0][3] + M[1][1] * Other.M[1][3] + M[1][2] * Other.M[2][3] + M[1][3] * Other.M[3][3];
    Result.M[2][0] = M[2][0] * Other.M[0][0] + M[2][1] * Other.M[1][0] + M[2][2] * Other.M[2][0] + M[2][3] * Other.M[3][0];
    Result.M[2][1] = M[2][0] * Other.M[0][1] + M[2][1] * Other.M[1][1] + M[2][2] * Other.M[2][1] + M[2][3] * Other.M[3][1];
    Result.M[2][2] = M[2][0] * Other.M[0][2] + M[2][1] * Other.M[1][2] + M[2][2] * Other.M[2][2] + M[2][3] * Other.M[3][2];
    Result.M[2][3] = M[2][0] * Other.M[0][3] + M[2][1] * Other.M[1][3] + M[2][2] * Other.M[2][3] + M[2][3] * Other.M[3][3];
    Result.M[3][0] = M[3][0] * Other.M[0][0] + M[3][1] * Other.M[1][0] + M[3][2] * Other.M[2][0] + M[3][3] * Other.M[3][0];
    Result.M[3][1] = M[3][0] * Other.M[0][1] + M[3][1] * Other.M[1][1] + M[3][2] * Other.M[2][1] + M[3][3] * Other.M[3][1];
    Result.M[3][2] = M[3][0] * Other.M[0][2] + M[3][1] * Other.M[1][2] + M[3][2] * Other.M[2][2] + M[3][3] * Other.M[3][2];
    Result.M[3][3] = M[3][0] * Other.M[0][3] + M[3][1] * Other.M[1][3] + M[3][2] * Other.M[2][3] + M[3][3] * Other.M[3][3];
    return Result;
}

struct IDirect3DBaseTexture8;

class UD3DRenderDevice;

struct FD3DDeferredState
{
    UD3DRenderDevice *RenDev;                   // +0x000
    char unk_4[0x4c8 - 0x4];
    DWORD DirtyFlags;                           // +0x4c8 (neutral)
    char unk_4cc[0xe34 - 0x4cc];
    IDirect3DBaseTexture8 *Textures[8];         // +0xe34 (neutral)

    inline void SetTexture(DWORD Stage, IDirect3DBaseTexture8 *Texture);
    inline void SetDirty(DWORD Flag) { DirtyFlags |= Flag; }
};

class UD3DRenderDevice
{
public:
    char unk_0[0x41d4];
    DWORD NumTextureStages;                     // +0x41d4 (neutral)
    char unk_41d8[0x46a4 - 0x41d8];
    IDirect3DDevice8 *Direct3DDevice8;          // +0x46a4
    char unk_46a8[0x2fb58 - 0x46a8];
    FD3DDeferredState DeferredState;            // +0x2fb58
};

class UnnamedRenderInterface_7b350
{
public:
    char unk_0[0x108];
    UD3DRenderDevice *RenDev;                   // +0x108

    void UnbindTextures();
};

// RVA 0x7b350
void UnnamedRenderInterface_7b350::UnbindTextures()
{
    for (DWORD i = 0; i < RenDev->NumTextureStages; i++)
        RenDev->DeferredState.SetTexture(i, 0);
    RenDev->DeferredState.SetDirty(0x400);
}

inline void FD3DDeferredState::SetTexture(DWORD Stage, IDirect3DBaseTexture8 *Texture)
{
    RenDev->Direct3DDevice8->SetTexture(Stage, (IDirect3DBaseTexture8 *)Texture);
    Textures[Stage] = Texture;
}

// Scaffolding for the link, not part of the unit.
void Driver_7b110(FMatrix *Out, const FMatrix *A, const FMatrix *B) { *Out = *A * *B; }
void Driver_7b350(UnnamedRenderInterface_7b350 *RI) { RI->UnbindTextures(); }
