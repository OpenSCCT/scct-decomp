// vertex_shader.cpp -- the shader compiler's back end for vertex shaders and preshaders
//
// Every name of a class, a member or a method is invented: the library keeps none.
#include <ctype.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "buffer.h"
#include "vertex_shader.h"

extern const char *const VertexUsages[15];                                          // 0x111de638

// Checks that the outputs are scalars or vectors as they must be. Invented name.
int CVertexShader::CheckRegisters()
{
    if (bPreshader) {
        return S_OK;
    }
    unsigned int i;
    int components[4];
    int bFogError = 0;
    int bSizeError = 0;
    int bError = 0;
    CNode *position = NULL;
    memset(components, 0, sizeof(components));
    for (i = 0; i < ValueCount; i++) {
        CCodeValue *value = Values[i];
        if (!(Variables[value->Variable]->Flags & VARIABLE_OUTPUT)) {
            continue;
        }
        unsigned int index = (value->Place >> 16) & 0xffff;
        switch (value->Place & 0xffff) {
        case 5:
            if (index == 0 && value->Component > 0 && !bSizeError) {
                CodeError(this, value->Node, 4540, "PSIZE must be a scalar");
                bSizeError = 1;
                bError = 1;
            }
            break;
        case 12:
            if (index == 0 && value->Component > 0 && !bFogError) {
                CodeError(this, value->Node, 4540, "FOG must be a scalar");
                bFogError = 1;
                bError = 1;
            }
            break;
        case 1:
            if (index == 0) {
                components[value->Component] = 1;
                position = value->Node;
            }
            break;
        }
    }
    unsigned int count = 0;
    for (i = 0; i < 4; i++) {
        if (components[i]) {
            count++;
        }
    }
    if (count != 4) {
        CodeError(this, position, 4541,
            "vertex shader must minimally write all four components of POSITION");
        bError = 1;
    }
    return bError ? E_FAIL : S_OK;
}

// Finds the register of an output. Invented name.
int CVertexShader::GetOutputRegister(CCodeValue *value, unsigned int *reg, unsigned int *type,
    int *bAll)
{
    unsigned int kind = value->Place & 0xffff;
    *reg = (value->Place >> 16) & 0xffff;
    if (bAll) {
        *bAll = 0;
    }
    if (kind == 1) {
        if (*reg != 0) {
            return E_FAIL;
        }
        *type = REGISTER_POSITION_OUTPUT;
        *reg = 0;
    } else if (kind == 5) {
        if (*reg != 0) {
            return E_FAIL;
        }
        *type = REGISTER_POSITION_OUTPUT;
        *reg = 2;
        if (bAll) {
            *bAll = 1;
        }
    } else if (kind == 12) {
        if (*reg != 0) {
            return E_FAIL;
        }
        *type = REGISTER_POSITION_OUTPUT;
        *reg = 1;
        if (bAll) {
            *bAll = 1;
        }
    } else if (kind == 11) {
        if (*reg >= 2) {
            return E_FAIL;
        }
        *type = REGISTER_COLOR_OUTPUT;
    } else if (kind == 6) {
        if (*reg >= 8) {
            return E_FAIL;
        }
        *type = REGISTER_TEXCOORD_OUTPUT;
    } else if (kind == 0xffff) {
        *type = REGISTER_TEMPORARY;
    } else {
        return E_FAIL;
    }
    return S_OK;
}

