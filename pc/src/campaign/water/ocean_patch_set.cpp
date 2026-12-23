// ocean_patch_set.cpp -- constructor or destructor of UOceanPatchSet.

#include "../core/allocator_global.h"

// Constructor at VA 0x109aad50 (vtable at VA 0x110ccb80): runs the base class constructor at VA
// 0x10cd7930, then zeroes the words at 0x28, 0x38, 0x3c, 0x40 and 0x44. The class and member names
// are invented; the offsets and the addresses are the binary's.

class UnkType_109aad50_Base
{
public:
    UnkType_109aad50_Base();
    virtual ~UnkType_109aad50_Base();

protected:
    unsigned char unk_04[0x28 - 0x04];
};

class UnkType_109aad50 : public UnkType_109aad50_Base
{
public:
    UnkType_109aad50();
    virtual ~UnkType_109aad50();

private:
    int unk_28;
    unsigned char unk_2c[0x38 - 0x2c];
    int unk_38;
    int unk_3c;
    int unk_40;
    int unk_44;
};

// UnkType_109aad50::UnkType_109aad50
UnkType_109aad50::UnkType_109aad50() : unk_28(0), unk_38(0), unk_3c(0), unk_40(0), unk_44(0)
{
}

// Constructor at VA 0x109ab590 (vtable at VA 0x110ccb10) taking three words and a 12-byte vector:
// runs the base class constructor at VA 0x10cd7930, then stores the words at 0x28, 0x2c and 0x30
// and the vector at 0x34. The class and member names are invented; the offsets and the addresses
// are the binary's.

struct UnkType_109ab590_Vector
{
    float unk_00;
    float unk_04;
    float unk_08;
};

class UnkType_109ab590_Base
{
public:
    UnkType_109ab590_Base();
    virtual ~UnkType_109ab590_Base();

private:
    unsigned char unk_04[0x28 - 0x04];
};

class UnkType_109ab590 : public UnkType_109ab590_Base
{
public:
    UnkType_109ab590(int InA, int InB, int InC, UnkType_109ab590_Vector InVector);
    virtual ~UnkType_109ab590();

private:
    int unk_28;
    int unk_2c;
    int unk_30;
    UnkType_109ab590_Vector unk_34;
};

// UnkType_109ab590::UnkType_109ab590
UnkType_109ab590::UnkType_109ab590(int InA, int InB, int InC, UnkType_109ab590_Vector InVector)
    : unk_28(InA), unk_2c(InB), unk_30(InC), unk_34(InVector)
{
}

// Static function at VA 0x109ab9f0 taking a block: when it is set, constructs an object in it with
// the class's inline constructor (vtable at VA 0x110ccb80): runs the base class constructor at VA
// 0x10cd7930, then zeroes the words at 0x28, 0x38, 0x3c, 0x40 and 0x44. guess: the engine's
// InternalConstructor of a class. The class and member names are invented; the offsets and the
// addresses are the binary's.

inline void* operator new(unsigned int Size, void* Block)
{
    return Block;
}

class UnkType_109ab9f0_Base
{
public:
    UnkType_109ab9f0_Base();
    virtual ~UnkType_109ab9f0_Base();

protected:
    unsigned char unk_04[0x28 - 0x04];
};

class UnkType_109ab9f0 : public UnkType_109ab9f0_Base
{
public:
    UnkType_109ab9f0() : unk_28(0), unk_38(0), unk_3c(0), unk_40(0), unk_44(0)
    {
    }
    virtual ~UnkType_109ab9f0();

    static void Unk_109ab9f0(void* Block);

private:
    int unk_28;
    unsigned char unk_2c[0x38 - 0x2c];
    int unk_38;
    int unk_3c;
    int unk_40;
    int unk_44;
};

// UnkType_109ab9f0::Unk_109ab9f0
void UnkType_109ab9f0::Unk_109ab9f0(void* Block)
{
    new(Block) UnkType_109ab9f0;
}

// Method at VA 0x109abbc0: empties each of the four rows of three 0x38-byte records at 0xb8, whose
// first member is a dynamic array of wide characters (data pointer, count, capacity): zeroes the
// count and the capacity and reallocates the data to nothing through virtual slot 1 of the
// allocator global at VA 0x111c88a0 with the tag "FArray::_WORD". The class, member and method
// names are invented; the offsets and the addresses are the binary's.

class UnkType_109abbc0_String
{
public:

    void Realloc()
    {
        unk_00 = (unsigned short*)GUnk_111c88a0->Realloc(
            unk_00, unk_08 * sizeof(unsigned short), L"FArray::_WORD");
    }

    void Empty()
    {
        unk_04 = 0;
        unk_08 = 0;
        Realloc();
    }

private:
    unsigned short* unk_00;
    int unk_04;
    int unk_08;
};

struct UnkType_109abbc0_Record
{
    UnkType_109abbc0_String unk_00;
    unsigned char unk_0c[0x38 - 0x0c];
};

class UnkType_109abbc0
{
public:
    void Unk_109abbc0();

private:
    unsigned char unk_00[0xb8];
    UnkType_109abbc0_Record unk_b8[4][3];
};

// UnkType_109abbc0::Unk_109abbc0
void UnkType_109abbc0::Unk_109abbc0()
{
    for ( int i = 0; i < 4; i++ )
    {
        for ( int j = 0; j < 3; j++ )
        {
            unk_b8[i][j].unk_00.Empty();
        }
    }
}
