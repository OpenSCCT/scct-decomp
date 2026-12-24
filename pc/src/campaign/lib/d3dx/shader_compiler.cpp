// shader_compiler.cpp -- the D3DX 9 shader compiler's class that turns nodes into code: what orders
// its tables, and its construction
//
// Every name of a class, a member or a method is invented: the library keeps none.
#include <stddef.h>
#include <string.h>

#include "buffer.h"
#include "shader_program.h"

// Compares two values by variable and number. Invented name.
int CompareNumbers(unsigned int first, unsigned int second, const CCodeTables *tables)
{
    CCodeValue *left = tables->Values[first];
    CCodeValue *right = tables->Values[second];
    if (left->Variable < right->Variable) {
        return -1;
    }
    if (left->Variable > right->Variable) {
        return 1;
    }
    if (left->Number < right->Number) {
        return -1;
    }
    if (left->Number > right->Number) {
        return 1;
    }
    return 0;
}

// Compares two values by variable and place. Invented name.
int ComparePlaces(unsigned int first, unsigned int second, const CCodeTables *tables)
{
    CCodeValue *left = tables->Values[first];
    CCodeValue *right = tables->Values[second];
    if (left->Variable < right->Variable) {
        return -1;
    }
    if (left->Variable > right->Variable) {
        return 1;
    }
    if (left->unk_8 < right->unk_8) {
        return -1;
    }
    if (left->unk_8 > right->unk_8) {
        return 1;
    }
    if (left->unk_4 < right->unk_4) {
        return -1;
    }
    if (left->unk_4 > right->unk_4) {
        return 1;
    }
    if (left->unk_c < right->unk_c) {
        return -1;
    }
    if (left->unk_c > right->unk_c) {
        return 1;
    }
    return 0;
}

// Compares two numbers. Invented name.
int CompareIndices(unsigned int first, unsigned int second, const CCodeTables *tables)
{
    if (first < second) {
        return -1;
    }
    if (first > second) {
        return 1;
    }
    return 0;
}

// Compares two instructions by the member at 0x2c, then by place. Invented name.
int CompareInstructions(unsigned int first, unsigned int second, const CCodeTables *tables)
{
    if (tables->Instructions[first]->unk_2c < tables->Instructions[second]->unk_2c) {
        return -1;
    }
    if (tables->Instructions[first]->unk_2c > tables->Instructions[second]->unk_2c) {
        return 1;
    }
    if (first < second) {
        return -1;
    }
    if (first > second) {
        return 1;
    }
    return 0;
}

// Constructs an empty program. Invented name.
CShaderCompiler::CShaderCompiler()
{
    unk_28 = 0;
    unk_2c = 0;
    unk_30 = 0;
    unk_34 = 0;
    Name = NULL;
    unk_3c = 0;
    unk_40 = 0;
    unk_4c = -1;
    unk_50 = -1;
    unk_54 = -1;
    unk_58 = -1;
    unk_5c = -1;
    unk_60 = -1;
    unk_64 = -1;
}

// Deletes the name. Invented name.
CShaderCompiler::~CShaderCompiler()
{
    delete[] Name;
}

// Keeps a copy of a name. Invented name.
int CShaderCompiler::SetName(const char *name)
{
    char *copy = NULL;
    if (name) {
        unsigned int length = strlen(name) + 1;
        copy = new char[length];
        if (!copy) {
            return E_OUTOFMEMORY;
        }
        memcpy(copy, name, length);
    }
    delete[] Name;
    Name = copy;
    return S_OK;
}

// Sets what a target without limits of its own can do. Invented name.
int CShaderCompiler::SetLimits()
{
    unk_74 = 0;
    Flags &= ~3;
    unk_6c = 64;
    unk_70 = 64;
    unk_78 = 0x2000;
    return S_OK;
}

// Whether an operation can be written as a modifier of its operand. Invented name.
int CShaderCompiler::IsSourceModifier(unsigned int code)
{
    switch (code & CODE_OPERATION) {
    case CODE_UNARY_12:
    case CODE_UNARY_13:
    case CODE_UNARY_14:
    case CODE_UNARY_15:
    case CODE_UNARY_16:
        return 1;
    }
    return 0;
}
