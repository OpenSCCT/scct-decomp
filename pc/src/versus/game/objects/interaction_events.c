/* interaction_events.c -- the order in which a player's interactions are offered */
#include "../../script/vm_argument.h"

/* FAKEMATCH: the original members in this range are not recovered; these padding members are not
   named by offset and only push later members into place. */
struct Interaction {
    unsigned char before_priority[0x300];
    int priority;
    unsigned char before_flags[0x24];
    unsigned flags;
};
static __inline int compare_priority(const struct Interaction *first, const struct Interaction *second) {
    if (second == first) {
        return 0;
    }
    return second->priority >= first->priority ? 3 : 1;
}
void __fastcall versus_compare_interactions(void *self, unsigned reserved_edx,
                                            struct ScriptFrame *frame, int *result) {
    struct Interaction *first = 0;
    struct Interaction *second;
    read_argument(frame, &first);
    second = 0;
    read_argument(frame, &second);
    ++frame->code;
    *result = compare_priority(first, second);
}
