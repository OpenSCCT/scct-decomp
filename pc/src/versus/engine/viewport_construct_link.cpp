// viewport_construct_link.cpp -- link context for units that construct a viewport
//
// Scaffolding, not a unit: a stand-in for the UViewport constructor. The one at 0x10ab40 takes
// `this` on the stack, and so does this one.
#include "../windrv/viewport.h"
#include "../actor/controller.h"

void Touch(void *Member);
UObject *MakeObject(INT Kind);

// FAKEMATCH: the original is the 610-byte constructor at 0x10ab40. This body is invented and
// stands only for a call that takes `this` on the stack.
UViewport::UViewport()
{
    Touch(unk_74);
    ((UClient *)Outer)->Viewports.AddItem((UWindowsViewport *)this);
    Canvas = MakeObject(1);
    Input = (UInput *)MakeObject(2);
    ScaleX = 1.0f;
    ScaleY = 1.0f;
    ColorBytes = 4;
    unk_9c = 0;
    for (INT i = 0; i < 20; i++)
        Touch(&unk_e0[i]);
    Actor = (APlayerController *)((UClient *)Outer)->CurrentViewport;
    if (Actor)
        Console = (UInteraction *)Actor->Outer;
}
