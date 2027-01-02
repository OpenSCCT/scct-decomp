// effect_shader.cpp -- the shader compiler's back end for the expressions of an effect
//
// Every name of a class, a member or a method is invented: the library keeps none.
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#include "buffer.h"
#include "effect_shader.h"
#include "preshader.h"
#include "target_comments.h"

// VIEW: part of CEffectShader, to be joined with effect_shader.h
class CEffectWriter : public CEffectShader {
public:
    int WriteUses(unsigned int index, unsigned int total);
    int WriteVariableKind(CCodeValue *value);
    int WriteNumber(double number);
};

// An expression has no name yet.
CEffectShader::CEffectShader()
{
    unk_10c = 0;
}

// An expression may use 64 registers of each kind and 8192 constants.
int CEffectShader::SetLimits()
{
    unk_74 = 0;
    unk_6c = 64;
    unk_70 = 64;
    unk_78 = 0x2000;
    Flags = Flags & ~3 | 0x100;
    return 0;
}

// Gives a value its place: a running number in an effect, otherwise what its semantic says.
int CEffectShader::ParseSemantic(CCodeValue *value, int bDeclared)
{
    char name[32];
    int bInvalid;
    unsigned int number = 0;
    unsigned int usage = 0;
    if ((Version & VERSION_KIND) == (VERSION_EFFECT & VERSION_KIND)) {
        if (value->Place == -1) {
            value->Place = unk_10c++;
        }
        return 0;
    }
    if (value->Place != -1) {
        return 0;
    }
    strncpy(name, ((CNodeToken *)value->Semantic)->Token.Name, 32);
    char *end = name;
    while (*end && isalpha(*end)) {
        end++;
    }
    number = *end ? atoi(end) : 0;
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
    CCodeVariable *variable = Variables[value->Variable];
    if ((variable->Flags & VARIABLE_SET) && !(variable->Flags & VARIABLE_CONSTANT)) {
        if (_stricmp(name, "position") == 0) {
            usage = 2;
            bInvalid = number >= 1;
        } else if (_stricmp(name, "psize") == 0) {
            usage = 3;
            bInvalid = number >= 1;
        } else {
            usage = 0;
            bInvalid = 1;
        }
        if (bInvalid && !value->Component) {
            CodeError(this, value->Semantic, 4502, "invalid reference to input semantic '%s%d'",
                name, number);
        }
    } else if (variable->Flags & VARIABLE_OUTPUT) {
        if (_stricmp(name, "color") == 0) {
            usage = 1;
            bInvalid = number >= 1;
        } else {
            usage = 0;
            bInvalid = 1;
        }
        if (bInvalid && !value->Component) {
            CodeError(this, value->Semantic, 4502, "invalid reference to output semantic '%s%d'",
                name, number);
        }
    }
    if (!usage) {
        bInvalid = 1;
    }
    if (number > 0xffff) {
        bInvalid = 1;
    }
    value->Place = (0xffffff00 | number) << 8 | (usage & 0xff);
    return bInvalid ? 0x80004005 : 0;
}

// Writes the instructions that set a value, the first one first, and counts them in a token. An invented name.
int CEffectWriter::WriteUses(unsigned int index, unsigned int total)
{
    CCodeValue *value = Values[index];
    if (value->Address != -1 && WriteUses(value->Address, total) < 0) {
        return 0x8007000e;
    }
    if (WriteToken(value->Variable) < 0) {
        return 0x8007000e;
    }
    if (WriteToken(value->Component + value->Register * 4) < 0) {
        return 0x8007000e;
    }
    Tokens[total]++;
    return 0;
}

// Writes the number that stands for the kind of a value's variable. An invented name.
int CEffectWriter::WriteVariableKind(CCodeValue *value)
{
    unsigned int flags = Variables[value->Variable]->Flags;
    if (0 != (flags & VARIABLE_LITERAL)) {
        return WriteToken(1);
    }
    if (0 != (flags & VARIABLE_CONSTANT) && 0 != (flags & VARIABLE_SAMPLER)) {
        return WriteToken(7);
    }
    if (0 != (flags & VARIABLE_CONSTANT)) {
        return WriteToken(2);
    }
    if (0 != (flags & VARIABLE_SET)) {
        return WriteToken(3);
    }
    if (0 != (flags & VARIABLE_OUTPUT)) {
        return WriteToken(4);
    }
    if (0 != (flags & VARIABLE_READ) && 0 != (flags & VARIABLE_WRITE)) {
        return WriteToken(5);
    }
    if (0 != (flags & VARIABLE_WRITE) && 0 != (flags & VARIABLE_ADDRESS)) {
        return WriteToken(6);
    }
    return 0x80004005;
}

// Writes a number of eight bytes. An invented name.
int CEffectWriter::WriteNumber(double number)
{
    int result = ReserveTokens(2);
    if (result < 0) {
        return result;
    }
    memcpy(&Tokens[TokenCount], &number, sizeof(number));
    TokenCount += 2;
    return 0;
}

