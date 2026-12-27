// pixel_shader_2.cpp -- the shader compiler's back end for ps_2_0
//
// Every name of a class, a member or a method is invented: the library keeps none.
#include <ctype.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

#include "buffer.h"
#include "pixel_shader_2.h"

// The swizzles that ps_2_0 has.
extern const int PixelSwizzles[8][4];                                               // 0x111de5b8

extern const char *const PixelUsages[5];                                            // 0x111de5a0

// Nothing is known of the zero yet. Invented name.
CPixelShader2::CPixelShader2()
{
    bReferenceReported = 0;
}

// Forgets the inputs of the last program. Invented name.
int CPixelShader2::unk_c_method(int *unk4, int unk8)
{
    memset(TexcoordSizes, 0, sizeof(TexcoordSizes));
    memset(ColorSizes, 0, sizeof(ColorSizes));
    return CShaderTarget::unk_c_method(unk4, unk8);
}

// Says how many registers the version has. Invented name.
int CPixelShader2::SetLimits()
{
    unk_6c = 2;
    unk_70 = 12;
    unk_74 = 0;
    unk_78 = 0x2000;
    unk_80 = 10;
    unk_84 = 4;
    unk_88 = 16;
    unk_8c = 0;
    Traits.bit_0 = 1;
    Traits.bListedSwizzles = 1;
    Traits.bit_2 = 0;
    Traits.bit_3 = 0;
    Traits.bit_4 = 0;
    Traits.bit_5 = 1;
    Traits.bit_7 = 1;
    Traits.bit_20 = 1;
    Traits.bPixelShader1 = 0;
    Traits.bWholeColors = 0;
    Traits.bit_24 = 0;
    Traits.bit_25 = 1;
    Traits.bit_26 = 0;
    return S_OK;
}

// Finds the components that an instruction sets, and how the result is changed. Invented name.
int CPixelShader2::GetWriteMask(int *values, unsigned int count, unsigned int *mask, int bAll)
{
    unsigned int i;
    unsigned int components = 0;
    if (count > 0 && Values[values[0]]->Variable == OutputVariable) {
        components = 0xf0000;
    } else {
        if (Values[values[0]]->Modifiers & 0x200) {
            components = 0x100000;
        }
        for (i = 0; i < count; i++) {
            unsigned int component = 0;
            switch (Values[values[i]]->Component) {
            case 0:
                component = 0x10000;
                break;
            case 1:
                component = 0x20000;
                break;
            case 2:
                component = 0x40000;
                break;
            case 3:
                component = 0x80000;
                break;
            }
            if (components & component) {
                CodeError(this, Instruction->Node, 4821,
                    "internal error: overlapping output writes");
            }
            components |= component;
        }
    }
    for (i = 0; i < count; i++) {
        CCodeValue *value = Values[values[i]];
        if (!(value->Flags & 0x2000000)) {
            if (!(Variables[value->Variable]->Flags & VARIABLE_READ) || value->Instruction == -1
                || value->FirstUse != -1) {
                break;
            }
        }
    }
    if (i == count) {
        components |= 0x200000;
    }
    if ((CompileFlags & COMPILE_DEBUG) && Records) {
        for (i = 0; i < count; i++) {
            Records[RecordCount - 1].Outputs[i] = values[i];
        }
    }
    *mask = components;
    return S_OK;
}

// Writes a comparison: one where the first number is less, otherwise zero. Invented name.
int CPixelShader2::WriteLess()
{
    int others[4];
    int chosen[4];
    int sources[4];
    int temporaries[4];
    unsigned int outputCount = Instruction->OutputCount;
    int *inputs = Instruction->Inputs;
    int *outputs = Instruction->Outputs;
    unsigned int count = Instruction->Code & CODE_COUNT;
    int *second = inputs + count;
    int result = GetTemporaries(InstructionIndex, temporaries, 4, NULL, 0);
    if (FAILED(result)) {
        return result;
    }
    for (unsigned int i = 0; i < 4; i++) {
        others[i] = ZeroValue;
        chosen[i] = OneValue;
        if (i < outputCount) {
            sources[i] = temporaries[Values[outputs[i]]->Component];
        }
    }
    Write(2, sources, outputCount, inputs, second, NULL, count, 0, 0x1000000, 0);
    return Write(0x58, outputs, outputCount, sources, chosen, others, count, 0, 0, 0);
}

