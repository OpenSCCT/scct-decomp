/* geometry_natives.c -- the operators and functions of Core.Object on vectors and rotators */
#include "native_arguments.h"

HANDLER(execAdd_RotatorRotator, Rotator)
{
    Rotator a, b, value;
    step(frame, &a);
    step(frame, &b);
    ++frame->code;
    value.pitch = a.pitch + b.pitch;
    value.yaw = a.yaw + b.yaw;
    value.roll = a.roll + b.roll;
    *result = value;
}

HANDLER(execSubtract_RotatorRotator, Rotator)
{
    Rotator a, b, value;
    step(frame, &a);
    step(frame, &b);
    ++frame->code;
    value.pitch = a.pitch - b.pitch;
    value.yaw = a.yaw - b.yaw;
    value.roll = a.roll - b.roll;
    *result = value;
}

HANDLER(execEqualEqual_RotatorRotator, int)
{
    Rotator a, b;
    step(frame, &a);
    step(frame, &b);
    ++frame->code;
    *result = a.pitch == b.pitch && a.yaw == b.yaw && a.roll == b.roll;
}

HANDLER(execNotEqual_RotatorRotator, int)
{
    Rotator a, b;
    step(frame, &a);
    step(frame, &b);
    ++frame->code;
    *result = a.pitch != b.pitch || a.yaw != b.yaw || a.roll != b.roll;
}

/* Core.Object.EqualEqual_VectorVector */
HANDLER(execEqualEqual_VectorVector, int)
{
    Vector a, b;
    step(frame, &a);
    step(frame, &b);
    ++frame->code;
    *result = a.x == b.x && a.y == b.y && a.z == b.z;
}

/* Core.Object.Dot_VectorVector */
HANDLER(execDot_VectorVector, float)
{
    Vector a, b;
    step(frame, &a);
    step(frame, &b);
    ++frame->code;
    *result = a.x * b.x + a.y * b.y + a.z * b.z;
}

#pragma intrinsic(sqrt)

/* Core.Object.VSize */
HANDLER(execVSize, float)
{
    Vector a;
    step(frame, &a);
    ++frame->code;
    *result = (float)sqrt(a.x * a.x + a.y * a.y + a.z * a.z);
}

/* Core.Object.IsNullVector */
HANDLER(execIsNullVector, int)
{
    Vector a;
    step(frame, &a);
    ++frame->code;
    *result = a.x == 0.0 && a.y == 0.0 && a.z == 0.0;
}

HANDLER(execRotRand, Rotator)
{
    int roll = 0;
    Rotator angles;
    Rand random;
    step(frame, &roll);
    ++frame->code;
    random = rand;
    angles.yaw = (2 * random()) % 65535;
    angles.pitch = (2 * random()) % 65535;
    angles.roll = roll ? (2 * random()) % 65535 : 0;
    *result = angles;
}

HANDLER(execMultiply_RotatorFloat, Rotator)
{
    Rotator r;
    float scale;
    Rotator angles;
    step(frame, &r);
    scale = 0.0f;
    step(frame, &scale);
    ++frame->code;
    angles.pitch = (int)(r.pitch * scale);
    angles.yaw = (int)(r.yaw * scale);
    angles.roll = (int)(r.roll * scale);
    *result = angles;
}

HANDLER(execMultiply_FloatRotator, Rotator)
{
    float scale = 0.0f;
    Rotator r;
    Rotator angles;
    step(frame, &scale);
    step(frame, &r);
    ++frame->code;
    angles.pitch = (int)(r.pitch * scale);
    angles.yaw = (int)(r.yaw * scale);
    angles.roll = (int)(r.roll * scale);
    *result = angles;
}

HANDLER(execDivide_RotatorFloat, Rotator)
{
    Rotator r;
    float scale;
    Rotator angles;
    step(frame, &r);
    scale = 0.0f;
    step(frame, &scale);
    scale = *(const float *)0x10c109fcu / scale;
    ++frame->code;
    angles.pitch = (int)(r.pitch * scale);
    angles.yaw = (int)(r.yaw * scale);
    angles.roll = (int)(r.roll * scale);
    *result = angles;
}

static __forceinline int wrap_angle(int angle)
{
    angle &= 65535;
    if (angle > 32767)
        angle -= 65536;
    return angle;
}

HANDLER(execNormalize, Rotator)
{
    Rotator r;
    Rotator angles;
    step(frame, &r);
    ++frame->code;
    angles.pitch = wrap_angle(r.pitch);
    angles.roll = wrap_angle(r.roll);
    angles.yaw = wrap_angle(r.yaw);
    *result = angles;
}

HANDLER(execClockwiseFrom_IntInt, int)
{
    int a = 0;
    int b;
    int difference;
    step(frame, &a);
    b = 0;
    step(frame, &b);
    ++frame->code;
    a &= 65535;
    b &= 65535;
    difference = a - b;
    if (difference < 0)
        difference = -difference;
    *result = difference > 32768 ? a < b : a > b;
}

void __fastcall execRotRandWithAngle(void *self, unsigned int unused_edx, struct ScriptFrame *frame, Rotator *result)
{
    int range = 0;
    Rotator angles;
    Rand random;
    step(frame, &range);
    ++frame->code;
    random = rand;
    angles.yaw = (int)((2 * random()) % range - range * *(const float *)0x10c10a10u);
    angles.pitch = (int)((2 * random()) % range - range * *(const float *)0x10c10a10u);
    angles.roll = (int)((2 * random()) % range - range * *(const float *)0x10c10a10u);
    *result = angles;
}
