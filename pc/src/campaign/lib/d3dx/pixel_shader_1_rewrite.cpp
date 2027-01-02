// pixel_shader_1_rewrite.cpp -- how the back end for ps_1_1 to ps_1_4 fits a program to what these
// chips can do
//
// Every name of a class, a member or a method is invented: the library keeps none.
#include <stddef.h>
#include <string.h>

#include "pixel_shader_1_views.h"

// Checks that a clip reads three components and lets it read them where a move has them from.
int CPixelShader1Rewriter::CheckClip()
{
    int bWrong = 0;
    if ((Instruction->Code & CODE_COUNT) == 4
        && Instruction->InputCount == (Instruction->Code & CODE_COUNT)) {
        int *inputs = Instruction->Inputs;
        CCodeValue *last = Values[inputs[3]];
        if (last->Instruction != -1) {
            CCodeInstruction *source = Instructions[last->Instruction];
            for (unsigned int i = 0; i < 3; i++) {
                if (last->Component == i) {
                    bWrong = 1;
                }
            }
            unsigned int count = source->Code & CODE_COUNT;
            if (source->OutputCount == 1) {
                bWrong = 1;
                if (source->Code == (CODE_MOVE | 1)) {
                    for (unsigned int j = 0; j < 3; j++) {
                        if (source->Inputs[0] == Instruction->Inputs[j]) {
                            bWrong = 0;
                        }
                    }
                }
            } else if ((source->Code & CODE_OPERATION) != CODE_DOT) {
                unsigned int operands = source->InputCount / count;
                unsigned int k;
                for (k = 0; k < count - 1; k++) {
                    int bDifferent = 0;
                    for (unsigned int j = 0; j < operands; j++) {
                        CCodeValue *value = Values[source->Inputs[j * count + k]];
                        CCodeValue *other = Values[source->Inputs[j * count + count - 1]];
                        if (value->Component != other->Component
                            || value->Variable != other->Variable
                            || value->Register != other->Register) {
                            bDifferent = 1;
                        }
                    }
                    if (!bDifferent) {
                        break;
                    }
                }
                if (k == count - 1) {
                    bWrong = 1;
                }
            }
            if (bWrong) {
                CodeError(this, Instruction->Node, 4544,
                    "Clip must be from a 3 vector in ps_1_%i", Version & 0xff);
                return E_FAIL;
            }
            if (source->Code == (CODE_MOVE | 4)) {
                int bOnly = 1;
                for (unsigned int j = 0; j < 4; j++) {
                    CCodeValue *value = Values[Instruction->Inputs[j]];
                    if (value->FirstUse != value->LastUse
                        || value->FirstUse != InstructionIndex) {
                        bOnly = 0;
                    }
                }
                memcpy(inputs, source->Inputs, 3 * sizeof(int));
                if (bOnly) {
                    source->Code = CODE_NOTHING;
                }
            }
            Instruction->InputCount = 3;
            Instruction->Code = CODE_SPECIAL_34 | 3;
            return S_OK;
        } else {
            CodeError(this, Instruction->Node, 4544, "Clip must be from a 3 vector in ps_1_%i",
                Version & 0xff);
            return E_FAIL;
        }
    } else {
        CodeError(this, Instruction->Node, 4820, "internal error: malformed clip found");
        return E_FAIL;
    }
}

// Lets the instructions that read a moved texture coordinate read the coordinate itself.
int CPixelShader1Rewriter::ReadTexcoordsDirectly()
{
    if ((Instruction->Code & CODE_OPERATION) == CODE_MOVE && (Version & 0xffff) < 0x104) {
        int first = Instruction->Inputs[0];
        int second = Instruction->Outputs[0];
        unsigned int count = Instruction->Code & CODE_COUNT;
        CCodeValue *input = Values[first];
        CCodeValue *output = Values[second];
        if (!input->Modifiers && (output->Modifiers & 0x200) && (input->Place & 0xff) == 3
            && output->Variable == TemporaryVariable) {
            for (unsigned int i = 0; i < count; i++) {
                Values[Instruction->Inputs[i]]->Modifiers |= 0x200;
                for (unsigned int j = InstructionIndex; j < InstructionCount; j++) {
                    CCodeInstruction *user = Instructions[j];
                    for (unsigned int k = 0; k < user->InputCount; k++) {
                        if (user->Inputs[k] == Instruction->Outputs[i]) {
                            user->Inputs[k] = Instruction->Inputs[i];
                        }
                    }
                }
            }
            Instruction->Code = CODE_NOTHING;
        }
    }
    return S_OK;
}

