// target_writers.cpp -- how the shader compiler's back ends write instructions with their own rules
//
// Every name of a class, a member or a method is invented: the library keeps none.
#include "shader_target.h"

// Writes a blend of two numbers by a third. Invented name.
int CShaderTarget::WriteBlend()
{
    unsigned int reg;
    unsigned int mask;
    int bAll;
    unsigned int address;
    unsigned int swizzle;
    int *inputs;
    unsigned int i;
    int result;
    unsigned int count = Instruction->Code & CODE_COUNT;
    if (FAILED(result = BeginInstruction(GetOperation(0x12)))) {
        goto failed;
    }
    if (FAILED(result = GetOutput(Values[Instruction->Outputs[0]], &reg, &bAll))) {
        goto failed;
    }
    if (FAILED(result = GetWriteMask(Instruction->Outputs, count, &mask, bAll))) {
        goto failed;
    }
    if (FAILED(result = WriteOutput(reg, mask))) {
        goto failed;
    }
    for (i = 0; i < 3; i++) {
        inputs = Instruction->Inputs + i * count;
        if (FAILED(result = GetInput(Values[inputs[0]], &reg, &address))) {
            goto failed;
        }
        if (FAILED(result = GetSwizzle(inputs, count, mask, &swizzle))) {
            goto failed;
        }
        if (FAILED(result = WriteInput(reg, swizzle, address))) {
            goto failed;
        }
    }
    if (FAILED(result = FinishTokens())) {
        goto failed;
    }
    if (FAILED(result = EndInstruction())) {
        goto failed;
    }
    return S_OK;
failed:
    return result;
}

// Writes a product with a sum or with a difference. Invented name.
int CShaderTarget::WriteSum()
{
    unsigned int reg;
    unsigned int mask;
    int bAll;
    unsigned int address;
    unsigned int swizzle;
    unsigned int modifier;
    int *inputs;
    unsigned int i;
    unsigned int count = Instruction->Code & CODE_COUNT;
    int result;
    if (FAILED(result = BeginInstruction(GetOperation(4)))) {
        goto failed;
    }
    if (FAILED(result = GetOutput(Values[Instruction->Outputs[0]], &reg, &bAll))) {
        goto failed;
    }
    if (FAILED(result = GetWriteMask(Instruction->Outputs, count, &mask, bAll))) {
        goto failed;
    }
    if (FAILED(result = WriteOutput(reg, mask))) {
        goto failed;
    }
    for (i = 0; i < 3; i++) {
        inputs = Instruction->Inputs + i * count;
        if (i == 1 && (Instruction->Code & CODE_OPERATION) == 0xf6000000) {
            modifier = 0x1000000;
        } else {
            modifier = 0;
        }
        if (FAILED(result = GetInput(Values[inputs[0]], &reg, &address))) {
            goto failed;
        }
        if (FAILED(result = GetSwizzle(inputs, count, mask, &swizzle))) {
            goto failed;
        }
        if (FAILED(result = WriteInput(reg ^ modifier, swizzle, address))) {
            goto failed;
        }
    }
    if (FAILED(result = FinishTokens())) {
        goto failed;
    }
    if (FAILED(result = EndInstruction())) {
        goto failed;
    }
    return S_OK;
failed:
    return result;
}

// Writes the product of a vector and a matrix. Invented name.
int CShaderTarget::WriteMatrix()
{
    unsigned int reg;
    unsigned int mask;
    int bAll;
    unsigned int address;
    unsigned int swizzle;
    unsigned int operation;
    unsigned int count = Instruction->Code & CODE_COUNT;
    switch (Instruction->Code) {
    case 0xf9000004:
        operation = 0x14;
        break;
    case 0xf9000003:
        operation = 0x16;
        break;
    case 0xf8000004:
        operation = 0x15;
        break;
    case 0xf8000003:
        operation = 0x17;
        break;
    case 0xf7000003:
        operation = 0x18;
        break;
    }
    int result;
    if (FAILED(result = BeginInstruction(operation))) {
        goto failed;
    }
    if (FAILED(result = GetOutput(Values[Instruction->Outputs[0]], &reg, &bAll))) {
        goto failed;
    }
    if (FAILED(result = GetWriteMask(Instruction->Outputs, Instruction->OutputCount, &mask, bAll))) {
        goto failed;
    }
    if (FAILED(result = WriteOutput(reg, mask))) {
        goto failed;
    }
    mask = count == 3 ? 0x70000 : 0xf0000;
    if (FAILED(result = GetInput(Values[Instruction->Inputs[0]], &reg, &address))) {
        goto failed;
    }
    if (FAILED(result = GetSwizzle(Instruction->Inputs, count, mask, &swizzle))) {
        goto failed;
    }
    if (FAILED(result = WriteInput(reg, swizzle, address))) {
        goto failed;
    }
    if (FAILED(result = GetInput(Values[Instruction->Inputs[count]], &reg, &address))) {
        goto failed;
    }
    if (FAILED(result = GetSwizzle(Instruction->Inputs + count, count, mask, &swizzle))) {
        goto failed;
    }
    if (FAILED(result = WriteInput(reg, swizzle, address))) {
        goto failed;
    }
    if (FAILED(result = FinishTokens())) {
        goto failed;
    }
    if (FAILED(result = EndInstruction())) {
        goto failed;
    }
    return S_OK;
failed:
    return result;
}

// Writes a move unless it would change nothing. Invented name.
int CShaderTarget::WriteMove()
{
    unsigned int i;
    if (AddressVariable == Values[Instruction->Outputs[0]]->Variable) {
        return WriteTernary(0x2e);
    }
    if (!(CompileFlags & COMPILE_NO_OPTIMIZATION) && !(Flags & 0x80000)) {
        for (i = 0; i < Instruction->OutputCount; i++) {
            CCodeValue *input = Values[Instruction->Inputs[i]];
            CCodeValue *output = Values[Instruction->Outputs[i]];
            if (output->Variable != input->Variable || output->Address != input->Address
                || output->Register != input->Register || output->Component != input->Component
                || output->Modifiers != input->Modifiers) {
                break;
            }
        }
        if (i == Instruction->OutputCount) {
            return S_OK;
        }
    }
    for (i = 0; i < Instruction->OutputCount; i++) {
        if (!(Values[Instruction->Outputs[i]]->Flags & 0xe000000)) {
            Values[Instruction->Outputs[i]]->Flags |= Values[Instruction->Inputs[i]]->Flags & 0xe000000;
        }
    }
    return WriteTernary(1);
}
