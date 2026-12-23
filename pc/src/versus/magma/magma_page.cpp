// magma_page.cpp -- the widgets of a Magma page, and what the page tells its handlers
#include <algorithm>
#include "heap.h"
#include "files.h"
#include "contents.h"
#include "children.h"
#include "../../unreal_types.h"

typedef std::list<MgmArea *, MagmaAllocator<MgmArea *> > MgmAreaList;

// FindAreaOfChild
MgmArea *FindAreaOfChild(MgmAreaList &Areas, MgmArea *First, MgmChild *Child)
{
    if (First) {
        MgmChildVector::iterator It;
        for (It = First->Children.begin(); It != First->Children.end(); ++It)
            if (*It == Child)
                return First;
    }
    for (MgmAreaList::iterator Area = Areas.begin(); Area != Areas.end(); ++Area) {
        if (*Area != First) {
            MgmChildVector::const_iterator It;
            for (It = (*Area)->Children.begin(); It != (*Area)->Children.end(); ++It)
                if (*It == Child)
                    return *Area;
        }
    }
    return 0;
}

// LinkNeighbors
void LinkNeighbors(MgmPage *Page)
{
    for (INT i = 0; i < (INT)Page->Children.size(); i++) {
        if (IsWidget(Page->GetElement(i))) {
            MgmWidget *Widget = (MgmWidget *)Page->GetElement(i);
            for (INT j = 0; j < MGMDIR_Count; j++)
                Widget->Neighbors[j] = (MgmWidget *)FindMgmChild(Page,
                    Widget->NeighborNames[j].c_str());
            Widget->ClearNeighborNames();
        }
    }
}

// SelectDefaultWidget
void SelectDefaultWidget(MgmPage *Page)
{
    bool bFound = false;
    MgmWidget *FirstEnabled = 0;
    INT i;
    Page->Focused = 0;
    for (i = 0; i < (INT)Page->Children.size(); i++) {
        if (IsWidget(Page->GetElement(i))) {
            MgmWidget *Widget = (MgmWidget *)Page->GetElement(i);
            if (Widget->bDefault && !bFound && Widget->bEnabled) {
                Page->Focused = Widget;
                bFound = true;
            }
            if (!FirstEnabled && Widget->bEnabled)
                FirstEnabled = Widget;
        }
    }
    if (!bFound && FirstEnabled)
        Page->Focused = FirstEnabled;
    if (Page->Focused) {
        for (i = 0; i < (INT)Page->Children.size(); i++) {
            if (IsWidget(Page->GetElement(i))) {
                MgmWidget *Widget = (MgmWidget *)Page->GetElement(i);
                if (Widget != Page->Focused && Widget->bFocused && Widget->bEnabled)
                    Widget->EndFocus();
            }
        }
        Page->Focused->BeginFocus(0);
    }
}

// FindPackageOfMaterial
MgmPackage *FindPackageOfMaterial(MgmPackageList &Packages, MgmPackage *First,
    MgmMaterial *Material)
{
    if (First && std::find(First->Materials.begin(), First->Materials.end(), Material)
        != First->Materials.end())
        return First;
    for (MgmPackageList::iterator It = Packages.begin(); It != Packages.end(); ++It) {
        if (*It != First && std::find((*It)->Materials.begin(), (*It)->Materials.end(), Material)
            != (*It)->Materials.end())
            return *It;
    }
    return 0;
}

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

// MgmPage::Activate
void MgmPage::Activate()
{
    for (MgmPageHandlerVector::reverse_iterator It = Handlers.rbegin(); It != Handlers.rend();
        ++It)
        if ((*It)->bActive && (*It)->OnActivate(this))
            break;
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

// MgmPage::Tick
void MgmPage::Tick(FLOAT DeltaSeconds)
{
    if (DeltaSeconds > 0.1f)
        DeltaSeconds = 0.1f;
    MgmArea::Tick(DeltaSeconds);
    if (!Cursors.empty())
        Cursors.back()->Tick(DeltaSeconds);
    for (MgmPageHandlerVector::reverse_iterator It = Handlers.rbegin(); It != Handlers.rend(); ++It)
        if ((*It)->bActive && (*It)->OnTick(this, DeltaSeconds))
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
