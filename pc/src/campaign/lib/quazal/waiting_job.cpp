// waiting_job.cpp -- functions at file offsets 0x4c7560 to 0x4c75a0.

// File offset 0x4c7560, VA 0x10dc7560: the constructor runs the base constructor at 0x10dc1560 with
// Value, installs the vtable at 0x1113df08, clears the int at offset 0x64 and calls the method at
// 0x10dc14d0 with 0. The class, method, member and parameter names are invented; the offset and the
// bytes are the binary's.

class UnkType_10dc7560_Base
{
public:
    unsigned char unk_4[0x60];

    UnkType_10dc7560_Base(int Value);

    virtual void VirtualSlot0();

    void Unk_10dc14d0(int State);
};

class UnkType_10dc7560 : public UnkType_10dc7560_Base
{
public:
    int unk_64;

    UnkType_10dc7560(int Value);

    virtual void VirtualSlot0();
};

// UnkType_10dc7560::UnkType_10dc7560
UnkType_10dc7560::UnkType_10dc7560(int Value)
    : UnkType_10dc7560_Base(Value)
{
    unk_64 = 0;
    Unk_10dc14d0(0);
}

// File offset 0x4c75a0, VA 0x10dc75a0: when the int at offset 0x64 is positive it calls the method
// at 0x10dc14d0 with 0 and copies that int to offset 0x1c; otherwise it calls the method with 4.
// The class, method and member names are invented; the offset and the bytes are the binary's.

class UnkType_10dc75a0
{
public:
    unsigned char unk_0[0x1c];
    int unk_1c;
    unsigned char unk_20[0x44];
    int unk_64;

    void Unk_10dc14d0(int State);
    void Unk_10dc75a0();
};

// UnkType_10dc75a0::Unk_10dc75a0
void UnkType_10dc75a0::Unk_10dc75a0()
{
    if ( unk_64 > 0 )
    {
        Unk_10dc14d0(0);
        unk_1c = unk_64;
    }
    else
    {
        Unk_10dc14d0(4);
    }
}
