// shader_registers.cpp -- how the shader compiler's back ends write the operands of an instruction
//
// Every name of a class, a member or a method is invented: the library keeps none.
#include <stddef.h>
#include <string.h>

#include "buffer.h"
#include "shader_target.h"

// Finds the register that an instruction sets. Invented name.
int CShaderTarget::GetOutput(CCodeValue *value, unsigned int *token, int *bAll)
{
    unsigned int type = 0;
    unsigned int reg = 0;
    if (bAll) {
        *bAll = 0;
    }
    if (TemporaryVariable == value->Variable) {
        type = REGISTER_TEMPORARY;
        reg = value->Register;
        if (reg >= unk_70) {
            CodeError(this, Instruction->Node, 4505, "maximum temp register index exceeded");
            return E_INVALID_REGISTER;
        }
        if (unk_8c && reg >= unk_8c) {
            reg -= unk_8c;
            type = REGISTER_TEXTURE;
        }
    } else if (AddressVariable == value->Variable) {
        type = REGISTER_TEXTURE;
        reg = value->Register;
        if (reg >= 1) {
            CodeError(this, Instruction->Node, 4508, "maximum address register index exceeded");
            return E_INVALID_REGISTER;
        }
    } else if (OutputVariable == value->Variable) {
        if (FAILED(GetOutputRegister(value, &reg, &type, bAll))) {
            return E_FAIL;
        }
    } else {
        CodeError(this, NULL, 0, "internal error: unexpected output register type");
        return E_FAIL;
    }
    *token = RegisterToken(type, reg);
    return S_OK;
}

// Finds the components that an instruction sets, and how the result is changed. Invented name.
int CShaderTarget::GetWriteMask(int *values, unsigned int count, unsigned int *mask, int bAll)
{
    unsigned int i;
    unsigned int components = 0;
    unsigned int modifier = 0;
    unsigned int flags = Values[values[0]]->Modifiers;
    if (flags & 0x400) {
        modifier = 0x1000000;
    } else if (flags & 0x800) {
        modifier = 0x2000000;
    } else if (flags & 0x1000) {
        modifier = 0x3000000;
    } else if (flags & 0x2000) {
        modifier = 0xf000000;
    } else if (flags & 0x4000) {
        modifier = 0xe000000;
    } else if (flags & 0x8000) {
        modifier = 0xd000000;
    }
    if (flags & 0x200) {
        modifier |= 0x100000;
    }
    if (bAll) {
        components = 0xf0000;
    } else {
        for (i = 0; i < count; i++) {
            unsigned int component = 0;
            switch (Values[values[i]]->Component) {
            case 0:
                component = 0x10000;
                break;
            case 1:
                component = 0x20000;
                break;
            case 2:
                component = 0x40000;
                break;
            case 3:
                component = 0x80000;
                break;
            }
            if (components & component) {
                CodeError(this, Instruction->Node, 4821,
                    "internal error: overlapping output writes");
            }
            components |= component;
        }
    }
    if (Flags & 0x400000) {
        if (!(components & 0x80000)) {
            components = 0x70000;
        } else if (components & 0x70000) {
            components = 0xf0000;
        }
    }
    if ((CompileFlags & COMPILE_DEBUG) && Records) {
        for (i = 0; i < count; i++) {
            Records[RecordCount - 1].Outputs[i] = values[i];
        }
    }
    *mask = modifier | components;
    return S_OK;
}

// Finds a register that an instruction reads, and the value that chooses it at run time.
// Invented name.
int CShaderTarget::GetInput(CCodeValue *value, unsigned int *token, unsigned int *address)
{
    unsigned int type;
    unsigned int reg;
    unsigned int modifier;
    CCodeVariable *variable = Variables[value->Variable];
    if (TemporaryVariable == value->Variable) {
        type = REGISTER_TEMPORARY;
        reg = value->Register;
        if (reg >= unk_70) {
            CodeError(this, Instruction->Node, 4505, "maximum temp register index exceeded");
            return E_INVALID_REGISTER;
        }
        if (unk_8c && reg >= unk_8c) {
            reg -= unk_8c;
            type = REGISTER_TEXTURE;
        }
    } else if ((variable->Flags & VARIABLE_SET) && !(variable->Flags & VARIABLE_CONSTANT)) {
        int result = GetInputRegister(value, &reg, &type);
        if (FAILED(result)) {
            return result;
        }
    } else if ((variable->Flags & VARIABLE_CONSTANT) && !(variable->Flags & VARIABLE_SAMPLER)) {
        reg = value->Register;
        if (reg >= unk_78) {
            CodeError(this, Instruction->Node, 4507, "maximum constant register index exceeded");
            return E_INVALID_REGISTER;
        }
        if (reg < 0x800) {
            type = 2;
        } else if (reg < 0x1000) {
            type = 11;
        } else if (reg < 0x1800) {
            type = 12;
        } else {
            type = 13;
        }
        reg &= 0x7ff;
    } else if (variable->Flags & VARIABLE_SAMPLER) {
        type = REGISTER_SAMPLER;
        reg = value->Register;
        if (reg >= unk_88) {
            CodeError(this, Instruction->Node, 4505, "maximum sampler register index exceeded");
            return E_INVALID_REGISTER;
        }
    } else {
        CodeError(this, NULL, 0, "internal error: unexpected input register type");
        return E_FAIL;
    }
    modifier = 0;
    if ((value->Modifiers & 0xf0000) == 0x80000) {
        modifier = 0x1000000;
    } else if ((value->Modifiers & 0xf0000) == 0x20000) {
        modifier = 0x2000000;
    } else if ((value->Modifiers & 0xf0000) == 0xa0000) {
        modifier = 0x3000000;
    } else if ((value->Modifiers & 0xf0000) == 0x60000) {
        modifier = 0x4000000;
    } else if ((value->Modifiers & 0xf0000) == 0xe0000) {
        modifier = 0x5000000;
    } else if ((value->Modifiers & 0xf0000) == 0x10000) {
        modifier = 0x6000000;
    } else if ((value->Modifiers & 0xf0000) == 0x40000) {
        modifier = 0x7000000;
    } else if ((value->Modifiers & 0xf0000) == 0xc0000) {
        modifier = 0x8000000;
    }
    *token = RegisterToken(type, reg) | modifier;
    *address = value->Address;
    if (value->Address != -1) {
        if (!bRelativeAddresses) {
            CodeError(this, Instruction->Node, 4511, "target does not support relative addressing");
            return E_FAIL;
        }
        *token |= 0x2000;
    }
    return S_OK;
}

