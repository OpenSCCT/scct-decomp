// shader_variable.cpp -- the D3DX 9 shader compiler's own code: a variable of a program
//
// Every name of a class, a member or a method is invented: the library keeps none.
#include <stddef.h>

#include "buffer.h"
#include "shader_program.h"

// Constructs a variable; Initialize sets it up. Invented name.
CCodeVariable::CCodeVariable()
{
}

// Has nothing to give back. Invented name.
CCodeVariable::~CCodeVariable()
{
}

// Sets a variable up. Invented name.
int CCodeVariable::Initialize(const char *name, unsigned int flags, unsigned int registers,
    unsigned int columns)
{
    if (columns > 4) {
        columns = 4;
    }
    Name = name;
    Flags = flags;
    Registers = registers;
    Columns = columns;
    FirstRegister = 0;
    unk_14 = 0;
    Target = -1;
    unk_1c = 0;
    Writers = NULL;
    FirstWrite = -1;
    FirstUse = -1;
    LastUse = 0;
    UseCount = 0;
    return S_OK;
}

// Makes this variable a copy of another. Invented name.
int CCodeVariable::Initialize(const CCodeVariable *source)
{
    if (!source) {
        return E_FAIL;
    }
    Name = source->Name;
    Flags = source->Flags;
    Registers = source->Registers;
    Columns = source->Columns;
    FirstRegister = source->FirstRegister;
    unk_14 = source->unk_14;
    Target = source->Target;
    unk_1c = source->unk_1c;
    Writers = source->Writers;
    FirstWrite = source->FirstWrite;
    FirstUse = source->FirstUse;
    LastUse = source->LastUse;
    UseCount = source->UseCount;
    return S_OK;
}
