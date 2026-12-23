/* interaction_queries.c -- counts a player's interactions and gives the current one */
#include "../../script/c_script_frame.h"

/* FAKEMATCH: the original members in this range are not recovered; these padding members are not
   named by offset and only push later members into place. */
struct InteractionSlotOwner {
    unsigned char unknown[0x2f8];
    void *slots[15];
    int count;
    int selected;
    int current_subinteraction;
};

void __fastcall versus_interaction_count(struct InteractionSlotOwner *self, unsigned reserved_edx,
                                         struct ScriptFrame *stack, int *result) {
    ++stack->code;
    *result = self->count;
}

void __fastcall versus_current_subinteraction(struct InteractionSlotOwner *self, unsigned reserved_edx,
                                              struct ScriptFrame *stack, int *result) {
    ++stack->code;
    *result = self->current_subinteraction;
}

void __fastcall versus_current_interaction(struct InteractionSlotOwner *self, unsigned reserved_edx,
                                           struct ScriptFrame *stack, void * *result) {
    int selected;
    ++stack->code;
    selected = self->selected;
    if (selected >= 0 && selected < 15) {
        *result = self->slots[selected];
    } else {
        *result = 0;
    }
}
