// versus_mgm_default_constructors.cpp -- two Magma objects whose construction sets only a vtable

#include "unreal_types.h"

class MgmVisitor;
class MgmFileReader;

// Plays a sound of the menus: vtable at VA 0x10bf1ca4. A menu file calls the action PlaySound.
// The class name is invented.
class MgmSoundAction {
public:
    MgmSoundAction();
    virtual ~MgmSoundAction();
    virtual void Accept(MgmVisitor &Visitor);
    virtual void Execute();

    INT Sound;
};

// The library's default object maker: vtable at VA 0x10bf0da4. The name is the one
// versus_mgm_host_creators.cpp invented.
class MgmDefaultHost_2a17c0 {
public:
    MgmDefaultHost_2a17c0();
    virtual ~MgmDefaultHost_2a17c0();
    virtual MgmFileReader *CreateObject(DWORD Arg0, DWORD Arg1, DWORD Arg2);
};

// MgmSoundAction::MgmSoundAction: leaves the sound for the reader to set.
MgmSoundAction::MgmSoundAction()
{
}

// MgmDefaultHost_2a17c0::MgmDefaultHost_2a17c0
MgmDefaultHost_2a17c0::MgmDefaultHost_2a17c0()
{
}
