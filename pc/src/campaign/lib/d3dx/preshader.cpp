// preshader.cpp -- D3DX 9: runs the part of an effect's shader that needs no vertex or pixel
//
// A small program of its own stands in a comment of the shader. It works on numbers of 64 bits.
// The names are invented where no other source is given. Those of the instructions follow the names of
// the shader instructions that do the same.

#include <math.h>
#include <string.h>
#include "math_types.h"
#include "../../core/windows_com.h"
#include "preshader.h"

// Where an operand lies.
enum PreshaderOperand {
    OPERAND_LITERAL = 1,
    OPERAND_INPUT = 2,
    OPERAND_CONSTANT = 3,
    OPERAND_OUTPUT = 4,
    OPERAND_TEMPORARY = 5,
    OPERAND_FLOAT_OUTPUT = 7
};

// What an instruction does: the highest byte of its first word.
enum PreshaderInstruction {
    PRESHADER_MOV = 0x10000000,
    PRESHADER_NEG = 0x11000000,
    PRESHADER_RCP = 0x12000000,
    PRESHADER_FRC = 0x13000000,
    PRESHADER_EXP = 0x14000000,
    PRESHADER_LOG = 0x15000000,
    PRESHADER_RSQ = 0x16000000,
    PRESHADER_SIN = 0x17000000,
    PRESHADER_COS = 0x18000000,
    PRESHADER_ASIN = 0x19000000,
    PRESHADER_ACOS = 0x1a000000,
    PRESHADER_ATAN = 0x1b000000,
    PRESHADER_MIN = 0x20000000,
    PRESHADER_MAX = 0x21000000,
    PRESHADER_LT = 0x22000000,
    PRESHADER_GE = 0x23000000,
    PRESHADER_ADD = 0x24000000,
    PRESHADER_MUL = 0x25000000,
    PRESHADER_ATAN2 = 0x26000000,
    PRESHADER_DOT = 0x30000000,
    PRESHADER_NOISE = 0x35000000,
    PRESHADER_INSTRUCTION_MASK = 0xff000000
};

// PreshaderMov: copies.
static void PreshaderMov(UINT inCount, UINT outCount, const double **in, double *out)
{
    for (UINT i = 0; i < inCount; i++) {
        memcpy(&out[i], in[i], sizeof(double));
    }
}

// PreshaderNeg: the numbers with the other sign.
static void PreshaderNeg(UINT inCount, UINT outCount, const double **in, double *out)
{
    for (UINT i = 0; i < inCount; i++) {
        out[i] = -*in[i];
    }
}

// PreshaderRcp: reciprocals.
static void PreshaderRcp(UINT inCount, UINT outCount, const double **in, double *out)
{
    for (UINT i = 0; i < inCount; i++) {
        out[i] = 1.0 / *in[i];
    }
}

// PreshaderFrc: what stands behind the point.
static void PreshaderFrc(UINT inCount, UINT outCount, const double **in, double *out)
{
    for (UINT i = 0; i < inCount; i++) {
        out[i] = *in[i] - floor(*in[i]);
    }
}

// PreshaderExp: powers of two.
static void PreshaderExp(UINT inCount, UINT outCount, const double **in, double *out)
{
    for (UINT i = 0; i < inCount; i++) {
        out[i] = pow(2.0, *in[i]);
    }
}

// PreshaderLog: logarithms to the base two, 0 for a negative number.
static void PreshaderLog(UINT inCount, UINT outCount, const double **in, double *out)
{
    for (UINT i = 0; i < inCount; i++) {
        if (*in[i] >= 0.0) {
            out[i] = log(*in[i]) * 1.4426950408889634;
        } else {
            out[i] = 0.0;
        }
    }
}

// PreshaderRsq: square roots of the numbers without their sign.
static void PreshaderRsq(UINT inCount, UINT outCount, const double **in, double *out)
{
    for (UINT i = 0; i < inCount; i++) {
        out[i] = sqrt(fabs(*in[i]));
    }
}

// PreshaderSin: sines.
static void PreshaderSin(UINT inCount, UINT outCount, const double **in, double *out)
{
    for (UINT i = 0; i < inCount; i++) {
        out[i] = sin(*in[i]);
    }
}

// PreshaderCos: cosines.
static void PreshaderCos(UINT inCount, UINT outCount, const double **in, double *out)
{
    for (UINT i = 0; i < inCount; i++) {
        out[i] = cos(*in[i]);
    }
}

// PreshaderAsin: arcsines.
static void PreshaderAsin(UINT inCount, UINT outCount, const double **in, double *out)
{
    for (UINT i = 0; i < inCount; i++) {
        out[i] = asin(*in[i]);
    }
}

// PreshaderAcos: arccosines.
static void PreshaderAcos(UINT inCount, UINT outCount, const double **in, double *out)
{
    for (UINT i = 0; i < inCount; i++) {
        out[i] = acos(*in[i]);
    }
}

// PreshaderAtan: arctangents.
static void PreshaderAtan(UINT inCount, UINT outCount, const double **in, double *out)
{
    for (UINT i = 0; i < inCount; i++) {
        out[i] = atan(*in[i]);
    }
}

