// versus_member_virtual_forwarder_2a18c0.cpp -- a member that tail-calls a virtual of an object it points to

class UnkType_10ba18c0_Target
{
public:
    virtual void VirtualSlot0();
};

class UnkType_10ba18c0
{
public:
    void UnkFunc_10ba18c0();

private:
    unsigned char unk_00[0x10];
    UnkType_10ba18c0_Target *Target;
};

// UnkType_10ba18c0::UnkFunc_10ba18c0
void UnkType_10ba18c0::UnkFunc_10ba18c0()
{
    Target->VirtualSlot0();
}
