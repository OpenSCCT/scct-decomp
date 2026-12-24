// shader_instruction.cpp -- the D3DX 9 shader compiler's own code: an instruction and a value of a
// program
//
// Every name of a class, a member or a method is invented: the library keeps none.
#include <stddef.h>
#include <string.h>

#include "buffer.h"
#include "shader_program.h"

// Constructs an instruction without operands. Invented name.
CCodeInstruction::CCodeInstruction()
{
    unk_2c = -1;
    Code = CODE_NOTHING;
    InputCount = 0;
    Inputs = NULL;
    OutputCount = 0;
    Outputs = NULL;
    unk_14 = 0;
    unk_18 = NULL;
    unk_1c = 0;
    unk_20 = NULL;
    unk_24 = 0;
    unk_28 = 0;
    unk_30 = 0;
    unk_34 = 0;
}

// Deletes the operands and the lists of neighbours. Invented name.
CCodeInstruction::~CCodeInstruction()
{
    delete[] Inputs;
    delete[] Outputs;
    delete[] unk_18;
    delete[] unk_20;
}

// Makes this instruction a copy of another. Invented name.
int CCodeInstruction::Initialize(const CCodeInstruction *source)
{
    if (!source) {
        return E_FAIL;
    }
    Code = source->Code;
    InputCount = source->InputCount;
    OutputCount = source->OutputCount;
    if (!(Inputs = new int[InputCount]) || !(Outputs = new int[OutputCount])) {
        return E_OUTOFMEMORY;
    }
    memcpy(Inputs, source->Inputs, InputCount * sizeof(int));
    memcpy(Outputs, source->Outputs, OutputCount * sizeof(int));
    unk_24 = source->unk_24;
    unk_2c = source->unk_2c;
    unk_34 = source->unk_34;
    return S_OK;
}

// Takes over what another instruction says besides its operands. Invented name.
int CCodeInstruction::CopyUse(const CCodeInstruction *source)
{
    if (!source) {
        return E_FAIL;
    }
    unk_34 = source->unk_34;
    return S_OK;
}

// Hands out the values of one operand. Returns how many there are. Invented name.
unsigned int CCodeInstruction::GetInputs(unsigned int operand, int **inputs)
{
    unsigned int count = Code & CODE_COUNT;
    unsigned int first = count * operand;
    if (first + count > InputCount) {
        if (inputs) {
            *inputs = NULL;
        }
        return 0;
    }
    if (inputs) {
        *inputs = Inputs + first;
    }
    return count;
}

// Whether the instruction does nothing. Invented name.
int CCodeInstruction::IsNothing()
{
    return (Code & CODE_OPERATION) == CODE_NOTHING;
}

// Whether the instruction is a plain copy. Invented name.
int CCodeInstruction::IsMove()
{
    return (Code & CODE_OPERATION) == CODE_MOVE;
}

// Whether the code is 0x11. Invented name.
int CCodeInstruction::IsUnary11()
{
    return (Code & CODE_OPERATION) == CODE_UNARY_11;
}

// Whether the instruction is a dot product. Invented name.
int CCodeInstruction::IsDot()
{
    return (Code & CODE_OPERATION) == CODE_DOT;
}

// Whether the instruction names the inputs of the program. Invented name.
int CCodeInstruction::IsInput()
{
    return (Code & CODE_OPERATION) == CODE_INPUT;
}

// Whether the instruction names the outputs of the program. Invented name.
int CCodeInstruction::IsOutput()
{
    return (Code & CODE_OPERATION) == CODE_OUTPUT;
}

// Whether the code is 0x34. Invented name.
int CCodeInstruction::IsSpecial34()
{
    return (Code & CODE_OPERATION) == CODE_SPECIAL_34;
}

// Whether the instruction has one operand. Invented name.
int CCodeInstruction::IsUnary()
{
    return (Code & CODE_FAMILY) == FAMILY_UNARY;
}

// Whether the instruction has two operands. Invented name.
int CCodeInstruction::IsBinary()
{
    return (Code & CODE_FAMILY) == FAMILY_BINARY;
}

