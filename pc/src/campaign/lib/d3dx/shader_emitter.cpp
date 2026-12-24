// shader_emitter.cpp -- how the shader compiler's back ends write the instructions they share
//
// Every name of a class, a member or a method is invented: the library keeps none.
#include <stddef.h>
#include <string.h>

#include "buffer.h"
#include "shader_target.h"

// Writes the instruction that drops a pixel. Invented name.
int CShaderTarget::WriteClip()
{
    unsigned int type;
    unsigned int reg;
    int result;
    CCodeValue *value;
    for (unsigned int i = 0; i < Instruction->InputCount; i++) {
        if (Values[Instruction->Inputs[i]]->Component != i && (Flags & 0x200000)) {
            CodeError(this, Instruction->Node, 4500, "cannot clip from a swizzled vector");
            return E_FAIL;
        }
    }
    if (Flags & 0x200000) {
        if (Instruction->InputCount != 3) {
            CodeError(this, Instruction->Node, 4500,
                "clip must be performed from a float3 vector for ps_1_x models");
            return E_FAIL;
        }
    } else {
        if (Instruction->InputCount != 4) {
            CodeError(this, Instruction->Node, 4500,
                "clip must be performed from a float4 vector for ps_2_0 models");
            return E_FAIL;
        }
    }
    value = Values[Instruction->Inputs[0]];
    if (value->Variable == InputVariable) {
        if (FAILED(GetInputRegister(value, &reg, &type))) {
            CodeError(this, NULL, 4500, "internal error: unexpected input register type");
            return E_FAIL;
        }
    } else if (value->Variable == TemporaryVariable) {
        type = REGISTER_TEMPORARY;
        reg = value->Register;
    } else {
        CodeError(this, Instruction->Node, 4500,
            "clip cannot be performed from a constant or literal");
        return E_FAIL;
    }
    result = BeginInstruction(0x41);
    if (FAILED(result)) {
        return result;
    }
    unsigned int token = RegisterToken(type, reg);
    result = WriteOutput(token, 0xf0000);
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

// Writes a move of negative numbers. Invented name.
int CShaderTarget::WriteNegation()
{
    unsigned int reg;
    unsigned int mask;
    int bAll;
    unsigned int address;
    unsigned int swizzle;
    int result = BeginInstruction(1);
    if (FAILED(result)) {
        return result;
    }
    result = GetOutput(Values[Instruction->Outputs[0]], &reg, &bAll);
    if (FAILED(result)) {
        return result;
    }
    result = GetWriteMask(Instruction->Outputs, Instruction->OutputCount, &mask, bAll);
    if (FAILED(result)) {
        return result;
    }
    result = WriteOutput(reg, mask);
    if (FAILED(result)) {
        return result;
    }
    result = GetInput(Values[Instruction->Inputs[0]], &reg, &address);
    if (FAILED(result)) {
        return result;
    }
    result = GetSwizzle(Instruction->Inputs, Instruction->OutputCount, mask, &swizzle);
    if (FAILED(result)) {
        return result;
    }
    result = WriteInput(reg, swizzle | 0x1000000, address);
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

// Writes the instruction that makes a vector one unit long. Invented name.
int CShaderTarget::WriteNormalize()
{
    int temporaries[4];
    int result;
    int *outputs = Instruction->Outputs;
    unsigned int count = Instruction->Code & CODE_COUNT;
    if (TemporaryVariable != Values[outputs[0]]->Variable) {
        result = GetTemporaries(InstructionIndex, temporaries, count, NULL, 0);
        if (FAILED(result)) {
            return result;
        }
        outputs = temporaries;
    }
    result = Write(0x24, outputs, count, Instruction->Inputs, NULL, NULL, count, 0, 0, 0);
    if (FAILED(result)) {
        return result;
    }
    if (outputs == temporaries) {
        result = Write(1, Instruction->Outputs, count, temporaries, NULL, NULL, count, 0, 0, 0);
        if (FAILED(result)) {
            return result;
        }
    }
    return S_OK;
}

// Writes an instruction that computes one number at a time, once for every source component.
// Invented name.
int CShaderTarget::WriteScalar(unsigned int operation, int *outputs, int *inputs,
    unsigned int outputCount, unsigned int inputCount, unsigned int modifier, int unk1c)
{
    unsigned int i;
    unsigned int j;
    int *results;
    int temporaries[4];
    int result;
    if (outputCount > inputCount && inputCount == 1 && Instruction->Inputs[0] == inputs[0]) {
        return WriteTernary(operation);
    }
    if (inputCount != outputCount) {
        CodeError(this, NULL, 4819, "internal error: size mismatch in scalar instruction");
        return E_FAIL;
    }
    CCodeValue *output = Values[outputs[0]];
    CCodeValue *input = Values[inputs[0]];
    int bTemporaries = output->Variable == input->Variable && output->Register == input->Register;
    if (bTemporaries) {
        if (!(CompileFlags & COMPILE_NO_OPTIMIZATION)) {
            for (i = 0; i < outputCount; i++) {
                for (j = 0; j < i; j++) {
                    if (Values[inputs[i]]->Component == Values[outputs[i]]->Component) {
                        break;
                    }
                }
                if (j < i) {
                    break;
                }
            }
            bTemporaries = i < outputCount;
        }
    }
    if (bTemporaries) {
        result = GetTemporaries(InstructionIndex, temporaries, outputCount, NULL, 0);
        if (FAILED(result)) {
            return result;
        }
        results = outputs;
        outputs = temporaries;
    }
    for (i = 0; i < outputCount; i += j) {
        for (j = 1; i + j < outputCount; j++) {
            if (Values[inputs[i + j]]->Component != Values[inputs[i]]->Component) {
                break;
            }
        }
        result = Write(operation, outputs + i, j, inputs + i, NULL, NULL, j, modifier, modifier,
            modifier);
        if (FAILED(result)) {
            return result;
        }
    }
    if (bTemporaries) {
        result = Write(1, results, outputCount, outputs, NULL, NULL, outputCount, 0, 0, 0);
        if (FAILED(result)) {
            return result;
        }
    }
    return S_OK;
}
