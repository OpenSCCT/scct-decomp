/* gadget_selection.c -- the script native that tells whether a sticky camera can be used */
#include "../../script/c_script_frame.h"

/* FAKEMATCH: the original members in this range are not recovered; these padding members are not
   named by offset and only push later members into place. */
struct CamOwner {
    unsigned char unknown[0x604];
    void *active;
};

/* FAKEMATCH: the original members in this range are not recovered; these padding members are not
   named by offset and only push later members into place. */
struct ComponentState {
    unsigned char unknown[0x104];
    struct CamOwner *owner;
};

void __fastcall versus_sticky_cam_can_use(struct ComponentState *self, unsigned reserved_edx,
                                          struct ScriptFrame *stack, int *result) {
    ++stack->code;
    *result = self->owner->active == 0;
}
