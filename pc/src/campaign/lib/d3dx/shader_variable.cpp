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
int CCodeVariable::Initialize(int unk0, unsigned int flags, int unk8, unsigned int columns)
{
    if (columns > 4) {
        columns = 4;
    }
    unk_0 = unk0;
    Flags = flags;
    unk_8 = unk8;
    Columns = columns;
    unk_10 = 0;
    unk_14 = 0;
    unk_18 = -1;
    unk_1c = 0;
    unk_20 = 0;
    unk_24 = -1;
    unk_28 = -1;
    unk_2c = 0;
    unk_30 = 0;
    return S_OK;
}

// Makes this variable a copy of another. Invented name.
int CCodeVariable::Initialize(const CCodeVariable *source)
{
    if (!source) {
        return E_FAIL;
    }
    unk_0 = source->unk_0;
    Flags = source->Flags;
    unk_8 = source->unk_8;
    Columns = source->Columns;
    unk_10 = source->unk_10;
    unk_14 = source->unk_14;
    unk_18 = source->unk_18;
    unk_1c = source->unk_1c;
    unk_20 = source->unk_20;
    unk_24 = source->unk_24;
    unk_28 = source->unk_28;
    unk_2c = source->unk_2c;
    unk_30 = source->unk_30;
    return S_OK;
}