// Writes a negation that the version cannot express as a product with a constant.
int CPixelShader1Rewriter::ReplaceNegation()
{
    if ((Instruction->Code & CODE_OPERATION) != CODE_UNARY_11) {
        return S_OK;
    }
    int bReplace = 0;
    unsigned int i;
    unsigned int count = Instruction->Code & CODE_COUNT;
    if (Variables[Values[Instruction->Inputs[0]]->Variable]->Flags & VARIABLE_CONSTANT) {
        bReplace = 1;
    }
    if (Traits.bit_16) {
        for (i = 0; i < count; i++) {
            CCodeValue *value = Values[Instruction->Inputs[i]];
            if (value->Modifiers & 0x200) {
                bReplace = 1;
            }
            if (value->Source != -1) {
                value = Values[value->Source];
            }
            if (value->Modifiers & 0x200) {
                bReplace = 1;
            }
        }
    }
    if (!bReplace) {
        return S_OK;
    }
    int result;
    CCodeInstruction *instruction = new CCodeInstruction;
    if (!instruction) {
        result = E_OUTOFMEMORY;
        goto fail;
    }
    result = instruction->Initialize(CODE_BINARY_25 | (count & CODE_COUNT), count * 2, count, 0);
    if (FAILED(result)) {
        goto fail;
    }
    result = instruction->CopyUse(Instruction);
    if (FAILED(result)) {
        goto fail;
    }
    unsigned int variable;
    variable = AddVariable("c", VARIABLE_READ | VARIABLE_SET | VARIABLE_LITERAL
        | VARIABLE_CONSTANT, 1, 4);
    if (variable == -1) {
        result = E_OUTOFMEMORY;
        goto fail;
    }
    int value;
    value = AddValue(variable, 0, 0, -1.0);
    if (value == -1) {
        result = E_OUTOFMEMORY;
        goto fail;
    }
    memcpy(instruction->Inputs, Instruction->Inputs, count * sizeof(int));
    memcpy(instruction->Outputs, Instruction->Outputs, count * sizeof(int));
    for (i = 0; i < count; i++) {
        instruction->Inputs[count + i] = value;
    }
    delete Instructions[InstructionIndex];
    Instructions[InstructionIndex] = instruction;
    instruction = NULL;
    result = S_OK;
fail:
    delete instruction;
    return result;
}

// Lets the instructions of the second half write the output themselves where a move follows.
int CPixelShader1Rewriter::RemoveOutputMove()
{
    unsigned int i;
    unsigned int j;
    unsigned int k;
    CCodeInstruction *move = SecondPhase[SecondCount - 1];
    if (move->Code == (CODE_MOVE | 4)) {
        for (unsigned int part = 0; part < 4; part++) {
            if (Values[move->Outputs[part]]->Variable != OutputVariable) {
                return S_OK;
            }
        }
        int bFree = 1;
        for (i = 0; i < 4; i++) {
            int bFound = 0;
            for (j = 0; j < SecondCount - 1; j++) {
                CCodeInstruction *instruction = SecondPhase[j];
                if (!instruction || !instruction->Code) {
                    continue;
                }
                for (k = 0; k < instruction->OutputCount; k++) {
                    if (instruction->Outputs[k] == move->Inputs[i]) {
                        bFound = 1;
                    }
                }
                if (bFound) {
                    break;
                }
            }
            if ((Version & 0xffff) == 0x104) {
                if (j < unk_88 && j != 0) {
                    bFree = 0;
                }
            } else if (j < unk_88) {
                bFree = 0;
            }
            if (!bFound) {
                return S_OK;
            }
            for (j++; j < SecondCount - 1; j++) {
                CCodeInstruction *instruction = SecondPhase[j];
                if (!instruction || !instruction->Code) {
                    continue;
                }
                for (k = 0; k < instruction->OutputCount; k++) {
                    CCodeValue *value = Values[instruction->Outputs[k]];
                    if (value->Variable == TemporaryVariable && value->Component == i
                        && value->Register == 0) {
                        bFree = 0;
                    }
                }
                for (k = 0; k < instruction->InputCount; k++) {
                    CCodeValue *value = Values[instruction->Inputs[k]];
                    if (value->Variable == TemporaryVariable && value->Component == i
                        && value->Register == 0) {
                        bFree = 0;
                    }
                }
            }
        }
        if (bFree) {
            for (i = 0; i < 4; i++) {
                for (j = 0; j < SecondCount - 1; j++) {
                    CCodeInstruction *instruction = SecondPhase[j];
                    if (!instruction || !instruction->Code) {
                        continue;
                    }
                    for (k = 0; k < instruction->OutputCount; k++) {
                        if (instruction->Outputs[k] == move->Inputs[i]) {
                            instruction->Outputs[k] = move->Outputs[i];
                        }
                    }
                }
            }
            move->Code = CODE_NOTHING;
        }
    }
    return S_OK;
}