// Writes a comparison: zero where the first number is less, otherwise one. Invented name.
int CPixelShader2::WriteNotLess()
{
    int others[4];
    int chosen[4];
    int sources[4];
    int temporaries[4];
    unsigned int outputCount = Instruction->OutputCount;
    int *inputs = Instruction->Inputs;
    int *outputs = Instruction->Outputs;
    unsigned int count = Instruction->Code & CODE_COUNT;
    int *second = inputs + count;
    int result = GetTemporaries(InstructionIndex, temporaries, 4, NULL, 0);
    if (FAILED(result)) {
        return result;
    }
    for (unsigned int i = 0; i < 4; i++) {
        chosen[i] = ZeroValue;
        others[i] = OneValue;
        if (i < outputCount) {
            sources[i] = temporaries[Values[outputs[i]]->Component];
        }
    }
    Write(2, sources, outputCount, inputs, second, NULL, count, 0, 0x1000000, 0);
    return Write(0x58, outputs, outputCount, sources, chosen, others, count, 0, 0, 0);
}

// Writes the larger of two numbers, by hand where the result would overwrite a source.
// Invented name.
int CPixelShader2::WriteMaximum()
{
    int sources[4];
    int temporaries[4];
    unsigned int outputCount = Instruction->OutputCount;
    int *outputs = Instruction->Outputs;
    int *inputs = Instruction->Inputs;
    unsigned int count = Instruction->Code & CODE_COUNT;
    int *second = inputs + count;
    CCodeValue *output = Values[outputs[0]];
    CCodeValue *firstValue = Values[inputs[0]];
    CCodeValue *secondValue = Values[second[0]];
    if ((output->Variable == firstValue->Variable && output->Register == firstValue->Register)
        || (output->Variable == secondValue->Variable
            && output->Register == secondValue->Register)) {
        int result = GetTemporaries(InstructionIndex, temporaries, 4, NULL, 0);
        if (FAILED(result)) {
            return result;
        }
        for (unsigned int i = 0; i < outputCount; i++) {
            sources[i] = temporaries[Values[outputs[i]]->Component];
        }
        Write(2, sources, outputCount, inputs, second, NULL, count, 0, 0x1000000, 0);
        return Write(0x58, outputs, outputCount, sources, inputs, second, count, 0, 0, 0);
    }
    return Write(11, outputs, outputCount, inputs, second, NULL, count, 0, 0, 0);
}

// Writes the smaller of two numbers, by hand where the result would overwrite a source.
// Invented name.
int CPixelShader2::WriteMinimum()
{
    int sources[4];
    int temporaries[4];
    unsigned int outputCount = Instruction->OutputCount;
    int *outputs = Instruction->Outputs;
    int *inputs = Instruction->Inputs;
    unsigned int count = Instruction->Code & CODE_COUNT;
    int *second = inputs + count;
    CCodeValue *output = Values[outputs[0]];
    CCodeValue *firstValue = Values[inputs[0]];
    CCodeValue *secondValue = Values[second[0]];
    if ((output->Variable == firstValue->Variable && output->Register == firstValue->Register)
        || (output->Variable == secondValue->Variable
            && output->Register == secondValue->Register)) {
        int result = GetTemporaries(InstructionIndex, temporaries, 4, NULL, 0);
        if (FAILED(result)) {
            return result;
        }
        for (unsigned int i = 0; i < outputCount; i++) {
            sources[i] = temporaries[Values[outputs[i]]->Component];
        }
        Write(2, sources, outputCount, inputs, second, NULL, count, 0, 0x1000000, 0);
        return Write(0x58, outputs, outputCount, sources, second, inputs, count, 0, 0, 0);
    }
    return Write(10, outputs, outputCount, inputs, second, NULL, count, 0, 0, 0);
}

// Writes the length of an instruction into its first token. Invented name.
int CPixelShader2::FinishTokens()
{
    Tokens[FirstToken] |= (TokenCount - FirstToken - 1) << 24;
    return S_OK;
}

// Writes the token with the version. Invented name.
int CPixelShader2::WriteVersion()
{
    int result = WriteToken(Version);
    if (FAILED(result)) {
        return result;
    }
    result = EndInstruction();
    if (FAILED(result)) {
        return result;
    }
    return S_OK;
}

