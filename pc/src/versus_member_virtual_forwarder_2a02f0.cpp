// versus_member_virtual_forwarder_2a02f0.cpp -- a member that tail-calls a virtual of an object it points to

class UnkType_10ba02f0_Target
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
};

class UnkType_10ba02f0
{
public:
    void UnkFunc_10ba02f0();

private:
    unsigned char unk_00[0x4];
    UnkType_10ba02f0_Target *Target;
};

// UnkType_10ba02f0::UnkFunc_10ba02f0
void UnkType_10ba02f0::UnkFunc_10ba02f0()
{
    Target->VirtualSlot4();
}
