// shader_program.cpp -- the D3DX 9 shader compiler's own code: the nodes that stand for a value
// and for a register, and the tables of a program
//
// Every name of a class, a member or a method is invented: the library keeps none.
#include <math.h>
#include <stddef.h>
#include <string.h>

#include "buffer.h"
#include "shader_program.h"

// Constructs an empty value node. Invented name.
CNodeCode::CNodeCode() : CNode(NODE_CODE)
{
    unk_30 = 0;
    unk_34 = 0;
    unk_38 = 0;
    unk_3c = NULL;
    unk_40 = NULL;
    unk_54 = 0;
    unk_58 = 0;
    memset(&Token, 0, sizeof(Token));
    memset(unk_44, 0, sizeof(unk_44));
}

// Constructs the node of a value. Invented name.
CNodeCode::CNodeCode(const ShaderToken *token, int unk30, int unk34, int unk38) : CNode(NODE_CODE)
{
    Token = *token;
    unk_30 = unk30;
    unk_34 = unk34;
    unk_38 = unk38;
    unk_3c = NULL;
    unk_40 = NULL;
    unk_54 = 0;
    unk_58 = 0;
    memset(unk_44, 0, sizeof(unk_44));
}

// Deletes the operands. Invented name.
CNodeCode::~CNodeCode()
{
    delete unk_3c;
    delete unk_40;
    for (unsigned int i = 0; i < 4; i++) {
        delete unk_44[i];
    }
}

// Copies the node with its operands. Invented name.
CNode *CNodeCode::Copy()
{
    CNodeCode *copy = new CNodeCode;
    if (!copy) {
        return NULL;
    }
    copy->Token = Token;
    copy->unk_30 = unk_30;
    copy->unk_34 = unk_34;
    copy->unk_38 = unk_38;
    copy->unk_54 = unk_54;
    copy->unk_58 = unk_58;
    if (unk_3c && !(copy->unk_3c = unk_3c->Copy())) {
        delete copy;
        return NULL;
    }
    if (unk_40 && !(copy->unk_40 = unk_40->Copy())) {
        delete copy;
        return NULL;
    }
    unsigned int i;
    for (i = 0; i < 4; i++) {
        if (unk_44[i] && !(copy->unk_44[i] = unk_44[i]->Copy())) {
            delete copy;
            return NULL;
        }
    }
    return copy;
}

// Constructs an empty register node. Invented name.
CNodeRegister::CNodeRegister() : CNode(NODE_REGISTER)
{
    unk_10 = 0;
    unk_14 = 0;
    unk_18 = 0;
    unk_1c = 0;
    WriteMask = 0xf0000;
    Swizzle = 0xe40000;
    unk_28 = NULL;
}

// Constructs a register node. Invented name.
CNodeRegister::CNodeRegister(int unk10, int unk14, int unk18, int unk1c, CNode *unk28) :
    CNode(NODE_REGISTER)
{
    unk_10 = unk10;
    unk_14 = unk14;
    unk_18 = unk18;
    unk_1c = unk1c;
    WriteMask = 0xf0000;
    Swizzle = 0xe40000;
    unk_28 = unk28;
}

// Deletes the index. Invented name.
CNodeRegister::~CNodeRegister()
{
    delete unk_28;
}

// Copies the register node. Invented name.
CNode *CNodeRegister::Copy()
{
    CNodeRegister *copy = new CNodeRegister;
    if (!copy) {
        return NULL;
    }
    copy->unk_10 = unk_10;
    copy->unk_14 = unk_14;
    copy->unk_18 = unk_18;
    copy->unk_1c = unk_1c;
    copy->WriteMask = WriteMask;
    copy->Swizzle = Swizzle;
    if (unk_28 && !(copy->unk_28 = unk_28->Copy())) {
        delete copy;
        return NULL;
    }
    return copy;
}

// Constructs empty tables. Invented name.
CCodeTables::CCodeTables()
{
    VariableCount = 0;
    VariableCapacity = 0;
    Variables = NULL;
    ValueCount = 0;
    ValueCapacity = 0;
    Values = NULL;
    InstructionCount = 0;
    InstructionCapacity = 0;
    Instructions = NULL;
}

// Puts a variable at the end of the table, or deletes it when there is no room. Returns its
// number, or -1. Invented name.
int CCodeTables::AddVariable(CCodeVariable *variable)
{
    if (VariableCount == VariableCapacity) {
        unsigned int capacity = VariableCapacity ? VariableCapacity * 2 : 16;
        CCodeVariable **variables = new CCodeVariable *[capacity];
        if (!variables) {
            delete variable;
            return -1;
        }
        memcpy(variables, Variables, VariableCount * sizeof(CCodeVariable *));
        memset(variables + VariableCount, 0, (capacity - VariableCount) * sizeof(CCodeVariable *));
        delete[] Variables;
        Variables = variables;
        VariableCapacity = capacity;
    }
    Variables[VariableCount] = variable;
    return VariableCount++;
}

