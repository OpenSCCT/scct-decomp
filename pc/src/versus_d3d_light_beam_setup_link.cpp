// versus_d3d_light_beam_setup_link.cpp -- what the light beam's setup calls, for its link
//
// Never a unit of its own.

#include "versus_d3d_light_beam_setup.h"

enum EFillMode {
    FM_Solid = 2
};

/*
================
FD3DMaterialState::FD3DMaterialState

The body follows the recorded unit versus-vd-6ce90.
================
*/
FD3DMaterialState::FD3DMaterialState() throw()
{
    FD3DStageState *Stage = Stages;
    for (INT i = 8; i; i--, Stage++) {
        appMemcpy(&Stage->Matrix, &FMatrix::Identity, sizeof(FMatrix));
        Stage->AddressU = D3DTADDRESS_CLAMP;
        Stage->AddressV = D3DTADDRESS_CLAMP;
        Stage->AddressW = D3DTADDRESS_CLAMP;
        Stage->ColorOp = D3DTOP_SELECTARG1;
        Stage->AlphaOp = D3DTOP_SELECTARG1;
        Stage->UseMatrix = 0;
        Stage->TexCoordIndex = 0;
        Stage->TextureTransformFlags = 0;
        Stage->MipBias = -1000.f;
        Stage->Texture = 0;
        Stage->ColorArg0 = D3DTA_CURRENT;
        Stage->ColorArg1 = D3DTA_CURRENT;
        Stage->ColorArg2 = D3DTA_CURRENT;
        Stage->AlphaArg1 = D3DTA_CURRENT;
        Stage->AlphaArg2 = D3DTA_CURRENT;
    }
    ZTest = 1;
    ZWrite = 1;
    FillMode = FM_Solid;
    SrcBlend = D3DBLEND_ONE;
    DestBlend = D3DBLEND_ZERO;
    AlphaBlending = 0;
    AlphaTest = 0;
    AlphaRef = 0;
    TwoSided = 0;
    TextureFactor = 0;
    StagesUsed = 0;
    OverrideFogColor = 0;
    PixelShader = 0;
    NumPixelShaderConstants = 0;
}

extern "C" __declspec(dllimport) int __cdecl sprintf(char *Dest, const char *Format, ...);
extern char *GShaderCursor;
inline void ShaderAppend(const char *Text)
{
    while (*Text) {
        *GShaderCursor++ = *Text++;
    }
}
extern char GShaderLine[];
extern char GShaderBuffer[];
extern const char GShaderFmt0[], GShaderFmt1[], GShaderFmt2[], GShaderFmt3[], GShaderFmt4[];
extern const char GShaderA[], GShaderB[], GShaderC[], GShaderD[], GShaderE[];
extern DWORD GShaderVersion;
long __stdcall AssembleShader(char *Source, DWORD Usage, DWORD Version, DWORD *Handle);
// FAKEMATCH: the original is the assembling of a vertex shader, 0x5f7e0.
__declspec(noinline) void CreateShaderFromSource(char *Source, UD3DRenderDevice *RenDev,
    DWORD Usage, DWORD Version, DWORD *Handle)
{
    if (AssembleShader(Source, Usage, Version, Handle) < 0) {
        RenDev->unk_40dc = 0;
    }
}
// FAKEMATCH: the original writes the text of the shader, 0x6ae90. This one has its shape.
__declspec(noinline) DWORD FLightBeamShaderGenerator::GenerateShader(DWORD Flags)
{
    ShaderAppend(GShaderA);
    ShaderAppend(GShaderB);
    if (Flags & 8) {
        sprintf(GShaderLine, GShaderFmt0, 0x1c);
        ShaderAppend(GShaderLine);
        ShaderAppend(GShaderC);
    } else {
        sprintf(GShaderLine, GShaderFmt1, 0x1d);
        ShaderAppend(GShaderLine);
        ShaderAppend(GShaderD);
    }
    INT Count = 0;
    if (Flags & 4) {
        sprintf(GShaderLine, GShaderFmt2, 0, 0xc);
        ShaderAppend(GShaderLine);
        Count = 1;
    }
    if (Flags & 2) {
        sprintf(GShaderLine, GShaderFmt3, Count, Flags);
        ShaderAppend(GShaderLine);
        Count++;
    }
    if (Flags & 1) {
        sprintf(GShaderLine, GShaderFmt3, Count);
        ShaderAppend(GShaderLine);
        Count++;
    }
    if (Flags & 0x10) {
        sprintf(GShaderLine, GShaderFmt4, Count, Count * 4 + 0xc);
        ShaderAppend(GShaderLine);
    }
    ShaderAppend(GShaderA);
    sprintf(GShaderLine, GShaderFmt0, 0x1e);
    ShaderAppend(GShaderLine);
    ShaderAppend(GShaderB);
    ShaderAppend(GShaderC);
    *GShaderCursor = 0;
    GShaderCursor = GShaderBuffer;
    DWORD Handle = (DWORD)-1;
    CreateShaderFromSource(GShaderBuffer, RenDev, RenDev->unk_40dc ? 0 : 0x10, GShaderVersion,
        &Handle);
    return Handle;
}

void __stdcall InitShaderBlock(void *Block);      // 0x6ac30

// 0x6a790, recorded as versus-vd-6a790
__declspec(noinline) FD3DVertexShader::FD3DVertexShader(UD3DRenderDevice *InRenDev, DWORD InHandle)
{
    InitShaderBlock(unk_4);
    unk_448 = unk_44c = unk_450 = 0;
    RefCount = 1;
    RenDev = InRenDev;
    Handle = InHandle;
    NextShader = InRenDev->VertexShaders;
    InRenDev->VertexShaders = this;
}

/*
================
FD3DLightBeamSetup::GetVertexShader

The body follows the recorded unit versus-vd-7bc90.
================
*/
FD3DVertexShader *FD3DLightBeamSetup::GetVertexShader(FD3DRenderInterface *RI, DWORD Flags)
{
    FD3DVertexShader *Shader = RI->RenDev->LightBeamShaders[Flags];
    if (!Shader) {
        Shader = new(L"new") FD3DVertexShader(RI->RenDev,
            RI->RenDev->LightBeamGenerator.GenerateShader(Flags));
        RI->RenDev->LightBeamShaders[Flags] = Shader;
    }
    return Shader;
}

// Scaffolding for the link. The second caller makes the linker choose retail's registers.
void Escape(const void *Pointer);

void Driver_light_beam_shader(FD3DRenderInterface *RI, FD3DMaterialSetup *Setup, DWORD Flags)
{
    Escape(&GShaderCursor);
    Escape(((FD3DLightBeamSetup *)Setup)->GetVertexShader(RI, Flags));
}
