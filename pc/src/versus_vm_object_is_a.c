/* versus_vm_object_is_a.c -- Core script native IsA.
   The x86 native handler ABI passes the receiver in ecx, followed by the script frame and
   result pointer on the stack. */
#include "versus_native_registration.h"
#define HANDLER(name, result_type) \
    void __fastcall name(struct ScriptObject *self, void *unused_edx, \
                         struct ScriptFrame *frame, result_type *result)
/* Steam 252084 initializes its UnrealScript native table at this image VA. */
#define DISPATCH ((VmHandler * const *)0x10c819d8u)

/* The part of a class object this unit reads: its name and the class it extends. */
struct ScriptClass {
    unsigned char unk_00[0x20];
    int name;
    unsigned char unk_24[0x28 - 0x24];
    struct ScriptClass *super;
};

/* The part of the receiver this unit reads: its class. */
struct ScriptObjectClass {
    unsigned char unk_00[0x24];
    struct ScriptClass *object_class;
};

/* step: evaluate the next expression of the frame into result. */
static __forceinline void step(struct ScriptFrame *frame, void *result)
{
    struct ScriptObject *receiver = frame->object;
    unsigned int opcode = *frame->code++;
    DISPATCH[opcode](receiver, opcode, frame, result);
}

/* execIsA: Core.Object.IsA, whether the receiver's class or a class it extends has the
   given name. */
HANDLER(execIsA, int)
{
    int name = 0;
    const struct ScriptClass *node;
    step(frame, &name);
    ++frame->code;
    for (node = ((const struct ScriptObjectClass *)self)->object_class; node;
         node = node->super) {
        if (node->name == name) {
            break;
        }
    }
    *result = node != 0;
}
