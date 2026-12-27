/* bytecode.c -- the instructions of the script code that load constants, jump and convert */
#include "native_arguments.h"

static __forceinline int read_int(struct ScriptFrame *frame)
{
    int value = *(const int *)frame->code;
    frame->code += sizeof(int);
    return value;
}

#define CAST_VALUE(name, source_type, destination_type, conversion) \
    HANDLER(name, destination_type) { \
        source_type value = 0; \
        step(frame, &value); \
        *result = (conversion); \
    }

HANDLER(execSelf, struct ScriptObject *)
{
    *result = self;
}

HANDLER(execStop, void)
{
    frame->code = 0;
}

HANDLER(execIntConst, int)
{
    *result = read_int(frame);
}

HANDLER(execFloatConst, float)
{
    float value = *(const float *)frame->code;
    frame->code += sizeof(float);
    *result = value;
}

HANDLER(execVectorConst, Vector)
{
    *result = *(const Vector *)frame->code;
    frame->code += sizeof(Vector);
}

HANDLER(execRotationConst, Rotator)
{
    result->pitch = read_int(frame);
    result->yaw = read_int(frame);
    result->roll = read_int(frame);
}

HANDLER(execByteConst, unsigned char)
{
    *result = *frame->code;
    ++frame->code;
}

HANDLER(execIntConstByte, int)
{
    *result = *frame->code;
    ++frame->code;
}

HANDLER(execIntZero, int)
{
    *result = 0;
}

HANDLER(execIntOne, int)
{
    *result = 1;
}

HANDLER(execPrimitiveCast, void)
{
    unsigned int cast = *frame->code++;
    ((VmHandler * const *)0x10c815d8u)[cast](frame->object, cast, frame, result);
}

CAST_VALUE(execByteToInt, unsigned char, int, (int)value)

CAST_VALUE(execByteToBool, unsigned char, int, value != 0)

CAST_VALUE(execByteToFloat, unsigned char, float, (float)value)

HANDLER(execJump, void)
{
    int offset = *(const unsigned short *)frame->code;
    frame->code += sizeof(unsigned short);
    frame->code = frame->node->script + offset;
}

/* execJumpIfNot: reads a 16-bit script offset and a condition, and jumps to the offset when
   the condition is false. */
HANDLER(execJumpIfNot, void)
{
    int offset = *(const unsigned short *)frame->code;
    int value;
    frame->code += sizeof(unsigned short);
    value = 0;
    step(frame, &value);
    if (!value) {
        frame->code = frame->node->script + offset;
    }
}

/* execFloatToBool: primitive cast, true for a float that is not zero. */
HANDLER(execFloatToBool, int)
{
    float value = 0.0f;
    step(frame, &value);
    *result = value != 0.0f ? 1 : 0;
}

/* execBoolToFloat: primitive cast 66, a boolean to 0.0 or 1.0. */
HANDLER(execBoolToFloat, float)
{
    int value = 0;
    step(frame, &value);
    *result = (float)(value & 1);
}