// PreshaderMin: the smaller number of each pair.
static void PreshaderMin(UINT inCount, UINT outCount, const double **in, double *out)
{
    const double **second = in + inCount / 2;

    for (UINT i = 0; i < outCount; i++) {
        out[i] = *in[i] < *second[i] ? *in[i] : *second[i];
    }
}

// PreshaderMax: the larger number of each pair.
static void PreshaderMax(UINT inCount, UINT outCount, const double **in, double *out)
{
    const double **second = in + inCount / 2;

    for (UINT i = 0; i < outCount; i++) {
        out[i] = *in[i] > *second[i] ? *in[i] : *second[i];
    }
}

// PreshaderLt: 1 where the first number of a pair is the smaller one, else 0.
static void PreshaderLt(UINT inCount, UINT outCount, const double **in, double *out)
{
    const double **second = in + inCount / 2;

    for (UINT i = 0; i < outCount; i++) {
        out[i] = *in[i] < *second[i] ? 1.0 : 0.0;
    }
}

// PreshaderGe: 1 where the first number of a pair is not the smaller one, else 0.
static void PreshaderGe(UINT inCount, UINT outCount, const double **in, double *out)
{
    const double **second = in + inCount / 2;

    for (UINT i = 0; i < outCount; i++) {
        out[i] = *in[i] >= *second[i] ? 1.0 : 0.0;
    }
}

// PreshaderAdd: the sums of the pairs.
static void PreshaderAdd(UINT inCount, UINT outCount, const double **in, double *out)
{
    const double **second = in + inCount / 2;

    for (UINT i = 0; i < outCount; i++) {
        double a = *in[i];
        double b = *second[i];

        out[i] = a + b;
    }
}

// PreshaderMul: the products of the pairs.
static void PreshaderMul(UINT inCount, UINT outCount, const double **in, double *out)
{
    const double **second = in + inCount / 2;

    for (UINT i = 0; i < outCount; i++) {
        double a = *in[i];
        double b = *second[i];

        out[i] = a * b;
    }
}

// PreshaderAtan2: the angles of the pairs.
static void PreshaderAtan2(UINT inCount, UINT outCount, const double **in, double *out)
{
    const double **second = in + inCount / 2;

    for (UINT i = 0; i < outCount; i++) {
        out[i] = atan2(*in[i], *second[i]);
    }
}

// PreshaderDot: the dot product of the two halves.
static void PreshaderDot(UINT inCount, UINT outCount, const double **in, double *out)
{
    const double **second = in + inCount / 2;

    out[0] = 0.0;
    for (UINT i = 0; i < inCount / 2; i++) {
        double a = *in[i];
        double b = *second[i];

        out[0] += a * b;
    }
}

// PreshaderNoise: noise at a place with up to three coordinates.
static void PreshaderNoise(UINT inCount, UINT outCount, const double **in, double *out)
{
    FLOAT place[3];
    UINT i;

    for (i = 0; i < inCount && i < 3; i++) {
        place[i] = (FLOAT)*in[i];
    }
    for (; i < 3; i++) {
        place[i] = 0.0f;
    }
    *out = GradientNoise(place);
}

// ReadPreshaderOperands: finds the numbers that the next operands of the program mean. The index of
// an operand may itself be the value of another one.
HRESULT __stdcall ReadPreshaderOperands(
    UINT count, const double *literals, const double *inputs, const FLOAT *floatOutputs,
    const double *constants, const double *outputs, const double *temporaries, const DWORD **code,
    const double **operands, UINT constantMask, UINT inputMask, UINT floatOutputMask,
    UINT outputMask, UINT literalCount, UINT temporaryMask, BOOL write)
{
    for (UINT i = 0; i < count; i++) {
        UINT levels = *(*code)++;
        UINT index = 0;
        UINT kind;

        for (UINT j = 0; j < levels; j++) {
            kind = *(*code)++;
            index = index * 4 + *(*code)++;
            if (kind == OPERAND_LITERAL) {
                index = (UINT)literals[index % literalCount];
            } else if (kind == OPERAND_INPUT) {
                index = (UINT)inputs[index & inputMask];
            } else if (kind == OPERAND_CONSTANT) {
                index = (UINT)constants[index & constantMask];
            } else if (kind == OPERAND_OUTPUT) {
                index = (UINT)outputs[index & outputMask];
            } else if (kind == OPERAND_TEMPORARY) {
                index = (UINT)temporaries[index & temporaryMask];
            }
        }

        kind = *(*code)++;
        index = index * 4 + *(*code)++;
        if (kind == OPERAND_LITERAL) {
            if (!write) {
                operands[i] = &literals[index % literalCount];
            }
        } else if (kind == OPERAND_INPUT) {
            operands[i] = &inputs[index & inputMask];
        } else if (kind == OPERAND_CONSTANT) {
            operands[i] = &constants[index & constantMask];
        } else if (kind == OPERAND_OUTPUT) {
            operands[i] = &outputs[index & outputMask];
        } else if (kind == OPERAND_TEMPORARY) {
            operands[i] = &temporaries[index & temporaryMask];
        } else if (kind == OPERAND_FLOAT_OUTPUT) {
            operands[i] = (const double *)&floatOutputs[index & floatOutputMask];
        }
    }
    return S_OK;
}

