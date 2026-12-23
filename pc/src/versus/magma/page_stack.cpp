// page_stack.cpp -- opens and closes pages of the Magma library
#include "magma_allocator.h"
#include "../menus/mgm_menu_system.h"
#include "draw_state.h"

// MgmPageStack::Draw: every page from the top-level one up, then the cursor.
void MgmPageStack::Draw()
{
    GMgmRenderState->ResetDepth();
    GMgmRenderState->unk_1e0 = -1;
    for (DWORD i = TopLevelIndex; i < Entries.size(); ++i)
        Entries[i].Page->Render();
    if (!Entries.empty())
        Entries.back().Page->DrawCursor(MousePosition);
}

// MgmPageStack::KeyDown
bool MgmPageStack::KeyDown(const MgmKeyEvent &Event)
{
    if (Entries.empty())
        return false;
    return Entries.back().Page->KeyDown(Event);
}

// MgmPageStack::KeyUp
bool MgmPageStack::KeyUp(const MgmKeyEvent &Event)
{
    if (Entries.empty())
        return false;
    return Entries.back().Page->KeyUp(Event);
}

// MgmPageStack::Tick
void MgmPageStack::Tick(FLOAT DeltaSeconds)
{
    for (DWORD i = TopLevelIndex; i < Entries.size(); ++i)
        Entries[i].Page->Tick(DeltaSeconds);
}

// MgmPageStack::PopPage
void MgmPageStack::PopPage(bool bAll, signed char MaxPriority)
{
    bool bRemovedTopLevel = false;
    INT Index;
    do {
        Index = Entries.size() - 1;
        for (; Index >= 0; --Index)
            if (Entries[Index].Priority <= MaxPriority)
                break;
        if (Index < 0)
            return;

        MgmPageStackEntry Removed = Entries[Index];
        Entries.erase(Entries.begin() + Index);
        if (bActive)
            Removed.Page->Deactivate();
        if (Removed.bTopLevel) {
            bRemovedTopLevel = true;
            break;
        }
        if (bActive) {
            for (INT i = Index - 1; i >= 0; --i) {
                Entries[i].Page->PagePopped(Removed.Page);
                if (Entries[i].bTopLevel)
                    break;
            }
        }
    } while (bAll);

    UpdateTopLevelIndex();
    if (bRemovedTopLevel) {
        for (INT i = TopLevelIndex; i < Index; ++i) {
            if (bPlayOnShow)
                Entries[i].Page->SetTime(0.0f, true);
            if (bActive)
                Entries[i].Page->Activate();
        }
    }
    if (!Entries.empty())
        Entries.back().Page->UpdateMouse(MgmMouseEvent(0, MousePosition));
}

// MgmPageStack::PushPage
void MgmPageStack::PushPage(MgmPage *Page, bool bTopLevel, signed char Priority)
{
    INT Index = Entries.size();
    while (Index > 0 && Priority < Entries[Index - 1].Priority)
        --Index;

    bTopLevel = bTopLevel || Entries.empty();
    if (bActive) {
        if (bTopLevel) {
            for (INT i = Index - 1; i >= TopLevelIndex; --i)
                Entries[i].Page->Deactivate();
        } else {
            for (INT i = Index - 1; i >= TopLevelIndex; --i)
                Entries[i].Page->PagePushed(Page);
        }
    }

    Entries.insert(Entries.begin() + Index, MgmPageStackEntry(Page, bTopLevel, Priority));
    if (bTopLevel && Index > TopLevelIndex)
        TopLevelIndex = Index;
    if (bActive)
        Page->Activate();
    if (bPlayOnShow) {
        Page->SetTime(0.0f, true);
        Page->SetPlaying(true);
    }
    Page->UpdateMouse(MgmMouseEvent(0, MousePosition));
}
