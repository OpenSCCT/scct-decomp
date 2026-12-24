// shader_target.cpp -- what the back ends of the shader compiler have in common: the list of tokens
//
// Every name of a class, a member or a method is invented: the library keeps none.
#include <stddef.h>
#include <string.h>

#include "buffer.h"
#include "shader_target.h"

// Gives a value and the one it comes from the same first and last use. Invented name.
int CShaderTarget::MergeUses()
{
    for (unsigned int i = 0; i < ValueCount; i++) {
        CCodeValue *value = Values[i];
        if (value->Source == -1) {
            continue;
        }
        CCodeValue *source = Values[value->Source];
        value->Instruction = source->Instruction;
        value->PreviousWriter = source->PreviousWriter;
        value->NextWriter = source->NextWriter;
        if (source->FirstUse == -1) {
            source->FirstUse = value->FirstUse;
            source->LastUse = value->LastUse;
            source->UseCount = value->UseCount;
        } else {
            source->FirstUse = value->FirstUse = source->FirstUse < value->FirstUse
                ? source->FirstUse : value->FirstUse;
            source->LastUse = value->LastUse = source->LastUse > value->LastUse
                ? source->LastUse : value->LastUse;
            source->UseCount += value->UseCount;
        }
    }
    return S_OK;
}

