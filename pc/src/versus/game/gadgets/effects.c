/* effects.c -- the SBase script native that forces an effect slot of the HUD */
#include "../../script/vm_argument.h"
/* FAKEMATCH: the original members in this range are not recovered; these padding members are not
   named by offset and only push later members into place. */
struct HUD {
    unsigned char before_slot[0x7f8];
    int forced_slot;
};
void __fastcall versus_sfx_force_slot(struct HUD *self, unsigned reserved_edx,
                                      struct ScriptFrame *frame, void *result) {
    int slot = 0;
    read_argument(frame, &slot);
    ++frame->code;
    self->forced_slot = slot;
}
