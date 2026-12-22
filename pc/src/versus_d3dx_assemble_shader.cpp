/* versus_d3dx_assemble_shader.cpp -- D3DXAssembleShader, the public entry of the assembler */

#include "versus_d3dx_shader_assembler.h"

/* D3DXAssembleShader */
extern "C" HRESULT __stdcall D3DXAssembleShader(const char *source, UINT sourceSize, DWORD flags,
    ID3DXBuffer **constants, ID3DXBuffer **compiled, ID3DXBuffer **errors)
{
    CShaderAssembler assembler;
    HRESULT result = S_OK;

    if (constants)
        *constants = 0;
    if (compiled)
        *compiled = 0;
    if (errors)
        *errors = 0;
    HRESULT hr = assembler.Assemble(source, sourceSize, 0, 1, flags, constants, compiled, errors);
    if (FAILED(hr))
        result = hr;
    return result;
}
