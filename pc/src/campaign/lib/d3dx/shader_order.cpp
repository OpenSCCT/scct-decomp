// shader_order.cpp -- the last steps of the D3DX 9 shader compiler: indexed registers, instructions
// that the target cannot take whole, and the order of instructions and operands
//
// Every name of a class, a member or a method is invented: the library keeps none.
#include <string.h>

#include "buffer.h"
#include "shader_program.h"

// Puts every instruction behind those that it needs, close to where its numbers are used.
// Invented name.
int CShaderCompiler::OrderInstructions()
{
    int result;
    unsigned int i;
    unsigned int j;
    unsigned int *roots = NULL;
    unsigned int *order = NULL;
    CCodeInstruction **sorted = NULL;
    if (CompileFlags & 8) {
        return S_OK;
    }
    result = RemoveNothing();
    if (FAILED(result)) {
        goto done;
    }
    result = FindNeeds();
    if (FAILED(result)) {
        goto done;
    }
    if (Flags & 0x2000000) {
        for (i = 0; i < InstructionCount; i++) {
            Instructions[i]->unk_28 = 0;
        }
        for (i = InstructionCount; i > 0;) {
            CCodeInstruction *instruction = Instructions[--i];
            if (instruction->IsNothing()) {
                continue;
            }
            unsigned int depth = instruction->unk_28;
            if (instruction->IsTexture()) {
                instruction->unk_28++;
                depth += 2;
            }
            for (j = 0; j < instruction->NeedCount; j++) {
                CCodeInstruction *need = Instructions[instruction->Needs[j]];
                if (need->unk_28 < depth) {
                    need->unk_28 = depth;
                }
            }
        }
    }
    unsigned int rootCount;
    unsigned int count;
    rootCount = 0;
    if (!(roots = new unsigned int[InstructionCount])
        || !(order = new unsigned int[InstructionCount])
        || !(sorted = new CCodeInstruction *[InstructionCount])) {
        result = E_OUTOFMEMORY;
        goto done;
    }
    for (i = 0; i < InstructionCount; i++) {
        CCodeInstruction *instruction = Instructions[i];
        instruction->bPlaced = 0;
        instruction->Visit = -1;
        if (!instruction->IsNothing() && !instruction->UserCount) {
            roots[rootCount++] = i;
        }
    }
    count = 0;
    for (i = 0; i < rootCount; i++) {
        result = Place(roots[i], order, &count);
        if (FAILED(result)) {
            goto done;
        }
    }
    for (i = 0; i < InstructionCount; i++) {
        sorted[i] = Instructions[order[i]];
    }
    memcpy(Instructions, sorted, InstructionCount * sizeof(CCodeInstruction *));
    result = S_OK;

done:
    delete[] roots;
    delete[] order;
    delete[] sorted;
    return result;
}

// Sorts the operands of every instruction by component, and the two sides of a sum or product by
// what they are. Invented name.
int CShaderCompiler::SortOperands()
{
    for (unsigned int i = 0; i < InstructionCount; i++) {
        CCodeInstruction *instruction = Instructions[i];
        if (instruction->IsNothing()) {
            continue;
        }
        unsigned int order[4];
        unsigned int j;
        unsigned int count = instruction->Code & CODE_COUNT;
        if (instruction->IsInput()) {
            SortByComponent(instruction->Outputs, order, count, 1);
        } else if (instruction->IsOutput()) {
            SortByComponent(instruction->Inputs, order, count, 1);
        } else if (instruction->IsDot()) {
            SortByComponent(instruction->Inputs + count, order, count, 1);
            SortByComponent(instruction->Inputs, order, count, 0);
        } else if (instruction->IsUnary()) {
            SortByComponent(instruction->Outputs, order, count, 1);
            SortByComponent(instruction->Inputs, order, count, 0);
        } else if (instruction->IsBinary()) {
            SortByComponent(instruction->Outputs, order, count, 1);
            SortByComponent(instruction->Inputs, order, count, 0);
            SortByComponent(instruction->Inputs + instruction->OutputCount, order, count, 0);
        } else if (instruction->IsTernary()) {
            SortByComponent(instruction->Outputs, order, count, 1);
            SortByComponent(instruction->Inputs, order, count, 0);
            SortByComponent(instruction->Inputs + instruction->OutputCount, order, count, 0);
            SortByComponent(instruction->Inputs + instruction->OutputCount * 2, order, count, 0);
        }
        if (instruction->IsBinary() && instruction->IsCommutative()) {
            CCodeValue *left = Values[instruction->Inputs[0]];
            CCodeValue *right = Values[instruction->Inputs[count]];
            unsigned int leftWriter = -1;
            unsigned int rightWriter = -1;
            for (j = 0; j < count; j++) {
                if (Values[instruction->Inputs[j]]->Instruction < leftWriter) {
                    leftWriter = Values[instruction->Inputs[j]]->Instruction;
                }
                if (Values[instruction->Inputs[count + j]]->Instruction < rightWriter) {
                    rightWriter = Values[instruction->Inputs[count + j]]->Instruction;
                }
            }
            if (leftWriter < rightWriter || (leftWriter == rightWriter
                && (Variables[left->Variable]->Flags < Variables[right->Variable]->Flags
                || (Variables[left->Variable]->Flags == Variables[right->Variable]->Flags
                && (left->Variable < right->Variable || (left->Variable == right->Variable
                && left->Register < right->Register)))))) {
                continue;
            }
            for (j = 0; j < count; j++) {
                int swap = instruction->Inputs[j];
                instruction->Inputs[j] = instruction->Inputs[count + j];
                instruction->Inputs[count + j] = swap;
            }
        }
    }
    return S_OK;
}