// Writes the declaration of a sampler with the kind of its texture. Invented name.
int CPixelShader2::DeclareSampler(CCodeValue *value)
{
    int result = BeginInstruction(0x200001f);
    if (FAILED(result)) {
        return result;
    }
    if (value->Modifiers == TEXTURE_FLAT) {
        result = WriteToken(0x90000000);
        if (FAILED(result)) {
            return result;
        }
    } else if (value->Modifiers == TEXTURE_CUBE) {
        result = WriteToken(0xa0000000);
        if (FAILED(result)) {
            return result;
        }
    } else if (value->Modifiers == TEXTURE_VOLUME) {
        result = WriteToken(0x98000000);
        if (FAILED(result)) {
            return result;
        }
    } else {
        CodeError(this, NULL, 4814, "internal error: unexpected Alias on texture declaration");
        return E_FAIL;
    }
    result = WriteOutput((value->Register & 0x7ff) | 0xa0000800, 0xf0000);
    if (FAILED(result)) {
        return result;
    }
    result = EndInstruction();
    if (FAILED(result)) {
        return result;
    }
    return S_OK;
}

// Notes the kind of texture of each sampler and checks that it stays the same. Invented name.
int CPixelShader2::CheckSamplers()
{
    int bMismatch = 0;
    for (unsigned int i = 0; i < InstructionCount; i++) {
        InstructionIndex = i;
        Instruction = Instructions[i];
        CCodeValue *value = Values[Instruction->Inputs[0]];
        unsigned int operation = Instruction->Code & CODE_OPERATION;
        if (operation != CODE_TEXTURE_44 && operation != CODE_TEXTURE_46
            && operation != CODE_TEXTURE_47 && operation != CODE_TEXTURE_40
            && operation != CODE_TEXTURE_42 && operation != CODE_TEXTURE_43) {
            if (operation != CODE_TEXTURE_48 && operation != CODE_TEXTURE_4A
                && operation != CODE_TEXTURE_4B) {
                if (operation == CODE_TEXTURE_4C || operation == CODE_TEXTURE_4E
                    || operation == CODE_TEXTURE_4F) {
                    if (value->Modifiers & (TEXTURE_FLAT | TEXTURE_CUBE)) {
                        bMismatch = 1;
                    }
                    value->Modifiers = TEXTURE_VOLUME;
                }
            } else {
                if (value->Modifiers & (TEXTURE_FLAT | TEXTURE_VOLUME)) {
                    bMismatch = 1;
                }
                value->Modifiers = TEXTURE_CUBE;
            }
        } else {
            if (value->Modifiers & (TEXTURE_CUBE | TEXTURE_VOLUME)) {
                bMismatch = 1;
            }
            value->Modifiers = TEXTURE_FLAT;
        }
    }
    if (bMismatch) {
        CodeError(this, NULL, 4539, "sampler mismatch: sampler used inconsistently");
        return E_FAIL;
    }
    return S_OK;
}

// Writes the declaration of an input with the components that the program reads. Invented name.
int CPixelShader2::DeclareInput(CCodeValue *value, unsigned int *reg)
{
    unsigned int i;
    unsigned int type;
    unsigned int size;
    unsigned int kind = value->Place & 0xff;
    unsigned int index = (value->Place >> 8) & 0xff;
    if (kind == 1) {
        if (index >= unk_6c) {
            return E_FAIL;
        }
        *reg = index;
        type = REGISTER_INPUT;
        size = ColorSizes[index];
    } else if (kind == 3) {
        if (index >= 8) {
            return E_FAIL;
        }
        *reg = index + 2;
        type = REGISTER_TEXTURE;
        size = TexcoordSizes[index];
    } else {
        return E_FAIL;
    }
    unsigned int mask = 0;
    for (i = 0; i < size; i++) {
        switch (i) {
        case 0:
            mask |= 0x10000;
            break;
        case 1:
            mask |= 0x20000;
            break;
        case 2:
            mask |= 0x40000;
            break;
        case 3:
            mask |= 0x80000;
            break;
        }
    }
    if (kind == 3 && (value->Flags & 0x2000000)) {
        mask |= 0x200000;
    }
    int result = BeginInstruction(0x200001f);
    if (FAILED(result)) {
        return result;
    }
    result = WriteToken(0x80000000);
    if (FAILED(result)) {
        return result;
    }
    if (CompileFlags & COMPILE_DEBUG) {
        int values[4];
        unsigned int written;
        unsigned int count = 0;
        memset(values, 0xff, sizeof(values));
        for (i = 0; i < ValueCount; i++) {
            CCodeValue *other = Values[i];
            if (value->Variable == other->Variable && value->Address == other->Address
                && value->Register == other->Register) {
                values[other->Component] = i;
            }
        }
        for (i = 0; i < 4; i++) {
            if (values[i] != -1) {
                values[count++] = values[i];
            }
        }
        result = GetWriteMask(values, count, &written, 1);
        if (FAILED(result)) {
            return result;
        }
    }
    result = WriteOutput(RegisterToken(type, index), mask);
    if (FAILED(result)) {
        return result;
    }
    result = EndInstruction();
    if (FAILED(result)) {
        return result;
    }
    return S_OK;
}

