// MGM keeps this listener in static storage. Its secondary interface starts at +0xc.
#include "versus_build.h"
#include "unreal_types.h"

bool CloseMgmScreen();

class MgmListenerBase_22fdf0 {
public:
    virtual ~MgmListenerBase_22fdf0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual bool VirtualSlot5(INT Event);

    INT RefCount;
    BYTE Enabled;
};

class MgmListenerInterface_22fdf0 {
public:
    virtual ~MgmListenerInterface_22fdf0();
    virtual void VirtualSlot1();
};

class MgmScreenListener_22fdf0 : public MgmListenerBase_22fdf0, public MgmListenerInterface_22fdf0 {
public:
    virtual ~MgmScreenListener_22fdf0();
    virtual bool VirtualSlot5(INT Event);
};

MgmScreenListener_22fdf0::~MgmScreenListener_22fdf0()
{
}

bool MgmScreenListener_22fdf0::VirtualSlot5(INT)
{
    CloseMgmScreen();
    return true;
}
