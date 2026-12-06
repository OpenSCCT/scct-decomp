// versus_member_virtual_forwarder_2a0250.cpp -- a member that tail-calls a virtual of an object it points to

class UnkType_10ba0250_Target
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
};

class UnkType_10ba0250
{
public:
    void UnkFunc_10ba0250();

private:
    unsigned char unk_00[0x4];
    UnkType_10ba0250_Target *Target;
};

// UnkType_10ba0250::UnkFunc_10ba0250
void UnkType_10ba0250::UnkFunc_10ba0250()
{
    Target->VirtualSlot3();
}
