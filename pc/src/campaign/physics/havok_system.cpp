// havok_system.cpp -- functions at file offsets 0xa00c0 to 0xa4200.

#include "../core/allocator_global.h"

// File offset 0xa00c0, VA 0x109a00c0: it returns -1 when the word at offset 0x34 is at least
// 0x7fff. Otherwise it stores the word plus one there and returns the old word. The class and
// method names are invented; the offset and the bytes are the binary's.

class UnkType_109a00c0
{
public:
    int UnkNext();

private:
    unsigned char unk_00[0x34];     // not read by this function
    int unk_34;
};

// UnkType_109a00c0::UnkNext
int UnkType_109a00c0::UnkNext()
{
    if ( unk_34 < 0x7fff )
    {
        int Old = unk_34;
        unk_34 = Old + 1;
        return Old;
    }
    return -1;
}

// Virtual destructor at VA 0x109a4200 (vtable at VA 0x110cb3c8): calls the method at VA 0x10cd7a30,
// destroys the dynamic array at 0x2c0 (method at VA 0x10929a90 with 0, its count and the element
// size 4, then frees its data through virtual slot 2 of the allocator global at VA 0x111c88a0),
// then the member at 0x2b4 (destructor at VA 0x1090ba70), and ends in the base class destructor at
// VA 0x1092ad20. The class, member and method names are invented; the offsets and the addresses are
// the binary's.

class UnkType_109a4200_Base
{
public:
    virtual ~UnkType_109a4200_Base();
    void Unk_10cd7a30();

private:
    unsigned char unk_04[0x2b4 - 0x04];
};

class UnkType_109a4200_Member
{
public:
    ~UnkType_109a4200_Member();

private:
    unsigned char unk_00[0x0c];
};

class UnkType_109a4200_Array
{
public:
    ~UnkType_109a4200_Array()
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

class UnkType_109a4200 : public UnkType_109a4200_Base
{
public:
    virtual ~UnkType_109a4200();

private:
    UnkType_109a4200_Member unk_2b4;
    UnkType_109a4200_Array unk_2c0;
};

// UnkType_109a4200::~UnkType_109a4200
UnkType_109a4200::~UnkType_109a4200()
{
    Unk_10cd7a30();
}
