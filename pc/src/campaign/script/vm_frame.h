#ifndef CAMPAIGN_SCRIPT_VM_FRAME_H
#define CAMPAIGN_SCRIPT_VM_FRAME_H

#include "register_native.h"

typedef ScriptFrame Frame;
typedef struct FrameArg { Frame *frame; } FrameArg;
/* FAKEMATCH: the VM member call takes a frame reference and a null result pointer.
   FrameArg and a float zero put those two words on the stack in this C ABI view. */
typedef void (__fastcall *DebugInfoCall)(struct ScriptObject *, FrameArg, float);
#define DISPATCH campaign_native_table
#define HANDLER(name, result_type) \
    void __fastcall name(struct ScriptObject *self, void *unused_edx, Frame *frame, result_type *result)

static __forceinline void step(Frame *frame, void *result)
{
    struct ScriptObject *receiver = frame->object;
    unsigned opcode = *frame->code++;
    DISPATCH[opcode](receiver, opcode, frame, result);
}

static __forceinline void finish_arguments(Frame *frame)
{
    ++frame->code;
    if (*frame->code == 0x42) {
        FrameArg call_frame = { frame };
        ++frame->code;
        ((DebugInfoCall)DISPATCH[0x42])(frame->object, call_frame, 0.0f);
    }
}

#endif
