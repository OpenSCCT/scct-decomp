// pixel_shader_1.cpp -- the shader compiler's back end for ps_1_1 to ps_1_4
//
// Every name of a class, a member or a method is invented: the library keeps none.
#include <ctype.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

#include "buffer.h"
#include "pixel_shader_1.h"

// The swizzles that ps_1_4 has: one component four times, or all in order. The older versions
// have blue, alpha and all in order.
extern const int SourceSwizzles[5][4];                                              // 0x111de4e8
// The swizzles that need no instruction of their own.
extern const int FreeSwizzles[5][4];                                                // 0x111de538
extern const char *const TextureFunctions[4];                                       // 0x111de588
extern const char *const TextureFunctionEnds[2];                                    // 0x111de598

extern const char *const PixelUsages1[6];                                           // 0x111de4a0

// Nothing is known of the program yet. Invented name.
CPixelShader1::CPixelShader1()
{
    SpecularVariable = -1;
    FirstPhase = NULL;
    SecondPhase = NULL;
    bReferenceReported = 0;
}

// Forgets the last program. Invented name.
int CPixelShader1::unk_c_method(int *unk4, int unk8)
{
    memset(TexcoordSizes, 0, sizeof(TexcoordSizes));
    memset(ColorSizes, 0, sizeof(ColorSizes));
    FirstCount = 0;
    SecondCount = 0;
    delete[] FirstPhase;
    delete[] SecondPhase;
    FirstPhase = NULL;
    SecondPhase = NULL;
    return CShaderTarget::unk_c_method(unk4, unk8);
}

// Says how many registers the version has. Invented name.
int CPixelShader1::SetLimits()
{
    unk_6c = 2;
    unk_70 = 24;
    unk_74 = 0;
    unk_78 = 8;
    unk_84 = 1;
    Traits.bit_0 = 0;
    Traits.bListedSwizzles = 1;
    Traits.bit_3 = 1;
    Traits.bit_5 = 0;
    Traits.bit_7 = 1;
    Traits.bit_9 = 1;
    Traits.bit_10 = 1;
    Traits.bit_12 = 1;
    Traits.bit_15 = 1;
    Traits.bKeepMoves = 1;
    Traits.bit_20 = 1;
    Traits.bPixelShader1 = 1;
    Traits.bit_24 = 1;
    Traits.bit_25 = 1;
    Traits.bit_26 = 1;
    if ((Version & 0xffff) == 0x104) {
        unk_7c = 6;
        unk_80 = 8;
        unk_88 = 6;
        unk_8c = 0;
        Traits.bit_2 = 0;
        Traits.bit_4 = 1;
        Traits.bit_5 = 0;
        Traits.bit_7 = 1;
        Traits.bit_11 = 1;
        Traits.bit_13 = 1;
        Traits.bit_14 = 1;
        Traits.bit_16 = 0;
        Traits.bit_17 = 0;
        Traits.bit_18 = 0;
        Traits.bWholeColors = 0;
    } else {
        unk_7c = 4;
        unk_80 = 6;
        unk_88 = 4;
        unk_8c = 2;
        Traits.bit_16 = (Version & 0xffff) == 0x101;
        Traits.bit_2 = 1;
        Traits.bit_4 = 1;
        Traits.bit_11 = 0;
        Traits.bit_13 = 0;
        Traits.bit_14 = 0;
        Traits.bit_17 = 1;
        Traits.bit_18 = 1;
        Traits.bWholeColors = 1;
        Traits.bit_27 = 1;
    }
    return S_OK;
}

// Warns when a texture coordinate is used as a number, because it is clamped then. Invented name.
int CPixelShader1::WarnOfClampedInputs()
{
    for (unsigned int i = unk_88; i < SecondCount; i++) {
        CCodeInstruction *instruction = SecondPhase[i];
        if (!instruction || !instruction->Code) {
            continue;
        }
        if (Values[instruction->Outputs[0]]->Variable == OutputVariable
            && (instruction->Code & CODE_OPERATION) == CODE_MOVE) {
            continue;
        }
        for (unsigned int j = 0; j < instruction->InputCount; j++) {
            CCodeValue *value = Values[instruction->Inputs[j]];
            unsigned int modifiers = value->Modifiers;
            while (value->Source != -1) {
                value = Values[value->Source];
            }
            if ((value->Place & 0xff) == 3 && !((value->Modifiers | modifiers) & 0x200)) {
                CodeWarning(this, instruction->Node, 4707,
                    "texcoord inputs used directly (that is, other than sampling from "
                    "textures) in shader body in ps_1_%i are always clamped from 0 to 1",
                    Version & 0xff);
                return S_OK;
            }
        }
    }
    return S_OK;
}

