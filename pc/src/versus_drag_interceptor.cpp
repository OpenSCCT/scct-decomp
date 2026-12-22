// versus_drag_interceptor.cpp -- the window that follows a splitter
#include "versus_property_items.h"

// Scaffolding for the link, not part of the unit.
void *operator new(unsigned int Size, void *Where);
void Driver_1edb0(void **Mem, WWindow *Owner, FPoint *Points, FRect *Rects)
{
    new (Mem[0]) WDragInterceptor(Owner, Points[0], Rects[0], Points[1]);
    new (Mem[1]) WDragInterceptor(Owner, Points[2], Rects[1], Points[3]);
}
