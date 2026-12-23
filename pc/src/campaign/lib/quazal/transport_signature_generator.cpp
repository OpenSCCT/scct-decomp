// transport_signature_generator.cpp -- functions at file offsets 0x4ef110 to 0x4efad0.

// File offset 0x4ef110, VA 0x10def110: it makes the virtual call in slot 2 on the object at offset
// 4 and then clears that pointer. The class, method and member names are invented; the offset and
// the bytes are the binary's.

class UnkType_10def110_Inner
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
};

class UnkType_10def110
{
public:
    int unk_0;
    UnkType_10def110_Inner* unk_4;

    void Unk_10def110();
};

// UnkType_10def110::Unk_10def110
void UnkType_10def110::Unk_10def110()
{
    unk_4->VirtualSlot2();
    unk_4 = 0;
}

// File offset 0x4efad0, VA 0x10defad0: the constructor runs the base constructor at 0x10def9d0 with
// 8 and 0x40 and installs the vtable at 0x11148924. The class names are invented; the offset and
// the bytes are the binary's.

class UnkType_10defad0_Base
{
public:
    UnkType_10defad0_Base(int Count, int Size);

    virtual void VirtualSlot0();
};

class UnkType_10defad0 : public UnkType_10defad0_Base
{
public:
    UnkType_10defad0();

    virtual void VirtualSlot0();
};

// UnkType_10defad0::UnkType_10defad0
UnkType_10defad0::UnkType_10defad0()
    : UnkType_10defad0_Base(8, 0x40)
{
}