// Moves the constants that a texture would be read with into temporaries in the first half.
int CPixelShader1Rewriter::MoveTextureConstants()
{
    for (unsigned int i = 0; i < unk_88; i++) {
        CCodeInstruction *instruction = SecondPhase[i];
        if (!instruction || (instruction->Code & CODE_OPERATION) == CODE_SPECIAL_E1
            || (instruction->Code & CODE_OPERATION) == CODE_NOTHING) {
            continue;
        }
        unsigned int count = instruction->Code & CODE_COUNT;
        unsigned int first = (instruction->Code & CODE_OPERATION) == CODE_SPECIAL_34 ? 0 : count;
        if (!(Variables[Values[instruction->Inputs[first]]->Variable]->Flags
            & VARIABLE_CONSTANT)) {
            continue;
        }
        CCodeInstruction *move = new CCodeInstruction;
        if (!move) {
            return E_OUTOFMEMORY;
        }
        int result = move->Initialize(CODE_MOVE | (count & CODE_COUNT), count, count, 0);
        if (FAILED(result)) {
            delete move;
            return result;
        }
        result = move->CopyUse(SecondPhase[i]);
        if (FAILED(result)) {
            delete move;
            return result;
        }
        for (unsigned int j = 0; j < count; j++) {
            int value = AddValue(TemporaryVariable, 0, j, 0.0);
            Values[value]->Modifiers = 0;
            move->Outputs[j] = value;
            move->Inputs[j] = SecondPhase[i]->Inputs[first + j];
            SecondPhase[i]->Inputs[first + j] = value;
        }
        if (FirstCount >= 512) {
            delete move;
            return E_OUTOFMEMORY;
        }
        FirstPhase[FirstCount++] = move;
    }
    return S_OK;
}

// Lets the program write a temporary, and adds a move of it to the output at the end.
int CPixelShader1Rewriter::AddOutputMove()
{
    int result;
    unsigned int count = InstructionCount;
    CCodeInstruction *move = new CCodeInstruction;
    if (!move) {
        return E_OUTOFMEMORY;
    }
    result = move->Initialize(CODE_MOVE | 4, 4, 4, 0);
    if (FAILED(result)) {
        delete move;
        return result;
    }
    for (unsigned int i = 0; i < 4; i++) {
        move->Inputs[i] = AddValue(TemporaryVariable, 0, i, 0.0);
        if (move->Inputs[i] == -1) {
            delete move;
            return E_OUTOFMEMORY;
        }
        Values[move->Inputs[i]]->Modifiers = 0;
    }
    for (i = 0; i < ValueCount; i++) {
        if (Values[i]->Variable == OutputVariable) {
            move->Outputs[Values[i]->Component] = i;
        }
    }
    result = AddInstruction(move);
    if (FAILED(result)) {
        delete move;
        return result;
    }
    for (i = 0; i < count; i++) {
        CCodeInstruction *instruction = Instructions[i];
        if (!instruction || !instruction->OutputCount
            || Values[instruction->Outputs[0]]->Variable != OutputVariable) {
            continue;
        }
        unsigned int outputCount = instruction->OutputCount;
        for (unsigned int j = 0; j < outputCount; j++) {
            for (unsigned int k = 0; k < 4; k++) {
                if (instruction->Outputs[j] == move->Outputs[k]) {
                    instruction->Outputs[j] = move->Inputs[k];
                }
            }
        }
    }
    return S_OK;
}
