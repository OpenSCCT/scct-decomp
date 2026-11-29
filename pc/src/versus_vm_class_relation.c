/* versus_vm_class_relation.c -- Core script native ClassIsChildOf.
   The x86 native handler ABI passes the receiver in ecx, followed by the script frame and
   result pointer on the stack. */
#include "versus_native_registration.h"
#define HANDLER(name, result_type) \
    void __fastcall name(struct ScriptObject *self, void *unused_edx, \
                         struct ScriptFrame *frame, result_type *result)
/* Steam 252084 initializes its UnrealScript native table at this image VA. */
#define DISPATCH ((VmHandler * const *)0x10c819d8u)

/* The part of a class object this unit reads: the link to the class it extends. */
struct ScriptClass {
    unsigned char unk_00[0x28];
    struct ScriptClass *super;
};

/* step: evaluate the next expression of the frame into result. */
static __forceinline void step(struct ScriptFrame *frame, void *result)
{
    struct ScriptObject *receiver = frame->object;
    unsigned int opcode = *frame->code++;
    DISPATCH[opcode](receiver, opcode, frame, result);
}

/* is_child_of: whether base is node or one of the classes node extends. */
static __forceinline int is_child_of(const struct ScriptClass *node,
                                     const struct ScriptClass *base)
{
    for (; node; node = node->super) {
        if (node == base) {
            return 1;
        }
    }
    return 0;
}

/* execClassIsChildOf: Core.Object.ClassIsChildOf, whether the first class is the second
   class or extends it; false when either is none. */
HANDLER(execClassIsChildOf, int)
{
    struct ScriptClass *child = 0, *base;
    step(frame, &child);
    base = 0;
    step(frame, &base);
    ++frame->code;
    *result = (base && child) ? is_child_of(child, base) : 0;
}
