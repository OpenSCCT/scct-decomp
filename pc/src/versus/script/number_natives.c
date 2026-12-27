/* number_natives.c -- the operators and functions of Core.Object on truth values, integers and floats */
#include "native_arguments.h"

#define BINARY(name, operand_type, result_type, expression) \
    HANDLER(name, result_type) \
    { \
        operand_type a = 0, b; \
        step(frame, &a); \
        b = 0; \
        step(frame, &b); \
        ++frame->code; \
        *result = (expression); \
    }
#define UNARY(name, operand_type, result_type, expression) \
    HANDLER(name, result_type) \
    { \
        operand_type a = 0; \
        step(frame, &a); \
        ++frame->code; \
        *result = (expression); \
    }



BINARY(execMultiply_IntInt, int, int, a * b)

BINARY(execAdd_IntInt, int, int, a + b)

BINARY(execSubtract_IntInt, int, int, a - b)

BINARY(execLess_IntInt, int, int, a < b)

BINARY(execGreater_IntInt, int, int, a > b)

BINARY(execLessEqual_IntInt, int, int, a <= b)

BINARY(execGreaterEqual_IntInt, int, int, a >= b)

BINARY(execEqualEqual_IntInt, int, int, a == b)

BINARY(execNotEqual_IntInt, int, int, a != b)

BINARY(execAnd_IntInt, int, int, a & b)

BINARY(execOr_IntInt, int, int, a | b)

BINARY(execXor_IntInt, int, int, a ^ b)

BINARY(execLessLess_IntInt, int, int, a << b)

BINARY(execGreaterGreater_IntInt, int, int, a >> b)

BINARY(execDivide_IntInt, int, int, b ? a / b : 0)

BINARY(execGreaterGreaterGreater_IntInt, int, int, (unsigned)a >> b)

HANDLER(execMultiply_FloatFloat, float)
{
    float a = 0.0f;
    step(frame, &a);
    {
        float b = 0.0f;
        step(frame, &b);
        ++frame->code;
        *result = a * b;
    }
}

HANDLER(execAdd_FloatFloat, float)
{
    float a = 0.0f;
    step(frame, &a);
    {
        float b = 0.0f;
        step(frame, &b);
        ++frame->code;
        *result = a + b;
    }
}

HANDLER(execSubtract_FloatFloat, float)
{
    float a = 0.0f;
    step(frame, &a);
    {
        float b = 0.0f;
        step(frame, &b);
        ++frame->code;
        *result = a - b;
    }
}

BINARY(execLess_FloatFloat, float, int, a < b)

BINARY(execGreater_FloatFloat, float, int, a > b)

BINARY(execLessEqual_FloatFloat, float, int, a <= b)

BINARY(execGreaterEqual_FloatFloat, float, int, a >= b)

BINARY(execDivide_FloatFloat, float, float, a / b)

BINARY(execMin, int, int, a <= b ? a : b)

BINARY(execMax, int, int, a >= b ? a : b)

BINARY(execEqualEqual_BoolBool, int, int, !a == !b)

BINARY(execNotEqual_BoolBool, int, int, !a != !b)

UNARY(execNot_PreBool, int, int, !a)

UNARY(execSubtract_PreInt, int, int, -a)

UNARY(execComplement_PreInt, int, int, ~a)

UNARY(execSin, float, float, (float)sin(a))

UNARY(execCos, float, float, (float)cos(a))

UNARY(execSqrt, float, float, (float)sqrt(a))

HANDLER(execFRand, float)
{
    const Rand *crt_rand = (const Rand *)0x10bdf3ccu;
    const float *inverse_range = (const float *)0x10c10a88u;
    ++frame->code;
    *result = (*crt_rand)() * *inverse_range;
}

/* Core.Object.Rand */
HANDLER(execRand, int)
{
    int a = 0;
    step(frame, &a);
    ++frame->code;
    *result = a > 0 ? rand() % a : 0;
}

/* Core.Object.EqualEqual_FloatFloat */
HANDLER(execEqualEqual_FloatFloat, int)
{
    float a = 0, b;
    step(frame, &a);
    b = 0;
    step(frame, &b);
    ++frame->code;
    *result = a == b;
}

HANDLER(execAndAnd_BoolBool, int)
{
    int a = 0;
    unsigned short skip;
    step(frame, &a);
    ++frame->code;
    skip = *(const unsigned short *)frame->code;
    frame->code += sizeof(skip);
    if (a) {
        int b = 0;
        step(frame, &b);
        *result = a && b;
        ++frame->code;
    } else {
        *result = 0;
        frame->code += skip;
    }
}

HANDLER(execOrOr_BoolBool, int)
{
    int a = 0;
    unsigned short skip;
    step(frame, &a);
    ++frame->code;
    skip = *(const unsigned short *)frame->code;
    frame->code += sizeof(skip);
    if (!a) {
        int b = 0;
        step(frame, &b);
        *result = a || b;
        ++frame->code;
    } else {
        *result = 1;
        frame->code += skip;
    }
}

HANDLER(execXorXor_BoolBool, int)
{
    int a = 0, b;
    step(frame, &a);
    b = 0;
    step(frame, &b);
    ++frame->code;
    *result = (!a) ^ (!b);
}

