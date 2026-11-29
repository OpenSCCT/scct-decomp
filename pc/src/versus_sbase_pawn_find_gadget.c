/* versus_sbase_pawn_find_gadget.c -- SBase script native SBasePawn.FindGadgetType.
   The x86 native handler ABI passes the receiver in ecx, followed by the script frame and
   result pointer on the stack. */
#include "versus_native_registration.h"
#define HANDLER(name, result_type) \
    void __fastcall name(struct ScriptObject *self, void *unused_edx, \
                         struct ScriptFrame *frame, result_type *result)
/* Steam 252084 initializes its UnrealScript native table at this image VA. */
#define DISPATCH ((VmHandler * const *)0x10c819d8u)

struct ScriptClass;

/* The part of a gadget this unit reads. guess: the list is the pawn's inventory of gadgets. */
struct ScriptGadget {
    unsigned char unk_00[0x24];
    struct ScriptClass *object_class;
    unsigned char unk_28[0x338 - 0x28];
    struct ScriptGadget *next_gadget;
};

/* The part of an SBasePawn this unit reads. */
struct ScriptPawn {
    unsigned char unk_00[0xa88];
    struct ScriptGadget *first_gadget;
};

/* step: evaluate the next expression of the frame into result. */
static __forceinline void step(struct ScriptFrame *frame, void *result)
{
    struct ScriptObject *receiver = frame->object;
    unsigned int opcode = *frame->code++;
    DISPATCH[opcode](receiver, opcode, frame, result);
}

/* find_gadget: the first gadget in the pawn's list whose class is exactly type, or null. */
static __forceinline struct ScriptGadget *find_gadget(const struct ScriptPawn *pawn,
                                                      const struct ScriptClass *type)
{
    struct ScriptGadget *gadget;
    for (gadget = pawn->first_gadget; gadget; gadget = gadget->next_gadget) {
        if (gadget->object_class == type) {
            return gadget;
        }
    }
    return 0;
}

/* execFindGadgetType: SBase.SBasePawn.FindGadgetType, the first gadget in the pawn's list
   whose class is exactly the given class, or none. */
HANDLER(execFindGadgetType, struct ScriptGadget *)
{
    struct ScriptClass *type = 0;
    step(frame, &type);
    ++frame->code;
    *result = find_gadget((const struct ScriptPawn *)self, type);
}
