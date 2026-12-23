// water_primitives.cpp -- functions at file offsets 0xad0f0 to 0xadfc0.

#include "../core/allocator_global.h"

// Free function at VA 0x109ad0f0 taking an object: for each of three indices stores the index in
// the first word of the 0x1c-byte record at 0x40 and passes the index to the methods at VA
// 0x109ac3d0, 0x109ac6e0 and 0x109acc10 of the three 0x38-byte members of the 0xa8-byte record at
// 0x98; then stores 3 at 0x94 and passes 3 to the method at VA 0x109ac3d0 of the member at 0x290.
// The class, member and function names are invented; the offsets and the addresses are the
// binary's.

class UnkType_109ad0f0_First
{
public:
    void Unk_109ac3d0(unsigned int Index);

private:
    unsigned char unk_00[0x38];
};

class UnkType_109ad0f0_Second
{
public:
    void Unk_109ac6e0(unsigned int Index);

private:
    unsigned char unk_00[0x38];
};

class UnkType_109ad0f0_Third
{
public:
    void Unk_109acc10(unsigned int Index);

private:
    unsigned char unk_00[0x38];
};

struct UnkType_109ad0f0_Group
{
    UnkType_109ad0f0_First unk_00;
    UnkType_109ad0f0_Second unk_38;
    UnkType_109ad0f0_Third unk_70;
};

struct UnkType_109ad0f0_Slot
{
    int unk_00;
    unsigned char unk_04[0x1c - 0x04];
};

class UnkType_109ad0f0
{
public:
    unsigned char unk_00[0x40];
    UnkType_109ad0f0_Slot unk_40[3];
    int unk_94;
    UnkType_109ad0f0_Group unk_98[3];
    UnkType_109ad0f0_First unk_290;
};

// Unk_109ad0f0
void Unk_109ad0f0(UnkType_109ad0f0* Object)
{
    for ( unsigned int i = 0; i < 3; i++ )
    {
        Object->unk_40[i].unk_00 = i;
        Object->unk_98[i].unk_00.Unk_109ac3d0(i);
        Object->unk_98[i].unk_38.Unk_109ac6e0(i);
        Object->unk_98[i].unk_70.Unk_109acc10(i);
    }
    Object->unk_94 = 3;
    Object->unk_290.Unk_109ac3d0(3);
}

// Constructor at VA 0x109ad370: sets the value at 0x04 to -1 and the value at 0x08 to 0, then
// constructs the member at 0x0c with the constructor at VA 0x10aa6d50. The class names are
// invented; the offsets, the constants and the address are the binary's.

class UnkType_109ad370_10aa6d50
{
public:
    UnkType_109ad370_10aa6d50();

private:
    int unk_00;
};

class UnkType_109ad370
{
public:
    UnkType_109ad370();

private:
    int unk_00;
    int unk_04;
    int unk_08;
    UnkType_109ad370_10aa6d50 unk_0c;
};

// UnkType_109ad370::UnkType_109ad370
UnkType_109ad370::UnkType_109ad370()
: unk_04(-1)
, unk_08(0)
{
}

// Virtual destructor at VA 0x109ad570 (vtable at VA 0x110ccc68): calls the method at VA 0x10cd7a30,
// destroys the five 0x2c-byte records at 0x88 in reverse order (each destroys its 16-bit array at
// 0x00: method at VA 0x10907710 with 0, its count and the element size 2, then frees its data
// through virtual slot 2 of the allocator global at VA 0x111c88a0), then runs the inline destructor
// of its base class (vtable at VA 0x110c0b98), which calls the same method, and ends in that
// class's base destructor at VA 0x10cdc460. The class, member and method names are invented; the
// offsets and the addresses are the binary's.

class UnkType_109ad570_Base
{
public:
    virtual ~UnkType_109ad570_Base();
    void Unk_10cd7a30();
};

class UnkType_109ad570_Middle : public UnkType_109ad570_Base
{
public:
    virtual ~UnkType_109ad570_Middle()
    {
        Unk_10cd7a30();
    }
};

class UnkType_109ad570_Array
{
public:
    ~UnkType_109ad570_Array()
    {
        Unk_10907710(0, unk_04, 2);
        if ( unk_00 )
        {
            GUnk_111c88a0->Free(unk_00);
        }
        unk_00 = 0;
        unk_04 = unk_08 = 0;
    }

    void Unk_10907710(int Index, int Count, int ElementSize);

private:
    void* unk_00;
    int unk_04;
    int unk_08;
};

struct UnkType_109ad570_Record
{
    UnkType_109ad570_Array unk_00;
    unsigned char unk_0c[0x2c - 0x0c];
};

class UnkType_109ad570 : public UnkType_109ad570_Middle
{
public:
    virtual ~UnkType_109ad570();

private:
    unsigned char unk_04[0x88 - 0x04];
    UnkType_109ad570_Record unk_88[5];
};

