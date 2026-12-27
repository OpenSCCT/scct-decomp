// shader_functions.cpp -- D3DX 9: assembles and compiles shaders out of files, resources and memory
//
// The names of the functions are those of the public Direct3D 9 interface. The parts of the program
// that they use have invented names.
#include <stddef.h>

#include "../../core/windows_types.h"
#include "d3dx_error.h"
#include "shader_assembler.h"
#include "shader_builder.h"
#include "shader_tokenizer.h"

// D3DXAssembleShaderFromFileA: assembles a shader out of a file.
HRESULT __stdcall D3DXAssembleShaderFromFileA(const char *file,
    const D3DXMACRO *defines, ID3DXInclude *include, DWORD flags, ID3DXBuffer **shader,
    ID3DXBuffer **errors)
{
    if (shader) {
        *shader = NULL;
    }

    CShaderTokenizer tokenizer;
    int result = tokenizer.Open(file, 0, defines, include);
    if (FAILED(result)) {
        goto done;
    }
    {
        CShaderAssembler assembler;
        result = assembler.Assemble(&tokenizer, flags, NULL, shader);
    }
    if (FAILED(result)) {
        goto done;
    }
    if (tokenizer.Errors.GetErrorCount()) {
        result = D3DXERR_INVALIDDATA;
    }
done:
    if (errors) {
        tokenizer.Errors.GetMessages(errors);
    }
    return result;
}

// D3DXAssembleShaderFromFileW: assembles a shader out of a file.
HRESULT __stdcall D3DXAssembleShaderFromFileW(const unsigned short *file,
    const D3DXMACRO *defines, ID3DXInclude *include, DWORD flags, ID3DXBuffer **shader,
    ID3DXBuffer **errors)
{
    if (shader) {
        *shader = NULL;
    }

    CShaderTokenizer tokenizer;
    int result = tokenizer.Open(file, 1, defines, include);
    if (FAILED(result)) {
        goto done;
    }
    {
        CShaderAssembler assembler;
        result = assembler.Assemble(&tokenizer, flags, NULL, shader);
    }
    if (FAILED(result)) {
        goto done;
    }
    if (tokenizer.Errors.GetErrorCount()) {
        result = D3DXERR_INVALIDDATA;
    }
done:
    if (errors) {
        tokenizer.Errors.GetMessages(errors);
    }
    return result;
}

// D3DXAssembleShaderFromResourceA: assembles a shader out of a resource of a program.
HRESULT __stdcall D3DXAssembleShaderFromResourceA(HMODULE module, const char *resource,
    const D3DXMACRO *defines, ID3DXInclude *include, DWORD flags, ID3DXBuffer **shader,
    ID3DXBuffer **errors)
{
    if (shader) {
        *shader = NULL;
    }

    CShaderTokenizer tokenizer;
    int result = tokenizer.OpenResource(module, resource, 0, defines, include);
    if (FAILED(result)) {
        goto done;
    }
    {
        CShaderAssembler assembler;
        result = assembler.Assemble(&tokenizer, flags, NULL, shader);
    }
    if (FAILED(result)) {
        goto done;
    }
    if (tokenizer.Errors.GetErrorCount()) {
        result = D3DXERR_INVALIDDATA;
    }
done:
    if (errors) {
        tokenizer.Errors.GetMessages(errors);
    }
    return result;
}

// D3DXAssembleShaderFromResourceW: assembles a shader out of a resource of a program.
HRESULT __stdcall D3DXAssembleShaderFromResourceW(HMODULE module, const unsigned short *resource,
    const D3DXMACRO *defines, ID3DXInclude *include, DWORD flags, ID3DXBuffer **shader,
    ID3DXBuffer **errors)
{
    if (shader) {
        *shader = NULL;
    }

    CShaderTokenizer tokenizer;
    int result = tokenizer.OpenResource(module, resource, 1, defines, include);
    if (FAILED(result)) {
        goto done;
    }
    {
        CShaderAssembler assembler;
        result = assembler.Assemble(&tokenizer, flags, NULL, shader);
    }
    if (FAILED(result)) {
        goto done;
    }
    if (tokenizer.Errors.GetErrorCount()) {
        result = D3DXERR_INVALIDDATA;
    }
done:
    if (errors) {
        tokenizer.Errors.GetMessages(errors);
    }
    return result;
}

// D3DXAssembleShader: assembles a shader out of memory.
HRESULT __stdcall D3DXAssembleShader(const char *text, unsigned int size,
    const D3DXMACRO *defines, ID3DXInclude *include, DWORD flags, ID3DXBuffer **shader,
    ID3DXBuffer **errors)
{
    if (shader) {
        *shader = NULL;
    }

    CShaderTokenizer tokenizer;
    int result = tokenizer.OpenMemory(text, size, defines, include);
    if (FAILED(result)) {
        goto done;
    }
    {
        CShaderAssembler assembler;
        result = assembler.Assemble(&tokenizer, flags, NULL, shader);
    }
    if (FAILED(result)) {
        goto done;
    }
    if (tokenizer.Errors.GetErrorCount()) {
        result = D3DXERR_INVALIDDATA;
    }
done:
    if (errors) {
        tokenizer.Errors.GetMessages(errors);
    }
    return result;
}