// Whether an instruction reads more registers of one kind than the version allows, and which
// source is the first too many. Invented name.
int CVertexShader::ReadsTooMuch(CCodeInstruction *instruction, unsigned int *operand)
{
    unsigned int counts[8];
    unsigned int limits[8];
    if (!instruction) {
        return 1;
    }
    if (instruction->IsNothing()) {
        return 0;
    }
    unsigned int count = instruction->Code & CODE_COUNT;
    unsigned int operandCount = instruction->InputCount / count;
    unsigned int operation = instruction->Code & CODE_OPERATION;
    if (operation == 0xf7000000 || operation == 0xf8000000 || operation == 0xf9000000) {
        operandCount = 2;
    }
    if (operandCount > 1) {
        counts[InputVariable] = 0;
        counts[TemporaryVariable] = 0;
        counts[ConstantVariable] = 0;
        limits[InputVariable] = 1;
        limits[TemporaryVariable] = 3;
        limits[ConstantVariable] = 1;
        unsigned int constantCount = 0;
        for (unsigned int i = 0; i < operandCount; i++) {
            CCodeValue *value = Values[instruction->Inputs[i * count]];
            CCodeVariable *variable = Variables[value->Variable];
            unsigned int kind;
            if ((variable->Flags & VARIABLE_CONSTANT) && !(variable->Flags & VARIABLE_SAMPLER)) {
                kind = ConstantVariable;
            } else if ((variable->Flags & VARIABLE_SET)
                && !(variable->Flags & VARIABLE_CONSTANT)) {
                kind = InputVariable;
            } else {
                kind = value->Variable;
            }
            unsigned int j;
            for (j = 0; j < i; j++) {
                CCodeValue *other = Values[instruction->Inputs[j * count]];
                if (value->Variable == other->Variable && value->Address == other->Address
                    && value->Register == other->Register) {
                    break;
                }
            }
            if (j == i && kind < 8) {
                counts[kind]++;
                if (counts[kind] > limits[kind]) {
                    if (operand) {
                        *operand = i;
                    }
                    return 1;
                }
            }
            if ((Version & 0xffff) >= 0x200 && ConstantVariable == kind) {
                constantCount++;
                if (constantCount > 2) {
                    if (operand) {
                        *operand = i;
                    }
                    return 1;
                }
            }
        }
    }
    return 0;
}

// Finds the register of an input. Invented name.
int CVertexShader::GetInputRegister(CCodeValue *value, unsigned int *reg, unsigned int *type)
{
    if ((value->Place & 0xffff) == 0xffff) {
        *type = REGISTER_TEMPORARY;
        *reg = (value->Place >> 16) & 0xffff;
    } else {
        *type = REGISTER_INPUT;
        *reg = value->Register;
    }
    return S_OK;
}

// Notes whether the version can choose a register at run time. Invented name.
int CVertexShader::unk_c_method(int *unk4, int unk8)
{
    bRelativeAddresses = (Version & 0xffff) > 0x100;
    return CShaderTarget::unk_c_method(unk4, unk8);
}

// Writes the length of an instruction into its first token. Invented name.
int CVertexShader::FinishTokens()
{
    if ((Version & 0xffff) >= 0x200) {
        Tokens[FirstToken] |= (TokenCount - FirstToken - 1) << 24;
    }
    return S_OK;
}

// Whether an instruction reads a temporary that is set again before an instruction. Invented name.
int CVertexShader::ReadsLaterTemporary(CCodeInstruction *instruction, unsigned int index)
{
    for (unsigned int i = 0; i < instruction->InputCount; i++) {
        CCodeValue *value = Values[instruction->Inputs[i]];
        if (TemporaryVariable == value->Variable && value->NextWriter < index
            && !Instructions[value->NextWriter]->IsNothing()) {
            return 1;
        }
    }
    return 0;
}

// Writes the token with the version. Invented name.
int CVertexShader::WriteVersion()
{
    int result;
    if (bPreshader) {
        result = WriteToken(Version & 0x7fffffff);
        if (FAILED(result)) {
            return result;
        }
    } else {
        result = WriteToken(Version);
        if (FAILED(result)) {
            return result;
        }
    }
    result = EndInstruction();
    if (FAILED(result)) {
        return result;
    }
    return S_OK;
}

// Writes a logarithm, a rough one if that is enough. Invented name.
int CVertexShader::WriteVertexLogarithm()
{
    unsigned int i;
    for (i = 0; i < Instruction->OutputCount; i++) {
        if (!(Values[Instruction->Outputs[i]]->Flags & 0x2000000)) {
            break;
        }
    }
    return WriteScalar(i == Instruction->OutputCount ? 0x4f : 0xf, Instruction->Outputs,
        Instruction->Inputs, Instruction->OutputCount, Instruction->InputCount, 0, 0);
}

