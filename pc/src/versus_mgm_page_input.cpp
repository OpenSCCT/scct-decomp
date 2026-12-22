// versus_mgm_page_input.cpp -- mouse dispatch, handlers and deactivation of Magma pages

#include "versus_mgm_heap.h"
#include "versus_mgm_widgets.h"

// MgmPage::UpdateMouse
bool MgmPage::UpdateMouse(const MgmMouseEvent &Mouse)
{
    if (Captured) {
        Captured->Content->OnMouseMove(Captured, Mouse);
        return true;
    }
    MgmWidget *Hit = HitTest(Mouse.Position);
    if (Hit != Hovered) {
        if (Hovered)
            Hovered->Content->OnMouseLeave(Hovered);
        Hovered = Hit;
        if (Hit)
            Hit->Content->OnMouseEnter(Hit);
    }
    if (Hit)
        Hit->Content->OnMouseMove(Hit, Mouse);
    return true;
}

// MgmPage::Deactivate
void MgmPage::Deactivate()
{
    if (Hovered) {
        Hovered->Content->OnMouseLeave(Hovered);
        Hovered = 0;
    }
    if (Captured)
        Captured = 0;
    for (MgmHandlerVector::iterator It = Handlers.end(); It != Handlers.begin(); --It) {
        MgmHandler *Handler = It[-1].Object;
        if (Handler->bActive && Handler->OnDeactivate(this))
            break;
    }
}

// MgmPage::PopHandler
MgmHandlerReference MgmPage::PopHandler()
{
    MgmHandlerReference Result;
    if (!Handlers.empty()) {
        Result = Handlers.back();
        Handlers.pop_back();
    }
    return Result;
}

// MgmPage::PushHandler
void MgmPage::PushHandler(MgmHandlerReference Handler)
{
    Handlers.push_back(Handler);
}
