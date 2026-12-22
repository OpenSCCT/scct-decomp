// versus_gui_component_link.cpp -- UGUIComponent members, linked in as context
#include "versus_gui_control_layout.h"

// UGUIComponent, slot 41 (0x159800): whether the mouse has just come over the control
__declspec(noinline) UBOOL UGUIComponent::VirtualSlot41()
{
    if (bVisible && Controller && this != Controller->ActivePage) {
        FLOAT X = (FLOAT)Controller->MouseX;
        if (X >= Bounds[0] && X <= Bounds[2]) {
            FLOAT Y = (FLOAT)Controller->MouseY;
            if (Y >= Bounds[1] && Y <= Bounds[3]) {
                if (Controller->MoveControl == this) {
                    Controller->MoveControl = 0;
                    return 0;
                }
                if (Controller->MoveControl == 0) {
                    Controller->MoveControl = this;
                    return 1;
                }
            }
        }
    }
    return 0;
}