// Moves instructions past others as long as the registers suffice, so that those that read
// textures come together. Invented name.
int CShaderCompiler::BalanceRegisters()
{
    int result;
    if ((CompileFlags & 8) || !(Flags & 0x2000000)) {
        return S_OK;
    }
    result = RemoveNothing();
    if (FAILED(result)) {
        return result;
    }
    for (unsigned int round = 0; round < 32; round++) {
        int bChanged = 0;
        unsigned int i;
                result = AssignRegisters(TemporaryVariable, unk_70, 0);
        if (FAILED(result)) {
            return result;
        }
        for (i = 0; i < InstructionCount; i++) {
            CCodeInstruction *instruction = Instructions[i];
            unsigned int before = instruction->bPlaced;
            unsigned int after = instruction->Priority;
            unsigned int added = before < after ? after - before : 0;
            unsigned int spare = instruction->IsTexture() ? 0 : 2;
            unsigned int j;
            for (j = i; j > 0; j--) {
                CCodeInstruction *other = Instructions[j - 1];
                if (other->unk_28 >= instruction->unk_28) {
                    break;
                }
                unsigned int otherBefore = other->bPlaced;
                unsigned int otherAfter = other->Priority;
                unsigned int freed = otherAfter < otherBefore ? otherBefore - otherAfter : 0;
                if (otherBefore + added > unk_70 - spare || otherAfter + added > unk_70 - spare) {
                    j = i;
                    break;
                }
                before += freed;
                after += freed;
            }
            if (i != j && before <= unk_70 - spare && after <= unk_70 - spare) {
                for (unsigned int k = i; k > j; k--) {
                    CCodeInstruction *other = Instructions[k - 1];
                    other->bPlaced += added;
                    other->Priority += added;
                    Instructions[k] = other;
                }
                instruction->bPlaced = before;
                instruction->Priority = after;
                Instructions[j] = instruction;
                bChanged = 1;
            }
        }
        result = AssignRegisters(TemporaryVariable, unk_70, 0);
        if (FAILED(result)) {
            return result;
        }
        for (i = InstructionCount; i > 0;) {
            CCodeInstruction *instruction = Instructions[--i];
            unsigned int before = instruction->bPlaced;
            unsigned int after = instruction->Priority;
            unsigned int freed = after < before ? before - after : 0;
            unsigned int spare = instruction->IsTexture() ? 0 : 2;
            unsigned int j;
            for (j = i; j < InstructionCount - 1; j++) {
                CCodeInstruction *other = Instructions[j + 1];
                if (other->unk_28 <= instruction->unk_28) {
                    break;
                }
                unsigned int otherBefore = other->bPlaced;
                unsigned int otherAfter = other->Priority;
                unsigned int added = otherBefore < otherAfter ? otherAfter - otherBefore : 0;
                if (otherBefore + freed > unk_70 - spare || otherAfter + freed > unk_70 - spare) {
                    j = i;
                    break;
                }
                before += added;
                after += added;
            }
            if (i != j && before <= unk_70 - spare && after <= unk_70 - spare) {
                for (unsigned int k = i; k < j; k++) {
                    CCodeInstruction *other = Instructions[k + 1];
                    other->bPlaced += freed;
                    other->Priority += freed;
                    Instructions[k] = other;
                }
                instruction->bPlaced = before;
                instruction->Priority = after;
                Instructions[j] = instruction;
                bChanged = 1;
            }
        }
        if (!bChanged) {
            break;
        }
    }
    return S_OK;
}