// Loads the address register with a value. Invented name.
int CVertexShader::WriteAddress(unsigned int index)
{
    unsigned int reg;
    unsigned int address;
    unsigned int swizzle;
    CCodeValue *value = Values[index];
    if ((Version & 0xffff) <= 0x100) {
        CodeError(this, Instruction->Node, 4511,
            "relative addressing not supported in vs_1_0 instruction set");
        return E_NOTIMPL;
    }
    int result;
    if (value->Address != -1) {
        result = WriteAddress(value->Address);
        if (FAILED(result)) {
            return result;
        }
    }
    if (AddressValue == index) {
        return S_OK;
    }
    result = BeginInstruction(1);
    if (FAILED(result)) {
        return result;
    }
    result = WriteOutput(0xb0000000, 0x10000);
    if (FAILED(result)) {
        return result;
    }
    result = GetInput(value, &reg, &address);
    if (FAILED(result)) {
        return result;
    }
    result = GetSwizzle((int *)&index, 1, 0x10000, &swizzle);
    if (FAILED(result)) {
        return result;
    }
    result = WriteInput(reg, swizzle, address);
    if (FAILED(result)) {
        return result;
    }
    result = FinishTokens();
    if (FAILED(result)) {
        return result;
    }
    result = EndInstruction();
    if (FAILED(result)) {
        return result;
    }
    AddressValue = index;
    return S_OK;
}

// Writes a register that an instruction reads, and the address register that chooses it.
// Invented name.
int CVertexShader::WriteInput(unsigned int reg, unsigned int swizzle, unsigned int address)
{
    unsigned int token = reg | swizzle;
    int result = WriteOperand(token);
    if (FAILED(result)) {
        return result;
    }
    if ((token & 0x2000) && (Version & 0xffff) >= 0x200) {
        CCodeValue *value = Values[address];
        token = (value->Register & 0x7ff) | 0xb0000000;
        switch (value->Component) {
        case 0:
            token |= 0x000000;
            break;
        case 3:
            token |= 0xff0000;
            break;
        case 2:
            token |= 0xaa0000;
            break;
        case 1:
            token |= 0x550000;
            break;
        }
        WriteOperand(token);
    }
    return S_OK;
}

// Counts the entries of a preshader's constant table. Invented name.
int CVertexShader::GetConstantCount()
{
    if (!bPreshader) {
        return 0;
    }
    return ConstantCount + InputCount + RegisterCount;
}

// Writes the numbers of a constant register, or notes them for the preshader. Invented name.
int CVertexShader::WriteConstant(unsigned int reg, const float *numbers)
{
    char name[32];
    if (!bPreshader) {
        return CShaderTarget::WriteConstant(reg, numbers);
    }
    sprintf(name, "c_$zz%d", reg);
    int result = Registers.Add(name, reg, 1);
    if (FAILED(result)) {
        return result;
    }
    NameEntry *entry = Registers.Find(name);
    entry->bSet = 1;
    memcpy(entry->Numbers, numbers, sizeof(entry->Numbers));
    ConstantCount++;
    return S_OK;
}

// Starts with empty tables. Invented name.
CVertexShader::CVertexShader(int bPreshader)
{
    this->bPreshader = bPreshader;
    InputCount = 0;
    ConstantCount = 0;
}

// Frees the tables. Invented name.
CVertexShader::~CVertexShader()
{
}

// Loads the address register for the current instruction where the version needs it.
// Invented name.
int CVertexShader::WriteAddresses()
{
    if ((Version & 0xffff) >= 0x200) {
        return S_OK;
    }
    if (!(Instruction->Code & CODE_OPERATION)) {
        return S_OK;
    }
    for (unsigned int i = 0; i < Instruction->InputCount; i++) {
        CCodeValue *value = Values[Instruction->Inputs[i]];
        if (value->Address != -1) {
            int result = WriteAddress(value->Address);
            if (FAILED(result)) {
                return result;
            }
            break;
        }
    }
    return S_OK;
}