// Whether a swizzle has the wanted components: -1 stands for any. Invented name.
int CPixelShader1::IsSwizzle(const int *components, const int *swizzle)
{
    for (unsigned int i = 0; i < 4; i++) {
        if (components[i] != -1 && components[i] != swizzle[i]) {
            return 0;
        }
    }
    return 1;
}

// Whether one of the first swizzles has the wanted components: -1 stands for any. Invented name.
int CPixelShader1::FindSwizzle(const int *swizzle, const int *components, unsigned int count)
{
    for (unsigned int i = 0; i < count; i++) {
        int bFound = 1;
        for (unsigned int j = 0; j < 4; j++) {
            if (swizzle[j] != FreeSwizzles[i][j] && components[j] != -1) {
                bFound = 0;
            }
        }
        if (bFound) {
            return 1;
        }
    }
    return 0;
}

// Whether an instruction sets some but not all of red, green and blue. Invented name.
int CPixelShader1::SetsPartOfColor(CCodeInstruction *instruction)
{
    unsigned int i;
    int bResult = 0;
    int components[4];
    memset(components, 0, sizeof(components));
    for (i = 0; i < instruction->OutputCount; i++) {
        unsigned int component = Values[instruction->Outputs[i]]->Component;
        if (component > 3) {
            return 0;
        }
        components[component] = 1;
    }
    int bMissing = 0;
    int bNone = 1;
    for (i = 0; i < 3; i++) {
        if (components[i]) {
            bNone = 0;
        } else {
            bMissing = 1;
        }
    }
    if (bMissing && !bNone) {
        bResult = 1;
    }
    return bResult;
}

// Refuses the ways to read a texture that need a later version. Invented name.
int CPixelShader1::CheckTextures()
{
    unsigned int i;
    unsigned int function;
    unsigned int end;
    for (i = 0; i < InstructionCount; i++) {
        InstructionIndex = i;
        Instruction = Instructions[i];
        if (!Instruction || !Instruction->Code) {
            continue;
        }
        switch (Instruction->Code & CODE_OPERATION) {
        case CODE_TEXTURE_47:
            function = 1;
            end = 0;
            break;
        case CODE_TEXTURE_46:
            function = 1;
            end = 1;
            break;
        case CODE_TEXTURE_43:
            function = 0;
            end = 0;
            break;
        case CODE_TEXTURE_42:
            function = 0;
            end = 1;
            break;
        case CODE_TEXTURE_4A:
            function = 2;
            end = 1;
            break;
        case CODE_TEXTURE_4F:
            function = 3;
            end = 0;
            break;
        case CODE_TEXTURE_4E:
            function = 3;
            end = 1;
            break;
        case CODE_TEXTURE_4B:
            function = 2;
            end = 0;
            break;
        default:
            continue;
        }
        CodeError(this, Instruction->Node, 4532, "%s%s is not supported on ps_1_%i",
            TextureFunctions[function], TextureFunctionEnds[end], Version & 0xff);
        return E_FAIL;
    }
    for (i = 0; i < InstructionCount; i++) {
        InstructionIndex = i;
        Instruction = Instructions[i];
        if (!Instruction || !Instruction->Code) {
            continue;
        }
        for (unsigned int j = 0; j < Instruction->InputCount; j++) {
            CCodeValue *value = Values[Instruction->Inputs[j]];
            if (value->Variable == InputVariable && (value->Place & 0xff) == 5) {
                CodeError(this, Instruction->Node, 4512,
                    "cannot access w component from texcoord in general expression");
                return E_FAIL;
            }
        }
    }
    return S_OK;
}

// Gives the sources that read a value the register of another. Returns the last instruction with
// one. Invented name.
unsigned int CPixelShader1::ReplaceRegister(CCodeInstruction **instructions, unsigned int first,
    unsigned int end, unsigned int value, CCodeValue *source, int *bFound)
{
    unsigned int last = 0;
    *bFound = 0;
    for (unsigned int i = first; i < end; i++) {
        CCodeInstruction *instruction = instructions[i];
        if (!instruction) {
            continue;
        }
        for (unsigned int j = 0; j < instruction->InputCount; j++) {
            unsigned int index = instruction->Inputs[j];
            CCodeValue *input = Values[index];
            if (index == value || input->Source == value) {
                input->Register = source->Register;
                input->Component = source->Component;
                last = i;
                *bFound = 1;
            }
        }
    }
    return last;
}

