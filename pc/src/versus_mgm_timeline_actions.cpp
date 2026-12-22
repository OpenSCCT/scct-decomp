// versus_mgm_timeline_actions.cpp -- the Magma actions that stop and continue a linked area
//
// A menu file calls these actions Stop and Continue (name table 7 at VA 0x10c40008). Execute is
// the third slot of the vtables at 0x10bf0de4 and 0x10bf0dd4. Class and method names are
// invented.

#include "versus_mgm_heap.h"
#include "versus_mgm_elements.h"

// Acts on the area a link names.
class MgmLinkAction : public MgmAction {
public:
    virtual void Accept(MgmVisitor &Visitor);
    virtual void Execute() = 0;

    MgmAreaLink Link;
};

class MgmStopAction : public MgmLinkAction {
public:
    virtual void Accept(MgmVisitor &Visitor);
    virtual void Execute();
};

class MgmContinueAction : public MgmLinkAction {
public:
    virtual void Accept(MgmVisitor &Visitor);
    virtual void Execute();
};

// MgmStopAction::Execute
void MgmStopAction::Execute()
{
    if (Link.Area)
        Link.Area->SetPlaying(false);
}

// MgmContinueAction::Execute
void MgmContinueAction::Execute()
{
    if (Link.Area)
        Link.Area->SetPlaying(true);
}
