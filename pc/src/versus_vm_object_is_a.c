/* versus_vm_object_is_a.c -- Core script native IsA.
   The x86 native handler ABI passes the receiver in ecx, followed by the script frame and
   result pointer on the stack. */
#include "versus_native_registration.h"
#include "versus_vm_condition.h"
#include "versus_vm_script_class.h"
/* The part of a class object this unit reads: its name and the class it extends. */
/* The part of the receiver this unit reads: its class. */
struct ScriptObjectClass {
    unsigned char unk_00[0x24];
    struct ScriptClass *object_class;
};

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
