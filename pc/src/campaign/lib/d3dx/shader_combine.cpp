// shader_combine.cpp -- how the back ends join two instructions of a program into one
//
// Every name of a class, a member or a method is invented: the library keeps none.
#include <stddef.h>
#include <string.h>

#include "buffer.h"
#include "shader_target.h"

// Puts an instruction in the place of some others, where all it reads is set and nothing it sets
// is used yet. Deletes it and returns S_FALSE where there is no such place. Invented name.
int CShaderTarget::ReplaceInstructions(CCodeInstruction *instruction, CCodeInstruction **others,
    unsigned int count)
{
    int result = S_FALSE;
    unsigned int i;
    unsigned int position;
    if (!ReadsTooMuch(instruction, NULL)) {
        unsigned int start = 0;
        unsigned int end = 0xffffffff;
        for (i = 0; i < instruction->OutputCount; i++) {
            CCodeValue *value = Values[instruction->Outputs[i]];
            if (start < value->PreviousWriter) {
                start = value->PreviousWriter;
            }
            if (end > value->Instruction) {
                end = value->Instruction;
            }
        }
        for (i = 0; i < instruction->InputCount; i++) {
            CCodeValue *value = Values[instruction->Inputs[i]];
            if (!(Variables[value->Variable]->Flags & VARIABLE_WRITE)) {
                continue;
            }
            if (value->Instruction == -1) {
                continue;
            }
            if (start < value->Instruction + 1) {
                start = value->Instruction + 1;
            }
            while (end >= value->NextWriter) {
                unsigned int j;
                unsigned int k;
                if (value->NextWriter == -1) {
                    goto limit;
                }
                for (j = 0; j < count; j++) {
                    if (others[j] == Instructions[value->NextWriter]) {
                        break;
                    }
                }
                if (j >= count) {
                    goto limit;
                }
                for (k = 0; k < others[j]->OutputCount; k++) {
                    if (value->Component == Values[others[j]->Outputs[k]]->Component) {
                        break;
                    }
                }
                if (k >= others[j]->OutputCount) {
                    goto limit;
                }
                value = Values[others[j]->Outputs[k]];
                continue;
limit:
                end = value->NextWriter - 1;
                break;
            }
        }
        for (i = 0; i < count; i++) {
            position = Values[others[i]->Outputs[0]]->Instruction;
            if (position >= start && position <= end) {
                break;
            }
        }
        if (i != count && !ReadsLaterTemporary(instruction, position)) {
            result = S_OK;
        }
    }
    if (result != S_OK) {
        delete instruction;
        return result;
    }
    for (i = 0; i < count; i++) {
        others[i]->Code = CODE_NOTHING;
    }
    delete Instructions[position];
    Instructions[position] = instruction;
    for (i = 0; i < instruction->OutputCount; i++) {
        Values[instruction->Outputs[i]]->Instruction = position;
    }
    return S_OK;
}

// Turns the larger of a number and its negative into the number without its sign. Invented name.
int CShaderTarget::JoinAbsolute()
{
    unsigned int count = Instruction->Code & CODE_COUNT;
    for (unsigned int i = 0; i < count; i++) {
        CCodeValue *first = Values[Instruction->Inputs[i]];
        CCodeValue *second = Values[Instruction->Inputs[i + count]];
        if (first->Variable != second->Variable || first->Address != second->Address
            || first->Register != second->Register || first->Component != second->Component
            || (second->Modifiers ^ first->Modifiers) != 0x80000) {
            return S_FALSE;
        }
    }
    Instruction->Code = 0xf0000000 | (count & CODE_COUNT);
    Instruction->InputCount = count;
    if (count && (Values[Instruction->Inputs[0]]->Modifiers & 0x80000)) {
        memcpy(Instruction->Inputs, Instruction->Inputs + count, count * sizeof(int));
    }
    return S_OK;
}

