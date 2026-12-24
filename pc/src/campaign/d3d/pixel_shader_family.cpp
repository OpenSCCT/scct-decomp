// pixel_shader_family.cpp -- pixel shaders that are put together from parts, one for each choice of options
#include "pixel_shader_family.h"

void *operator new(unsigned int Size);      // 0x1480
void operator delete(void *Object);         // 0x14a0

extern const UINT GShaderHashSizes[];       // 0x11110f90: by the number of options

// FD3DPixelShaderFamily::FD3DPixelShaderFamily: makes an empty table for the shaders. The name is invented.
FD3DPixelShaderFamily::FD3DPixelShaderFamily(const char *InName, INT NumOptions, bool Option)
{
    HashSize = GShaderHashSizes[NumOptions];
    Hash = (FD3DPixelShaderEntry **)operator new(HashSize * sizeof(FD3DPixelShaderEntry *));
    memset(Hash, 0, HashSize * sizeof(FD3DPixelShaderEntry *));
    OptionMask = 0;
    Fragments = 0;
    NumShaders = 0;
    Name = InName;
    unk_4 = Option;
}

// FD3DPixelShaderFamily::SetFragments: gives the family its parts. The name is invented.
void FD3DPixelShaderFamily::SetFragments(const FD3DShaderFragment *InFragments, INT Count)
{
    Fragments = InFragments;
    NumFragments = Count;
    OptionMask = 0;
    for (INT i = 0; i < Count; i++)
        OptionMask |= InFragments[i].Mask;
}

// Mixes the bits of the options. The name is invented.
inline DWORD MixOptions(DWORD Hash, DWORD Options)
{
    return ((Hash + Options) ^ 0x8a97) * 33;
}

// FD3DPixelShaderFamily::GetShader: finds the shader for these options or puts it together. The name is invented.
IDirect3DPixelShader9 *FD3DPixelShaderFamily::GetShader(IDirect3DDevice9 *Device, DWORD Options)
{
    Options &= OptionMask;
    DWORD Mixed = 0;
    for (INT Round = 0; Round < 3; Round++)
        Mixed = MixOptions(Mixed, Options);
    UINT Index = Mixed % HashSize;
    for (FD3DPixelShaderEntry *Entry = Hash[Index]; Entry; Entry = Entry->Next) {
        if (Entry->Options == Options)
            return Entry->Shader;
    }

    DWORD *Code = (DWORD *)operator new(0x4000);
    DWORD *End = Code;
    for (INT i = 0; i < NumFragments; i++) {
        if ((Fragments[i].Mask & Options) == Fragments[i].Value) {
            memcpy(End, Fragments[i].Code, Fragments[i].Size * sizeof(DWORD));
            End += Fragments[i].Size;
        }
    }
    // shader version 2.0 becomes 2.1
    if (*Code == 0xffff0200 && unk_4)
        *Code = 0xffff0201;
    IDirect3DPixelShader9 *Shader;
    if (Device->CreatePixelShader(Code, &Shader) < 0)
        Shader = 0;
    operator delete(Code);

    FD3DPixelShaderEntry *NewEntry = (FD3DPixelShaderEntry *)operator new(sizeof(FD3DPixelShaderEntry));
    NewEntry->Options = Options;
    NewEntry->Shader = Shader;
    NewEntry->Next = Hash[Index];
    Hash[Index] = NewEntry;
    NumShaders++;
    return Shader;
}