// Gives every value the register of the one it comes from. Invented name.
int CPixelShader1::FollowSources()
{
    for (unsigned int i = 0; i < ValueCount; i++) {
        CCodeValue *value = Values[i];
        unsigned int source = value->Source;
        if (source != -1) {
            value->Register = Values[source]->Register;
            value->Component = Values[source]->Component;
        }
    }
    return S_OK;
}

// Handles the temporaries that hold texture coordinates in the second half. Invented name.
int CPixelShader1::unk_6d1fe8()
{
    for (unsigned int i = 0; i < unk_88; i++) {
        CCodeInstruction *instruction = SecondPhase[i];
        unsigned int count = instruction->Code & CODE_COUNT;
        if ((instruction->Code & CODE_OPERATION) == CODE_TEXTURE_44
            || (instruction->Code & CODE_OPERATION) == CODE_TEXTURE_40) {
            CCodeValue *value = Values[instruction->Inputs[count]];
            if (value->Variable == TemporaryVariable) {
                int result = unk_6d1c08(FirstPhase, FirstCount, value->Register);
                if (FAILED(result)) {
                    return result;
                }
            }
        }
    }
    return S_OK;
}

// Checks the outputs and notes how much of the inputs is used. Invented name.
int CPixelShader1::CheckRegisters()
{
    unsigned int i;
    int bError = 0;
    int bAddressError = 0;
    int bDepthError = 0;
    CNode *color = NULL;
    int components[4];
    memset(components, 0, sizeof(components));
    memset(ColorSizes, 0, sizeof(ColorSizes));
    memset(TexcoordSizes, 0, sizeof(TexcoordSizes));
    for (i = 0; i < ValueCount; i++) {
        CCodeValue *value = Values[i];
        CCodeVariable *variable = Variables[value->Variable];
        if (value->Address != -1 && !bAddressError) {
            CodeError(this, value->Node, 4511, "relative addressing not supported in ps_1_x");
            bAddressError = 1;
            bError = 1;
        }
        if (variable->Flags & VARIABLE_OUTPUT) {
            unsigned int index = (value->Place >> 8) & 0xff;
            if (index > 3) {
                break;
            }
            switch (value->Place & 0xff) {
            case 2:
                if (index == 0 && value->Component != 0 && !bDepthError) {
                    CodeError(this, value->Node, 4528, "DEPTH must be a scalar");
                    bDepthError = 1;
                    bError = 1;
                }
                break;
            case 1:
                if (index == 0) {
                    components[value->Component] = 1;
                    color = value->Node;
                }
                break;
            }
        } else if ((variable->Flags & VARIABLE_SET) && !(variable->Flags & VARIABLE_CONSTANT)) {
            unsigned int index = (value->Place >> 8) & 0xff;
            switch (value->Place & 0xff) {
            case 3:
                if (index < 8 && TexcoordSizes[index] < value->Component + 1) {
                    TexcoordSizes[index] = value->Component + 1;
                }
                break;
            case 1:
                if (index < 2 && ColorSizes[index] < value->Component + 1) {
                    ColorSizes[index] = value->Component + 1;
                }
                break;
            }
        }
    }
    unsigned int count = 0;
    for (i = 0; i < 4; i++) {
        count += components[i] != 0;
    }
    if (count != 4) {
        CodeError(this, color, 4530,
            "pixel shader must minimally write all four components of COLOR0");
        bError = 1;
    }
    for (i = 0; i < 8; i++) {
        if (TexcoordSizes[i] > 3) {
            if ((Version & 0xffff) != 0x104) {
                CodeError(this, NULL, 4512,
                    "cannot access texture coordinate w-component in ps_1_%d", Version & 0xff);
            } else {
                CodeError(this, NULL, 4512,
                    "accessing texture coordinate w-component not yet implemented in ps_1_4");
            }
            bError = 1;
            break;
        }
    }
    return bError ? E_FAIL : S_OK;
}

// Writes a dot product of four components as one of three and a sum. Invented name.
int CPixelShader1::WriteDotFour()
{
    int firsts[4];
    int seconds[4];
    unsigned int i;
    unsigned int outputCount = Instruction->OutputCount;
    int *outputs = Instruction->Outputs;
    int result;
    for (i = 0; i < 4; i++) {
        firsts[i] = Instruction->Inputs[3];
        seconds[i] = Instruction->Inputs[7];
    }
    if (Values[outputs[0]]->Variable == OutputVariable) {
        if (Values[outputs[0]]->Place != 1) {
            CodeError(this, Instruction->Node, 4813, "internal error: unexpected output register");
            return E_FAIL;
        }
        for (i = 0; i < outputCount; i++) {
            Values[outputs[0]]->Register = 0;
            Values[outputs[0]]->Variable = TemporaryVariable;
        }
    }
    result = Write(8, outputs, outputCount, Instruction->Inputs, Instruction->Inputs + 4, NULL, 2,
        0, 0, 0);
    if (FAILED(result)) {
        return result;
    }
    return Write(4, outputs, outputCount, firsts, seconds, outputs, outputCount, 0, 0, 0);
}