// Finds the register of an input. Invented name.
int CPixelShader2::GetInputRegister(CCodeValue *value, unsigned int *reg, unsigned int *type)
{
    unsigned int kind = value->Place & 0xff;
    unsigned int index = (value->Place >> 8) & 0xff;
    *reg = index;
    if (kind == 1) {
        if (index >= unk_6c) {
            return E_FAIL;
        }
        *type = REGISTER_INPUT;
    } else if (kind == 3) {
        if (index >= 8) {
            return E_FAIL;
        }
        *type = REGISTER_TEXTURE;
    } else {
        return E_FAIL;
    }
    return S_OK;
}

// Finds the register of an output. Invented name.
int CPixelShader2::GetOutputRegister(CCodeValue *value, unsigned int *reg, unsigned int *type,
    int *bAll)
{
    unsigned int kind = value->Place & 0xff;
    unsigned int index = (value->Place >> 8) & 0xff;
    *reg = index;
    if (kind == 1) {
        if (index >= 4) {
            return E_FAIL;
        }
        *type = REGISTER_PIXEL_OUTPUT;
        if (bAll) {
            *bAll = 1;
        }
    } else if (kind == 2) {
        if (index != 0) {
            return E_FAIL;
        }
        *type = REGISTER_DEPTH_OUTPUT;
        if (bAll) {
            *bAll = 1;
        }
    } else {
        return E_FAIL;
    }
    return S_OK;
}

// Whether an instruction reads a temporary that is set again before an instruction. Invented name.
int CPixelShader2::ReadsLaterTemporary(CCodeInstruction *instruction, unsigned int index)
{
    for (unsigned int i = 0; i < instruction->InputCount; i++) {
        CCodeValue *value = Values[instruction->Inputs[i]];
        if (TemporaryVariable == value->Variable && value->NextWriter < index
            && !Instructions[value->NextWriter]->IsNothing()) {
            return 1;
        }
    }
    return 0;
}

// Whether an instruction reads more registers of one kind than the version allows, and which
// source is the first too many. Invented name.
int CPixelShader2::ReadsTooMuch(CCodeInstruction *instruction, unsigned int *operand)
{
    unsigned int counts[8];
    unsigned int limits[8];
    if (!instruction) {
        return 1;
    }
    if (instruction->IsNothing()) {
        return 0;
    }
    unsigned int count = instruction->Code & CODE_COUNT;
    unsigned int operandCount = instruction->InputCount / count;
    if (operandCount > 1) {
        counts[InputVariable] = 0;
        counts[TemporaryVariable] = 0;
        counts[ConstantVariable] = 0;
        counts[SamplerVariable] = 0;
        limits[InputVariable] = 1;
        limits[TemporaryVariable] = 3;
        limits[ConstantVariable] = 1;
        limits[SamplerVariable] = 1;
        unsigned int constantCount = 0;
        for (unsigned int i = 0; i < operandCount; i++) {
            CCodeValue *value = Values[instruction->Inputs[i * count]];
            CCodeVariable *variable = Variables[value->Variable];
            unsigned int kind;
            if ((variable->Flags & VARIABLE_CONSTANT) && !(variable->Flags & VARIABLE_SAMPLER)) {
                kind = ConstantVariable;
            } else if (variable->Flags & VARIABLE_SAMPLER) {
                kind = SamplerVariable;
            } else {
                kind = value->Variable;
            }
            unsigned int j;
            for (j = 0; j < i; j++) {
                CCodeValue *other = Values[instruction->Inputs[j * count]];
                if (value->Variable == other->Variable && value->Address == other->Address
                    && value->Register == other->Register) {
                    break;
                }
            }
            if (j == i && kind < 8) {
                counts[kind]++;
                if (counts[kind] > limits[kind]) {
                    if (operand) {
                        *operand = i;
                    }
                    return 1;
                }
            }
            if (variable->Flags & VARIABLE_CONSTANT) {
                constantCount++;
                if (constantCount > 2) {
                    if (operand) {
                        *operand = i;
                    }
                    return 1;
                }
            }
        }
    }
    return 0;
}

