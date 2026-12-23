#include "../script/vm_argument.h"
#include "../magma/magma_viewport.h"

struct Canvas {
    unsigned char before_viewport[0x78];
    struct Viewport *viewport;
};
void __fastcall versus_draw_first_person(struct Canvas *self, unsigned reserved_edx,
                                         struct ScriptFrame *frame, void *result) {
    void *actor = 0;
    read_argument(frame, &actor);
    ++frame->code;
    self->viewport->first_person = actor;
}
