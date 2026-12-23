/* vm_condition.h -- declarations for the Versus VM condition handlers */
#ifndef VERSUS_SCRIPT_VM_CONDITION_H
#define VERSUS_SCRIPT_VM_CONDITION_H

#define HANDLER(name, result_type) \
    void __fastcall name(struct ScriptObject *self, void *unused_edx, struct ScriptFrame *frame, \
                         result_type *result)
/* The table of bytecode handlers the VM dispatches through, at its image address. */
#define DISPATCH ((VmHandler * const *)0x10c819d8u)

/* A script node; only the member the jump handlers read is known. */
typedef struct ScriptNode {
    unsigned char unk_00[0x3c];
    unsigned char *script;
} ScriptNode;

/* Evaluates the next expression of the frame into result. */
static __forceinline void step(struct ScriptFrame *frame, void *result)
{
    struct ScriptObject *receiver = frame->object;
    unsigned int opcode = *frame->code++;
    DISPATCH[opcode](receiver, opcode, frame, result);
}

#endif
