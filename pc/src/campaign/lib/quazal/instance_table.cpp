// instance_table.cpp -- functions at file offsets 0x4c7320 to 0x4c75f0.

// File offset 0x4c7320, VA 0x10dc7320: the constructor installs the vtable at 0x11143e98 and passes
// the new object to the method at 0x10dc72c0 of what the function at 0x10dc7080 returns. The class,
// function and method names are invented; the offset and the bytes are the binary's.

class UnkType_10dc7320;

class UnkType_10dc7320_Callee
{
public:
    void Unk_10dc72c0(UnkType_10dc7320* Item);
};

UnkType_10dc7320_Callee* Unk_10dc7080();

class UnkType_10dc7320
{
public:
    UnkType_10dc7320();

    virtual void VirtualSlot0();
};

// UnkType_10dc7320::UnkType_10dc7320
UnkType_10dc7320::UnkType_10dc7320()
{
    Unk_10dc7080()->Unk_10dc72c0(this);
}

// Constructor at VA 0x10dc75f0: runs the base constructor at VA 0x10d98ab0 and clears the dword at
// offset 0x24. All names are invented.

class UnkType_10d98ab0
{
public:
    UnkType_10d98ab0();

private:
    unsigned char unk_00[0x24];
};

class UnkType_10dc75f0 : public UnkType_10d98ab0
{
public:
    UnkType_10dc75f0();

private:
    int unk_24;
};

// UnkType_10dc75f0::UnkType_10dc75f0
UnkType_10dc75f0::UnkType_10dc75f0()
{
    unk_24 = 0;
}
