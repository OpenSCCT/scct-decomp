// versus_window_activate.cpp -- what a window does when it is activated

#include "versus_build.h"
#include "unreal_types.h"

class WWindow {
public:
    virtual void VirtualSlot21(UBOOL bActive);
    void VerifyPosition();              // 0x2157c0
};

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