// Writes a number raised from two, one component at a time where the version wants it. Invented
// name.
int CVertexShader::WriteVertexExponent()
{
    unsigned int i;
    int temporaries[4];
    int result;
    for (i = 0; i < Instruction->OutputCount; i++) {
        if (!(Values[Instruction->Outputs[i]]->Flags & 0x2000000)) {
            break;
        }
    }
    if (i < Instruction->OutputCount) {
        return WriteScalar(0xe, Instruction->Outputs, Instruction->Inputs,
            Instruction->OutputCount, Instruction->InputCount, 0, 0);
    }
    if ((Version & 0xffff) >= 0x200) {
        return WriteScalar(0x4e, Instruction->Outputs, Instruction->Inputs,
            Instruction->OutputCount, Instruction->InputCount, 0, 0);
    }
    int bTemporaries = 0;
    if (Instruction->OutputCount > Instruction->InputCount) {
        result = GetTemporaries(InstructionIndex, temporaries, 4, NULL, 0);
        if (FAILED(result)) {
            return result;
        }
        result = Write(0x4e, &temporaries[2], 1, Instruction->Inputs, NULL, NULL, 1, 0, 0, 0);
        if (FAILED(result)) {
            return result;
        }
        for (i = 0; i < Instruction->OutputCount; i++) {
            temporaries[i] = temporaries[2];
        }
        result = Write(1, Instruction->Outputs, Instruction->OutputCount, temporaries, NULL, NULL,
            Instruction->OutputCount, 0, 0, 0);
        if (FAILED(result)) {
            return result;
        }
    } else {
        for (i = 0; i < Instruction->OutputCount; i++) {
            CCodeValue *output = Values[Instruction->Outputs[i]];
            CCodeValue *value = Values[Instruction->Inputs[i]];
            if ((output->Component == 0 && (value->Flags & VALUE_WHOLE)) || output->Component == 2
                || (output->Component == 3 && (value->Flags & VALUE_NOT_NEGATIVE)
                    && (value->Flags & VALUE_NOT_POSITIVE))) {
                result = Write(0x4e, &Instruction->Outputs[i], 1, &Instruction->Inputs[i], NULL,
                    NULL, 1, 0, 0, 0);
                if (FAILED(result)) {
                    return result;
                }
            } else {
                if (!bTemporaries) {
                    result = GetTemporaries(InstructionIndex, temporaries, 4, NULL, 0);
                    if (FAILED(result)) {
                        return result;
                    }
                    bTemporaries = 1;
                }
                result = Write(0x4e, &temporaries[2], 1, &Instruction->Inputs[i], NULL, NULL, 1, 0,
                    0, 0);
                if (FAILED(result)) {
                    return result;
                }
                result = Write(1, &Instruction->Outputs[i], 1, &temporaries[2], NULL, NULL, 1, 0,
                    0, 0);
                if (FAILED(result)) {
                    return result;
                }
            }
        }
    }
    return S_OK;
}

// Rewrites the program with the instructions that vertex shaders have. Invented name.
int CVertexShader::RewriteInstructions()
{
    unsigned int i;
    int result;
    for (i = 0; i < InstructionCount; i++) {
        InstructionIndex = i;
        Instruction = Instructions[i];
        if (!unk_6db863()) {
            BeginTokens();
        }
    }
    for (i = 0; i < InstructionCount; i++) {
        InstructionIndex = i;
        Instruction = Instructions[i];
        switch (Instruction->Code & CODE_OPERATION) {
        case CODE_UNARY_11:
            result = unk_6e7b15();
            break;
        case CODE_UNARY_16:
            result = JoinRoot();
            break;
        case CODE_BINARY_21:
            if ((Version & 0xffff) < 0x200) {
                continue;
            }
            result = JoinAbsolute();
            break;
        case CODE_BINARY_24:
            if ((Version & 0xffff) >= 0x200) {
                JoinBlend();
            }
            result = JoinExpandedSum();
            break;
        case CODE_BINARY_25:
            result = JoinProductSum();
            break;
        case CODE_DOT:
            result = unk_6d9869();
            break;
        default:
            continue;
        }
        if (FAILED(result)) {
            return result;
        }
    }
    BeginTokens();
    MergeUses();
    for (i = 0; i < InstructionCount; i++) {
        InstructionIndex = i;
        Instruction = Instructions[i];
        switch (Instruction->Code & CODE_OPERATION) {
        case CODE_UNARY_12:
        case CODE_UNARY_14:
        case CODE_UNARY_15:
        case CODE_DOT:
        case 0xf3000000:
        case 0xf4000000:
            result = JoinMove();
            break;
        case 0xf5000000:
            if ((Version & 0xffff) >= 0x200) {
                result = JoinProducts();
            } else {
                result = S_FALSE;
            }
            break;
        default:
            continue;
        }
        if (FAILED(result)) {
            return result;
        }
    }
    return S_OK;
}

