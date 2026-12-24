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
    if (left->Register < right->Register) {
        return -1;
    }
    if (left->Register > right->Register) {
        return 1;
    }
    if (left->Address < right->Address) {
        return -1;
    }
    if (left->Address > right->Address) {
        return 1;
    }
    if (left->Component < right->Component) {
        return -1;
    }
    if (left->Component > right->Component) {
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
    if (tables->Instructions[first]->Priority < tables->Instructions[second]->Priority) {
        return -1;
    }
    if (tables->Instructions[first]->Priority > tables->Instructions[second]->Priority) {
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
    Errors = NULL;
    Version = 0;
    CompileFlags = 0;
    Name = NULL;
    bOptimized = 0;
    unk_40 = 0;
    NothingVariable = -1;
    LiteralVariable = -1;
    ConstantVariable = -1;
    InputVariable = -1;
    OutputVariable = -1;
    TemporaryVariable = -1;
    AddressVariable = -1;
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
