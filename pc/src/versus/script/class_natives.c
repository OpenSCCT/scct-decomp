/* class_natives.c -- the natives of Core.Object that ask for the class of an object */
#include "native_arguments.h"
#include "vm_script_class.h"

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
