// The MGM static listener uses a reference-counted primary base and a second event interface.
#include "../build.h"
#include "../../unreal_types.h"

bool CloseMgmScreen();

class MgmReferenceCounted_2266c0 {
public:
    MgmReferenceCounted_2266c0() : RefCount(0), Enabled(1) {}
    virtual ~MgmReferenceCounted_2266c0() {}

    INT RefCount;
    BYTE Enabled;
};

class MgmListenerInterface_1509e0 {
public:
    virtual ~MgmListenerInterface_1509e0() {}
    virtual void OnEvent(INT Event) = 0;
};

class MgmListenerBase_22fdf0 : public MgmReferenceCounted_2266c0, public MgmListenerInterface_1509e0 {
public:
    MgmListenerBase_22fdf0() { ++RefCount; }
    virtual ~MgmListenerBase_22fdf0() {}
    virtual INT VirtualSlot1() { return 0; }
    virtual bool VirtualSlot2(INT) { return false; }
    virtual bool VirtualSlot3(INT) { return false; }
    virtual bool VirtualSlot4(INT) { return false; }
    virtual bool VirtualSlot5(INT Event) = 0;
    virtual bool VirtualSlot6(INT, INT) { return false; }
    virtual bool VirtualSlot7(INT, INT) { return false; }
    virtual bool VirtualSlot8(INT, INT) { return false; }
    virtual bool VirtualSlot9(INT, INT) { return false; }
    virtual bool VirtualSlot10(INT, INT) { return false; }
    virtual bool VirtualSlot11(INT, INT) { return false; }
    virtual bool VirtualSlot12(INT) { return false; }
    virtual bool VirtualSlot13(INT) { return false; }
    virtual void OnEvent(INT) {}
};

class MgmScreenListener_22fdf0 : public MgmListenerBase_22fdf0 {
public:
    MgmScreenListener_22fdf0();
    virtual ~MgmScreenListener_22fdf0();
    virtual bool VirtualSlot5(INT Event);
};

MgmScreenListener_22fdf0::MgmScreenListener_22fdf0()
{
}

MgmScreenListener_22fdf0::~MgmScreenListener_22fdf0()
{
}

bool MgmScreenListener_22fdf0::VirtualSlot5(INT)
{
    CloseMgmScreen();
    return true;
}
