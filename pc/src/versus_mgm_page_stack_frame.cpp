// versus_mgm_page_stack_frame.cpp -- drawing and key input of the MGM page stack

#include "versus_mgm_page_stack.h"
#include "versus_mgm_render_state.h"

// A page as the stack sees it. Its virtual functions are named by what the callers do.
class MgmPage {
public:
    virtual ~MgmPage();
    virtual void VirtualSlot1();
    virtual void Tick(FLOAT DeltaSeconds);
    virtual void Draw();

    void DrawPointer(const MgmPoint &Position);
    bool KeyHeld(const void *Key);
    bool KeyReleased(const void *Key);
};

struct MgmPageEntry {
    MgmPage *Page;
    bool TopLevel;
    signed char Priority;
};

// The same page stack as MgmPageStack, with the page type its drawing code needs.
class MgmPageDrawStack {
public:
    void Draw();
    bool KeyHeld(const void *Key);
    bool KeyReleased(const void *Key);
    void Tick(FLOAT DeltaSeconds);

private:
    std::vector<MgmPageEntry> Entries;
    INT TopLevelIndex;
    bool Active, PlayOnShow;
    MgmPoint MousePosition;
};

// MgmPageDrawStack::Draw: every page from the top-level one up, then the pointer.
void MgmPageDrawStack::Draw()
{
    GMgmRenderState->ResetDepth();
    GMgmRenderState->unk_1e0 = -1;
    for (DWORD i = TopLevelIndex; i < Entries.size(); ++i)
        Entries[i].Page->Draw();
    if (!Entries.empty())
        Entries.back().Page->DrawPointer(MousePosition);
}

// MgmPageDrawStack::KeyHeld
bool MgmPageDrawStack::KeyHeld(const void *Key)
{
    if (Entries.empty())
        return false;
    return Entries.back().Page->KeyHeld(Key);
}

// MgmPageDrawStack::KeyReleased
bool MgmPageDrawStack::KeyReleased(const void *Key)
{
    if (Entries.empty())
        return false;
    return Entries.back().Page->KeyReleased(Key);
}

// MgmPageDrawStack::Tick
void MgmPageDrawStack::Tick(FLOAT DeltaSeconds)
{
    for (DWORD i = TopLevelIndex; i < Entries.size(); ++i)
        Entries[i].Page->Tick(DeltaSeconds);
}
