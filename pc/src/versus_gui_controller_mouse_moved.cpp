// versus_gui_controller_mouse_moved.cpp -- a test of GUI.GUIController's mouse position
#include "versus_gui_controller_layout.h"

// UGUIController::HasMouseMoved
// Whether the mouse moved since the last frame. The name is invented.
__declspec(noinline) UBOOL UGUIController::HasMouseMoved()
{
    if (MouseX == LastMouseX && MouseY == LastMouseY)
        return 0;
    return 1;
}

// Scaffolding for the link, not part of the unit.
void Escape(UBOOL Value);
void Driver_HasMouseMoved(UGUIController *First, UGUIController *Second)
{
    Escape(First->HasMouseMoved());
    Escape(Second->HasMouseMoved());
}
