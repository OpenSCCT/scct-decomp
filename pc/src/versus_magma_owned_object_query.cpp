// versus_magma_owned_object_query.cpp -- a Magma object that answers for the one it owns
//
// The classes are named as where the owner's destructor is recorded (0x150910).

typedef int INT;

class OwnedObject_150910 {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual void VirtualSlot10();
    virtual INT VirtualSlot11();
};

class UnnamedClass_150910 {
public:
    virtual ~UnnamedClass_150910();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual INT VirtualSlot4();

    OwnedObject_150910 *Child;          // 0x04
};

// 0x1509d0: UnnamedClass_150910::VirtualSlot4
INT UnnamedClass_150910::VirtualSlot4()
{
    if (!Child)
        return 0;
    return Child->VirtualSlot11();
}
