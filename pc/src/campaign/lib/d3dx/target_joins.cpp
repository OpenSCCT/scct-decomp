// target_joins.cpp -- how the back ends join instructions that one machine instruction can do
//
// Every name of a class, a member or a method is invented: the library keeps none.
#include <stddef.h>
#include <string.h>

#include "buffer.h"
#include "shader_target.h"

// Joins a doubling and a sum that turn zero to one into minus one to one, as one modifier.
// Invented name.
int CShaderTarget::JoinSignedScale()
{
    unsigned int i;
    unsigned int count;
    int bDoubled;
    int *inputs;
    int *numbers;
    float number;
    CCodeInstruction *user;
    CCodeInstruction *sum;
    int result;
    unk_f0 = 0;
    if ((Instruction->Code & CODE_OPERATION) == CODE_BINARY_24) {
        count = Instruction->Code & CODE_COUNT;
        bDoubled = 1;
        for (i = 0; i < count; i++) {
            if (Instruction->Inputs[i] != Instruction->Inputs[i + count]) {
                bDoubled = 0;
            }
        }
        if (bDoubled) {
            sum = FindUser(CODE_BINARY_24 | count, Instruction, NULL, 2, 1);
            number = -1.0f;
            if (!sum) {
                return S_FALSE;
            }
            user = sum;
        } else {
            sum = Instruction;
            number = -0.5f;
        }
        count = sum->Code & CODE_COUNT;
        if (Variables[Values[sum->Inputs[count]]->Variable]->Flags & VARIABLE_LITERAL) {
            inputs = sum->Inputs;
            numbers = sum->Inputs + count;
        } else if (Variables[Values[sum->Inputs[0]]->Variable]->Flags & VARIABLE_LITERAL) {
            inputs = sum->Inputs + count;
            numbers = sum->Inputs;
        } else {
            return S_FALSE;
        }
        for (i = 0; i < count; i++) {
            if (Values[numbers[i]]->Number != number) {
                return S_FALSE;
            }
        }
        if (!bDoubled) {
            CCodeInstruction *last;
            last = FindUser(CODE_BINARY_24 | (Instruction->Code & CODE_COUNT), Instruction,
                NULL, 2, 2);
            if (!last) {
                return S_FALSE;
            }
            bDoubled = 1;
            for (i = 0; i < count; i++) {
                if (last->Inputs[i] != last->Inputs[i + count]) {
                    bDoubled = 0;
                }
            }
            if (!bDoubled) {
                return S_FALSE;
            }
            user = last;
            result = ApplyModifier(0x60000, 0, inputs, 0x60000, user);
        } else {
            result = ApplyModifier(0x60000, 0, Instruction->Inputs, 0x60000, user);
        }
        if (result == S_OK) {
            user->Code = CODE_NOTHING;
        }
        return result;
    }
    return S_FALSE;
}
