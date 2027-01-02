// shader_moves.cpp -- how the D3DX 9 shader compiler takes constants out of addresses and removes
// the moves to its outputs
//
// Every name of a class, a member or a method is invented: the library keeps none. These functions
// stood in one file with those of shader_optimizer.cpp: the compiler knew which registers
// ResetIndices leaves alone. That file is included until the two are joined.
#include <stddef.h>

#include "shader_optimizer.cpp"

// Takes constants out of the numbers that choose a register at run time. Invented name.
int CShaderCompiler::FoldAddresses()
{
    int bChanged = 0;
    int bReset = 0;
    int bFound = 0;
    for (unsigned int i = 0; i < ValueCount; i++) {
        CCodeValue *value = Values[i];
        if (NothingVariable == value->Variable) {
            continue;
        }
        unsigned int *place = &value->Address;
        if (*place == -1) {
            continue;
        }
        if (!bFound) {
            FindUses();
            bFound = 1;
        }
        unsigned int address = *place;
        CCodeValue *source = Values[address];
        unsigned int *link;
        if (source->Instruction != -1 && Instructions[source->Instruction]->IsMove()) {
            CCodeInstruction *move = Instructions[source->Instruction];
            unsigned int j;
            for (j = 0; j < move->OutputCount; j++) {
                if (move->Outputs[j] == address) {
                    break;
                }
            }
            link = (unsigned int *)&move->Inputs[j];
        } else {
            link = place;
        }
        unsigned int index = *link;
        CCodeValue *number = Values[index];
        double rounding = Flags & 0x800000 ? 0.0 : 0.5;
        if ((Variables[number->Variable]->Flags & VARIABLE_LITERAL) && number->Address == -1) {
            unsigned int reg = (int)(rounding + number->Number) + value->Register;
            unsigned int j;
            for (j = 0; j < ValueCount; j++) {
                if (j != i && Values[j]->Variable == value->Variable && Values[j]->Address == -1
                    && Values[j]->Register == reg
                    && Values[j]->Component == value->Component) {
                    if (!bReset) {
                        ResetIndices();
                        bReset = 1;
                    }
                    value->Index = j;
                    break;
                }
            }
            if (j == ValueCount) {
                *place = -1;
                value->Register = reg;
                if (reg >= Variables[value->Variable]->Registers) {
                    CodeError(this, value->Node, 4007, "array index out of bounds");
                    return E_FAIL;
                }
            }
            bChanged = 1;
        } else if ((Variables[number->Variable]->Flags & VARIABLE_WRITE)
            && number->Instruction != -1) {
            CCodeInstruction *sum = Instructions[number->Instruction];
            if ((sum->Code & CODE_OPERATION) != CODE_BINARY_24) {
                continue;
            }
            unsigned int j;
            for (j = 0; j < sum->OutputCount; j++) {
                if (sum->Outputs[j] == index) {
                    break;
                }
            }
            index = sum->Inputs[j];
            CCodeValue *left = Values[index];
            unsigned int second = sum->Inputs[sum->OutputCount + j];
            CCodeValue *right = Values[second];
            int offset;
            if ((Variables[left->Variable]->Flags & VARIABLE_LITERAL) && left->Address == -1
                && (left->Flags & VALUE_NOT_NEGATIVE)
                && ((left->Flags & VALUE_WHOLE) || (right->Flags & VALUE_WHOLE))) {
                offset = (int)(rounding + left->Number);
            } else if ((Variables[right->Variable]->Flags & VARIABLE_LITERAL)
                && right->Address == -1 && (right->Flags & VALUE_NOT_NEGATIVE)
                && ((left->Flags & VALUE_WHOLE) || (right->Flags & VALUE_WHOLE))) {
                offset = (int)(rounding + right->Number);
                second = index;
            } else {
                continue;
            }
            if (*link == *place) {
                for (j = 0; j < ValueCount; j++) {
                    CCodeValue *other = Values[j];
                    if (address == other->Address) {
                        other->Register += offset;
                        other->Address = second;
                    }
                }
            } else {
                for (j = 0; j < ValueCount; j++) {
                    CCodeValue *other = Values[j];
                    if (address == other->Address) {
                        other->Register += offset;
                    }
                }
                *link = second;
            }
            bChanged = 1;
        }
    }
    if (!bChanged) {
        return S_FALSE;
    }
    if (bReset) {
        ReplaceValues();
    }
    return S_OK;
}

// Lets the instruction that computes a number write it to the output, and removes the move that
// did so. Invented name.
int CShaderCompiler::RemoveMoves()
{
    if (Flags & 1) {
        return S_FALSE;
    }
    int bChanged = 0;
    ResetIndices();
    FindUses();
    for (unsigned int i = 0; i < InstructionCount; i++) {
        CCodeInstruction *move = Instructions[i];
        if (!move->IsMove()) {
            continue;
        }
        unsigned int j;
        unsigned int k = 0;
        for (j = 0; j < move->OutputCount; j++) {
            if (move->Outputs[j] == -1) {
                continue;
            }
            CCodeValue *output = Values[move->Outputs[j]];
            if (!(Variables[output->Variable]->Flags & VARIABLE_OUTPUT)) {
                continue;
            }
            CCodeValue *input = Values[move->Inputs[j]];
            if (!(Variables[input->Variable]->Flags & VARIABLE_WRITE)) {
                continue;
            }
            CCodeInstruction *writer = Instructions[input->Instruction];
            unsigned int found = 0;
            for (k = 0; k < writer->OutputCount; k++) {
                if (Values[writer->Outputs[k]]->Address != -1
                    || Values[writer->Outputs[k]]->UseCount > 1U) {
                    continue;
                }
                unsigned int m;
                for (m = j; m < move->OutputCount; m++) {
                    if (writer->Outputs[k] == move->Inputs[m]
                        && Values[move->Outputs[m]]->Variable == output->Variable
                        && Values[move->Outputs[m]]->Register == output->Register
                        && (k == Values[move->Outputs[m]]->Component || writer->OutputCount <= 1
                            || !writer->IsSpecial())) {
                        found++;
                        break;
                    }
                }
            }
            if (found < writer->OutputCount) {
                continue;
            }
            for (k = 0; k < writer->OutputCount; k++) {
                unsigned int m;
                for (m = j; m < move->OutputCount; m++) {
                    if (writer->Outputs[k] == move->Inputs[m]) {
                        Values[move->Inputs[m]]->Index = move->Outputs[m];
                        Values[move->Outputs[m]]->Flags |= Values[move->Inputs[m]]->Flags;
                        move->Outputs[m] = -1;
                        move->Inputs[m] = -1;
                    }
                }
            }
        }
        k = 0;
        for (j = 0; j < move->OutputCount; j++) {
            if (move->Outputs[j] != -1) {
                move->Outputs[k] = move->Outputs[j];
                move->Inputs[k] = move->Inputs[j];
                k++;
            }
        }
        if (k != move->OutputCount) {
            move->Code = k ? CODE_MOVE | (k & CODE_COUNT) : 0;
            move->OutputCount = k;
            move->InputCount = k;
            bChanged = 1;
        }
    }
    if (!bChanged) {
        return S_FALSE;
    }
    ReplaceValues();
    return S_OK;
}
