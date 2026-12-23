/* vm_argument.h -- reads the next argument of a native function

   The Steam native table contains x86 member handlers. Passing the decoded opcode in the unused
   fastcall EDX position keeps both explicit VM arguments on the stack, as they are in the retail
   calling sequence. */
#ifndef VERSUS_SCRIPT_VM_ARGUMENT_H
#define VERSUS_SCRIPT_VM_ARGUMENT_H

#include "c_script_frame.h"

typedef void (__fastcall *NativeHandler)(void *context, unsigned token,
                                         struct ScriptFrame *frame, void *destination);

static __inline void read_argument(struct ScriptFrame *frame, void *destination)
{
    unsigned token = *frame->code++;
    ((NativeHandler *)0x10c819d8u)[token](frame->object, token, frame, destination);
}

#endif
