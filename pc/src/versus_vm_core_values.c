/* versus_vm_core_values.c -- Core script natives that convert and select values:
   BoolToFloat and FMax.
   The x86 native handler ABI passes the receiver in ecx, followed by the script frame and
   result pointer on the stack. */
#include "versus_native_registration.h"
#define HANDLER(name, result_type) \
    void __fastcall name(struct ScriptObject *self, void *unused_edx, \
                         struct ScriptFrame *frame, result_type *result)
/* Steam 252084 initializes its UnrealScript native table at this image VA. */
#define DISPATCH ((VmHandler * const *)0x10c819d8u)

/* step: evaluate the next expression of the frame into result. */
static __forceinline void step(struct ScriptFrame *frame, void *result)
{
    struct ScriptObject *receiver = frame->object;
    unsigned int opcode = *frame->code++;
    DISPATCH[opcode](receiver, opcode, frame, result);
}

/* execBoolToFloat: primitive cast 66, a boolean to 0.0 or 1.0. */
HANDLER(execBoolToFloat, float)
{
    int value = 0;
    step(frame, &value);
    *result = (float)(value & 1);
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
