/* versus_vm_core_operators.c -- Core.Object script operators: Rand and float equality */
#include "versus_native_registration.h"
#define HANDLER(name, result_type) \
    void __fastcall name(struct ScriptObject *self, void *unused_edx, struct ScriptFrame *frame, result_type *result)
/* Steam 252084 initializes its UnrealScript native table at this image VA. */
#define DISPATCH ((VmHandler * const *)0x10c819d8u)

typedef int (__cdecl *Rand)(void);
/* The import slot of the C runtime's rand. */
#define runtime_rand ((Rand const *)0x10bdf3ccu)

/* Evaluate one expression of the script into result. */
static __forceinline void step(struct ScriptFrame *frame, void *result)
{
    struct ScriptObject *receiver = frame->object;
    unsigned int opcode = *frame->code++;
    DISPATCH[opcode](receiver, opcode, frame, result);
}

/* Core.Object.Rand */
HANDLER(execRand, int)
{
    int a = 0;
    step(frame, &a);
    ++frame->code;
    *result = a > 0 ? (*runtime_rand)() % a : 0;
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
