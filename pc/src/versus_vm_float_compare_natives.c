/* versus_vm_float_compare_natives.c -- Core.Object float script natives */
#include "versus_native_registration.h"
#define HANDLER(name, result_type) \
    void __fastcall name(struct ScriptObject *self, void *unused_edx, struct ScriptFrame *frame, \
                         result_type *result)
#define DISPATCH native_table

double __cdecl log(double);

/* Evaluates the next expression of the frame into result. */
static __forceinline void step(struct ScriptFrame *frame, void *result)
{
    struct ScriptObject *receiver = frame->object;
    unsigned int opcode = *frame->code++;
    DISPATCH[opcode](receiver, opcode, frame, result);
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