// Writes every instruction of the program. Invented name.
int CVertexShader::WriteInstructions()
{
    for (unsigned int i = 0; i < InstructionCount; i++) {
        InstructionIndex = i;
        Instruction = Instructions[i];
        CNode *node = Instruction->Node;
        if (node && node->Kind == 12) {
            Source = &((CNodeExpression *)node)->Token;
        }
        int result = WriteAddresses();
        if (FAILED(result)) {
            return result;
        }
        switch (Instruction->Code & CODE_OPERATION) {
        case CODE_NOTHING:
            result = WriteNothing();
            break;
        case CODE_MOVE:
            result = WriteMove();
            break;
        case CODE_UNARY_11:
            result = WriteNegation();
            break;
        case CODE_UNARY_12:
            result = WriteReciprocal();
            break;
        case CODE_UNARY_13:
            result = WriteVertexFraction();
            break;
        case CODE_UNARY_14:
            result = WriteVertexExponent();
            break;
        case CODE_UNARY_15:
            result = WriteVertexLogarithm();
            break;
        case CODE_UNARY_16:
            result = WriteRoot();
            break;
        case CODE_BINARY_20:
            result = WriteSmaller();
            break;
        case CODE_BINARY_21:
            result = WriteLarger();
            break;
        case CODE_BINARY_22:
            result = WriteIsLess();
            break;
        case CODE_BINARY_23:
            result = WriteIsNotLess();
            break;
        case CODE_BINARY_24:
            result = WriteAddition();
            break;
        case CODE_BINARY_25:
            result = WriteProduct();
            break;
        case CODE_DOT:
            result = WriteDot();
            break;
        case CODE_SPECIAL_33:
            result = WriteLighting();
            break;
        case 0xf0000000:
            result = WriteAbsolute();
            break;
        case 0xf1000000:
            result = WriteBlend();
            break;
        case 0xf2000000:
            result = WriteNormalize();
            break;
        case 0xf3000000:
        case 0xf4000000:
            result = WriteReciprocalRoot();
            break;
        case 0xf5000000:
        case 0xf6000000:
            result = WriteSum();
            break;
        case 0xf7000000:
        case 0xf8000000:
        case 0xf9000000:
            result = WriteMatrix();
            break;
        case 0xfb000000:
            result = WriteDistance();
            break;
        default:
            result = E_NOTIMPL;
            break;
        }
        if (result == E_NOTIMPL) {
            CodeError(this, Instruction->Node, 4532,
                "cannot map expression to vertex shader instruction set");
            return E_NOTIMPL;
        }
    }
    return S_OK;
}