// Whether a swizzle has the wanted components: -1 stands for any. Invented name.
int CPixelShader2::IsSwizzle(const int *components, const int *swizzle)
{
    for (unsigned int i = 0; i < 4; i++) {
        if (components[i] != -1 && components[i] != swizzle[i]) {
            return 0;
        }
    }
    return 1;
}

// Whether the version has a swizzle for some components: -1 stands for any. Invented name.
int CPixelShader2::FindSwizzle(const int *swizzle, const int *components)
{
    for (unsigned int i = 0; i < 8; i++) {
        int bFound = 1;
        for (unsigned int j = 0; j < 4; j++) {
            if (swizzle[j] != PixelSwizzles[i][j] && components[j] != -1) {
                bFound = 0;
            }
        }
        if (bFound) {
            return 1;
        }
    }
    return 0;
}

// Lets the current instruction set temporaries and moves them to its outputs. Invented name.
int CPixelShader2::MoveOutputs(CCodeInstruction **move, unsigned int count)
{
    int temporaries[4];
    int result = GetTemporaries(InstructionIndex, temporaries, Instruction->OutputCount, NULL, 0);
    if (FAILED(result)) {
        return result;
    }
    *move = new CCodeInstruction;
    if (!*move) {
        return E_OUTOFMEMORY;
    }
    result = (*move)->Initialize((count & CODE_COUNT) | CODE_MOVE, count, count, 0);
    if (FAILED(result)) {
        delete *move;
        return result;
    }
    result = (*move)->CopyUse(Instruction);
    if (FAILED(result)) {
        delete *move;
        return result;
    }
    for (unsigned int i = 0; i < count; i++) {
        (*move)->Inputs[i] = temporaries[i];
        (*move)->Outputs[i] = Instruction->Outputs[i];
        Instruction->Outputs[i] = temporaries[i];
    }
    return S_OK;
}

// Finds which component of a register each component of the result reads. Invented name.
int CPixelShader2::GetSwizzle(int *values, unsigned int count, unsigned int mask,
    unsigned int *swizzle)
{
    int places[4];
    int components[4];
    unsigned int i;
    unsigned int placeCount = 0;
    const int *found;
    if (Variables[Values[values[0]]->Variable]->Flags & VARIABLE_SAMPLER) {
        *swizzle = 0xe40000;
        return S_OK;
    }
    if (mask & 0x10000) {
        places[placeCount++] = 0;
    }
    if (mask & 0x20000) {
        places[placeCount++] = 1;
    }
    if (mask & 0x40000) {
        places[placeCount++] = 2;
    }
    if (mask & 0x80000) {
        places[placeCount++] = 3;
    }
    if (count > placeCount) {
        count = placeCount;
    }
    if (Traits.bListedSwizzles) {
        for (i = 0; i < 4; i++) {
            components[i] = -1;
        }
    } else {
        for (i = 0; i < count; i++) {
            if (Values[values[0]]->Component != Values[values[i]]->Component) {
                break;
            }
        }
        if (i < count) {
            for (i = 0; i < 4; i++) {
                components[i] = i;
            }
        } else {
            for (i = 0; i < 4; i++) {
                components[i] = Values[values[0]]->Component;
            }
        }
    }
    for (i = 0; i < count; i++) {
        components[places[i]] = Values[values[i]]->Component;
    }
    if (Traits.bListedSwizzles) {
        found = NULL;
        for (i = 0; i < 8; i++) {
            if (IsSwizzle(components, PixelSwizzles[i])) {
                found = PixelSwizzles[i];
                break;
            }
        }
        if (!found) {
            CodeError(this, Instruction->Node, 4818, "internal error: invalid swizzle found");
            return E_FAIL;
        }
    } else {
        found = components;
    }
    unsigned int token = 0;
    for (i = 0; i < 4; i++) {
        token |= found[i] << (i * 2 + 16);
    }
    *swizzle = token;
    return S_OK;
}