// Puts a value at the end of the table, or deletes it when there is no room. A literal gets the
// flags of its number. Returns the value's number, or -1. Invented name.
int CCodeTables::AddValue(CCodeValue *value)
{
    if (ValueCount == ValueCapacity) {
        unsigned int capacity = ValueCapacity ? ValueCapacity * 2 : 1024;
        CCodeValue **values = new CCodeValue *[capacity];
        if (!values) {
            delete value;
            return -1;
        }
        memcpy(values, Values, ValueCount * sizeof(CCodeValue *));
        memset(values + ValueCount, 0, (capacity - ValueCount) * sizeof(CCodeValue *));
        delete[] Values;
        Values = values;
        ValueCapacity = capacity;
    }
    if (value && (Variables[value->Variable]->Flags & VARIABLE_LITERAL) && value->unk_4 == -1) {
        value->Flags |= VALUE_LITERAL;
        if (0.0 == value->Number || 1.0 == value->Number) {
            value->Flags |= VALUE_ZERO_OR_ONE;
        }
        if (fabs(value->Number - (int)value->Number) < 0.000001) {
            value->Flags |= VALUE_WHOLE;
        }
        if (value->Number >= 0.0) {
            value->Flags |= VALUE_NOT_NEGATIVE;
        }
        if (value->Number <= 0.0) {
            value->Flags |= VALUE_NOT_POSITIVE;
        }
        if (fabs(value->Number) <= 1.0) {
            value->Flags |= VALUE_UP_TO_ONE;
        }
    }
    Values[ValueCount] = value;
    return ValueCount++;
}

// Puts an instruction at the end of the table, or deletes it when there is no room. Returns its
// number, or -1. Invented name.
int CCodeTables::AddInstruction(CCodeInstruction *instruction)
{
    if (InstructionCount == InstructionCapacity) {
        unsigned int capacity = InstructionCapacity ? InstructionCapacity * 2 : 256;
        CCodeInstruction **instructions = new CCodeInstruction *[capacity];
        if (!instructions) {
            delete instruction;
            return -1;
        }
        memcpy(instructions, Instructions, InstructionCount * sizeof(CCodeInstruction *));
        memset(instructions + InstructionCount, 0,
            (capacity - InstructionCount) * sizeof(CCodeInstruction *));
        delete[] Instructions;
        Instructions = instructions;
        InstructionCapacity = capacity;
    }
    Instructions[InstructionCount] = instruction;
    return InstructionCount++;
}

// Makes a variable. Returns its number, or -1. Invented name.
int CCodeTables::AddVariable(int unk0, unsigned int flags, int unk8, unsigned int columns)
{
    CCodeVariable *variable = new CCodeVariable;
    if (!variable) {
        return -1;
    }
    if (FAILED(variable->Initialize(unk0, flags, unk8, columns))) {
        delete variable;
        return -1;
    }
    return AddVariable(variable);
}

// Makes a value. Returns its number, or -1. Invented name.
int CCodeTables::AddValue(unsigned int variable, unsigned int unk8, unsigned int unkc,
    double number)
{
    CCodeValue *value = new CCodeValue;
    if (!value) {
        return -1;
    }
    if (FAILED(value->Initialize(variable, unk8, unkc, number))) {
        delete value;
        return -1;
    }
    return AddValue(value);
}

// Makes an instruction. Returns its number, or -1. Invented name.
int CCodeTables::AddInstruction(unsigned int code, unsigned int inputCount,
    unsigned int outputCount)
{
    CCodeInstruction *instruction = new CCodeInstruction;
    if (!instruction) {
        return -1;
    }
    if (FAILED(instruction->Initialize(code, inputCount, outputCount, 0))) {
        delete instruction;
        return -1;
    }
    return AddInstruction(instruction);
}

// Makes a copy of a variable. Returns its number, or -1. Invented name.
int CCodeTables::CopyVariable(const CCodeVariable *source)
{
    CCodeVariable *variable = new CCodeVariable;
    if (!variable) {
        return -1;
    }
    if (FAILED(variable->Initialize(source))) {
        delete variable;
        return -1;
    }
    return AddVariable(variable);
}

// Makes a copy of a value. Returns its number, or -1. Invented name.
int CCodeTables::CopyValue(const CCodeValue *source)
{
    CCodeValue *value = new CCodeValue;
    if (!value) {
        return -1;
    }
    if (FAILED(value->Initialize(source))) {
        delete value;
        return -1;
    }
    return AddValue(value);
}

// Makes a copy of an instruction. Returns its number, or -1. Invented name.
int CCodeTables::CopyInstruction(const CCodeInstruction *source)
{
    CCodeInstruction *instruction = new CCodeInstruction;
    if (!instruction) {
        return -1;
    }
    if (FAILED(instruction->Initialize(source))) {
        delete instruction;
        return -1;
    }
    return AddInstruction(instruction);
}

// The variable with a number, or NULL. Invented name.
CCodeVariable *CCodeTables::GetVariable(unsigned int index)
{
    return index < VariableCount ? Variables[index] : NULL;
}

// The value with a number, or NULL. Invented name.
CCodeValue *CCodeTables::GetValue(unsigned int index)
{
    return index < ValueCount ? Values[index] : NULL;
}

// The instruction with a number, or NULL. Invented name.
CCodeInstruction *CCodeTables::GetInstruction(unsigned int index)
{
    return index < InstructionCount ? Instructions[index] : NULL;
}

// Deletes the tables with everything in them. Invented name.
CCodeTables::~CCodeTables()
{
    unsigned int i;
    if (Variables) {
        for (i = 0; i < VariableCount; i++) {
            delete Variables[i];
        }
        delete[] Variables;
    }
    if (Values) {
        for (i = 0; i < ValueCount; i++) {
            delete Values[i];
        }
        delete[] Values;
    }
    if (Instructions) {
        for (i = 0; i < InstructionCount; i++) {
            delete Instructions[i];
        }
        delete[] Instructions;
    }
}
