/* versus_vm_class_relation.c -- Core script native ClassIsChildOf.
   The x86 native handler ABI passes the receiver in ecx, followed by the script frame and
   result pointer on the stack. */
#include "versus_native_registration.h"
#include "versus_vm_condition.h"
#include "versus_vm_script_class.h"
/* The part of a class object this unit reads: the link to the class it extends. */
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
