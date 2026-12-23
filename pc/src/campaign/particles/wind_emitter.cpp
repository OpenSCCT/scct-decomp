// wind_emitter.cpp -- constructor or destructor of AWindEmitter.

#include "../core/allocator_global.h"

// Constructor at VA 0x109c8040 (vtable at VA 0x110cf0b8): runs the base class constructor at VA
// 0x10cd7930 and the inline constructor of the intermediate class, then sets up the 16-byte records
// at 0x1cc, 0x2d4 and 0x2e8: each zeroed except its float at 0x08, set to 1e-8. The class and
// member names are invented; the offsets, the values and the addresses are the binary's.

struct UnkType_109c8040_Sub
{
    UnkType_109c8040_Sub() : unk_00(0), unk_04(0), unk_08(1e-8f), unk_0c(0)
    {
    }

    int unk_00;
    int unk_04;
    float unk_08;
    int unk_0c;
};

class UnkType_109c8040_Base
{
public:
    UnkType_109c8040_Base();
    virtual ~UnkType_109c8040_Base();

private:
    unsigned char unk_04[0x1cc - 0x04];
};

class UnkType_109c8040_Middle : public UnkType_109c8040_Base
{
public:
    virtual ~UnkType_109c8040_Middle();

private:
    UnkType_109c8040_Sub unk_1cc;
};

class UnkType_109c8040 : public UnkType_109c8040_Middle
{
public:
    UnkType_109c8040();
    virtual ~UnkType_109c8040();

private:
    unsigned char unk_1dc[0x2d4 - 0x1dc];
    UnkType_109c8040_Sub unk_2d4;
    unsigned char unk_2e4[0x2e8 - 0x2e4];
    UnkType_109c8040_Sub unk_2e8;
};

// UnkType_109c8040::UnkType_109c8040
UnkType_109c8040::UnkType_109c8040()
{
}

// Virtual destructor at VA 0x109c80e0 (vtable at VA 0x110cf0b8): calls the method at VA 0x10cd7a30,
// then destroys the dynamic array at 0x2c4 (method at VA 0x10929a90, element size 4), the dynamic
// array at 0x2b8 (method at VA 0x109c7b30, element size 32); each array is passed 0 and its count,
// then its data is freed through virtual slot 2 of the allocator global at VA 0x111c88a0; it ends
// in the outermost base destructor at VA 0x1092ad20. The class, member and method names are
// invented; the offsets and the addresses are the binary's.

class UnkType_109c80e0_Array1
{
public:
    ~UnkType_109c80e0_Array1()
    {
        Unk_10929a90(0, unk_04, 4);
        if ( unk_00 )
        {
            GUnk_111c88a0->Free(unk_00);
        }
        unk_00 = 0;
        unk_04 = unk_08 = 0;
    }

    void Unk_10929a90(int Index, int Count, int ElementSize);

private:
    void* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_109c80e0_Array2
{
public:
    ~UnkType_109c80e0_Array2()
    {
        Unk_109c7b30(0, unk_04, 32);
        if ( unk_00 )
        {
            GUnk_111c88a0->Free(unk_00);
        }
        unk_00 = 0;
        unk_04 = unk_08 = 0;
    }

    void Unk_109c7b30(int Index, int Count, int ElementSize);

private:
    void* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_109c80e0_Base
{
public:
    virtual ~UnkType_109c80e0_Base();
    void Unk_10cd7a30();

private:
    unsigned char unk_04[0x2b8 - 0x04];
};

class UnkType_109c80e0 : public UnkType_109c80e0_Base
{
public:
    virtual ~UnkType_109c80e0();

private:
    UnkType_109c80e0_Array2 unk_2b8;
    UnkType_109c80e0_Array1 unk_2c4;
};

// UnkType_109c80e0::~UnkType_109c80e0
UnkType_109c80e0::~UnkType_109c80e0()
{
    Unk_10cd7a30();
}
