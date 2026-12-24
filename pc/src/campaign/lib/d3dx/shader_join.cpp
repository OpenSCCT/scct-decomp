// shader_join.cpp -- how the back ends turn a chain of instructions into one that they can write
//
// Every name of a class, a member or a method is invented: the library keeps none.
#include <stddef.h>
#include <string.h>

#include "buffer.h"
#include "shader_target.h"

// Writes the sum of two products as a blend, where the first operand is one minus the factor.
// Invented name.
int CShaderTarget::TryBlend(int *inverse, int *second, int *factor, int *first,
    CCodeInstruction *product, CCodeInstruction *sum, unsigned int position)
{
    int result;
    unsigned int i;
    unsigned int j;
    unsigned int count = product->Code & CODE_COUNT;
    CCodeInstruction *sources[4];
    int operands[4];
    memset(sources, 0, sizeof(sources));
    if (!(Flags & 0x1000000)) {
        for (i = 0; i < count; i++) {
            result = FindComplementSource(inverse[i], &sources[i], &operands[i]);
            if (result != S_OK) {
                return result;
            }
        }
        for (i = 0; i < count; i++) {
            if (Values[operands[i]]->Source != factor[i]) {
                return S_FALSE;
            }
            if (Values[factor[i]]->Modifiers & 0xf0000) {
                return S_FALSE;
            }
            if (sources[i] != sources[0]) {
                return S_FALSE;
            }
        }
        for (i = 0; i < sources[0]->OutputCount; i++) {
            int bOther = 1;
            for (j = 0; j < count; j++) {
                if (sources[0]->Outputs[i] == inverse[j]) {
                    bOther = 0;
                }
            }
            if (bOther) {
                return S_FALSE;
            }
        }
    } else {
        for (i = 0; i < count; i++) {
            if (Values[inverse[i]]->Source != factor[i]) {
                return S_FALSE;
            }
            if ((Values[inverse[i]]->Modifiers & 0xf0000) != 0x10000) {
                return S_FALSE;
            }
            CCodeValue *value = Values[factor[i]];
            if (value->Modifiers & 0xf0000) {
                return S_FALSE;
            }
            if (!(value->Modifiers & 0x200)
                && (!(value->Flags & VALUE_NOT_NEGATIVE) || !(value->Flags & VALUE_UP_TO_ONE))) {
                return S_FALSE;
            }
        }
    }
    CCodeInstruction *blend = new CCodeInstruction;
    if (!blend) {
        return E_OUTOFMEMORY;
    }
    result = blend->Initialize(0xf1000000 | (count & CODE_COUNT), count * 3, count, 0);
    if (FAILED(result)) {
        return result;
    }
    result = blend->CopyUse(product);
    if (FAILED(result)) {
        return result;
    }
    memcpy(blend->Outputs, sum->Outputs, count * sizeof(int));
    memcpy(blend->Inputs, factor, count * sizeof(int));
    memcpy(blend->Inputs + count * 2, second, count * sizeof(int));
    memcpy(blend->Inputs + count, first, count * sizeof(int));
    CCodeValue *output = Values[blend->Outputs[0]];
    CCodeValue *factorValue = Values[blend->Inputs[0]];
    CCodeValue *lastValue = Values[blend->Inputs[count * 2]];
    int bRejected = 0;
    if (((output->Variable == factorValue->Variable && output->Register == factorValue->Register)
            || (output->Variable == lastValue->Variable && output->Register == lastValue->Register)
            || output->Variable != TemporaryVariable)
        && !(Flags & 0x1000000)) {
        bRejected = 1;
    }
    if (!ReadsTooMuch(blend, NULL) && !bRejected) {
        delete Instructions[position];
        Instructions[position] = blend;
        product->Code = CODE_NOTHING;
        if (sources[0]) {
            sources[0]->Code = CODE_NOTHING;
        }
        return S_OK;
    }
    delete blend;
    return S_FALSE;
}

