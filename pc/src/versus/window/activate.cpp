// activate.cpp -- what a window does when it is activated

#include "../build.h"
#include "../../unreal_types.h"
#include "../engine/stats_arrays.h"
#include "window.h"

// 0x2154a0: WWindow::VirtualSlot21
void WWindow::VirtualSlot21(UBOOL bActive)
{
    VerifyPosition();
}

// Scaffolding for the link, not part of the unit.
// Only the vtables hold the function.
void Escape(WWindow *Window);
void Driver_WindowActivate()
{
    WWindow Window;
    Escape(&Window);
}
