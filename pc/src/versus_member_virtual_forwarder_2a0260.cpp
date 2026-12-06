// versus_member_virtual_forwarder_2a0260.cpp -- a member that tail-calls a virtual of an object it points to

class UnkType_10ba0260_Target
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
};

class UnkType_10ba0260
{
public:
    void UnkFunc_10ba0260();

private:
    unsigned char unk_00[0x8];
    UnkType_10ba0260_Target *Target;
};

// UnkType_10ba0260::UnkFunc_10ba0260
void UnkType_10ba0260::UnkFunc_10ba0260()
{
    Target->VirtualSlot1();
}
