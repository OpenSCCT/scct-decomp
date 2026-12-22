// versus_d3d_light_beam_vertex_shader.cpp -- finds or makes the vertex shader of a light beam
//
// Class and member names are invented, apart from UD3DRenderDevice.
#include "versus_malloc.h"

inline void *operator new(unsigned int Size) { return GMalloc->Malloc(Size, L"new"); }

struct FD3DVertexShader;

// Writes and assembles the vertex shader for a set of flags. Its one function is recorded from
// versus_d3d_vertex_shader_generator.cpp, which this file is linked with.
struct UnnamedShaderGenerator {
    class UD3DRenderDevice *RenDev;

    DWORD GenerateShader(DWORD Flags);                      // 0x6ae90
};

class UD3DRenderDevice {
public:
    BYTE unk_0[0x40b4];
    FD3DVertexShader *VertexShaders;                        // 0x40b4
    BYTE unk_40b8[0x30ea8 - 0x40b8];
    UnnamedShaderGenerator LightBeamGenerator;              // 0x30ea8
    FD3DVertexShader *LightBeamShaders[32];                 // 0x30eac, by the flags of the beam
};

// Sets up a shader declaration (0x6ac30).
// FAKEMATCH: the original is the constructor of the declaration, a member with 'this' on the stack.
void __stdcall InitShaderDeclaration(void *Declaration);

struct FD3DVertexShader {
    INT Type;                                               // 0x000
    BYTE Declaration[0x444];                                // 0x004
    INT unk_448;                                            // 0x448
    INT unk_44c;                                            // 0x44c
    INT unk_450;                                            // 0x450
    DWORD Handle;                                           // 0x454
    UD3DRenderDevice *RenDev;                               // 0x458
    FD3DVertexShader *NextShader;                           // 0x45c

    FD3DVertexShader(UD3DRenderDevice *InRenDev, DWORD InHandle);
};

// FD3DVertexShader::FD3DVertexShader, linked in with the lookup below. It has the bytes of 0x6a790,
// which is recorded from another file as versus-vd-6a790.
__declspec(noinline) FD3DVertexShader::FD3DVertexShader(UD3DRenderDevice *InRenDev, DWORD InHandle)
{
    InitShaderDeclaration(Declaration);
    unk_448 = 0;
    unk_44c = 0;
    unk_450 = 0;
    Type = 1;
    RenDev = InRenDev;
    Handle = InHandle;
    NextShader = InRenDev->VertexShaders;
    InRenDev->VertexShaders = this;
}

class FD3DRenderInterface {
public:
    BYTE unk_0[0x108];
    UD3DRenderDevice *RenDev;                               // 0x108
};

class FD3DLightBeamSetup {
public:
    FD3DVertexShader *GetVertexShader(FD3DRenderInterface *RI, DWORD Flags);
};

// FD3DLightBeamSetup::GetVertexShader
FD3DVertexShader *FD3DLightBeamSetup::GetVertexShader(FD3DRenderInterface *RI, DWORD Flags)
{
    FD3DVertexShader *Shader = RI->RenDev->LightBeamShaders[Flags];
    if (!Shader) {
        Shader = new FD3DVertexShader(RI->RenDev,
            RI->RenDev->LightBeamGenerator.GenerateShader(Flags));
        RI->RenDev->LightBeamShaders[Flags] = Shader;
    }
    return Shader;
}

// Scaffolding for the link, not part of the unit.
void Escape(const void *Pointer);

void Driver_LightBeamShader(FD3DLightBeamSetup *Setup, FD3DRenderInterface *RI, DWORD Flags)
{
    Escape(&GMalloc);
    Escape(Setup->GetVertexShader(RI, Flags));
}
