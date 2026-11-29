/* versus_vm_vector_scalar.c -- Core.Object script natives that reduce a float or a vector to
   one value: Square, VSize, Dot_VectorVector and IsNullVector. */
#include "versus_native_registration.h"

typedef struct Vector { float x, y, z; } Vector;
#define HANDLER(name, result_type) \
    void __fastcall name(struct ScriptObject *self, void *unused_edx, struct ScriptFrame *frame, result_type *result)

static __forceinline void step(struct ScriptFrame *frame, void *result)
{
    struct ScriptObject *receiver = frame->object;
    unsigned int opcode = *frame->code++;
    native_table[opcode](receiver, opcode, frame, result);
}

/* Core.Object.Square */
HANDLER(execSquare, float)
{
    float a = 0.0f;
    step(frame, &a);
    ++frame->code;
    *result = a * a;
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

double __cdecl sqrt(double);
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
