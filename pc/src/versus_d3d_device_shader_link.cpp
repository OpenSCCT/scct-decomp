// versus_d3d_device_shader_link.cpp -- the pixel shader helper of the render device, linked in as
// context
//
// Never a unit of its own. The body is that of versus-vd-5f990 with its parameters in the order the
// callers evaluate them, which is also the order of CreatePixelShaderFromAsm.
#include "versus_d3d_device_set_res.h"

extern "C" __declspec(dllimport) void __stdcall DebugBreak();

// UD3DRenderDevice::CreatePixelShaderFromCode: makes a pixel shader from compiled code.
// FAKEMATCH: the original is the one function at 0x5f990, recorded with the two parameters swapped.
void UD3DRenderDevice::CreatePixelShaderFromCode(const DWORD *Function, DWORD *Handle)
{
    if (Direct3DDevice8->CreatePixelShader(Function, Handle) < 0)
        DebugBreak();
}
