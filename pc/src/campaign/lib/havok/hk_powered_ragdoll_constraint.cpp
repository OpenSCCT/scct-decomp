// hk_powered_ragdoll_constraint.cpp -- functions at file offsets 0x55e0e0 to 0x55f2f0.

// Thiscall method at VA 0x10e5e0e0: passes the object it is given to the method at VA 0x10e6d2a0 on
// the same object, then copies the member at 0x18 into that object's member at 0x04. The class and
// method names are invented.

struct UnkType_10e5e0e0_Arg
{
    int unk_00;
    int unk_04;
};

class UnkType_10e5e0e0
{
public:
    void Unk_10e6d2a0(UnkType_10e5e0e0_Arg* Object);
    void Unk_10e5e0e0(UnkType_10e5e0e0_Arg* Object);

private:
    int unk_00[6];
    int unk_18;
};

// UnkType_10e5e0e0::Unk_10e5e0e0
void UnkType_10e5e0e0::Unk_10e5e0e0(UnkType_10e5e0e0_Arg* Object)
{
    Unk_10e6d2a0(Object);
    Object->unk_04 = unk_18;
}

// Thiscall method at VA 0x10e5f2f0: passes its argument to the method at VA 0x10e60640, then to the
// method at VA 0x10e5e7d0, both on the same object. The class and method names are invented.

class UnkType_10e5f2f0
{
public:
    void Unk_10e60640(int Value);
    void Unk_10e5e7d0(int Value);
    void Unk_10e5f2f0(int Value);
};

// UnkType_10e5f2f0::Unk_10e5f2f0
void UnkType_10e5f2f0::Unk_10e5f2f0(int Value)
{
    Unk_10e60640(Value);
    Unk_10e5e7d0(Value);
}
