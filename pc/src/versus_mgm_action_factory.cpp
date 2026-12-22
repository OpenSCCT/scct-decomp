// versus_mgm_action_factory.cpp -- makes the actions a Magma menu file names by kind

#include "versus_magma_library.h"

// Class and member names are invented; they follow the roles.

// What an event of a menu starts.
class MgmAction {
public:
    virtual ~MgmAction();
};

// Opens the page a link names. Its constructor is at 0x2b77f0.
class MgmPushPageAction : public MgmAction {
public:
    MgmPushPageAction();

private:
    DWORD unk_04[6];
};

// The library's own maker of actions. The five other makers are named by their vtable slots.
class MgmActionFactory {
public:
    virtual MgmAction *CreateAction(DWORD Kind);
    virtual MgmAction *CreateSlot1();
    virtual MgmAction *CreateSlot2();
    virtual MgmAction *CreateSlot3();
    virtual MgmAction *CreatePushPageAction();
    virtual MgmAction *CreateSlot5();
    virtual MgmAction *CreateSlot6();
};

// MgmActionFactory::CreateAction
MgmAction *MgmActionFactory::CreateAction(DWORD Kind)
{
    switch (Kind) {
    case 0:
        return CreateSlot1();
    case 2:
        return CreateSlot2();
    case 1:
        return CreateSlot3();
    case 3:
        return CreatePushPageAction();
    case 4:
        return CreateSlot5();
    case 5:
        return CreateSlot6();
    }
    return 0;
}

// MgmActionFactory::CreatePushPageAction
MgmAction *MgmActionFactory::CreatePushPageAction()
{
    return new MgmPushPageAction;
}