// Whether the instruction has three operands. Invented name.
int CCodeInstruction::IsTernary()
{
    return (Code & CODE_FAMILY) == FAMILY_TERNARY;
}

// Whether the instruction reads a texture. Invented name.
int CCodeInstruction::IsTexture()
{
    return (Code & CODE_FAMILY) == FAMILY_TEXTURE;
}

// Whether the code is of family 3 or above. Invented name.
int CCodeInstruction::IsSpecial()
{
    return (Code & CODE_FAMILY) >= FAMILY_SPECIAL;
}

// Whether the instruction's operands may change places. Invented name.
int CCodeInstruction::IsCommutative()
{
    switch (Code & CODE_OPERATION) {
    case CODE_BINARY_20:
    case CODE_BINARY_21:
    case CODE_BINARY_24:
    case CODE_BINARY_25:
    case CODE_DOT:
        return 1;
    }
    return 0;
}

// Hands out the values that one part of the instruction sets. Returns how many there are.
// Invented name.
unsigned int CCodeInstruction::GetOutputs(unsigned int operand, int **outputs)
{
    unsigned int count;
    switch (Code & CODE_OPERATION) {
    case CODE_NOTHING:
        count = 0;
        break;
    case CODE_DOT:
    case CODE_SPECIAL_35:
        count = 1;
        break;
    default:
        if ((Code & CODE_FAMILY) == FAMILY_TEXTURE) {
            count = 4;
        } else {
            count = Code & CODE_COUNT;
        }
        break;
    }
    unsigned int first = count * operand;
    if (first + count > OutputCount) {
        if (outputs) {
            *outputs = NULL;
        }
        return 0;
    }
    if (outputs) {
        *outputs = Outputs + first;
    }
    return count;
}

// Constructs a value; Initialize sets it up. Invented name.
CCodeValue::CCodeValue()
{
}

// Has nothing to give back. Invented name.
CCodeValue::~CCodeValue()
{
}

// Sets a value up. Invented name.
int CCodeValue::Initialize(unsigned int variable, unsigned int unk8, unsigned int unkc,
    double number)
{
    Variable = variable;
    unk_4 = -1;
    unk_8 = unk8;
    unk_c = unkc;
    Number = number;
    Flags = 0;
    unk_1c = -1;
    Modifiers = -1;
    Source = -1;
    unk_28 = -1;
    Instruction = -1;
    unk_30 = -1;
    unk_34 = -1;
    unk_38 = -1;
    unk_3c = -1;
    unk_50 = -1;
    unk_58 = -1;
    unk_40 = 0;
    Node = NULL;
    unk_48 = 0;
    unk_4c = 0;
    unk_54 = 0;
    return S_OK;
}

// Makes this value a copy of another. Invented name.
int CCodeValue::Initialize(const CCodeValue *source)
{
    if (!source) {
        return E_FAIL;
    }
    Variable = source->Variable;
    unk_4 = source->unk_4;
    unk_8 = source->unk_8;
    unk_c = source->unk_c;
    Number = source->Number;
    Flags = source->Flags;
    unk_1c = source->unk_1c;
    Modifiers = source->Modifiers;
    Source = source->Source;
    unk_28 = source->unk_28;
    Instruction = source->Instruction;
    unk_30 = source->unk_30;
    unk_34 = source->unk_34;
    unk_38 = source->unk_38;
    unk_3c = source->unk_3c;
    unk_40 = source->unk_40;
    Node = source->Node;
    unk_48 = source->unk_48;
    unk_4c = source->unk_4c;
    unk_50 = source->unk_50;
    unk_54 = source->unk_54;
    unk_58 = source->unk_58;
    return S_OK;
}

// Takes over the node and what goes with it from another value. Invented name.
int CCodeValue::CopyUse(const CCodeValue *source)
{
    if (!source) {
        return E_FAIL;
    }
    Node = source->Node;
    unk_48 = source->unk_48;
    unk_4c = source->unk_4c;
    unk_50 = source->unk_50;
    unk_54 = source->unk_54;
    unk_58 = source->unk_58;
    return S_OK;
}
