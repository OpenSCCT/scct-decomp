// versus_guarded_member_forwarder_096c30.cpp -- a member that tail-calls a virtual of an object it points to, if there is one

class UnkType_10996c30_Target
{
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
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
};

class UnkType_10996c30
{
public:
    void UnkFunc_10996c30();

private:
    unsigned char unk_00[0x30];
    UnkType_10996c30_Target *Target;
};

// UnkType_10996c30::UnkFunc_10996c30
void UnkType_10996c30::UnkFunc_10996c30()
{
    if (Target != 0)
    {
        Target->VirtualSlot25();
    }
}
