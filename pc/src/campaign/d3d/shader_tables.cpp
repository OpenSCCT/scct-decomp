// shader_tables.cpp -- the code of the shaders and the layouts of the vertices, by number
#include "../core/app_memory.h"
#include "../lib/directx/d3d9_device.h"

// All names of this file are invented.
extern const D3DVERTEXELEMENT9 *const GVertexElements[]; // 0x111c7fc0
extern const DWORD *const GVertexShaderCode[];        // 0x111c7ff8
extern const DWORD *const GVertexShader2Code[];       // 0x111c8180
extern const DWORD *const GVertexShader3Code[];       // 0x111c81c8
extern const DWORD *const GPixelShaderCode[];         // 0x111c8220
extern const DWORD *const GPixelShader2Code[];        // 0x111c8358
extern const DWORD *const GPixelShader3Code[];        // 0x111c8420

// GetVertexElements: the layout of a kind of vertices. The name is invented.
const D3DVERTEXELEMENT9 *GetVertexElements(INT Index)
{
    return GVertexElements[Index];
}

// GetVertexShaderCode: the code of a vertex shader. The name is invented.
const DWORD *GetVertexShaderCode(INT Index)
{
    return GVertexShaderCode[Index];
}

// GetVertexShader2Code: the code of a vertex shader for shader model 2. The name is invented.
const DWORD *GetVertexShader2Code(INT Index)
{
    return GVertexShader2Code[Index];
}

// GetVertexShader3Code: the code of a vertex shader for shader model 3. The name is invented.
const DWORD *GetVertexShader3Code(INT Index)
{
    return GVertexShader3Code[Index];
}

// GetPixelShaderCode: the code of a pixel shader. The name is invented.
const DWORD *GetPixelShaderCode(INT Index)
{
    return GPixelShaderCode[Index];
}

// GetPixelShader2Code: the code of a pixel shader for shader model 2. The name is invented.
const DWORD *GetPixelShader2Code(INT Index)
{
    return GPixelShader2Code[Index];
}

// GetPixelShader3Code: the code of a pixel shader for shader model 3. The name is invented.
const DWORD *GetPixelShader3Code(INT Index)
{
    return GPixelShader3Code[Index];
}
