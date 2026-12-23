// proxy_bitmap_material.cpp -- functions at file offsets 0x6a8c0 to 0x6cdb0.

// Destructor at VA 0x1096a8c0 of a class whose vtable is at VA 0x110bf470: calls the method at VA
// 0x10cd7a30, then runs the destructors of the base classes whose vtables are at VA 0x110bf398,
// 0x110bf2a8, each of which calls that method again, before the base destructor at VA 0x10cdc460.
// The class and method names are invented; the addresses are the binary's.

class UnkType_1096a8c0_Base
{
public:
    virtual ~UnkType_1096a8c0_Base();
    void Unk_10cd7a30();
};

class UnkType_110bf2a8 : public UnkType_1096a8c0_Base
{
public:
    virtual ~UnkType_110bf2a8()
    {
        Unk_10cd7a30();
    }
};

class UnkType_110bf398 : public UnkType_110bf2a8
{
public:
    virtual ~UnkType_110bf398()
    {
        Unk_10cd7a30();
    }
};

class UnkType_1096a8c0 : public UnkType_110bf398
{
public:
    virtual ~UnkType_1096a8c0();
};

// UnkType_1096a8c0::~UnkType_1096a8c0
UnkType_1096a8c0::~UnkType_1096a8c0()
{
    Unk_10cd7a30();
}

// Static function at VA 0x1096cdb0: constructs, in the memory its argument points to when that is
// not null, an object of the class whose vtable is at VA 0x110c06c0; its inline constructor runs
// the inline constructor of its base class, which runs the base constructor at VA 0x10cd7930,
// clears the value at 0x64 and sets the one at 0x68 to -1. The class and member names are invented;
// the offsets, the constants and the addresses are the binary's.

inline void* operator new(unsigned int Size, void* Memory) throw()
{
    return Memory;
}

class UnkType_10cd7930_06cdb0
{
public:
    UnkType_10cd7930_06cdb0();
    virtual void VirtualSlot0();

private:
    unsigned char unk_04[0x60];
};

class UnkType_110bf470 : public UnkType_10cd7930_06cdb0
{
public:
    UnkType_110bf470()
    : unk_64(0)
    , unk_68(-1)
    {
    }

    virtual void VirtualSlot0();

private:
    int unk_64;
    int unk_68;
};

class UnkType_110c06c0 : public UnkType_110bf470
{
public:
    UnkType_110c06c0()
    {
    }

    virtual void VirtualSlot0();
    static void Unk_1096cdb0(void* Memory);
};

// UnkType_110c06c0::Unk_1096cdb0
void UnkType_110c06c0::Unk_1096cdb0(void* Memory)
{
    new(Memory) UnkType_110c06c0;
}
