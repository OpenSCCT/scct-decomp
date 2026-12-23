/* stop_waiting.c -- the script native that ends a controller's wait */
#include "../script/c_script_frame.h"

struct StateFrame {
    unsigned char unknown[0x24];
    int latent_action;
};
struct Controller {
    unsigned char unknown[12];
    struct StateFrame *state;
    unsigned char gap[0x1e8];
    float move_timer;
};

void __fastcall AController_execStopWaiting(struct Controller *self, unsigned reserved_edx,
                                    struct ScriptFrame *frame, void *result) {
    ++frame->code;
    if (self->state->latent_action == 384) {
        self->move_timer = -1.0f;
    }
}