// Turns the program into tokens: a table of its constants, its numbers and its instructions.
int CEffectShader::unk_c_method(int *unk4, int unk8)
{
    CEffectWriter *writer = (CEffectWriter *)this;
    double *numbers = 0;
    unsigned int literalCount;
    unsigned int temporaryCount;
    unsigned int start;
    unsigned int uses;
    unsigned int i;
    unsigned int j;
    int result;
    if (FAILED(result = CShaderCompiler::unk_c_method(unk4, unk8))) {
        goto done;
    }
    literalCount = 0;
    temporaryCount = 0;
    for (i = 0; i < ValueCount; i++) {
        CCodeValue *value = Values[i];
        if (LiteralVariable == value->Variable && value->Register + 1 > literalCount) {
            literalCount = value->Register + 1;
        } else if (TemporaryVariable == value->Variable && value->Register + 1 > temporaryCount) {
            temporaryCount = value->Register + 1;
        }
    }
    numbers = new double[literalCount * 4];
    if (!numbers) {
        result = E_OUTOFMEMORY;
        goto done;
    }
    if (temporaryCount > 64) {
        goto done;
    }
    memset(numbers, 0, literalCount * 4 * sizeof(double));
    for (i = 0; i < ValueCount; i++) {
        CCodeValue *value = Values[i];
        if (LiteralVariable == value->Variable && value->Address == -1) {
            numbers[value->Component + value->Register * 4] = value->Number;
        }
        if (Version == VERSION_TEXTURE) {
            if (InputVariable == value->Variable) {
                if (value->Register > 1) {
                    CodeError(this, 0, 4500, "too many arguments to target TX");
                    goto done;
                }
                if ((value->Place & 0xff) == 2) {
                    value->Register = 0;
                } else if ((value->Place & 0xff) == 3) {
                    value->Register = 1;
                }
            }
            if (OutputVariable == value->Variable && value->Register > 0) {
                CodeError(this, 0, 4500, "too many outputs to target TX");
                goto done;
            }
        }
    }
    if (FAILED(result = WriteToken(Version))) {
        goto done;
    }
    if (FAILED(result = ((CCommentTarget *)this)->WriteConstantTable())) {
        goto done;
    }
    if (FAILED(result = WriteToken(CommentToken(literalCount * 8 + 2)))) {
        goto done;
    }
    if (FAILED(result = WriteToken(COMMENT_CLIT))) {
        goto done;
    }
    literalCount *= 4;
    if (FAILED(result = WriteToken(literalCount))) {
        goto done;
    }
    for (i = 0; i < literalCount; i++) {
        if (FAILED(result = writer->WriteNumber(numbers[i]))) {
            goto done;
        }
    }
    start = TokenCount;
    if (FAILED(result = WriteToken(0))) {
        goto done;
    }
    if (FAILED(result = WriteToken(COMMENT_FXLC))) {
        goto done;
    }
    if (FAILED(result = WriteToken(InstructionCount))) {
        goto done;
    }
    for (i = 0; i < InstructionCount; i++) {
        if (FAILED(result = WriteToken(Instructions[i]->Code))) {
            goto done;
        }
        if (FAILED(result = WriteToken(Instructions[i]->InputCount))) {
            goto done;
        }
        if (FAILED(result = WriteToken(Instructions[i]->OutputCount))) {
            goto done;
        }
        Tokens[start] += 3;
        for (j = 0; j < Instructions[i]->InputCount; j++) {
            CCodeValue *value = Values[Instructions[i]->Inputs[j]];
            uses = TokenCount;
            if (FAILED(result = WriteToken(0))) {
                goto done;
            }
            if (value->Address != -1 && FAILED(result = writer->WriteUses(value->Address, uses))) {
                goto done;
            }
            if (FAILED(result = writer->WriteVariableKind(value))) {
                goto done;
            }
            if (FAILED(result = WriteToken(value->Component + value->Register * 4))) {
                goto done;
            }
            Tokens[start] += Tokens[uses] * 2 + 3;
        }
        for (j = 0; j < Instructions[i]->OutputCount; j++) {
            CCodeValue *value = Values[Instructions[i]->Outputs[j]];
            uses = TokenCount;
            if (FAILED(result = WriteToken(0))) {
                goto done;
            }
            if (value->Address != -1 && FAILED(result = writer->WriteUses(value->Address, uses))) {
                goto done;
            }
            if (FAILED(result = writer->WriteVariableKind(value))) {
                goto done;
            }
            if (FAILED(result = WriteToken(value->Component + value->Register * 4))) {
                goto done;
            }
            Tokens[start] += Tokens[uses] * 2 + 3;
        }
    }
    if (FAILED(result = WriteToken(0xf0f0f0f0))) {
        goto done;
    }
    if (FAILED(result = WriteToken(0x0f0f0f0f))) {
        goto done;
    }
    Tokens[start] = CommentToken(Tokens[start] + 4);
    if (FAILED(result = WriteToken(0x0000ffff))) {
        goto done;
    }
    if (unk4) {
        ID3DXBuffer *buffer;
        if (FAILED(result = D3DXCreateBuffer(TokenCount * sizeof(unsigned int), &buffer))) {
            goto done;
        }
        memcpy(buffer->GetBufferPointer(), Tokens, TokenCount * sizeof(unsigned int));
        *unk4 = (int)buffer;
    }
    result = S_OK;
done:
    delete[] numbers;
    return result;
}
