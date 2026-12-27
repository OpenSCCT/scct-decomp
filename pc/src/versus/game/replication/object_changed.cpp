// object_changed.cpp -- whether a replicated object reference has to be sent

#include "../../build.h"
#include "../../../unreal_types.h"
#include "../../net/channels.h"

class UPackageMap
{
public:
    virtual void VirtualSlot0(); virtual void VirtualSlot1();
    virtual void VirtualSlot2(); virtual void VirtualSlot3();
    virtual void VirtualSlot4(); virtual void VirtualSlot5();
    virtual void VirtualSlot6(); virtual void VirtualSlot7();
    virtual void VirtualSlot8(); virtual void VirtualSlot9();
    virtual void VirtualSlot10(); virtual void VirtualSlot11();
    virtual void VirtualSlot12(); virtual void VirtualSlot13();
    virtual void VirtualSlot14(); virtual void VirtualSlot15();
    virtual void VirtualSlot16(); virtual void VirtualSlot17();
    virtual void VirtualSlot18(); virtual void VirtualSlot19();
    virtual void VirtualSlot20(); virtual void VirtualSlot21();
    virtual UBOOL CanSerializeObject(void *Object);     // slot 22
};

// CanSerializeObject: an object that the other side does not know yet keeps the actor dirty and
// counts as none
bool CanSerializeObject(UPackageMap *Map, void *Object, void *Recent, UActorChannel *Channel)
{
    if (Map->CanSerializeObject(Object))
        return Object != Recent;
    Channel->bActorMustStayDirty = 1;
    return Recent != 0;
}

// Scaffolding for the link, not part of the units.
// Built with /Ob1 so the driver calls the helper instead of inlining it, as retail callers do.
void Sink(int);
void Driver_92f70(UPackageMap **O, UActorChannel **T, void **A, void **B)
{
    Sink(CanSerializeObject(O[0], A[0], B[0], T[0]));
    Sink(CanSerializeObject(O[1], A[1], B[1], T[1]));
    Sink(CanSerializeObject(O[2], A[2], B[2], T[2]));
    Sink(CanSerializeObject(O[3], A[3], B[3], T[3]));
    Sink(CanSerializeObject(O[4], A[4], B[4], T[4]));
    Sink(CanSerializeObject(O[5], A[5], B[5], T[5]));
    Sink(CanSerializeObject(O[6], A[6], B[6], T[6]));
    Sink(CanSerializeObject(O[7], A[7], B[7], T[7]));
    Sink(CanSerializeObject(O[8], A[8], B[8], T[8]));
    Sink(CanSerializeObject(O[9], A[9], B[9], T[9]));
    Sink(CanSerializeObject(O[10], A[10], B[10], T[10]));
    Sink(CanSerializeObject(O[11], A[11], B[11], T[11]));
}