// Whether an instruction reads components in an order that the version does not have.
// Invented name.
int CPixelShader2::NeedsSwizzle(CCodeInstruction *instruction)
{
    int components[4];
    unsigned int count = instruction->Code & CODE_COUNT;
    if (!count) {
        return 1;
    }
    unsigned int operandCount = instruction->InputCount / count;
    for (unsigned int i = 0; i < operandCount; i++) {
        unsigned int j;
        for (j = 0; j < 4; j++) {
            components[j] = -1;
        }
        for (j = 0; j < count; j++) {
            components[j] = Values[instruction->Inputs[i * count + j]]->Component;
        }
        if (Traits.bListedSwizzles) {
            for (j = 0; j < 8; j++) {
                if (IsSwizzle(components, PixelSwizzles[j])) {
                    break;
                }
            }
            if (j == 8) {
                return 1;
            }
        }
    }
    return 0;
}

// Rewrites the program with the instructions that ps_2_0 has. Invented name.
int CPixelShader2::RewriteInstructions()
{
    unsigned int i;
    int result;
    ZeroValue = -1;
    OneValue = -1;
    for (i = 0; i < InstructionCount; i++) {
        InstructionIndex = i;
        Instruction = Instructions[i];
        if (!(CompileFlags & COMPILE_NO_OPTIMIZATION)) {
            switch (Instruction->Code & CODE_OPERATION) {
            case CODE_UNARY_11:
                result = unk_6e7b15();
                break;
            case CODE_UNARY_16:
                result = JoinRoot();
                break;
            case CODE_BINARY_20:
            case CODE_BINARY_21:
                result = JoinRange();
                break;
            case CODE_BINARY_24:
                result = JoinBlend();
                break;
            case CODE_BINARY_25:
                result = JoinProductSum();
                break;
            case CODE_DOT:
                result = unk_6d86c9();
                break;
            case CODE_TERNARY_50:
                result = JoinRange();
                if (result == S_FALSE) {
                    result = JoinAbsoluteChoice();
                }
                break;
            default:
                result = S_FALSE;
                break;
            }
            if (FAILED(result)) {
                goto done;
            }
        }
        InstructionIndex = i;
        Instruction = Instructions[i];
        if (((Instruction->Code & CODE_OPERATION) == CODE_BINARY_23
                || (Instruction->Code & CODE_OPERATION) == CODE_BINARY_22)
            && ZeroValue == -1) {
            int variable = AddVariable("c",
                VARIABLE_CONSTANT | VARIABLE_LITERAL | VARIABLE_SET | VARIABLE_READ, 1, 4);
            ZeroValue = AddValue(variable, 0, 0, 0.0);
            OneValue = AddValue(variable, 0, 1, 1.0);
        }
    }
    BeginTokens();
    if (!(CompileFlags & COMPILE_NO_OPTIMIZATION)) {
        for (i = 0; i < InstructionCount; i++) {
            InstructionIndex = i;
            Instruction = Instructions[i];
            switch (Instruction->Code & CODE_OPERATION) {
            case CODE_BINARY_24:
                result = JoinExpandedSum();
                break;
            case CODE_TERNARY_50:
                result = JoinComparison();
                break;
            default:
                result = S_FALSE;
                break;
            }
            if (FAILED(result)) {
                goto done;
            }
        }
        for (i = 0; i < InstructionCount; i++) {
            InstructionIndex = i;
            Instruction = Instructions[i];
            switch (Instruction->Code & CODE_OPERATION) {
            case CODE_UNARY_12:
            case CODE_UNARY_14:
            case CODE_UNARY_15:
            case 0xf3000000:
            case 0xf4000000:
                result = JoinMove();
                break;
            case CODE_DOT:
                if ((Instruction->Code & CODE_COUNT) > 2) {
                    result = JoinMove();
                }
                break;
            case 0xf5000000:
                JoinProducts();
                result = JoinExpandedBlend();
                break;
            default:
                result = S_FALSE;
                break;
            }
            if (FAILED(result)) {
                goto done;
            }
        }
    }
    BeginTokens();
    i = 0;
    result = S_OK;
    for (; i < ValueCount; i++) {
        CCodeValue *value = Values[i];
        if (value->FirstUse == -1 && (Variables[value->Variable]->Flags & VARIABLE_LITERAL)
            && OneValue != i && ZeroValue != i) {
            value->Variable = NothingVariable;
        }
    }
done:
    return result;
}