// Adds moves in front of the instructions that read more registers of a kind than the target
// allows. Invented name.
int CShaderTarget::MoveReads()
{
    unsigned int i;
    int result = BeginTokens();
    if (FAILED(result)) {
        return result;
    }
    unsigned int count = InstructionCount;
    for (i = 0; i < count; i++) {
        CCodeInstruction *instruction = Instructions[i];
        if (instruction->IsNothing()) {
            continue;
        }
        int moved[4];
        int sources[4];
        unsigned int excluded[4];
        unsigned int operand;
        unsigned int excludedCount = 0;
        unsigned int size = instruction->Code & CODE_COUNT;
        while (ReadsTooMuch(instruction, &operand)) {
            if (i >= TemporaryUse) {
                memset(moved, 0xff, sizeof(moved));
                memset(sources, 0xff, sizeof(sources));
            }
            unsigned int first = size == 1 ? 3 : 0;
            int *inputs = instruction->Inputs + operand * size;
            if (memcmp(inputs, sources + first, size * sizeof(int))) {
                int index = AddInstruction(CODE_MOVE | (size & CODE_COUNT), -1, -1);
                if (index == -1) {
                    return E_OUTOFMEMORY;
                }
                CCodeInstruction *move = Instructions[index];
                result = move->CopyUse(instruction);
                if (FAILED(result)) {
                    return result;
                }
                result = GetTemporaries(i, moved + first, size, excluded, excludedCount);
                if (FAILED(result)) {
                    return result;
                }
                excluded[excludedCount++] = Values[moved[first]]->Register;
                memcpy(move->Outputs, moved + first, size * sizeof(int));
                memcpy(move->Inputs, inputs, size * sizeof(int));
                memcpy(sources + first, inputs, size * sizeof(int));
            }
            memcpy(inputs, moved + first, size * sizeof(int));
        }
        if (CopyInstruction(instruction) == -1) {
            return E_OUTOFMEMORY;
        }
        delete instruction;
        Instructions[i] = NULL;
    }
    for (i = count; i < InstructionCount; i++) {
        Instructions[i - count] = Instructions[i];
    }
    InstructionCount -= count;
    return S_OK;
}

// Joins a doubling into what reads or sets its operand, as the modifier for a factor of two.
// Invented name.
int CShaderTarget::JoinDoubling()
{
    unk_f0 = 0;
    if ((Instruction->Code & CODE_OPERATION) == CODE_BINARY_25) {
        unsigned int count = Instruction->Code & CODE_COUNT;
        int *second = Instruction->Inputs + count;
        int *inputs;
        int *numbers;
        // The test finds the number, but then the other operand is taken for it.
        if (Variables[Values[Instruction->Inputs[0]]->Variable]->Flags & VARIABLE_LITERAL) {
            inputs = Instruction->Inputs;
            numbers = second;
        } else if (Variables[Values[*second]->Variable]->Flags
            & VARIABLE_LITERAL) {
            inputs = second;
            numbers = Instruction->Inputs;
        } else {
            return S_FALSE;
        }
        for (unsigned int i = 0; i < count; i++) {
            if (Values[numbers[i]]->Number != 2.0) {
                return S_FALSE;
            }
            if ((Values[inputs[i]]->Modifiers & 0xf0000) != 0x20000 && (Flags & 0x40000)) {
                return S_FALSE;
            }
        }
        return ApplyModifier(0x40000, 0x20000, inputs, 0x40000, NULL);
    } else if ((Instruction->Code & CODE_OPERATION) == CODE_BINARY_24) {
        unsigned int count = Instruction->Code & CODE_COUNT;
        int *inputs = Instruction->Inputs;
        int *others = Instruction->Inputs + count;
        for (unsigned int i = 0; i < count; i++) {
            if (inputs[i] != others[i]) {
                return S_FALSE;
            }
            if ((Values[inputs[i]]->Modifiers & 0xf0000) != 0x20000
                && (Flags & 0x40000)) {
                return S_FALSE;
            }
        }
        return ApplyModifier(0x40000, 0x20000, inputs, 0x40000, NULL);
    }
    return S_FALSE;
}

// Joins an instruction with the unary one that uses its result, directly or without its sign.
// Invented name.
int CShaderTarget::JoinRoot()
{
    CCodeInstruction *instruction = Instruction;
    int result;
    unsigned int position;
    unsigned int count = instruction->Code & CODE_COUNT;
    CCodeInstruction *middle = NULL;
    CCodeInstruction *user = FindUser(CODE_UNARY_12 | (count & CODE_COUNT), instruction, &position,
        2, 1);
    if (!user) {
        middle = FindUser(CODE_UNARY_11 | (count & CODE_COUNT), instruction, NULL, 2, 1);
        if (!middle) {
            return S_FALSE;
        }
        user = FindUser(CODE_UNARY_12 | (count & CODE_COUNT), middle, &position, 2, 1);
        if (!user) {
            return S_FALSE;
        }
    }
    CCodeInstruction *joined = new CCodeInstruction;
    if (!joined) {
        return E_OUTOFMEMORY;
    }
    unsigned int code;
    if (middle) {
        code = 0xf4000000 | (count & CODE_COUNT);
    } else {
        code = 0xf3000000 | (count & CODE_COUNT);
    }
    result = joined->Initialize(code, count, count, 0);
    if (FAILED(result)) {
        return result;
    }
    result = joined->CopyUse(user);
    if (FAILED(result)) {
        return result;
    }
    memcpy(joined->Outputs, user->Outputs, count * sizeof(int));
    memcpy(joined->Inputs, instruction->Inputs, count * sizeof(int));
    instruction->Code = CODE_NOTHING;
    user->Code = CODE_NOTHING;
    if (middle) {
        middle->Code = CODE_NOTHING;
    }
    unsigned int index = position;
    delete Instructions[index];
    Instructions[index] = joined;
    return S_FALSE;
}

