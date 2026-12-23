// versus_gui_page_bounds.cpp -- whether the mouse is over a page of the GUI
//
// Only the slot the two classes share is declared.

#include "versus_build.h"
#include "unreal_types.h"

class UGUIComponent {
public:
    virtual UBOOL PerformInBounds(INT MouseX, INT MouseY);
};

class UGUIPage : public UGUIComponent {
public:
    virtual UBOOL PerformInBounds(INT MouseX, INT MouseY);
};

// 0x159e00: UGUIPage::PerformInBounds: a page answers like any component.
UBOOL UGUIPage::PerformInBounds(INT MouseX, INT MouseY)
{
    return UGUIComponent::PerformInBounds(MouseX, MouseY);
}
