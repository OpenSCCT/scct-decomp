// pixel_shader_1_split.cpp -- how the back end for ps_1_1 to ps_1_4 gets by with few swizzles
//
// Every name of a class, a member or a method is invented: the library keeps none.
#include <float.h>
#include <stddef.h>
#include <string.h>

#include "pixel_shader_1_views.h"

// The swizzles that need no instruction of their own.
extern const int FreeSwizzles[5][4];                                              // 0x111de538

// Whether one of the first swizzles has the wanted components: -1 stands for any. Invented name.
// It is CPixelShader1::FindSwizzle of pixel_shader_1.cpp, to be joined with it: no caller passes an
// object, and the compiler knew from its body that the two arrays stay where they are.
int IsFreeSwizzle(const int *swizzle, const int *components, unsigned int count)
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

// Gives each operand with a swizzle that the chip cannot read a dot product of its own.
int CPixelShader1Rewriter::SplitSwizzles()
{
    int result;
    CCodeInstruction *dot = NULL;
    CCodeInstruction *copy = NULL;
    unsigned int end = SecondCount;
    for (unsigned int i = unk_88; i < end; i++) {
        CCodeInstruction *instruction = SecondPhase[i];
        if (!instruction || !instruction->Code) {
            continue;
        }
        unsigned int count = instruction->Code & CODE_COUNT;
        unsigned int operands = instruction->InputCount / count;
        int swizzles[3][4];
        for (unsigned int j = 0; j < operands; j++) {
            int used[5][4];
            int outputs[4];
            int numbers[4];
            int sources[4];
            memset(swizzles[j], 0xff, 4 * sizeof(int));
            memset(used[0], 0xff, 4 * sizeof(int));
            int bAlpha = 0;
            for (unsigned int k = 0; k < count; k++) {
                CCodeValue *value = Values[instruction->Inputs[j * count + k]];
                unsigned int component;
                if ((instruction->Code & CODE_OPERATION) != CODE_DOT
                    && count == instruction->OutputCount) {
                    component = Values[instruction->Outputs[k]]->Component;
                } else {
                    component = k;
                }
                if (Variables[value->Variable]->Flags & VARIABLE_LITERAL) {
                    swizzles[j][component] = component;
                } else {
                    swizzles[j][component] = value->Component;
                }
                if (component == 3) {
                    bAlpha = 1;
                }
                used[0][component] = 0;
            }
            if (bAlpha) {
                int bFree = 1;
                if (count == 1 && ((instruction->Code & CODE_OPERATION) != CODE_DOT
                    || instruction->OutputCount != 1)) {
                    for (unsigned int k = 0; k < 4; k++) {
                        if (swizzles[j][k] != FreeSwizzles[4][k] && used[0][k] != -1) {
                            bFree = 0;
                        }
                    }
                    if (bFree) {
                        continue;
                    }
                }
            }
            if (IsFreeSwizzle(swizzles[j], used[0], 2)) {
                continue;
            }
            unsigned int results = 1;
            for (unsigned int k = 0; k < results; k++) {
                outputs[k] = AddValue(TemporaryVariable, 0, 3, 0.0);
                if (outputs[k] == -1) {
                    goto memory;
                }
                Values[outputs[k]]->Modifiers = 0;
            }
            dot = new CCodeInstruction;
            if (!dot) {
                goto memory;
            }
            result = dot->Initialize(CODE_DOT | 3, 6, 1, 0);
            if (FAILED(result)) {
                goto fail;
            }
            result = dot->CopyUse(instruction);
            if (FAILED(result)) {
                goto fail;
            }
            CCodeValue *value = Values[instruction->Inputs[j * count]];
            unsigned int component = value->Component;
            for (unsigned int k = 0; k < 3; k++) {
                if (k == component) {
                    numbers[k] = OneValue;
                } else {
                    numbers[k] = ZeroValue;
                }
                sources[k] = AddValue(value->Variable, 0, k, value->Number);
                if (sources[k] == -1) {
                    goto memory;
                }
                CCodeValue *source = Values[sources[k]];
                source->Initialize(value);
                source->Source = instruction->Inputs[j * count];
            }
            memcpy(dot->Inputs, numbers, 3 * sizeof(int));
            memcpy(dot->Inputs + 3, sources, 3 * sizeof(int));
            memcpy(dot->Outputs, outputs, results * sizeof(int));
            for (unsigned int k = 0; k < count; k++) {
                instruction->Inputs[j * count + k] = outputs[0];
            }
            if (SecondCount >= 512) {
                goto memory;
            }
            SecondPhase[SecondCount++] = dot;
            dot = NULL;
        }
        copy = new CCodeInstruction;
        if (!copy) {
            goto memory;
        }
        result = copy->Initialize(instruction);
        if (FAILED(result)) {
            goto fail;
        }
        if (SecondCount >= 512) {
            goto memory;
        }
        SecondPhase[SecondCount++] = copy;
        copy = NULL;
        instruction->Code = CODE_NOTHING;
    }
    result = S_OK;
fail:
    delete dot;
    delete copy;
    return result;
memory:
    result = E_OUTOFMEMORY;
    goto fail;
}