// Tries the operands of two products and their sum in every order as those of a blend. Invented
// name.
int CShaderTarget::JoinProducts()
{
    CCodeInstruction *instruction = Instruction;
    unsigned int count = instruction->Code & CODE_COUNT;
    if ((instruction->Code & CODE_OPERATION) == 0xf5000000) {
        unsigned int position = InstructionIndex;
        CCodeInstruction *sources[3];
        FindSources(CODE_BINARY_25 | (count & CODE_COUNT), instruction, sources, 2);
        if (!sources[2]) {
            return S_FALSE;
        }
        for (unsigned int i = 0; i < count; i++) {
            if (instruction->Inputs[count * 2 + i] != sources[2]->Outputs[i]) {
                return S_FALSE;
            }
        }
        int *operands[4];
        operands[0] = instruction->Inputs;
        operands[1] = instruction->Inputs + count;
        operands[2] = sources[2]->Inputs;
        operands[3] = sources[2]->Inputs + count;
        if (TryBlend(operands[0], operands[1], operands[2], operands[3], sources[2],
                instruction, position) == S_OK) {
            return S_OK;
        }
        if (TryBlend(operands[1], operands[0], operands[2], operands[3], sources[2],
                instruction, position) == S_OK) {
            return S_OK;
        }
        if (TryBlend(operands[0], operands[1], operands[3], operands[2], sources[2],
                instruction, position) == S_OK) {
            return S_OK;
        }
        if (TryBlend(operands[1], operands[0], operands[3], operands[2], sources[2],
                instruction, position) == S_OK) {
            return S_OK;
        }
        if (TryBlend(operands[2], operands[3], operands[0], operands[1], sources[2],
                instruction, position) == S_OK) {
            return S_OK;
        }
        if (TryBlend(operands[3], operands[2], operands[0], operands[1], sources[2],
                instruction, position) == S_OK) {
            return S_OK;
        }
        if (TryBlend(operands[2], operands[3], operands[1], operands[0], sources[2],
                instruction, position) == S_OK) {
            return S_OK;
        }
        return TryBlend(operands[3], operands[2], operands[1], operands[0], sources[2],
            instruction, position);
    }
    return S_FALSE;
}

// Joins a product with the sum that uses it, directly or without its sign. Invented name.
int CShaderTarget::JoinProductSum()
{
    CCodeInstruction *instruction = Instruction;
    int result;
    unsigned int position;
    unsigned int count = instruction->Code & CODE_COUNT;
    CCodeInstruction *middle = NULL;
    CCodeInstruction *user = FindUser(CODE_BINARY_24 | (count & CODE_COUNT), instruction, &position,
        2, 1);
    if (!user) {
        middle = FindUser(CODE_UNARY_11 | (count & CODE_COUNT), instruction, NULL, 2, 1);
        if (!middle) {
            return S_FALSE;
        }
        user = FindUser(CODE_BINARY_24 | (count & CODE_COUNT), middle, &position, 2, 1);
        if (!user) {
            return S_FALSE;
        }
    }
    CCodeValue *value = Values[Instruction->Outputs[0]];
    if (value->Modifiers & ~0x80000) {
        return S_FALSE;
    }
    CCodeInstruction *joined = new CCodeInstruction;
    if (!joined) {
        return E_OUTOFMEMORY;
    }
    unsigned int code;
    if (!middle && !(value->Modifiers & 0x80000)) {
        code = 0xf5000000 | (count & CODE_COUNT);
    } else {
        code = 0xf6000000 | (count & CODE_COUNT);
    }
    result = joined->Initialize(code, count * 3, count, 0);
    if (FAILED(result)) {
        return result;
    }
    result = joined->CopyUse(user);
    if (FAILED(result)) {
        return result;
    }
    memcpy(joined->Outputs, user->Outputs, count * sizeof(int));
    memcpy(joined->Inputs, instruction->Inputs, count * 2 * sizeof(int));
    memcpy(joined->Inputs + count * 2, user->Inputs + count, count * sizeof(int));
    if (!ReadsTooMuch(joined, NULL)) {
        instruction->Code = CODE_NOTHING;
        user->Code = CODE_NOTHING;
        if (middle) {
            middle->Code = CODE_NOTHING;
        }
        if (!ReadsLaterTemporary(joined, position)) {
            unsigned int index = position;
            delete Instructions[index];
            Instructions[index] = joined;
            return S_OK;
        }
        instruction->Code = CODE_BINARY_25 | (count & CODE_COUNT);
        user->Code = CODE_BINARY_24 | (count & CODE_COUNT);
        if (middle) {
            middle->Code = CODE_UNARY_11 | (count & CODE_COUNT);
        }
    }
    delete joined;
    return S_FALSE;
}
