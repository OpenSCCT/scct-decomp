// versus_member_virtual_forwarder_2a0270.cpp -- a member that tail-calls a virtual of an object it points to

class UnkType_10ba0270_Target
{
public:
    virtual void VirtualSlot0();
};

class UnkType_10ba0270
{
public:
    void UnkFunc_10ba0270();

private:
    unsigned char unk_00[0xc];
    UnkType_10ba0270_Target *Target;
};

// UnkType_10ba0270::UnkFunc_10ba0270
void UnkType_10ba0270::UnkFunc_10ba0270()
{
    Target->VirtualSlot0();
}
