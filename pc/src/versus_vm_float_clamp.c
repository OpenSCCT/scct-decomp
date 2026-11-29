/* versus_vm_float_clamp.c -- Core.Object script native FClamp. */
#include "versus_native_registration.h"
#define HANDLER(name, result_type) \
    void __fastcall name(struct ScriptObject *self, void *unused_edx, struct ScriptFrame *frame, result_type *result)

static __forceinline void step(struct ScriptFrame *frame, void *result)
{
    struct ScriptObject *receiver = frame->object;
    unsigned int opcode = *frame->code++;
    native_table[opcode](receiver, opcode, frame, result);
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