// Writes a texture instruction whose own stage is its result. Invented name.
int CPixelShader1::WriteStage(unsigned int operation)
{
    unsigned int reg;
    unsigned int swizzle;
    unsigned int count = Instruction->Code & CODE_COUNT;
    int *first = Instruction->Inputs;
    int *second = count != Instruction->InputCount ? first + count : NULL;
    int *third = Instruction->InputCount > count * 2 ? first + count * 2 : NULL;
    int result = BeginInstruction(operation);
    if (FAILED(result)) {
        return result;
    }
    operation = (Values[first[0]]->Place >> 8) & 0xff;
    reg = RegisterToken(REGISTER_TEXTURE, operation);
    result = WriteOutput(reg, 0xf0000);
    if (FAILED(result)) {
        return result;
    }
    if (second) {
        result = GetInput(Values[second[0]], &reg, &operation);
        if (FAILED(result)) {
            return result;
        }
        result = GetSwizzle(second, count, 0xf0000, &swizzle);
        if (FAILED(result)) {
            return result;
        }
        result = WriteInput(reg, swizzle, operation);
        if (FAILED(result)) {
            return result;
        }
    }
    if (third) {
        result = GetInput(Values[third[0]], &reg, &operation);
        if (FAILED(result)) {
            return result;
        }
        result = GetSwizzle(third, count, 0xf0000, &swizzle);
        if (FAILED(result)) {
            return result;
        }
        result = WriteInput(reg, swizzle, operation);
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

// Writes the instruction that reads a texture. Invented name.
int CPixelShader1::WriteLoad()
{
    unsigned int reg;
    unsigned int address;
    unsigned int swizzle;
    int result;
    unsigned int count = Instruction->Code & CODE_COUNT;
    if ((Version & 0xffff) == 0x104) {
        result = BeginInstruction(0x42);
        if (FAILED(result)) {
            return result;
        }
        result = GetOutput(Values[Instruction->Outputs[0]], &reg, NULL);
        if (FAILED(result)) {
            return result;
        }
        result = WriteOutput(reg, 0xf0000);
        if (FAILED(result)) {
            return result;
        }
        int *inputs = Instruction->Inputs + count;
        result = GetInput(Values[inputs[0]], &reg, &address);
        if (FAILED(result)) {
            return result;
        }
        result = GetSwizzle(inputs, count, 0xf0000, &swizzle);
        if (FAILED(result)) {
            return result;
        }
        result = WriteInput(reg, swizzle, address);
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
    } else {
        result = BeginInstruction(0x42);
        if (FAILED(result)) {
            return result;
        }
        result = GetOutput(Values[Instruction->Outputs[0]], &reg, NULL);
        if (FAILED(result)) {
            return result;
        }
        result = WriteOutput(reg, 0xf0000);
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
    }
    return S_OK;
}

// Writes the instruction that takes texture coordinates as numbers. Invented name.
int CPixelShader1::WriteCoordinates()
{
    unsigned int reg;
    int bAll;
    unsigned int mask;
    unsigned int address;
    unsigned int swizzle;
    int result;
    unsigned int count = Instruction->Code & CODE_COUNT;
    CCodeValue *output = Values[Instruction->Outputs[0]];
    if ((Version & 0xffff) == 0x104) {
        result = BeginInstruction(0x40);
        if (FAILED(result)) {
            return result;
        }
        result = GetOutput(output, &reg, &bAll);
        if (FAILED(result)) {
            return result;
        }
        result = GetWriteMask(Instruction->Outputs, count, &mask, bAll);
        if (FAILED(result)) {
            return result;
        }
        result = WriteOutput(reg, 0x70000);
        if (FAILED(result)) {
            return result;
        }
        int *inputs = Instruction->Inputs;
        result = GetInput(Values[inputs[0]], &reg, &address);
        if (FAILED(result)) {
            return result;
        }
        result = GetSwizzle(inputs, count, mask, &swizzle);
        if (FAILED(result)) {
            return result;
        }
        result = WriteInput(reg, 0xe40000, address);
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
    } else {
        result = BeginInstruction(0x40);
        if (FAILED(result)) {
            return result;
        }
        result = GetOutput(output, &reg, &bAll);
        if (FAILED(result)) {
            return result;
        }
        result = GetWriteMask(Instruction->Outputs, count, &mask, bAll);
        if (FAILED(result)) {
            return result;
        }
        result = WriteOutput(reg, 0xf0000);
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
    }
    return S_OK;
}

// Marks an instruction that runs beside the one before it. Invented name.
unsigned int CPixelShader1::GetOperation(unsigned int operation)
{
    if (Instruction->bPlaced == 1) {
        return operation | 0x40000000;
    }
    return operation;
}

// These versions note no length. Invented name.
int CPixelShader1::FinishTokens()
{
    return S_OK;
}

// Writes the token with the version. Invented name.
int CPixelShader1::WriteVersion()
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

// Finds the input register that a value comes in. Invented name.
int CPixelShader1::DeclareInput(CCodeValue *value, unsigned int *reg)
{
    unsigned int kind = value->Place & 0xff;
    unsigned int index = (value->Place >> 8) & 0xff;
    if (kind == 1) {
        if (index >= unk_6c) {
            return E_FAIL;
        }
        *reg = index;
    } else if (kind == 3) {
        if (index >= unk_7c) {
            return E_FAIL;
        }
        *reg = index + 2;
    } else if (kind == 5) {
        *reg = 12;
    } else {
        return E_FAIL;
    }
    return S_OK;
}

// Finds the register of an input. Invented name.
int CPixelShader1::GetInputRegister(CCodeValue *value, unsigned int *reg, unsigned int *type)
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
        if (index >= unk_7c) {
            return E_FAIL;
        }
        *type = REGISTER_TEXTURE;
    } else {
        return E_FAIL;
    }
    return S_OK;
}