// A product whose second factor has one subtracted or added first. Invented names.
extern __declspec(selectany) const CodePattern SubtractedProductPattern[] = {
    {0, CODE_BINARY_24, 2, {1, 0x12, 0}, 0, 1},
    {1, CODE_BINARY_25, 2, {0x10, 0x11, 0}, 0, 0},
    {2, 0, 3, {0x10, 0x11, 0x12}, 0, 0}
};
extern __declspec(selectany) const CodePattern NegativeSubtractedProductPattern[] = {
    {0, CODE_BINARY_24, 2, {1, 0x12, 0}, 0, 1},
    {1, CODE_BINARY_25, 2, {0x10, 0x11, 0}, 0x80000, 0},
    {2, 0, 3, {0x10, 0x11, 0x12}, 0, 0}
};

// Joins a product with the sum that it is added to. Invented name.
int CPixelShader1Rewriter::JoinSubtractedProduct()
{
    int result;
    unsigned int i;
    CCodeInstruction *instructions[16];
    int values[40];
    CCodeInstruction *joined = NULL;
    unsigned int count = 0;
    unsigned int order[4];
    order[0] = 0;
    order[1] = 1;
    order[2] = 2;
    order[3] = 3;
    int bNegative = 0;
    int bSwap;
    unsigned int size = Instruction->Code & CODE_COUNT;
    result = MatchPattern(Instruction, SubtractedProductPattern, instructions, &count, values,
        order, size);
    if (result != S_OK) {
        result = MatchPattern(Instruction, NegativeSubtractedProductPattern, instructions, &count,
            values, order, size);
        bNegative = 1;
    }
    if (result != S_OK) {
        goto done;
    }
    bSwap = 0;
    if (bNegative) {
        CCodeVariable *first = Variables[Values[values[0]]->Variable];
        CCodeVariable *second = Variables[Values[values[4]]->Variable];
        if (second->Flags & VARIABLE_CONSTANT) {
            bSwap = 1;
        }
        if ((first->Flags & (VARIABLE_CONSTANT | VARIABLE_LITERAL))
            && (second->Flags & (VARIABLE_CONSTANT | VARIABLE_LITERAL))) {
            result = S_FALSE;
            goto fail;
        }
    }
    joined = new CCodeInstruction;
    if (!joined) {
        result = E_OUTOFMEMORY;
        goto fail;
    }
    result = joined->Initialize(bNegative ? 0xf6000000 | (size & CODE_COUNT)
        : 0xf5000000 | (size & CODE_COUNT), size * 3, size, 0);
    if (FAILED(result)) {
        goto fail;
    }
    result = joined->CopyUse(Instruction);
    if (FAILED(result)) {
        goto fail;
    }
    for (i = 0; i < size; i++) {
        joined->Outputs[i] = Instruction->Outputs[i];
        if (bSwap) {
            joined->Inputs[i] = values[4 + i];
            joined->Inputs[size + i] = values[i];
        } else {
            joined->Inputs[i] = values[i];
            joined->Inputs[size + i] = values[4 + i];
        }
        joined->Inputs[size * 2 + i] = values[8 + i];
    }
    if (ReadsTooMuch(joined, NULL)) {
        result = S_FALSE;
        goto fail;
    }
    for (i = 0; i < count; i++) {
        instructions[i]->Code = CODE_NOTHING;
    }
    delete Instruction;
    Instructions[InstructionIndex] = joined;
    joined = NULL;
done:
    result = S_OK;
fail:
    delete joined;
    return result;
}