// Finds which component of a register each component of the result reads. Invented name.
int CShaderTarget::GetSwizzle(int *values, unsigned int count, unsigned int mask,
    unsigned int *swizzle)
{
    int places[4];
    int components[4];
    unsigned int i;
    unsigned int placeCount = 0;
    if (mask & 0x10000) {
        places[placeCount++] = 0;
    }
    if (mask & 0x20000) {
        places[placeCount++] = 1;
    }
    if (mask & 0x40000) {
        places[placeCount++] = 2;
    }
    if (mask & 0x80000) {
        places[placeCount++] = 3;
    }
    if (count > placeCount) {
        count = placeCount;
    }
    for (i = 0; i < count; i++) {
        if (Values[values[0]]->Component != Values[values[i]]->Component) {
            break;
        }
    }
    if (i < count) {
        for (i = 0; i < 4; i++) {
            components[i] = i;
        }
    } else {
        for (i = 0; i < 4; i++) {
            components[i] = Values[values[0]]->Component;
        }
    }
    for (i = 0; i < count; i++) {
        components[places[i]] = Values[values[i]]->Component;
    }
    unsigned int token = 0;
    for (i = 0; i < 4; i++) {
        token |= components[i] << (i * 2 + 16);
    }
    *swizzle = token;
    return S_OK;
}

// Makes values for a register that no value holds at an instruction. Invented name.
int CShaderTarget::GetTemporaries(unsigned int instruction, int *values, unsigned int count,
    const unsigned int *excluded, unsigned int excludedCount)
{
    int result;
    unsigned int *uses = NULL;
    unsigned int i;
    unsigned int j;
    int bExcluded = 0;
    for (i = 0; i < excludedCount; i++) {
        if (TemporaryRegister == excluded[i]) {
            bExcluded = 1;
        }
    }
    if (TemporaryUse <= instruction || bExcluded) {
        memset(Temporaries, 0xff, sizeof(Temporaries));
        uses = new unsigned int[unk_70];
        if (!uses) {
            goto fail;
        }
        memset(uses, 0xff, unk_70 * sizeof(unsigned int));
        for (i = 0; i < ValueCount; i++) {
            CCodeValue *value = Values[i];
            if (TemporaryVariable == value->Variable && value->Address == -1
                && value->Register < unk_70) {
                if (value->Instruction < instruction && value->LastUse >= instruction) {
                    uses[value->Register] = 0;
                }
                if (value->Instruction >= instruction
                    && value->Instruction < uses[value->Register]) {
                    uses[value->Register] = value->Instruction;
                }
            }
        }
        TemporaryRegister = 0;
        TemporaryUse = 0;
        for (i = 0; i < unk_70; i++) {
            for (j = 0; j < excludedCount; j++) {
                if (i == excluded[j]) {
                    break;
                }
            }
            if (j >= excludedCount && TemporaryUse < uses[i]) {
                TemporaryRegister = i;
                TemporaryUse = uses[i];
            }
        }
        if (TemporaryUse <= instruction) {
            TemporaryUse = -1;
            TemporaryRegister = unk_70;
        }
    }
    if (count == 1) {
        j = 3;
    } else {
        j = 0;
    }
    for (i = 0; i < count; j++, i++) {
        if (Temporaries[j] != -1) {
            Values[Temporaries[j]]->NextWriter = instruction;
        }
        Temporaries[j] = AddValue(TemporaryVariable, TemporaryRegister, j, 0.0);
        if (Temporaries[j] == -1) {
            goto fail;
        }
        CCodeValue *value = Values[Temporaries[j]];
        value->Modifiers = 0;
        value->Index = 0;
        value->Instruction = instruction;
        value->NextWriter = TemporaryUse;
        value->FirstUse = instruction;
        value->LastUse = instruction;
        value->UseCount = 1;
        if (values) {
            values[i] = Temporaries[j];
        }
    }
    result = S_OK;
done:
    delete[] uses;
    return result;
fail:
    result = E_OUTOFMEMORY;
    goto done;
}
