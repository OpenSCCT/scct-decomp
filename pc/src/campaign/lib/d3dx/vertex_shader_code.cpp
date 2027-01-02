// vertex_shader_code.cpp -- the limits, the inputs and some instructions of vertex shaders
//
// Every name of a class, a member or a method is invented: the library keeps none.
#include <stddef.h>

#include "vertex_shader.h"

// Says how many registers the version has. Invented name.
int CVertexShader::SetLimits()
{
    unk_6c = 16;
    unk_80 = 16;
    if ((Version & 0xffff) > 0x200) {
        unk_70 = 32;
    } else {
        unk_70 = 12;
    }
    RegisterCount = unk_70;
    unk_7c = 0;
    unk_88 = 0;
    unk_8c = 0;
    if ((Version & 0xffff) < 0x200) {
        unk_74 = 0;
        Traits.bOneAddress = 1;
    } else {
        Traits.bOneAddress = 0;
        unk_74 = 1;
    }
    unk_78 = 0x2000;
    Traits.bit_0 = 0;
    Traits.bListedSwizzles = 0;
    Traits.bit_2 = 0;
    Traits.bit_3 = 0;
    Traits.bit_4 = 0;
    Traits.bit_5 = 0;
    Traits.bit_6 = 1;
    Traits.bit_16 = 0;
    Traits.bit_20 = 0;
    Traits.bWholeColors = 0;
    Traits.bit_24 = 0;
    Traits.bit_26 = 0;
    return S_OK;
}

// Writes the part of a number behind the point, as the old versions allow it: for the first two
// components of a register, or only for the second. Invented name.
int CVertexShader::WriteVertexFraction()
{
    unsigned int i;
    int temporaries[4];
    int result;
    if ((Version & 0xffff) >= 0x200) {
        return WriteTernary(0x13);
    }
    int bTemporaries = 0;
    if (Instruction->OutputCount > Instruction->InputCount) {
        result = GetTemporaries(InstructionIndex, temporaries, 4, NULL, 0);
        if (FAILED(result)) {
            return result;
        }
        result = Write(0x4e, &temporaries[1], 1, Instruction->Inputs, NULL, NULL, 1, 0, 0, 0);
        if (FAILED(result)) {
            return result;
        }
        for (i = 0; i < Instruction->OutputCount; i++) {
            temporaries[i] = temporaries[1];
        }
        result = Write(1, Instruction->Outputs, Instruction->OutputCount, temporaries, NULL,
            NULL, Instruction->OutputCount, 0, 0, 0);
        if (FAILED(result)) {
            return result;
        }
    } else {
        for (unsigned int pass = 0; pass < 2; pass++) {
            for (i = 0; i < Instruction->OutputCount;) {
                unsigned int component = Values[Instruction->Outputs[i]]->Component;

                if (component == 1 && i + 2 < Instruction->OutputCount) {
                    if (pass == 1) {
                        result = Write(0x4e, &Instruction->Outputs[i], 1,
                            &Instruction->Inputs[i], NULL, NULL, 1, 0, 0, 0);
                        if (FAILED(result)) {
                            return result;
                        }
                    }
                    i++;
                    continue;
                }
                if (i + 1 >= Instruction->OutputCount) {
                    if (pass == 0) {
                        if (!bTemporaries) {
                            result = GetTemporaries(InstructionIndex, temporaries, 4, NULL, 0);
                            if (FAILED(result)) {
                                return result;
                            }
                            bTemporaries = 1;
                        }
                        result = Write(0x4e, &temporaries[1], 1, &Instruction->Inputs[i], NULL,
                            NULL, 1, 0, 0, 0);
                        if (FAILED(result)) {
                            return result;
                        }
                        result = Write(1, &Instruction->Outputs[i], 1, &temporaries[1], NULL,
                            NULL, 1, 0, 0, 0);
                        if (FAILED(result)) {
                            return result;
                        }
                    }
                    i++;
                    continue;
                }
                if (component == 0 && Values[Instruction->Outputs[i + 1]]->Component == 1) {
                    if (pass == 1) {
                        result = Write(0x13, &Instruction->Outputs[i], 2,
                            &Instruction->Inputs[i], NULL, NULL, 2, 0, 0, 0);
                        if (FAILED(result)) {
                            return result;
                        }
                    }
                    i += 2;
                    continue;
                }
                if (pass == 0) {
                    if (!bTemporaries) {
                        result = GetTemporaries(InstructionIndex, temporaries, 4, NULL, 0);
                        if (FAILED(result)) {
                            return result;
                        }
                        bTemporaries = 1;
                    }
                    result = Write(0x13, temporaries, 2, &Instruction->Inputs[i], NULL, NULL, 2,
                        0, 0, 0);
                    if (FAILED(result)) {
                        return result;
                    }
                    result = Write(1, &Instruction->Outputs[i], 2, temporaries, NULL, NULL, 2,
                        0, 0, 0);
                    if (FAILED(result)) {
                        return result;
                    }
                }
                i += 2;
            }
        }
    }
    return S_OK;
}
