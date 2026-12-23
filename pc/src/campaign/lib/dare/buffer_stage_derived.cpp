// buffer_stage_derived.cpp -- functions at file offsets 0x7731c0 to 0x7733e0.

// File offset 0x7731c0, VA 0x110731c0: when the pointer at 0x50 is set it passes it to the stdcall
// function at VA 0x1103c870 (which forwards it to slot 2 of the object at VA 0x111c88a0) and clears
// the words at 0x50 and 0x54. The class, method and member names are invented; the offsets and the
// callee's address are the binary's.

void __stdcall Unk_1103c870(void* Pointer);

class UnkType_110731c0
{
public:
    void Unk_110731c0();

    unsigned char unk_0[0x50];
    void* unk_50;
    int unk_54;
};

// UnkType_110731c0::Unk_110731c0
void UnkType_110731c0::Unk_110731c0()
{
    if ( unk_50 != 0 )
    {
        Unk_1103c870(unk_50);
        unk_50 = 0;
        unk_54 = 0;
    }
}

// File offset 0x7733c0, VA 0x110733c0: a constructor: it runs the base constructor at VA
// 0x1106eb00, zeroes the words at 0x4c, 0x50 and 0x54 and installs the vtable at VA 0x11177210. The
// class names are invented; the offsets and the addresses are the binary's.

class UnkType_110733c0_Base
{
public:
    UnkType_110733c0_Base();
    virtual ~UnkType_110733c0_Base();

    unsigned char unk_4[0x4c - 0x4];
};

class UnkType_110733c0 : public UnkType_110733c0_Base
{
public:
    UnkType_110733c0();
    virtual ~UnkType_110733c0();

    int unk_4c;
    int unk_50;
    int unk_54;
};

// UnkType_110733c0::UnkType_110733c0
UnkType_110733c0::UnkType_110733c0()
{
    unk_4c = 0;
    unk_50 = 0;
    unk_54 = 0;
}

// File offset 0x7733e0, VA 0x110733e0: a destructor: it installs the vtable at VA 0x11177210,
// releases the pointer at 0x50 through the stdcall function at VA 0x1103c870 (which forwards it to
// slot 2 of the object at VA 0x111c88a0) when it is set, clearing the words at 0x50 and 0x54, and
// runs the base destructor at VA 0x1106eb50. The class names are invented; the offsets and the
// addresses are the binary's.

class UnkType_110733e0_Base
{
public:
    virtual ~UnkType_110733e0_Base();

    unsigned char unk_4[0x50 - 0x4];
};

class UnkType_110733e0 : public UnkType_110733e0_Base
{
public:
    virtual ~UnkType_110733e0();

    void* unk_50;
    int unk_54;
};

// UnkType_110733e0::~UnkType_110733e0
UnkType_110733e0::~UnkType_110733e0()
{
    if ( unk_50 != 0 )
    {
        Unk_1103c870(unk_50);
        unk_50 = 0;
        unk_54 = 0;
    }
}
