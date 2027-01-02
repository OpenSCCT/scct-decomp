// shader_fragments.cpp -- D3DX 9: gathers the vertex fragments of a text into one buffer
//
// The names of the five D3DXGatherFragments functions are those of the public Direct3D 9
// interface. The function that does the work and everything it uses have invented names.
#include <stddef.h>
#include <string.h>

#include "../../core/windows_types.h"
#include "d3dx_error.h"
#include "shader_builder.h"
#include "shader_parser.h"
#include "shader_tokenizer.h"

// The marks that stand in the buffer: its version, a comment of Count numbers and the end.
#define FRAGMENT_VERSION 0x7ffe0000
#define FRAGMENT_COMMENT(Count) ((((Count) << 16) & 0x7fff0000) | 0xfffe)
#define FRAGMENT_END 0xffff
#define FRAGMENT_TAG 0x47415246         // "FRAG"
#define FRAGMENT_FLAG 4                 // compile a fragment, not a whole shader

// How many numbers of four bytes hold Size bytes.
#define NUMBERS(Size) (((Size) + 3) / 4)

// Parses the text, compiles each variable of type vertexfragment and writes all of them into one
// buffer, each behind its name. The name is invented.
HRESULT __stdcall GatherFragments(CShaderTokenizer *tokenizer, unsigned int flags,
    ID3DXBuffer **fragments, ID3DXBuffer **errors)
{
    CShaderParser parser;
    CNode *program = NULL;
    CShaderBuilder builder;
    unsigned int count = 0;
    unsigned int capacity = 0;
    ID3DXBuffer **codes = NULL;
    CNodeExpression *compile;
    unsigned int size;
    unsigned int *number;
    unsigned int index;

    HRESULT result = parser.Parse(tokenizer, flags, &program);
    if (FAILED(result)) {
        goto done;
    }

    size = 2;
    CNode *list;
    for (list = ((CNodeProgram *)program)->Declarations; list; list = list->Next) {
        CNodeDeclaration *declaration = (CNodeDeclaration *)list->Value;
        if (declaration && declaration->Kind == NODE_DECLARATION
            && declaration->Declaration == DECLARATION_VARIABLE) {
            CNodeToken *name = (CNodeToken *)declaration->Name;
            CNodeVariable *variable = (CNodeVariable *)declaration->Type;
            CNodeType *type = (CNodeType *)variable->Type;
            if (type->Class == CLASS_OBJECT && type->Base == BASE_VERTEX_FRAGMENT
                && type->Rows == 1 && type->Columns == 1 && variable->Default) {
                CNode *value = variable->Default;
                while (value && value->Kind != NODE_VALUE) {
                    if (value->Kind == NODE_EXPRESSION) {
                        value = ((CNodeExpression *)value)->Left;
                    } else if (value->Kind == NODE_LIST) {
                        value = value->Value;
                    } else {
                        break;
                    }
                }

                ID3DXBuffer *code;
                if (((CNodeValue *)value)->Constant.Type == VALUE_NODE) {
                    compile = (CNodeExpression *)((CNodeValue *)value)->Constant.Node;
                    const char *profile = ((CNodeToken *)compile->Left)->Token.Name;
                    CNode *ids = ((CNodeExpression *)compile->Right)->Left;
                    CNode *arguments = ((CNodeExpression *)compile->Right)->Right;

                    if (count == capacity) {
                        capacity = capacity * 2 + 2;
                        ID3DXBuffer **larger = new ID3DXBuffer *[capacity];
                        if (!larger) {
                            result = E_OUTOFMEMORY;
                            goto done;
                        }
                        if (count > 0) {
                            memcpy(larger, codes, count * sizeof(*codes));
                        }
                        delete[] codes;
                        codes = larger;
                    }
                    result = builder.Compile(tokenizer, program, ids, arguments, 1, profile,
                        flags | FRAGMENT_FLAG, &codes[count], NULL);
                    if (FAILED(result)) {
                        tokenizer->Errors.Error(&compile->Token, 2903,
                            "There was an error compiling the fragment '%s'", name->Token.Name);
                        goto done;
                    }
                    code = codes[count];
                    count++;
                } else if (((CNodeValue *)value)->Constant.Type == VALUE_STRING) {
                    code = ((CNodeValue *)value)->Constant.String;
                } else {
                    tokenizer->Errors.Error(&compile->Token, 2904,
                        "Internal error compiling the fragment '%s'", name->Token.Name);
                    result = E_FAIL;
                    goto done;
                }

                code->AddRef();
                size += 4 + NUMBERS(strlen(name->Token.Name) + 1)
                    + NUMBERS(code->GetBufferSize());
                code->Release();
            }
        }
    }

    if (size == 2) {
        result = E_FAIL;
        goto done;
    }
    result = CreateBuffer(size * sizeof(unsigned int), fragments);
    if (FAILED(result)) {
        goto done;
    }

    number = (unsigned int *)(*fragments)->GetBufferPointer();
    *number++ = FRAGMENT_VERSION;
    CNode *other;
    for (other = ((CNodeProgram *)program)->Declarations, index = 0; other;
        other = other->Next) {
        CNodeDeclaration *declaration = (CNodeDeclaration *)other->Value;
        if (declaration && declaration->Kind == NODE_DECLARATION
            && declaration->Declaration == DECLARATION_VARIABLE) {
            CNodeToken *name = (CNodeToken *)declaration->Name;
            CNodeVariable *variable = (CNodeVariable *)declaration->Type;
            CNodeType *type = (CNodeType *)variable->Type;
            if (type->Class == CLASS_OBJECT && type->Base == BASE_VERTEX_FRAGMENT
                && type->Rows == 1 && type->Columns == 1
                && (variable->Value || variable->Default)) {
                CNode *value = variable->Default;
                while (value && value->Kind != NODE_VALUE) {
                    if (value->Kind == NODE_EXPRESSION) {
                        value = ((CNodeExpression *)value)->Left;
                    } else if (value->Kind == NODE_LIST) {
                        value = value->Value;
                    } else {
                        break;
                    }
                }

                ID3DXBuffer *code;
                if (((CNodeValue *)value)->Constant.Type == VALUE_NODE) {
                    code = codes[index];
                    codes[index] = NULL;
                    index++;
                } else {
                    code = ((CNodeValue *)value)->Constant.String;
                    code->AddRef();
                }

                unsigned int length = strlen(name->Token.Name) + 1;
                *number++ = FRAGMENT_COMMENT(3 + NUMBERS(length)
                    + NUMBERS(code->GetBufferSize()));
                *number++ = FRAGMENT_TAG;
                *number++ = 2 * sizeof(unsigned int);
                *number++ = 2 * sizeof(unsigned int) + NUMBERS(length) * sizeof(unsigned int);
                memcpy(number, name->Token.Name, length);
                number += NUMBERS(length);
                memcpy(number, code->GetBufferPointer(), code->GetBufferSize());
                number += NUMBERS(code->GetBufferSize());
                code->Release();
            }
        }
    }
    *number = FRAGMENT_END;

done:
    for (unsigned int i = 0; i < count; i++) {
        if (codes[i]) {
            codes[i]->Release();
            codes[i] = NULL;
        }
    }
    delete program;
    delete[] codes;
    return result;
}