// Finds out which input or output of the hardware a semantic names. In a preshader the registers
// have names of their own. Invented name.
int CVertexShader::ParseSemantic(CCodeValue *value, int bDeclared)
{
    int bInvalid = 0;
    unsigned int usage = 0;
    int bDeprecated = 0;
    unsigned int number;
    if (value->Place != -1) {
        return S_OK;
    }
    if (!value->Semantic) {
        value->Place = 0;
        return S_OK;
    }
    const char *text = ((CNodeToken *)value->Semantic)->Token.Name;
    if (bPreshader && strlen(text) > 2 && memcmp("r_", text, 2) == 0) {
        if (value->SemanticOffset > 4) {
            CodeError(this, value->Semantic, 4543,
                "multi-register semantics are not allowed in fragments '%s'", text);
            bInvalid = 1;
        }
        NameEntry *entry = Registers.Find(text);
        if (!entry) {
            int result = Registers.Add(text, RegisterCount, 1);
            if (FAILED(result)) {
                return result;
            }
            number = RegisterCount++;
        } else {
            number = entry->Register;
        }
        usage = 0xffff;
    } else {
        char name[32];
        strncpy(name, ((CNodeToken *)value->Semantic)->Token.Name, 32);
        char *end = name;
        while (*end && isalpha(*end)) {
            end++;
        }
        if (*end) {
            number = atoi(end);
        } else {
            number = 0;
        }
        if (*end) {
            *end++ = 0;
        }
        while (*end && isdigit(*end)) {
            end++;
        }
        if (*end) {
            number = 0xffffffff;
        } else {
            number += value->SemanticOffset >> 2;
        }
        if ((Variables[value->Variable]->Flags & VARIABLE_SET)
            && !(Variables[value->Variable]->Flags & VARIABLE_CONSTANT)) {
            if (_stricmp(name, "position") == 0) {
                usage = 1;
                bInvalid = number >= 16;
            } else if (_stricmp(name, "blendweight") == 0) {
                usage = 2;
                bInvalid = number >= 16;
            } else if (_stricmp(name, "blendindices") == 0) {
                usage = 3;
                bInvalid = number >= 16;
            } else if (_stricmp(name, "normal") == 0) {
                usage = 4;
                bInvalid = number >= 16;
            } else if (_stricmp(name, "psize") == 0) {
                usage = 5;
                bInvalid = number >= 16;
            } else if (_stricmp(name, "texcoord") == 0) {
                usage = 6;
                bInvalid = number >= 16;
            } else if (_stricmp(name, "tangent") == 0) {
                usage = 7;
                bInvalid = number >= 16;
            } else if (_stricmp(name, "binormal") == 0) {
                usage = 8;
                bInvalid = number >= 16;
            } else if (_stricmp(name, "positiont") == 0) {
                usage = 10;
                bInvalid = number >= 16 || number == 0;
            } else if (_stricmp(name, "color") == 0) {
                usage = 11;
                bInvalid = number >= 16;
            } else if (_stricmp(name, "fog") == 0) {
                usage = 12;
                bInvalid = number >= 16;
            } else if (_stricmp(name, "depth") == 0) {
                usage = 13;
                bInvalid = number >= 16;
            } else if (_stricmp(name, "sample") == 0) {
                usage = 14;
                bInvalid = number >= 16;
            } else if (_stricmp(name, "diffuse") == 0) {
                usage = 11;
                bInvalid = number >= 1;
                bDeprecated = 1;
                if (!bInvalid) {
                    number = 0;
                }
            } else if (_stricmp(name, "specular") == 0) {
                usage = 11;
                bInvalid = number >= 1;
                bDeprecated = 1;
                if (!bInvalid) {
                    number = 1;
                }
            } else {
                usage = 0;
                bInvalid = 1;
            }
            if (!bDeclared || !value->Component) {
                if (bInvalid) {
                    CodeError(this, value->Semantic, 4502, "invalid input semantic '%s%d'",
                        name, number);
                    bInvalid = 1;
                } else if (bDeprecated) {
                    CodeWarning(this, value->Semantic, 4705,
                        "input semantic '%s' has been deprecated; use '%s%d' instead", name,
                        VertexUsages[usage], number);
                }
            }
        } else if (Variables[value->Variable]->Flags & VARIABLE_OUTPUT) {
            if (_stricmp(name, "position") == 0) {
                usage = 1;
                bInvalid = number >= 1;
            } else if (_stricmp(name, "psize") == 0) {
                usage = 5;
                bInvalid = number >= 1;
            } else if (_stricmp(name, "texcoord") == 0) {
                usage = 6;
                bInvalid = number >= 8;
            } else if (_stricmp(name, "color") == 0) {
                usage = 11;
                bInvalid = number >= 2;
            } else if (_stricmp(name, "fog") == 0) {
                usage = 12;
                bInvalid = number >= 1;
            } else if (_stricmp(name, "diffuse") == 0) {
                usage = 11;
                bInvalid = number >= 1;
                bDeprecated = 1;
                if (!bInvalid) {
                    number = 0;
                }
            } else if (_stricmp(name, "specular") == 0) {
                usage = 11;
                bInvalid = number >= 1;
                bDeprecated = 1;
                if (!bInvalid) {
                    number = 1;
                }
            } else {
                usage = 0;
                bInvalid = 1;
            }
            if (!bDeclared || !value->Component) {
                if (bInvalid) {
                    CodeError(this, value->Semantic, 4502, "invalid output semantic '%s%d'",
                        name, number);
                    bInvalid = 1;
                } else if (bDeprecated) {
                    CodeWarning(this, value->Semantic, 4706,
                        "output semantic '%s' has been deprecated; use '%s%d' instead", name,
                        VertexUsages[usage], number);
                }
            }
        }
        if (!usage) {
            bInvalid = 1;
        }
    }
    if (number > 0xffff) {
        bInvalid = 1;
    }
    value->Place = (number << 16) | (usage & 0xffff);
    return bInvalid ? E_FAIL : S_OK;
}