// UnkType_109ad570::~UnkType_109ad570
UnkType_109ad570::~UnkType_109ad570()
{
    Unk_10cd7a30();
}

// Virtual destructor at VA 0x109ad800 (vtable at VA 0x110ccce8): calls the method at VA 0x10cd7a30,
// then destroys the five 0x2c-byte records at 0x158 and the four at 0x88, last first, each by
// destroying the dynamic array of wide characters it starts with (method at VA 0x10907710 with 0,
// its count and the element size 2, then frees its data through virtual slot 2 of the allocator
// global at VA 0x111c88a0); then the inline destructor of its base class (vtable at VA 0x110c0b98)
// calls the same method, and it ends in the outermost base destructor at VA 0x10cdc460. The class,
// member and method names are invented; the offsets and the addresses are the binary's.

class UnkType_109ad800_Text
{
public:
    ~UnkType_109ad800_Text()
    {
        Unk_10907710(0, unk_04, 2);
        if ( unk_00 )
        {
            GUnk_111c88a0->Free(unk_00);
        }
        unk_00 = 0;
        unk_04 = unk_08 = 0;
    }

    void Unk_10907710(int Index, int Count, int ElementSize);

private:
    void* unk_00;
    int unk_04;
    int unk_08;
};

struct UnkType_109ad800_Record
{
    UnkType_109ad800_Text unk_00;
    unsigned char unk_0c[0x2c - 0x0c];
};

class UnkType_109ad800_Base
{
public:
    virtual ~UnkType_109ad800_Base();
    void Unk_10cd7a30();

private:
    unsigned char unk_04[0x88 - 0x04];
};

class UnkType_109ad800_Level1 : public UnkType_109ad800_Base
{
public:
    virtual ~UnkType_109ad800_Level1()
    {
        Unk_10cd7a30();
    }
};

class UnkType_109ad800 : public UnkType_109ad800_Level1
{
public:
    virtual ~UnkType_109ad800();

private:
    UnkType_109ad800_Record unk_88[4];
    unsigned char unk_138[0x158 - 0x138];
    UnkType_109ad800_Record unk_158[5];
};

// UnkType_109ad800::~UnkType_109ad800
UnkType_109ad800::~UnkType_109ad800()
{
    Unk_10cd7a30();
}

// Constructor at VA 0x109ad8b0: runs the base class constructor at VA 0x10cd7930, installs this
// class's vtable (VA 0x110ccd68) and constructs the member at 0x84 with the constructor at VA
// 0x10aa6d50. The class names are invented; the offsets and the addresses are the binary's.

class UnkType_109ad8b0_10cd7930
{
public:
    UnkType_109ad8b0_10cd7930();

    virtual void VirtualSlot0();

private:
    unsigned char unk_04[0x80];
};

class UnkType_109ad8b0_10aa6d50
{
public:
    UnkType_109ad8b0_10aa6d50();

private:
    int unk_00;
};

class UnkType_109ad8b0 : public UnkType_109ad8b0_10cd7930
{
public:
    UnkType_109ad8b0();

private:
    UnkType_109ad8b0_10aa6d50 unk_84;
};

// UnkType_109ad8b0::UnkType_109ad8b0
UnkType_109ad8b0::UnkType_109ad8b0()
{
}

// Virtual destructor at VA 0x109adfc0 (vtable at VA 0x110ccdc8): calls the method at VA 0x109abbc0,
// destroys the twelve 0x38-byte records at 0xb8 in reverse order (each destroys its 16-bit array at
// 0x00: method at VA 0x10907710 with 0, its count and the element size 2, then frees its data
// through virtual slot 2 of the allocator global at VA 0x111c88a0) and ends in the base class
// destructor at VA 0x10cdc460. The class, member and method names are invented; the offsets and the
// addresses are the binary's.

class UnkType_109adfc0_Base
{
public:
    virtual ~UnkType_109adfc0_Base();
};

class UnkType_109adfc0_Array
{
public:
    ~UnkType_109adfc0_Array()
    {
        Unk_10907710(0, unk_04, 2);
        if ( unk_00 )
        {
            GUnk_111c88a0->Free(unk_00);
        }
        unk_00 = 0;
        unk_04 = unk_08 = 0;
    }

    void Unk_10907710(int Index, int Count, int ElementSize);

private:
    void* unk_00;
    int unk_04;
    int unk_08;
};

struct UnkType_109adfc0_Record
{
    UnkType_109adfc0_Array unk_00;
    unsigned char unk_0c[0x38 - 0x0c];
};

class UnkType_109adfc0 : public UnkType_109adfc0_Base
{
public:
    virtual ~UnkType_109adfc0();
    void Unk_109abbc0();

private:
    unsigned char unk_04[0xb8 - 0x04];
    UnkType_109adfc0_Record unk_b8[12];
};

// UnkType_109adfc0::~UnkType_109adfc0
UnkType_109adfc0::~UnkType_109adfc0()
{
    Unk_109abbc0();
}