// Finds out which input or output of the hardware a semantic names. Invented name.
int CPixelShader2::ParseSemantic(CCodeValue *value, int bDeclared)
{
    char name[32];
    unsigned int number;
    int bInvalid = 0;
    int bDeprecated = 0;
    unsigned int usage = 0;
    strncpy(name, ((CNodeToken *)value->Semantic)->Token.Name, 31);
    name[31] = 0;
    char *end = name;
    while (*end && isalpha(*end)) {
        end++;
    }
    if (*end) {
        number = atoi(end);
    } else {
        number = 0;
    }
    if (*end) {
        *end++ = 0;
    }
    while (*end && isdigit(*end)) {
        end++;
    }
    if (*end) {
        number = 0xffffffff;
    } else {
        number += value->SemanticOffset >> 2;
    }
    CCodeVariable *variable = Variables[value->Variable];
    if (value->Place != -1) {
        number = (value->Place >> 8) & 0xff;
        usage = value->Place & 0xff;
        if (usage == 4 && !bReferenceReported && !bDeclared) {
            bInvalid = 1;
            bReferenceReported = 1;
            CodeError(this, value->Semantic, 4502, "invalid reference to input semantic '%s%d'",
                name, number);
        }
    } else if ((variable->Flags & VARIABLE_SET) && !(variable->Flags & VARIABLE_CONSTANT)) {
        if (_stricmp(name, "color") == 0) {
            usage = 1;
            bInvalid = number >= (bDeclared ? 2 : unk_6c);
        } else if (_stricmp(name, "texcoord") == 0) {
            usage = 3;
            bInvalid = number >= 8;
        } else if (_stricmp(name, "position") == 0) {
            usage = 4;
            bInvalid = number >= 1;
        } else if (_stricmp(name, "fog") == 0) {
            usage = 4;
            bInvalid = number >= 1;
        } else if (_stricmp(name, "psize") == 0) {
            usage = 4;
            bInvalid = number >= 1;
        } else if (_stricmp(name, "diffuse") == 0) {
            usage = 1;
            bInvalid = number >= 1;
            bDeprecated = 1;
            if (!bInvalid) {
                number = 0;
            }
        } else if (_stricmp(name, "specular") == 0) {
            usage = 1;
            bInvalid = number >= 1;
            bDeprecated = 1;
            if (!bInvalid) {
                number = 1;
            }
        } else {
            usage = 0;
            bInvalid = 1;
        }
        if (!bDeclared || !value->Component) {
            if (bInvalid) {
                CodeError(this, value->Semantic, 4502, "invalid input semantic '%s%d'",
                    name, number);
            } else if (bDeprecated) {
                CodeWarning(this, value->Semantic, 4705,
                    "input semantic '%s' has been deprecated; use '%s%d' instead", name,
                    PixelUsages[usage], number);
            }
        }
    } else if (variable->Flags & VARIABLE_OUTPUT) {
        if (_stricmp(name, "color") == 0) {
            usage = 1;
            bInvalid = number >= (unsigned int)unk_84;
        } else if (_stricmp(name, "depth") == 0) {
            usage = 2;
            bInvalid = number >= 1;
        } else {
            usage = 0;
            bInvalid = 1;
        }
        if (bInvalid && (!bDeclared || !value->Component)) {
            CodeError(this, value->Semantic, 4502, "invalid output semantic '%s%d'",
                name, number);
        }
    }
    if (!usage) {
        bInvalid = 1;
    }
    if (number > 0xffff) {
        bInvalid = 1;
    }
    value->Place = 0xffff0000 | (number << 8) | (usage & 0xff);
    return bInvalid ? E_FAIL : S_OK;
}
