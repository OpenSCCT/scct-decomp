// versus_viewport_construct_link.cpp -- link context for units that construct a viewport
//
// Scaffolding, not a unit: an abridged UViewport constructor. The one at 0x10ab40 is not
// recovered yet; it takes `this` on the stack, and so does this one.
#include "versus_windows_viewport.h"

void Touch(void *Member);
UObject *MakeObject(INT Kind);

// UViewport::UViewport, abridged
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
    Actor = (AActor *)((UClient *)Outer)->CurrentViewport;
    if (Actor)
        Console = Actor->Outer;
}