// Turns the choice between a number and its negative by its sign into the number without its sign.
// Invented name.
int CShaderTarget::JoinAbsoluteChoice()
{
    unsigned int count = Instruction->Code & CODE_COUNT;
    for (unsigned int i = 0; i < count; i++) {
        int index = Instruction->Inputs[i];
        CCodeValue *first = Values[index];
        CCodeValue *third = Values[Instruction->Inputs[i + count * 2]];
        if (index != Instruction->Inputs[i + count]) {
            return S_FALSE;
        }
        if (third->Source != Instruction->Inputs[i]
            && (third->Source == -1 || third->Source != first->Source)) {
            return S_FALSE;
        }
        if ((third->Modifiers ^ 0x80000) != first->Modifiers) {
            return S_FALSE;
        }
    }
    Instruction->Code = 0xf0000000 | (count & CODE_COUNT);
    Instruction->InputCount = count;
    return S_OK;
}

// Finds the instructions with the given code whose results only this instruction uses, one for
// each operand. Returns S_FALSE where there is none. Invented name.
int CShaderTarget::FindSources(unsigned int code, CCodeInstruction *instruction,
    CCodeInstruction **sources, unsigned int operands)
{
    unsigned int i;
    unsigned int j;
    unsigned int k;
    unsigned int count = instruction->Code & CODE_COUNT;
    if (!count) {
        return S_FALSE;
    }
    unsigned int operandCount = instruction->InputCount / count;
    for (i = 0; i < operandCount; i++) {
        CCodeValue *first = Values[instruction->Inputs[i * count]];
        unsigned int reader = first->FirstUse;
        unsigned int writer = first->Instruction;
        if (writer == -1) {
            sources[i] = NULL;
            continue;
        }
        CCodeInstruction *source = Instructions[writer];
        sources[i] = source;
        for (j = 0; j < count; j++) {
            CCodeValue *value = Values[instruction->Inputs[i * count + j]];
            if (TemporaryVariable != value->Variable) {
                sources[i] = NULL;
            }
            if (value->Modifiers) {
                sources[i] = NULL;
            }
            if (value->NextWriter > writer && value->NextWriter < reader) {
                sources[i] = NULL;
            }
            if (value->FirstUse != value->LastUse) {
                sources[i] = NULL;
            }
        }
        if (sources[i]) {
            if (code == source->Code) {
                for (j = 0; j < count; j++) {
                    if (Values[instruction->Inputs[i * count + j]]->Instruction != writer) {
                        sources[i] = NULL;
                    }
                }
                if (sources[i]) {
                    unsigned int sourceCount = source->Code & CODE_COUNT;
                    if (source->OutputCount == sourceCount
                        && source->InputCount <= sourceCount * operands) {
                        for (j = 0; j < instruction->InputCount; j++) {
                            if (instruction->Inputs[j] == source->Outputs[0]) {
                                break;
                            }
                        }
                        if (j != instruction->InputCount) {
                            if (source->OutputCount > 1) {
                                if (source->OutputCount != count
                                    || j + count > instruction->InputCount) {
                                    sources[i] = NULL;
                                }
                                for (k = 0; k < count; k++) {
                                    if (source->Outputs[k] != instruction->Inputs[j + k]) {
                                        sources[i] = NULL;
                                    }
                                }
                            }
                        } else {
                            sources[i] = NULL;
                        }
                    } else {
                        sources[i] = NULL;
                    }
                }
            } else {
                sources[i] = NULL;
            }
        }
    }
    for (i = 0; i < operandCount; i++) {
        if (sources[i]) {
            return S_OK;
        }
    }
    return S_FALSE;
}