// D3DXGatherFragmentsFromFileA: gathers the fragments of a file.
HRESULT __stdcall D3DXGatherFragmentsFromFileA(const char *file,
    const D3DXMACRO *defines, ID3DXInclude *include, DWORD flags, ID3DXBuffer **fragments,
    ID3DXBuffer **errors)
{
    if (fragments) {
        *fragments = NULL;
    }

    CShaderTokenizer tokenizer;
    HRESULT result = tokenizer.Open(file, 0, defines, include);
    if (FAILED(result)) {
        goto done;
    }
    result = GatherFragments(&tokenizer, flags, fragments, errors);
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

// D3DXGatherFragmentsFromFileW: gathers the fragments of a file.
HRESULT __stdcall D3DXGatherFragmentsFromFileW(const unsigned short *file,
    const D3DXMACRO *defines, ID3DXInclude *include, DWORD flags, ID3DXBuffer **fragments,
    ID3DXBuffer **errors)
{
    if (fragments) {
        *fragments = NULL;
    }

    CShaderTokenizer tokenizer;
    HRESULT result = tokenizer.Open(file, 1, defines, include);
    if (FAILED(result)) {
        goto done;
    }
    result = GatherFragments(&tokenizer, flags, fragments, errors);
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

// D3DXGatherFragmentsFromResourceA: gathers the fragments of a resource of a program.
HRESULT __stdcall D3DXGatherFragmentsFromResourceA(HMODULE module, const char *resource,
    const D3DXMACRO *defines, ID3DXInclude *include, DWORD flags, ID3DXBuffer **fragments,
    ID3DXBuffer **errors)
{
    if (fragments) {
        *fragments = NULL;
    }

    CShaderTokenizer tokenizer;
    HRESULT result = tokenizer.OpenResource(module, resource, 0, defines, include);
    if (FAILED(result)) {
        goto done;
    }
    result = GatherFragments(&tokenizer, flags, fragments, errors);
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

// D3DXGatherFragmentsFromResourceW: gathers the fragments of a resource of a program.
HRESULT __stdcall D3DXGatherFragmentsFromResourceW(HMODULE module, const unsigned short *resource,
    const D3DXMACRO *defines, ID3DXInclude *include, DWORD flags, ID3DXBuffer **fragments,
    ID3DXBuffer **errors)
{
    if (fragments) {
        *fragments = NULL;
    }

    CShaderTokenizer tokenizer;
    HRESULT result = tokenizer.OpenResource(module, resource, 1, defines, include);
    if (FAILED(result)) {
        goto done;
    }
    result = GatherFragments(&tokenizer, flags, fragments, errors);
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

// D3DXGatherFragments: gathers the fragments of a text in memory.
HRESULT __stdcall D3DXGatherFragments(const char *text, unsigned int size,
    const D3DXMACRO *defines, ID3DXInclude *include, DWORD flags, ID3DXBuffer **fragments,
    ID3DXBuffer **errors)
{
    if (fragments) {
        *fragments = NULL;
    }

    CShaderTokenizer tokenizer;
    HRESULT result = tokenizer.OpenMemory(text, size, defines, include);
    if (FAILED(result)) {
        goto done;
    }
    result = GatherFragments(&tokenizer, flags, fragments, errors);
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
