// versus_mgm_page_events.cpp -- the widgets of a Magma page, and what the page tells its handlers

#include "versus_mgm_heap.h"
#include "versus_mgm_files.h"
#include "versus_mgm_contents.h"

// MgmPage::SelectFocused: finds the widget that has the focus.
void MgmPage::SelectFocused()
{
    for (INT i = 0; i < (INT)Children.size(); i++) {
        MgmWidget *Widget = (MgmWidget *)GetElement(i);
        if (IsWidget(Widget) && Widget->bFocused) {
            Focused = Widget;
            break;
        }
    }
}

// MgmPage::HitTest
MgmWidget *MgmPage::HitTest(const MgmPoint &Position) const
{
    for (INT i = Children.size() - 1; i >= 0; i--) {
        MgmWidget *Widget = (MgmWidget *)GetElement(i);
        if (IsWidget(Widget) && Widget->Visible) {
            MgmImageRegion Bounds;
            Widget->Content->GetBounds(Bounds);
            if (Bounds.Contains(Position))
                return Widget;
        }
    }
    return 0;
}

// MgmPage::KeyDown
bool MgmPage::KeyDown(const MgmKeyEvent &Event)
{
    if (Focused) {
        SelectFocused();
        return Focused->Content->OnKeyDown(*Focused, Event);
    }
    return false;
}

// MgmPage::KeyUp
bool MgmPage::KeyUp(const MgmKeyEvent &Event)
{
    if (Focused) {
        SelectFocused();
        return Focused->Content->OnKeyUp(*Focused, Event);
    }
    return false;
}

// MgmPage::Activate
void MgmPage::Activate()
{
    for (MgmPageHandlerVector::reverse_iterator It = Handlers.rbegin(); It != Handlers.rend();
        ++It)
        if ((*It)->bActive && (*It)->OnActivate(this))
            break;
}

// MgmPage::PagePushed
void MgmPage::PagePushed(MgmPage *Pushed)
{
    for (MgmPageHandlerVector::reverse_iterator It = Handlers.rbegin(); It != Handlers.rend();
        ++It)
        if ((*It)->bActive && (*It)->OnPagePushed(this, Pushed))
            break;
}

// MgmPage::PagePopped
void MgmPage::PagePopped(MgmPage *Popped)
{
    for (MgmPageHandlerVector::reverse_iterator It = Handlers.rbegin(); It != Handlers.rend();
        ++It)
        if ((*It)->bActive && (*It)->OnPagePopped(this, Popped))
            break;
}