// Adds an instruction with the wanted components of the current one: -1 leaves one out. Invented
// name.
int CShaderTarget::AddPart(const int *components, unsigned int operands, unsigned int count)
{
    int result;
    unsigned int i;
    unsigned int partCount;
    CCodeInstruction *part = new CCodeInstruction;
    if (!part) {
        result = E_OUTOFMEMORY;
        goto done;
    }
    partCount = 0;
    for (i = 0; i < count; i++) {
        if (components[Values[Instruction->Outputs[i]]->Component] != -1) {
            partCount++;
        }
    }
    result = part->Initialize((Instruction->Code & CODE_OPERATION) | partCount,
        partCount * operands, partCount, 0);
    if (FAILED(result)) {
        goto done;
    }
    result = part->CopyUse(Instruction);
    if (FAILED(result)) {
        goto done;
    }
    for (i = 0; i < operands; i++) {
        unsigned int k = 0;
        for (unsigned int j = 0; j < count; j++) {
            if (components[Values[Instruction->Outputs[j]]->Component] != -1) {
                part->Inputs[i * partCount + k] = Instruction->Inputs[i * count + j];
                if (i == 0) {
                    part->Outputs[k] = Instruction->Outputs[j];
                }
                k++;
            }
        }
    }
    result = AddInstruction(part);
    if (FAILED(result)) {
        goto done;
    }
    part = NULL;
    result = S_OK;
done:
    delete part;
    return result;
}

// Finds a sum of one and a negative number, which a source modifier can write. The sum is the
// given instruction, whose operand the current one computes, or else the current one. Invented
// name.
int CShaderTarget::FindComplement(CCodeInstruction *instruction)
{
    int bGiven = 0;
    if (instruction) {
        bGiven = 1;
    } else {
        instruction = Instruction;
    }
    if ((instruction->Code & CODE_OPERATION) != CODE_BINARY_24) {
        return S_FALSE;
    }
    unsigned int count = instruction->Code & CODE_COUNT;
    int *numbers;
    int *others;
    if (Variables[Values[instruction->Inputs[count]]->Variable]->Flags & VARIABLE_LITERAL) {
        others = instruction->Inputs;
        numbers = instruction->Inputs + count;
    } else if (Variables[Values[instruction->Inputs[0]]->Variable]->Flags & VARIABLE_LITERAL) {
        others = instruction->Inputs + count;
        numbers = instruction->Inputs;
    } else {
        return S_FALSE;
    }
    int *inputs = others;
    if (Instruction != instruction) {
        inputs = Instruction->Inputs;
    }
    unk_f0 = 0;
    for (unsigned int i = 0; i < count; i++) {
        if (Values[numbers[i]]->Number != 1.0) {
            return S_FALSE;
        }
        if (!bGiven && (Values[inputs[i]]->Modifiers & 0xf0000) != 0x80000) {
            return S_FALSE;
        }
        CCodeValue *value = Values[inputs[i]];
        if (!(value->Modifiers & 0x200)
            && !(value->Flags & (bGiven ? VALUE_UP_TO_ONE | VALUE_NOT_NEGATIVE
                : VALUE_UP_TO_ONE | VALUE_NOT_POSITIVE))) {
            unk_f0 = 1;
        }
    }
    int result;
    if (bGiven) {
        result = ApplyModifier(0x10000, 0, Instruction->Inputs, 0x10000, instruction);
    } else {
        result = ApplyModifier(0x10000, 0x80000, others, 0x90000, NULL);
    }
    if (unk_f0 == 2) {
        CodeWarning(this, Instruction->Node, 4702,
            "complement opportunity missed because input result was not clamped from 0 to 1");
    }
    return result;
}

// Joins an instruction with the sum that uses its result, where that makes a complement. Invented
// name.
int CShaderTarget::JoinComplement()
{
    int result = S_FALSE;
    if ((Instruction->Code & CODE_OPERATION) == CODE_BINARY_25) {
        CCodeValue *value = Values[Instruction->Inputs[Instruction->Code & CODE_COUNT]];
        if (!(Variables[value->Variable]->Flags & VARIABLE_LITERAL) || value->Number != -1.0) {
            return S_FALSE;
        }
    }
    CCodeInstruction *user = FindUser(CODE_BINARY_24 | (Instruction->Code & CODE_COUNT),
        Instruction, NULL, 2, 1);
    if (user) {
        result = FindComplement(user);
        if (result == S_OK) {
            user->Code = CODE_NOTHING;
        }
    }
    return result;
}