// Finds the register of an output. Invented name.
int CPixelShader1::GetOutputRegister(CCodeValue *value, unsigned int *reg, unsigned int *type,
    int *bAll)
{
    unsigned int kind = value->Place & 0xff;
    unsigned int index = (value->Place >> 8) & 0xff;
    *reg = index;
    if (kind == 1) {
        if (index >= 1) {
            return E_FAIL;
        }
        *type = REGISTER_TEMPORARY;
        if (bAll) {
            *bAll = 0;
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
int CPixelShader1::ReadsLaterTemporary(CCodeInstruction *instruction, unsigned int index)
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

// Finds which component of a register each component of the result reads. Invented name.
int CPixelShader1::GetSwizzle(int *values, unsigned int count, unsigned int mask,
    unsigned int *swizzle)
{
    int places[4];
    int components[4];
    unsigned int i;
    unsigned int placeCount = 0;
    const int *found;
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
    for (i = 0; i < 4; i++) {
        components[i] = -1;
    }
    for (i = 0; i < count; i++) {
        components[places[i]] = Values[values[i]]->Component;
    }
    if ((Version & 0xffff) == 0x104) {
        found = NULL;
        for (i = 0; i < 5; i++) {
            if (IsSwizzle(components, SourceSwizzles[i])) {
                found = SourceSwizzles[i];
                break;
            }
        }
        if (!found) {
            CodeError(this, Instruction->Node, 4533, "cannot map swizzle to ps_1_4");
            return E_FAIL;
        }
    } else {
        if (IsSwizzle(components, SourceSwizzles[3])) {
            found = SourceSwizzles[3];
        } else if (IsSwizzle(components, SourceSwizzles[4])) {
            found = SourceSwizzles[4];
        } else if (IsSwizzle(components, SourceSwizzles[2]) && (mask & 0xf0000) == 0x80000) {
            found = SourceSwizzles[2];
        } else {
            found = SourceSwizzles[4];
        }
    }
    unsigned int token = 0;
    for (i = 0; i < 4; i++) {
        token |= found[i] << (i * 2 + 16);
    }
    *swizzle = token;
    return S_OK;
}

// Frees both halves of the program. Invented name.
CPixelShader1::~CPixelShader1()
{
    unsigned int i;
    if (FirstPhase) {
        for (i = 0; i < 512; i++) {
            delete FirstPhase[i];
        }
    }
    if (SecondPhase) {
        for (i = 0; i < 512; i++) {
            delete SecondPhase[i];
        }
    }
    delete[] FirstPhase;
    delete[] SecondPhase;
}

// Writes the instructions of both halves. Invented name.
int CPixelShader1::WriteInstructions()
{
    if (FirstPhase) {
        if ((Version & 0xffff) != 0x104) {
            return E_FAIL;
        }
        WritePhase(FirstPhase, FirstCount);
        int result = BeginInstruction(0xfffd);
        if (FAILED(result)) {
            return result;
        }
        result = EndInstruction();
        if (FAILED(result)) {
            return result;
        }
    }
    return WritePhase(SecondPhase, SecondCount);
}
