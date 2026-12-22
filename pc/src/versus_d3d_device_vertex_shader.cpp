// versus_d3d_device_vertex_shader.cpp -- finds or makes the vertex shader for a declaration
//
// Class and member names are those of versus_d3d_setups.h.
#include "versus_d3d_setups.h"

inline void *operator new(unsigned int Size) { return GMalloc->Malloc(Size, L"new"); }

// FShaderDeclaration::operator==, linked in with the lookup below.
// FAKEMATCH: the original is 0x602e0 (versus-vd-602e0); this body does the same with other code.
UBOOL FShaderDeclaration::operator==(const FShaderDeclaration &Other) const
{
    if (NumStreams != Other.NumStreams) {
        return 0;
    }
    for (INT i = 0; i < NumStreams; i++) {
        if (Streams[i].NumComponents != Other.Streams[i].NumComponents) {
            return 0;
        }
        for (INT j = 0; j < Streams[i].NumComponents; j++) {
            if (Streams[i].Components[j].Type != Other.Streams[i].Components[j].Type ||
                Streams[i].Components[j].Function != Other.Streams[i].Components[j].Function) {
                return 0;
            }
        }
    }
    return 1;
}

// FD3DFixedVertexShader::FD3DFixedVertexShader, linked in with the lookup below.
// FAKEMATCH: the original is 0x6a700 (versus-vd-6a700); this body is one byte longer.
FD3DFixedVertexShader::FD3DFixedVertexShader(UD3DRenderDevice *InRenDev,
    const FShaderDeclaration &InDeclaration)
    : FD3DVertexShader(InRenDev, InDeclaration)
{
    Type = 0;
    RenDev->Direct3DDevice8->CreateVertexShader(Tokens, 0, &Handle,
        InRenDev->UseHardwareTL ? 0 : 0x10);
}

// UD3DRenderDevice::GetVertexShader
FD3DVertexShader *UD3DRenderDevice::GetVertexShader(DWORD Type,
    const FShaderDeclaration &Declaration)
{
    for (FD3DVertexShader *Shader = VertexShaders; Shader; Shader = Shader->NextShader) {
        if (Shader->Type == Type && Declaration == Shader->Declaration) {
            return Shader;
        }
    }
    if (Type == 0) {
        return new FD3DFixedVertexShader(this, Declaration);
    }
    return 0;
}

// Scaffolding for the link, not part of the unit.
void Escape(const void *Pointer);

void Driver_VertexShader(UD3DRenderDevice *Device, DWORD Type,
    const FShaderDeclaration *Declaration)
{
    Escape(&GMalloc);
    Escape(Device->GetVertexShader(Type, *Declaration));
}
