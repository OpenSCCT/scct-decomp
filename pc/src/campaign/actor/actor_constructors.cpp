// actor_constructors.cpp -- functions at file offsets 0x94ee0 to 0x961f0.

// Constructor at VA 0x10994ee0 (vtable at VA 0x110c71d8): runs the base class constructor at VA
// 0x10cd7930 and the inline constructor of the intermediate class, then zeroes the 16-byte record
// at 0x1cc except its float at 0x1d4, which it sets to 1e-8. The class and member names are
// invented; the offsets, the values and the addresses are the binary's.

struct UnkType_10994ee0_Sub
{
    UnkType_10994ee0_Sub() : unk_00(0), unk_04(0), unk_08(1e-8f), unk_0c(0)
    {
    }

    int unk_00;
    int unk_04;
    float unk_08;
    int unk_0c;
};

class UnkType_10994ee0_Base
{
public:
    UnkType_10994ee0_Base();
    virtual ~UnkType_10994ee0_Base();

private:
    unsigned char unk_04[0x1cc - 0x04];
};

class UnkType_10994ee0_Middle : public UnkType_10994ee0_Base
{
public:
    virtual ~UnkType_10994ee0_Middle();

private:
    UnkType_10994ee0_Sub unk_1cc;
};

class UnkType_10994ee0 : public UnkType_10994ee0_Middle
{
public:
    UnkType_10994ee0();
    virtual ~UnkType_10994ee0();

private:
};

// UnkType_10994ee0::UnkType_10994ee0
UnkType_10994ee0::UnkType_10994ee0()
{
}

// Constructor at VA 0x10994f40 (vtable at VA 0x110c7470): runs the base class constructor at VA
// 0x10cd7930 and the inline constructor of the intermediate class, then zeroes the 16-byte record
// at 0x1cc except its float at 0x1d4, which it sets to 1e-8. The class and member names are
// invented; the offsets, the values and the addresses are the binary's.

struct UnkType_10994f40_Sub
{
    UnkType_10994f40_Sub() : unk_00(0), unk_04(0), unk_08(1e-8f), unk_0c(0)
    {
    }

    int unk_00;
    int unk_04;
    float unk_08;
    int unk_0c;
};

class UnkType_10994f40_Base
{
public:
    UnkType_10994f40_Base();
    virtual ~UnkType_10994f40_Base();

private:
    unsigned char unk_04[0x1cc - 0x04];
};

class UnkType_10994f40_Middle : public UnkType_10994f40_Base
{
public:
    virtual ~UnkType_10994f40_Middle();

private:
    UnkType_10994f40_Sub unk_1cc;
};

class UnkType_10994f40 : public UnkType_10994f40_Middle
{
public:
    UnkType_10994f40();
    virtual ~UnkType_10994f40();

private:
};

// UnkType_10994f40::UnkType_10994f40
UnkType_10994f40::UnkType_10994f40()
{
}

// Static function at VA 0x109961f0 taking a block: when it is set, constructs an object in it with
// the class's inline constructor (vtable at VA 0x110c71d8): the base class constructor at VA
// 0x10cd7930, then the 16-byte record at 0x1cc zeroed except its float at 0x1d4, set to 1e-8.
// guess: the engine's InternalConstructor of a class. The class and member names are invented; the
// offsets, the values and the addresses are the binary's.

inline void* operator new(unsigned int Size, void* Block)
{
    return Block;
}

class UnkType_109961f0_Base
{
public:
    UnkType_109961f0_Base();
    virtual ~UnkType_109961f0_Base();

private:
    unsigned char unk_04[0x1cc - 0x04];
};

struct UnkType_109961f0_Sub
{
    UnkType_109961f0_Sub() : unk_00(0), unk_04(0), unk_08(1e-8f), unk_0c(0)
    {
    }

    int unk_00;
    int unk_04;
    float unk_08;
    int unk_0c;
};

class UnkType_109961f0_Middle : public UnkType_109961f0_Base
{
public:
    virtual ~UnkType_109961f0_Middle();

private:
    UnkType_109961f0_Sub unk_1cc;
};

class UnkType_109961f0 : public UnkType_109961f0_Middle
{
public:
    UnkType_109961f0()
    {
    }

    virtual ~UnkType_109961f0();

    static void Unk_109961f0(void* Block);
};

// UnkType_109961f0::Unk_109961f0
void UnkType_109961f0::Unk_109961f0(void* Block)
{
    new(Block) UnkType_109961f0;
}
