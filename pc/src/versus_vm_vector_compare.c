/* versus_vm_vector_compare.c -- Core.Object vector comparison script native */
/* The x86 native handler ABI passes the receiver in ecx, followed by
   the script frame and result pointer on the stack. */
#include "versus_native_registration.h"
typedef struct Vector { float x, y, z; } Vector;
#define HANDLER(name, result_type) \
    void __fastcall name(struct ScriptObject *self, void *unused_edx, struct ScriptFrame *frame, result_type *result)
/* Steam 252084 initializes its UnrealScript native table at this image VA. */
#define DISPATCH ((VmHandler * const *)0x10c819d8u)

static __forceinline void step(struct ScriptFrame *frame, void *result)
{
    struct ScriptObject *receiver = frame->object;
    unsigned int opcode = *frame->code++;
    DISPATCH[opcode](receiver, opcode, frame, result);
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
