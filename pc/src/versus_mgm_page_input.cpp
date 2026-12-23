// versus_mgm_page_input.cpp -- mouse dispatch, handlers and deactivation of Magma pages

#include "versus_mgm_heap.h"
#include "versus_mgm_contents.h"

// MgmPage::UpdateMouse
bool MgmPage::UpdateMouse(const MgmMouseEvent &Event)
{
    if (Captured) {
        Captured->Content->OnMouseMove(*Captured, Event);
        return true;
    }
    MgmWidget *Hit = HitTest(Event.Position);
    if (Hit != Hovered) {
        if (Hovered)
            Hovered->Content->OnMouseLeave(*Hovered);
        Hovered = Hit;
        if (Hit)
            Hit->Content->OnMouseEnter(*Hit);
    }
    if (Hit)
        Hit->Content->OnMouseMove(*Hit, Event);
    return true;
}

// MgmPage::Deactivate
void MgmPage::Deactivate()
{
    if (Hovered) {
        Hovered->Content->OnMouseLeave(*Hovered);
        Hovered = 0;
    }
    if (Captured)
        Captured = 0;
    for (MgmPageHandlerVector::reverse_iterator It = Handlers.rbegin(); It != Handlers.rend();
        ++It)
        if ((*It)->bActive && (*It)->OnDeactivate(this))
            break;
}

// MgmPage::PopHandler
MgmPageHandlerReference MgmPage::PopHandler()
{
    MgmPageHandlerReference Result;
    if (!Handlers.empty()) {
        Result = Handlers.back();
        Handlers.pop_back();
    }
    return Result;
}

// MgmPage::PushHandler
void MgmPage::PushHandler(MgmPageHandlerReference Handler)
{
    Handlers.push_back(Handler);
}
