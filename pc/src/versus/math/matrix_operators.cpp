// matrix_operators.cpp -- FMatrix::operator*
// This is the UE2 FMatrix product returning by value.

#include "core_math.h"

#include "matrix_product.inl"
#include "../lib/directx/d3d8_device.h"

struct IDirect3DBaseTexture8;

class UD3DRenderDevice;

struct FD3DDeferredState
{
    UD3DRenderDevice *RenDev;                   // +0x000
    char unk_4[0x4c8 - 0x4];
    DWORD DirtyFlags;                           // +0x4c8
    char unk_4cc[0xe34 - 0x4cc];
    IDirect3DBaseTexture8 *Textures[8];         // +0xe34

    inline void SetTexture(DWORD Stage, IDirect3DBaseTexture8 *Texture);
    inline void SetDirty(DWORD Flag) { DirtyFlags |= Flag; }
};

class UD3DRenderDevice
{
public:
    char unk_0[0x41d4];
    DWORD NumTextureStages;                     // +0x41d4
    char unk_41d8[0x46a4 - 0x41d8];
    IDirect3DDevice8 *Direct3DDevice8;
    char unk_46a8[0x2fb58 - 0x46a8];
    FD3DDeferredState DeferredState;
};

class FD3DRenderInterface
{
public:
    char unk_0[0x108];
    UD3DRenderDevice *RenDev;                   // +0x108

    void UnbindTextures();
};

// FD3DRenderInterface::UnbindTextures
void FD3DRenderInterface::UnbindTextures()
{
    for (DWORD i = 0; i < RenDev->NumTextureStages; i++)
        RenDev->DeferredState.SetTexture(i, 0);
    RenDev->DeferredState.SetDirty(0x400);
}

inline void FD3DDeferredState::SetTexture(DWORD Stage, IDirect3DBaseTexture8 *Texture)
{
    RenDev->Direct3DDevice8->SetTexture(Stage, Texture);
    Textures[Stage] = Texture;
}

// Scaffolding for the link, not part of the units.
void Driver_7b110(FMatrix *Out, const FMatrix *A, const FMatrix *B) { *Out = *A * *B; }
void Driver_7b350(FD3DRenderInterface *RI) { RI->UnbindTextures(); }
