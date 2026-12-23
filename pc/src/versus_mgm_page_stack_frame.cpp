// versus_mgm_page_stack_frame.cpp -- drawing and key input of the MGM page stack

#include "versus_mgm_draw_state.h"
#include "versus_mgm_menu_system.h"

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
