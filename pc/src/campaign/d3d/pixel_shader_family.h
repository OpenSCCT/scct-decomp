// pixel_shader_family.h -- pixel shaders that are put together from parts, one for each choice of options
#ifndef CAMPAIGN_D3D_PIXEL_SHADER_FAMILY_H
#define CAMPAIGN_D3D_PIXEL_SHADER_FAMILY_H

#include "../core/app_memory.h"
#include "../lib/directx/d3d9_device.h"

// One part of a pixel shader. The names are invented.
struct FD3DShaderFragment {
    DWORD Mask;                             // the options that decide
    DWORD Value;                            // the part belongs to the shader when they have this value
    const DWORD *Code;
    INT Size;                               // in 32-bit words
};

// A finished pixel shader. The names are invented.
struct FD3DPixelShaderEntry {
    IDirect3DPixelShader9 *Shader;
    DWORD Options;
    FD3DPixelShaderEntry *Next;
};

// The pixel shaders of one kind, one for each choice of options. All names are invented.
class FD3DPixelShaderFamily {
public:
    const char *Name;                       // 0x0
    bool unk_4;                             // the code's version goes up by one step
    const FD3DShaderFragment *Fragments;    // 0x8
    INT NumFragments;                       // 0xc
    UINT HashSize;                          // 0x10
    FD3DPixelShaderEntry **Hash;            // 0x14
    DWORD OptionMask;                       // 0x18: the options that some part looks at
    INT NumShaders;                         // 0x1c

    FD3DPixelShaderFamily(const char *InName, INT NumOptions, bool Option);         // 0x3a3790
    ~FD3DPixelShaderFamily();                                                       // 0x3a3a20

    void SetFragments(const FD3DShaderFragment *InFragments, INT Count);            // 0x3a37f0
    IDirect3DPixelShader9 *GetShader(IDirect3DDevice9 *Device, DWORD Options);     // 0x3a38a0
};

#endif // CAMPAIGN_D3D_PIXEL_SHADER_FAMILY_H