// D3DXCompileShaderFromFileA: compiles a shader out of a file.
HRESULT __stdcall D3DXCompileShaderFromFileA(const char *file,
    const D3DXMACRO *defines, ID3DXInclude *include, const char *function, const char *profile,
    DWORD flags, ID3DXBuffer **shader, ID3DXBuffer **errors, ID3DXConstantTable **table)
{
    if (shader) {
        *shader = NULL;
    }
    if (table) {
        *table = NULL;
    }

    CShaderTokenizer tokenizer;
    int result = tokenizer.Open(file, 0, defines, include);
    if (FAILED(result)) {
        goto done;
    }
    {
        CShaderBuilder builder;
        result = builder.Compile(&tokenizer, NULL, function, 0, profile, flags, shader, table);
        if (FAILED(result)) {
            goto done;
        }
    }
    if (tokenizer.Errors.GetErrorCount()) {
        result = D3DXERR_INVALIDDATA;
    }
done:
    if (errors) {
        tokenizer.Errors.GetMessages(errors);
    }
    return result;
}

// D3DXCompileShaderFromFileW: compiles a shader out of a file.
HRESULT __stdcall D3DXCompileShaderFromFileW(const unsigned short *file,
    const D3DXMACRO *defines, ID3DXInclude *include, const char *function, const char *profile,
    DWORD flags, ID3DXBuffer **shader, ID3DXBuffer **errors, ID3DXConstantTable **table)
{
    if (shader) {
        *shader = NULL;
    }
    if (table) {
        *table = NULL;
    }

    CShaderTokenizer tokenizer;
    int result = tokenizer.Open(file, 1, defines, include);
    if (FAILED(result)) {
        goto done;
    }
    {
        CShaderBuilder builder;
        result = builder.Compile(&tokenizer, NULL, function, 0, profile, flags, shader, table);
        if (FAILED(result)) {
            goto done;
        }
    }
    if (tokenizer.Errors.GetErrorCount()) {
        result = D3DXERR_INVALIDDATA;
    }
done:
    if (errors) {
        tokenizer.Errors.GetMessages(errors);
    }
    return result;
}

// D3DXCompileShaderFromResourceA: compiles a shader out of a resource of a program.
HRESULT __stdcall D3DXCompileShaderFromResourceA(HMODULE module, const char *resource,
    const D3DXMACRO *defines, ID3DXInclude *include, const char *function, const char *profile,
    DWORD flags, ID3DXBuffer **shader, ID3DXBuffer **errors, ID3DXConstantTable **table)
{
    if (shader) {
        *shader = NULL;
    }
    if (table) {
        *table = NULL;
    }

    CShaderTokenizer tokenizer;
    int result = tokenizer.OpenResource(module, resource, 0, defines, include);
    if (FAILED(result)) {
        goto done;
    }
    {
        CShaderBuilder builder;
        result = builder.Compile(&tokenizer, NULL, function, 0, profile, flags, shader, table);
        if (FAILED(result)) {
            goto done;
        }
    }
    if (tokenizer.Errors.GetErrorCount()) {
        result = D3DXERR_INVALIDDATA;
    }
done:
    if (errors) {
        tokenizer.Errors.GetMessages(errors);
    }
    return result;
}

// D3DXCompileShaderFromResourceW: compiles a shader out of a resource of a program.
HRESULT __stdcall D3DXCompileShaderFromResourceW(HMODULE module, const unsigned short *resource,
    const D3DXMACRO *defines, ID3DXInclude *include, const char *function, const char *profile,
    DWORD flags, ID3DXBuffer **shader, ID3DXBuffer **errors, ID3DXConstantTable **table)
{
    if (shader) {
        *shader = NULL;
    }
    if (table) {
        *table = NULL;
    }

    CShaderTokenizer tokenizer;
    int result = tokenizer.OpenResource(module, resource, 1, defines, include);
    if (FAILED(result)) {
        goto done;
    }
    {
        CShaderBuilder builder;
        result = builder.Compile(&tokenizer, NULL, function, 0, profile, flags, shader, table);
        if (FAILED(result)) {
            goto done;
        }
    }
    if (tokenizer.Errors.GetErrorCount()) {
        result = D3DXERR_INVALIDDATA;
    }
done:
    if (errors) {
        tokenizer.Errors.GetMessages(errors);
    }
    return result;
}

// D3DXCompileShader: compiles a shader out of memory.
HRESULT __stdcall D3DXCompileShader(const char *text, unsigned int size,
    const D3DXMACRO *defines, ID3DXInclude *include, const char *function, const char *profile,
    DWORD flags, ID3DXBuffer **shader, ID3DXBuffer **errors, ID3DXConstantTable **table)
{
    if (shader) {
        *shader = NULL;
    }
    if (table) {
        *table = NULL;
    }

    CShaderTokenizer tokenizer;
    int result = tokenizer.OpenMemory(text, size, defines, include);
    if (FAILED(result)) {
        goto done;
    }
    {
        CShaderBuilder builder;
        result = builder.Compile(&tokenizer, NULL, function, 0, profile, flags, shader, table);
        if (FAILED(result)) {
            goto done;
        }
    }
    if (tokenizer.Errors.GetErrorCount()) {
        result = D3DXERR_INVALIDDATA;
    }
done:
    if (errors) {
        tokenizer.Errors.GetMessages(errors);
    }
    return result;
}