// FindPreshader: the program and its literals, which stand in two comments of the shader.
HRESULT __stdcall FindPreshader(const DWORD *shader, const void **code, const void **literals)
{
    HRESULT result;

    if (*shader == FX_VERSION_2_0 || *shader == TX_VERSION_1_0) {
        result = D3DXFindShaderComment(shader, COMMENT_FXLC, code, 0);
        if (FAILED(result) || result == S_FALSE) {
            return result;
        }
        result = D3DXFindShaderComment(shader, COMMENT_CLIT, literals, 0);
        if (FAILED(result) || result == S_FALSE) {
            return result;
        }
        if (*code && *literals) {
            return S_OK;
        }
    }
    return E_FAIL;
}

// ExecutePreshader: runs the program.
HRESULT __stdcall ExecutePreshader(
    const DWORD *code, const DWORD *literals, const double *constants, const double *inputs,
    const FLOAT *floatOutputs, const double *outputs, UINT constantMask, UINT inputMask,
    UINT floatOutputMask, UINT outputMask)
{
    UINT literalCount = literals[0];
    const double *values = (const double *)(literals + 1);
    UINT instructionCount = *code++;

    for (UINT n = 0; n < instructionCount; n++) {
        const double *in[256];
        double results[256];
        double *out[256];
        double temporaries[256];
        DWORD instruction = *code++;
        UINT inCount = *code++;
        UINT outCount = *code++;

        ReadPreshaderOperands(inCount, values, inputs, floatOutputs, constants,
            outputs, temporaries, &code, in, constantMask, inputMask, floatOutputMask, outputMask,
            literalCount, 0xff, 0);
        ReadPreshaderOperands(outCount, values, inputs, floatOutputs, constants,
            outputs, temporaries, &code, (const double **)out, constantMask, inputMask,
            floatOutputMask, outputMask, literalCount, 0xff, 1);

        switch (instruction & PRESHADER_INSTRUCTION_MASK) {
        case PRESHADER_MOV:
            PreshaderMov(inCount, outCount, in, results);
            break;
        case PRESHADER_NEG:
            PreshaderNeg(inCount, outCount, in, results);
            break;
        case PRESHADER_RCP:
            PreshaderRcp(inCount, outCount, in, results);
            break;
        case PRESHADER_FRC:
            PreshaderFrc(inCount, outCount, in, results);
            break;
        case PRESHADER_EXP:
            PreshaderExp(inCount, outCount, in, results);
            break;
        case PRESHADER_LOG:
            PreshaderLog(inCount, outCount, in, results);
            break;
        case PRESHADER_RSQ:
            PreshaderRsq(inCount, outCount, in, results);
            break;
        case PRESHADER_SIN:
            PreshaderSin(inCount, outCount, in, results);
            break;
        case PRESHADER_COS:
            PreshaderCos(inCount, outCount, in, results);
            break;
        case PRESHADER_ASIN:
            PreshaderAsin(inCount, outCount, in, results);
            break;
        case PRESHADER_ACOS:
            PreshaderAcos(inCount, outCount, in, results);
            break;
        case PRESHADER_ATAN:
            PreshaderAtan(inCount, outCount, in, results);
            break;
        case PRESHADER_MIN:
            PreshaderMin(inCount, outCount, in, results);
            break;
        case PRESHADER_MAX:
            PreshaderMax(inCount, outCount, in, results);
            break;
        case PRESHADER_LT:
            PreshaderLt(inCount, outCount, in, results);
            break;
        case PRESHADER_GE:
            PreshaderGe(inCount, outCount, in, results);
            break;
        case PRESHADER_ADD:
            PreshaderAdd(inCount, outCount, in, results);
            break;
        case PRESHADER_MUL:
            PreshaderMul(inCount, outCount, in, results);
            break;
        case PRESHADER_ATAN2:
            PreshaderAtan2(inCount, outCount, in, results);
            break;
        case PRESHADER_DOT:
            PreshaderDot(inCount, outCount, in, results);
            break;
        case PRESHADER_NOISE:
            PreshaderNoise(inCount, outCount, in, results);
            break;
        default:
            memset(results, 0, outCount * sizeof(double));
            break;
        }

        for (UINT i = 0; i < outCount; i++) {
            *out[i] = results[i];
        }
    }
    return S_OK;
}

// RunPreshader: finds the program of a shader and runs it.
HRESULT __stdcall RunPreshader(
    const DWORD *shader, const double *constants, const double *inputs, const FLOAT *floatOutputs,
    const double *outputs, UINT constantMask, UINT inputMask, UINT floatOutputMask, UINT outputMask)
{
    const void *code;
    const void *literals;
    HRESULT result = FindPreshader(shader, &code, &literals);

    if (FAILED(result)) {
        return result;
    }
    return ExecutePreshader((const DWORD *)code, (const DWORD *)literals, constants, inputs,
        floatOutputs, outputs, constantMask, inputMask, floatOutputMask, outputMask);
}
