// page_bounds.cpp -- whether the mouse is over a page of the GUI
#include "gui_core.h"

// UGUIPage::PerformHitTest: a page answers like any component.
UBOOL UGUIPage::PerformHitTest(INT MouseX, INT MouseY)
{
    return UGUIComponent::PerformHitTest(MouseX, MouseY);
}
