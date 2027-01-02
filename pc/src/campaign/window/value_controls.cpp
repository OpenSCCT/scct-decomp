// value_controls.cpp -- the controls in which a property line shows its value
//
// The names of the functions are those of Versus.
#include "window.h"
#include "window_resources.h"

// VIEW: part of WLabel, to be joined with window/window.h
class WFramedLabel : public WLabel {
public:
    void OpenWindow(UBOOL bVisible, UBOOL bEdge, DWORD Style);                  // 0x40c090
};

// WComboBox::WComboBox: without a window procedure of its own the box takes the one of its class.
WComboBox::WComboBox(WWindow *InOwner, INT InId, WNDPROC InSuperProc)
    : WControl(InOwner, InId, InSuperProc ? InSuperProc : SuperProc)
{
}

// WLabel::OpenWindow: creates the window of the label, with a sunken edge on request. The name
// follows the other controls.
void WFramedLabel::OpenWindow(UBOOL bVisible, UBOOL bEdge, DWORD Style)
{
    PerformCreateWindowEx(bEdge ? WS_EX_CLIENTEDGE : 0, 0, WS_CHILD | (bVisible ? WS_VISIBLE : 0) | Style, 0, 0, 0, 0,
        *OwnerWindow, (HMENU)ControlId, hInstance);
    SendMessageX(*this, WM_SETFONT, (WPARAM)GetStockObject(DEFAULT_GUI_FONT), 0);
}

// Scaffolding: a caller of the constructor of WTrackBar, which stands in window.h.
WTrackBar *NewTrackBar(WWindow *Owner)
{
    return new WTrackBar(Owner);
}