// Whether a texture instruction reads a value. Invented name.
int CShaderTarget::IsTextureOperand(unsigned int index)
{
    CCodeValue *value = Values[index];
    if (value->FirstUse == -1 || (Flags & 0x8000000)) {
        return 0;
    }
    for (unsigned int i = value->FirstUse; i <= value->LastUse; i++) {
        CCodeInstruction *instruction = Instructions[i];
        if (instruction->IsTexture()) {
            for (unsigned int j = 0; j < instruction->InputCount; j++) {
                if (instruction->Inputs[j] == index) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

// Exchanges two registers of a variable that nothing holds in its place. Invented name.
int CShaderTarget::SwapRegisters(unsigned int variable, unsigned int first, unsigned int second)
{
    unsigned int i;
    if (first == second) {
        return S_OK;
    }
    if (Variables[variable]->Flags & VARIABLE_CONSTANT) {
        return E_FAIL;
    }
    for (i = 0; i < ValueCount; i++) {
        CCodeValue *value = Values[i];
        if (value->Variable == variable && value->Index
            && (value->Register == first || value->Register == second)) {
            return E_FAIL;
        }
    }
    for (i = 0; i < ValueCount; i++) {
        CCodeValue *value = Values[i];
        if (value->Variable == variable) {
            if (value->Register == first) {
                value->Register = second;
            } else if (value->Register == second) {
                value->Register = first;
            }
        }
    }
    return S_OK;
}

// Makes room for more tokens. Invented name.
int CShaderTarget::ReserveTokens(unsigned int count)
{
    unsigned int capacity = TokenCapacity ? TokenCapacity : 1024;
    while (TokenCount + count > capacity) {
        capacity *= 2;
    }
    if (capacity != TokenCapacity) {
        unsigned int *tokens = new unsigned int[capacity];
        if (!tokens) {
            return E_OUTOFMEMORY;
        }
        memcpy(tokens, Tokens, TokenCount * sizeof(unsigned int));
        delete[] Tokens;
        Tokens = tokens;
        TokenCapacity = capacity;
    }
    return S_OK;
}

// Finds the register for a source of the current instruction. Invented name.
int CShaderTarget::GetInputRegister(CCodeValue *value, unsigned int *reg, unsigned int *type)
{
    *type = REGISTER_INPUT;
    *reg = value->Register;
    if (*reg >= unk_6c) {
        CodeError(this, Instruction->Node, 4506, "maximum input register index exceeded");
        return E_FAIL;
    }
    return S_OK;
}

// Shows the tokens written since the last call to the validator. Invented name.
int CShaderTarget::EndInstruction()
{
    if (Validator && CheckedTokens < TokenCount && !bFailed) {
        const char *file = NULL;
        int line = 0;
        if (Instruction && Instruction->Node && Instruction->Node->Kind == NODE_EXPRESSION) {
            file = ((CNodeExpression *)Instruction->Node)->Token.File;
            line = ((CNodeExpression *)Instruction->Node)->Token.Line;
        }
        int result = Validator->Instruction(file, line, Tokens + CheckedTokens,
            TokenCount - CheckedTokens);
        CheckedTokens = TokenCount;
        return result;
    }
    return S_OK;
}

// Prints an error that the validator found. Invented name.
int __stdcall ReportInvalidToken(const char *file, int line, unsigned int severity,
    unsigned int number, const char *message, CShaderTarget *target)
{
    if (line == -1) {
        if (target->Instruction && target->Instruction->Node
            && target->Instruction->Node->Kind == NODE_EXPRESSION) {
            file = ((CNodeExpression *)target->Instruction->Node)->Token.File;
            line = ((CNodeExpression *)target->Instruction->Node)->Token.Line;
        }
        if (line == -1) {
            line = 0;
        }
    }
    ShaderToken token;
    token.File = file;
    token.Line = line;
    switch (severity & 0xffff) {
    case 2:
    case 6:
        target->Errors->Error(&token, number + 5000, "%s", message);
        target->bFailed = 1;
        break;
    }
    return S_OK;
}

// Forgets the registers of the last program and finds where the values are used. Invented name.
int CShaderTarget::BeginTokens()
{
    AddressValue = -1;
    memset(Temporaries, 0xff, sizeof(Temporaries));
    TemporaryUse = 0;
    TemporaryRegister = 0;
    int result = FindUses();
    if (FAILED(result)) {
        return result;
    }
    result = MergeUses();
    if (FAILED(result)) {
        return result;
    }
    return S_OK;
}

// Unknown step. Invented name.
int CShaderTarget::unk_6e7b15()
{
    unk_f0 = 0;
    return ApplyModifier(0x80000, 0xe0000, Instruction->Inputs, 0x80000, NULL);
}

// Writes one token. Invented name.
int CShaderTarget::WriteToken(unsigned int token)
{
    int result = ReserveTokens(1);
    if (FAILED(result)) {
        return result;
    }
    Tokens[TokenCount++] = token;
    return S_OK;
}

// Writes the first token of an instruction and notes where it comes from. Invented name.
int CShaderTarget::BeginInstruction(unsigned int token)
{
    if ((CompileFlags & COMPILE_DEBUG) && Records) {
        if (RecordCount >= RecordCapacity) {
            InstructionRecord *records = new InstructionRecord[RecordCapacity * 2];
            if (!records) {
                return E_OUTOFMEMORY;
            }
            memcpy(records, Records, RecordCount * sizeof(InstructionRecord));
            delete[] Records;
            RecordCapacity *= 2;
            Records = records;
        }
        Records[RecordCount].Source = Source;
        Records[RecordCount].Offset = TokenCount * sizeof(unsigned int);
        for (unsigned int i = 0; i < 4; i++) {
            Records[RecordCount].Outputs[i] = -1;
        }
        RecordCount++;
    }
    FirstToken = TokenCount;
    WriteToken(token);
    return S_OK;
}

// Writes one more token of an instruction. Invented name.
int CShaderTarget::WriteOperand(unsigned int token)
{
    int result = WriteToken(token);
    if (FAILED(result)) {
        return result;
    }
    return S_OK;
}

// Writes the register that an instruction sets. Invented name.
int CShaderTarget::WriteOutput(unsigned int reg, unsigned int mask)
{
    int result = WriteOperand(reg | mask);
    if (FAILED(result)) {
        return result;
    }
    return S_OK;
}

// Writes a register that an instruction reads, and the address register that chooses it.
// Invented name.
int CShaderTarget::WriteInput(unsigned int reg, unsigned int swizzle, unsigned int address)
{
    unsigned int token = reg | swizzle;
    int result = WriteOperand(token);
    if (FAILED(result)) {
        return result;
    }
    if (token & 0x2000) {
        CCodeValue *value = Values[address];
        token = (value->Register & 0x7ff) | 0xb0000000;
        switch (value->Component) {
        case 0:
            token |= 0x000000;
            break;
        case 3:
            token |= 0xff0000;
            break;
        case 2:
            token |= 0xaa0000;
            break;
        case 1:
            token |= 0x550000;
            break;
        }
        WriteOperand(token);
    }
    return S_OK;
}

// Writes the four numbers of a constant register. Invented name.
int CShaderTarget::WriteConstant(unsigned int reg, const float *numbers)
{
    if (reg < 0x800) {
        reg = (reg & 0x7ff) | 0xa0000000;
    } else if (reg < 0x1000) {
        reg = (reg & 0x7ff) | 0xb0000800;
    } else if (reg < 0x1800) {
        reg = (reg & 0x7ff) | 0xc0000800;
    } else {
        reg = (reg & 0x7ff) | 0xd0000800;
    }
    int result = BeginInstruction(0x51);
    if (FAILED(result)) {
        return result;
    }
    result = WriteOutput(reg, 0xf0000);
    if (FAILED(result)) {
        return result;
    }
    result = WriteToken(((const unsigned int *)numbers)[0]);
    if (FAILED(result)) {
        return result;
    }
    result = WriteToken(((const unsigned int *)numbers)[1]);
    if (FAILED(result)) {
        return result;
    }
    result = WriteToken(((const unsigned int *)numbers)[2]);
    if (FAILED(result)) {
        return result;
    }
    result = WriteToken(((const unsigned int *)numbers)[3]);
    if (FAILED(result)) {
        return result;
    }
    result = FinishTokens();
    if (FAILED(result)) {
        return result;
    }
    result = EndInstruction();
    if (FAILED(result)) {
        return result;
    }
    return S_OK;
}

// Writes an instruction with up to three sources. The first argument serves as the mask of the
// components later: the bytes keep the mask in its place. Invented name.
int CShaderTarget::Write(unsigned int operation, int *outputs, unsigned int outputCount,
    int *first, int *second, int *third, unsigned int inputCount, unsigned int firstModifier,
    unsigned int secondModifier, unsigned int thirdModifier)
{
    unsigned int reg;
    unsigned int address;
    unsigned int swizzle;
    int bAll;
    unsigned int token = GetOperation(operation);
    int result = BeginInstruction(token);
    if (FAILED(result)) {
        return result;
    }
    result = GetOutput(Values[outputs[0]], &reg, &bAll);
    if (FAILED(result)) {
        return result;
    }
    result = GetWriteMask(outputs, outputCount, &operation, bAll);
    if (FAILED(result)) {
        return result;
    }
    result = WriteOutput(reg, operation);
    if (FAILED(result)) {
        return result;
    }
    if (token == 8) {
        operation = 0x70000;
    } else if (token == 9) {
        operation = 0xf0000;
    } else if (token == 0x5a) {
        operation = 0x30000;
    } else if (token == 6 || token == 14 || token == 15 || token == 7) {
        operation = 0x10000;
    }
    if (first) {
        result = GetInput(Values[first[0]], &reg, &address);
        if (FAILED(result)) {
            return result;
        }
        result = GetSwizzle(first, inputCount, operation, &swizzle);
        if (FAILED(result)) {
            return result;
        }
        result = WriteInput(reg ^ firstModifier, swizzle, address);
        if (FAILED(result)) {
            return result;
        }
    }
    if (second) {
        result = GetInput(Values[second[0]], &reg, &address);
        if (FAILED(result)) {
            return result;
        }
        result = GetSwizzle(second, inputCount, operation, &swizzle);
        if (FAILED(result)) {
            return result;
        }
        result = WriteInput(reg ^ secondModifier, swizzle, address);
        if (FAILED(result)) {
            return result;
        }
    }
    if (third) {
        result = GetInput(Values[third[0]], &reg, &address);
        if (FAILED(result)) {
            return result;
        }
        result = GetSwizzle(third, inputCount, operation, &swizzle);
        if (FAILED(result)) {
            return result;
        }
        result = WriteInput(reg ^ thirdModifier, swizzle, address);
        if (FAILED(result)) {
            return result;
        }
    }
    result = FinishTokens();
    if (FAILED(result)) {
        return result;
    }
    result = EndInstruction();
    if (FAILED(result)) {
        return result;
    }
    return S_OK;
}

// Writes an instruction that reads a texture. Invented name.
int CShaderTarget::WriteTexture()
{
    unsigned int outputCount = Instruction->OutputCount;
    int *outputs = Instruction->Outputs;
    unsigned int count = Instruction->Code & CODE_COUNT;
    int *first;
    int *second;
    Instruction->GetInputs(0, &first);
    Instruction->GetInputs(1, &second);
    return Write(0x42, outputs, outputCount, second, first, NULL, count, 0, 0, 0);
}

// Writes an instruction that reads a texture with projected coordinates. Invented name.
int CShaderTarget::WriteProjectedTexture()
{
    unsigned int outputCount = Instruction->OutputCount;
    int *outputs = Instruction->Outputs;
    unsigned int count = Instruction->Code & CODE_COUNT;
    int *first;
    int *second;
    Instruction->GetInputs(0, &first);
    Instruction->GetInputs(1, &second);
    return Write(0x10042, outputs, outputCount, second, first, NULL, count, 0, 0, 0);
}

// Writes an instruction that reads a texture with a level bias. Invented name.
int CShaderTarget::WriteBiasedTexture()
{
    unsigned int outputCount = Instruction->OutputCount;
    int *outputs = Instruction->Outputs;
    unsigned int count = Instruction->Code & CODE_COUNT;
    int *first;
    int *second;
    Instruction->GetInputs(0, &first);
    Instruction->GetInputs(1, &second);
    return Write(0x20042, outputs, outputCount, second, first, NULL, count, 0, 0, 0);
}

// Writes a dot product of two components with a sum. Invented name.
int CShaderTarget::WriteDotAdd()
{
    unsigned int outputCount = Instruction->OutputCount;
    int *outputs = Instruction->Outputs;
    unsigned int count = Instruction->Code & CODE_COUNT;
    int *inputs = Instruction->Inputs;
    return Write(0x5a, outputs, outputCount, inputs, inputs + count, inputs + count * 2, count,
        0, 0, 0);
}

// Writes an instruction with the sources of the current one. Invented name.
int CShaderTarget::WriteTernary(unsigned int operation)
{
    unsigned int outputCount = Instruction->OutputCount;
    int *outputs = Instruction->Outputs;
    unsigned int count = Instruction->Code & CODE_COUNT;
    int *first;
    int *second;
    int *third;
    Instruction->GetInputs(0, &first);
    Instruction->GetInputs(1, &second);
    Instruction->GetInputs(2, &third);
    return Write(operation, outputs, outputCount, first, second, third, count, 0, 0, 0);
}

// Writes a reciprocal. Invented name.
int CShaderTarget::WriteReciprocal()
{
    return WriteScalar(6, Instruction->Outputs, Instruction->Inputs, Instruction->OutputCount,
        Instruction->InputCount, 0, 0);
}

// Writes a power of two. Invented name.
int CShaderTarget::WriteExponent()
{
    return WriteScalar(14, Instruction->Outputs, Instruction->Inputs, Instruction->OutputCount,
        Instruction->InputCount, 0, 0);
}

// Writes a logarithm. Invented name.
int CShaderTarget::WriteLogarithm()
{
    return WriteScalar(15, Instruction->Outputs, Instruction->Inputs, Instruction->OutputCount,
        Instruction->InputCount, 0, 0);
}

// Writes a square root: the number times the reciprocal of its root. Invented name.
int CShaderTarget::WriteRoot()
{
    int temporaries[4];
    int result = GetTemporaries(InstructionIndex, temporaries, Instruction->OutputCount, NULL, 0);
    if (FAILED(result)) {
        return result;
    }
    result = WriteScalar(7, temporaries, Instruction->Inputs, Instruction->OutputCount,
        Instruction->InputCount, 0, 0);
    if (FAILED(result)) {
        return result;
    }
    result = Write(5, Instruction->Outputs, Instruction->OutputCount, temporaries,
        Instruction->Inputs, NULL, Instruction->OutputCount, 0, 0, 0);
    if (FAILED(result)) {
        return result;
    }
    return S_OK;
}

// Writes a dot product. Invented name.
int CShaderTarget::WriteDot()
{
    int result;
    int temporaries[2];
    switch (Instruction->Code & CODE_COUNT) {
    case 1:
        return WriteTernary(5);
    case 3:
        return WriteTernary(8);
    case 4:
        return WriteTernary(9);
    default:
        result = GetTemporaries(InstructionIndex, temporaries, 2, NULL, 0);
        if (FAILED(result)) {
            return result;
        }
        result = Write(5, temporaries, 2, Instruction->Inputs, Instruction->Inputs + 2, NULL, 2,
            0, 0, 0);
        if (FAILED(result)) {
            return result;
        }
        result = Write(2, Instruction->Outputs, Instruction->OutputCount, &temporaries[0],
            &temporaries[1], NULL, 1, 0, 0, 0);
        if (FAILED(result)) {
            return result;
        }
        return S_OK;
    }
}

// Writes the reciprocal of a square root. Invented name.
int CShaderTarget::WriteReciprocalRoot()
{
    return WriteScalar(7, Instruction->Outputs, Instruction->Inputs, Instruction->OutputCount,
        Instruction->InputCount,
        0xf4000000 == (Instruction->Code & CODE_OPERATION) ? 0x1000000 : 0, 0);
}

// An instruction that does nothing needs no tokens. Invented name.
int CShaderTarget::WriteNothing()
{
    return S_OK;
}

// Writes the part of a number behind the point. Invented name.
int CShaderTarget::WriteFraction()
{
    return WriteTernary(0x13);
}

// Writes the smaller of two numbers. Invented name.
int CShaderTarget::WriteSmaller()
{
    return WriteTernary(0xa);
}

// Writes the larger of two numbers. Invented name.
int CShaderTarget::WriteLarger()
{
    return WriteTernary(0xb);
}

// Writes one where the first number is less than the second, otherwise zero. Invented name.
int CShaderTarget::WriteIsLess()
{
    return WriteTernary(0xc);
}

// Writes zero where the first number is less than the second, otherwise one. Invented name.
int CShaderTarget::WriteIsNotLess()
{
    return WriteTernary(0xd);
}

// Writes the sum of two numbers. Invented name.
int CShaderTarget::WriteAddition()
{
    return WriteTernary(2);
}

// Writes the product of two numbers. Invented name.
int CShaderTarget::WriteProduct()
{
    return WriteTernary(5);
}

// Writes the vector that a distance needs for its attenuation. Invented name.
int CShaderTarget::WriteDistance()
{
    return WriteTernary(0x11);
}

// Writes the coefficients of a lit surface. Invented name.
int CShaderTarget::WriteLighting()
{
    return WriteTernary(0x10);
}

// Writes one of two numbers by the sign of a third. Invented name.
int CShaderTarget::WriteChoice()
{
    return WriteTernary(0x58);
}

// Writes a number without its sign. Invented name.
int CShaderTarget::WriteAbsolute()
{
    return WriteTernary(0x23);
}
