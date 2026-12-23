// first_person.cpp -- the native function Canvas.DrawFirstPerson

#include "../script/vm_argument.h"
#include "../magma/magma_viewport.h"

struct Canvas {
    unsigned char before_viewport[0x78];
    struct Viewport *viewport;
};
extern "C" void __fastcall versus_draw_first_person(struct Canvas *self, unsigned reserved_edx,
                                                    struct ScriptFrame *frame, void *result) {
    void *actor = 0;
    read_argument(frame, &actor);
    ++frame->code;
    self->viewport->first_person = actor;
}
