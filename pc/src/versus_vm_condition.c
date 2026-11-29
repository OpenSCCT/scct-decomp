/* versus_vm_condition.c -- the conditional jump and the float-to-bool cast of the Versus
   UnrealScript virtual machine */
/* The x86 native handler ABI passes the receiver in ecx, followed by
   the script frame and result pointer on the stack. */
#include "versus_native_registration.h"
#include "versus_vm_condition.h"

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