// Writes the declaration of an input. A preshader keeps its names instead. Invented name.
int CVertexShader::DeclareInput(CCodeValue *value, unsigned int *reg)
{
    unsigned int usage = value->Place & 0xffff;
    unsigned int number = (value->Place >> 16) & 0xffff;
    int result;
    if (bPreshader) {
        if (value->Place != -1) {
            if (usage != 0xffff) {
                char name[32];
                _snprintf(name, 32, "v_%s%d", VertexUsages[usage], number);
                name[31] = 0;
                result = Inputs.Add(name, value->Register, 1);
                if (FAILED(result)) {
                    return result;
                }
                InputCount++;
                if ((CompileFlags & COMPILE_DEBUG) && value->Node
                    && value->Node->Kind == NODE_DECLARATION) {
                    CNode *declared = ((CNodeDeclaration *)value->Node)->Name;
                    if (declared->Kind == NODE_TOKEN) {
                        const char *text = ((CNodeToken *)declared)->Token.Name;
                        char *longer = new char[strlen(text) + 3];
                        if (!longer) {
                            return E_OUTOFMEMORY;
                        }
                        sprintf(longer, "n_%s", ((CNodeToken *)declared)->Token.Name);
                        result = Inputs.Add(longer, value->Register, 1);
                        delete longer;
                        if (FAILED(result)) {
                            return result;
                        }
                        InputCount++;
                    }
                }
            }
            if (reg) {
                *reg = value->Place;
            }
        }
    } else {
        unsigned int token;
        switch (usage) {
        case 1:
            token = 0;
            break;
        case 2:
            token = 1;
            break;
        case 3:
            token = 2;
            break;
        case 4:
            token = 3;
            break;
        case 5:
            token = 4;
            break;
        case 6:
            token = 5;
            break;
        case 7:
            token = 6;
            break;
        case 8:
            token = 7;
            break;
        case 9:
            if (number) {
                return E_FAIL;
            }
            token = 8;
            break;
        case 10:
            token = 9;
            break;
        case 11:
            token = 10;
            break;
        case 12:
            token = 11;
            break;
        case 13:
            token = 12;
            break;
        case 14:
            token = 13;
            break;
        default:
            return E_FAIL;
        }
        if (number > 15) {
            return E_FAIL;
        }
        token |= 0x80000000 | (number << 16);
        result = BeginInstruction(0x1f);
        if (FAILED(result)) {
            return result;
        }
        result = WriteToken(token);
        if (FAILED(result)) {
            return result;
        }
        if (CompileFlags & COMPILE_DEBUG) {
            int values[4];
            unsigned int written;
            unsigned int count = 0;
            memset(values, 0xff, sizeof(values));
            for (unsigned int i = 0; i < ValueCount; i++) {
                CCodeValue *other = Values[i];
                if (value->Variable == other->Variable && value->Address == other->Address
                    && value->Register == other->Register) {
                    values[other->Component] = i;
                }
            }
            for (i = 0; i < 4; i++) {
                if (values[i] != -1) {
                    values[count++] = values[i];
                }
            }
            result = GetWriteMask(values, count, &written, 1);
            if (FAILED(result)) {
                return result;
            }
        }
        unsigned int index;
        unsigned int type;
        result = GetInputRegister(value, &index, &type);
        if (FAILED(result)) {
            return result;
        }
        result = WriteOutput(RegisterToken(type, index), 0xf0000);
        if (FAILED(result)) {
            return result;
        }
        result = FinishTokens();
        if (FAILED(result)) {
            return result;
        }
        result = EndInstruction();
        if (FAILED(result)) {
            return result;
        }
        if (reg) {
            *reg = token;
        }
    }
    return S_OK;
}
