// Work item 0028: RVA 0x5f9c0, UD3DRenderDevice shader release (LTCG, this in ESI).
// Device vtable slots 0x138/0x168 are IDirect3DDevice8::DeleteVertexShader (78)
// and DeletePixelShader (90). The function name is a guess; the class is
// inferred from the neighbouring delete_UD3DRenderDevice and the D3D8 calls.
#include "../build.h"
#include "../lib/directx/d3d8_device.h"
#include "../../unreal_types.h"


class UD3DRenderDevice
{
public:
    unsigned char unk_0[0x46a4];
    IDirect3DDevice8 *Direct3DDevice8;          // 0x46a4
    unsigned char unk_46a8[0x30e44 - 0x46a8];
    DWORD ExtraPixelShaders[6];                 // 0x30e44
    unsigned char unk_30e5c[0x30f2c - 0x30e5c];
    DWORD VertexShaderHandle;                   // 0x30f2c
    DWORD PixelShaders[(0x30fc0 - 0x30f30) / 4];// 0x30f30..0x30fbc

    void ReleaseShaders();
};

#define PS(off) PixelShaders[((off) - 0x30f30) / 4]
#define FREE_PS(h) if (h != 0 && h != (DWORD)-1) { Direct3DDevice8->DeletePixelShader(h); h = (DWORD)-1; }

void UD3DRenderDevice::ReleaseShaders()
{
    if (VertexShaderHandle != 0 && VertexShaderHandle != (DWORD)-1)
    {
        Direct3DDevice8->DeleteVertexShader(VertexShaderHandle);
        VertexShaderHandle = (DWORD)-1;
    }
    FREE_PS(PS(0x30f68));
    FREE_PS(PS(0x30f30));
    FREE_PS(PS(0x30f34));
    FREE_PS(PS(0x30f38));
    FREE_PS(PS(0x30f3c));
    FREE_PS(PS(0x30f40));
    FREE_PS(PS(0x30f44));
    FREE_PS(PS(0x30f48));
    FREE_PS(PS(0x30f4c));
    FREE_PS(PS(0x30f50));
    FREE_PS(PS(0x30f60));
    FREE_PS(PS(0x30f64));
    FREE_PS(PS(0x30f54));
    FREE_PS(PS(0x30f58));
    FREE_PS(PS(0x30f5c));
    FREE_PS(PS(0x30f6c));
    FREE_PS(PS(0x30f70));
    FREE_PS(PS(0x30f74));
    FREE_PS(PS(0x30f78));
    FREE_PS(PS(0x30f7c));
    FREE_PS(PS(0x30f80));
    FREE_PS(PS(0x30f84));
    FREE_PS(PS(0x30f88));
    FREE_PS(PS(0x30f8c));
    FREE_PS(PS(0x30f90));
    FREE_PS(PS(0x30f94));
    FREE_PS(PS(0x30f98));
    FREE_PS(PS(0x30f9c));
    FREE_PS(PS(0x30fa0));
    FREE_PS(PS(0x30fa4));
    FREE_PS(PS(0x30fa8));
    FREE_PS(PS(0x30fac));
    FREE_PS(PS(0x30fb0));
    FREE_PS(PS(0x30fb4));
    FREE_PS(PS(0x30fb8));
    FREE_PS(PS(0x30fbc));
    FREE_PS(ExtraPixelShaders[0]);
    FREE_PS(ExtraPixelShaders[1]);
    FREE_PS(ExtraPixelShaders[2]);
    FREE_PS(ExtraPixelShaders[3]);
    FREE_PS(ExtraPixelShaders[4]);
    FREE_PS(ExtraPixelShaders[5]);
}

// Scaffolding for the link, not part of the unit.
void Driver_5f9c0(UD3DRenderDevice *D) { D->ReleaseShaders(); }