HANDLER(execMultiplyMultiply_FloatFloat, float)
{
    float a = 0.0f;
    float b;
    step(frame, &a);
    b = 0.0f;
    step(frame, &b);
    ++frame->code;
    *result = (float)pow(a, b);
}

HANDLER(execPercent_FloatFloat, float)
{
    float a = 0.0f;
    float b;
    step(frame, &a);
    b = 0.0f;
    step(frame, &b);
    ++frame->code;
    *result = (float)fmod(a, b);
}

HANDLER(execAsin, float)
{
    float a = 0.0f;
    step(frame, &a);
    ++frame->code;
    *result = (float)asin(a);
}

HANDLER(execAcos, float)
{
    float a = 0.0f;
    step(frame, &a);
    ++frame->code;
    *result = (float)acos(a);
}

HANDLER(execComplementEqual_FloatFloat, int)
{
    float a = 0.0f;
    float b;
    float difference;
    step(frame, &a);
    b = 0.0f;
    step(frame, &b);
    ++frame->code;
    difference = a - b;
    *result = (difference >= *(const float *)0x10c109f8u ? difference : -difference) < *(const double *)0x10c109f0u;
}

#define CHANGE_BY_ONE(name, type, expression) \
    HANDLER(name, type) \
    { \
        type fallback = 0; \
        type *value = write_address(frame, &fallback); \
        ++frame->code; \
        *result = (expression); \
    }

CHANGE_BY_ONE(execAddAdd_PreByte, unsigned char, ++*value)
CHANGE_BY_ONE(execAddAdd_Byte, unsigned char, (*value)++)
CHANGE_BY_ONE(execSubtractSubtract_PreByte, unsigned char, --*value)
CHANGE_BY_ONE(execSubtractSubtract_Byte, unsigned char, (*value)--)
CHANGE_BY_ONE(execAddAdd_PreInt, int, ++*value)
CHANGE_BY_ONE(execAddAdd_Int, int, (*value)++)
CHANGE_BY_ONE(execSubtractSubtract_PreInt, int, --*value)
CHANGE_BY_ONE(execSubtractSubtract_Int, int, (*value)--)

HANDLER(execMultiplyEqual_ByteByte, unsigned char)
{
    unsigned char fallback = 0;
    unsigned char *lhs = write_address(frame, &fallback);
    unsigned char rhs = 0;
    step(frame, &rhs);
    ++frame->code;
    *result = (*lhs *= rhs);
}

HANDLER(execDivideEqual_ByteByte, unsigned char)
{
    unsigned char fallback = 0;
    unsigned char *lhs = write_address(frame, &fallback);
    unsigned char rhs = 0;
    step(frame, &rhs);
    ++frame->code;
    *result = rhs ? (*lhs /= rhs) : 0;
}

/* Core.Object._Core_Object_Subtract_PreFloat */
HANDLER(exec_Core_Object_Subtract_PreFloat, float)
{
    float value = 0.0f;
    step(frame, &value);
    ++frame->code;
    *result = -value;
}

/* execFMax: Core.Object.FMax, the larger of two floats. */
HANDLER(execFMax, float)
{
    float a = 0, b;
    step(frame, &a);
    b = 0;
    step(frame, &b);
    ++frame->code;
    *result = a >= b ? a : b;
}

/* UObject::execNotEqual_FloatFloat */
HANDLER(execNotEqual_FloatFloat, int)
{
    float a = 0, b;
    step(frame, &a);
    b = 0;
    step(frame, &b);
    ++frame->code;
    *result = a != b;
}

/* UObject::execLoge */
HANDLER(execLoge, float)
{
    float a = 0;
    step(frame, &a);
    ++frame->code;
    *result = (float)log(a);
}

/* Core.Object.FClamp */
HANDLER(execFClamp, float)
{
    float value = 0.0f, low, high;
    step(frame, &value);
    low = 0.0f;
    step(frame, &low);
    high = 0.0f;
    step(frame, &high);
    ++frame->code;
    *result = value < low ? low : (value < high ? value : high);
}

HANDLER(execTan, float)
{
    float a = 0.0f;
    step(frame, &a);
    ++frame->code;
    *result = (float)tan(a);
}

HANDLER(execExp, float)
{
    float a = 0.0f;
    step(frame, &a);
    ++frame->code;
    *result = (float)exp(a);
}

HANDLER(execAtan, float)
{
    float a = 0.0f, b;
    step(frame, &a);
    b = 0.0f;
    step(frame, &b);
    ++frame->code;
    *result = (float)atan2(a, b);
}

HANDLER(execClamp, int)
{
    int value = 0, low, high;
    step(frame, &value);
    low = 0;
    step(frame, &low);
    high = 0;
    step(frame, &high);
    ++frame->code;
    *result = value < low ? low : (value < high ? value : high);
}

HANDLER(execLerp, float)
{
    float fraction = 0, start, end;
    step(frame, &fraction);
    start = 0;
    step(frame, &start);
    end = 0;
    step(frame, &end);
    ++frame->code;
    *result = start + fraction * (end - start);
}

/* Core.Object.Square */
HANDLER(execSquare, float)
{
    float a = 0.0f;
    step(frame, &a);
    ++frame->code;
    *result = a * a;
}
