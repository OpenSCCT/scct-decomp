// streamer.cpp -- functions at file offsets 0x12fa10 to 0x12fb30.

#include "../core/allocator_global.h"

// Clears bit 0x01 of the dwords at offsets 0x2c and 0x44 of this. The argument is not read. File
// offset 0x12fa10, VA 0x10a2fa10. The class and method names are invented; the offsets are the
// binary's.

class UnkType_10a2fa10
{
public:
    void ClearBit0Unk2CAndUnk44(int);

private:
    unsigned char unk_00[0x2c];     // not read by this function
    unsigned int unk_2c;
    unsigned char unk_30[0x14];     // not read by this function
    unsigned int unk_44;
};

// UnkType_10a2fa10::ClearBit0Unk2CAndUnk44
void UnkType_10a2fa10::ClearBit0Unk2CAndUnk44(int)
{
    unk_2c &= 0xfffffffe;
    unk_44 &= 0xfffffffe;
}

// File offset 0x12fb30, VA 0x10a2fb30: a destructor: it installs its class's virtual table, calls
// the base's method at VA 0x10cd7a30, destroys the array at offset 0x4c (its method at VA
// 0x1090d050 removes every element), the array at offset 0x34 (its method at VA 0x1090d050 removes
// every element), freeing each block through the allocator at VA 0x111c88a0, and the base
// destructor at VA 0x10cdc460 runs last. The class and member names are invented; the offset and
// the bytes are the binary's.

class UnkType_10a2fb30_Object
{
public:
    virtual ~UnkType_10a2fb30_Object();

    void Unk_10cd7a30();

    unsigned char unk_4[0x28 - 0x4];
};

class UnkType_10a2fb30_Array
{
public:
    void* Data;
    int ArrayNum;
    int ArrayMax;

    void Unk_1090d050(int Index, int Count);

    ~UnkType_10a2fb30_Array()
    {
        Unk_1090d050(0, ArrayNum);
        if ( Data )
        {
            GUnk_111c88a0->Free(Data);
        }
        Data = 0;
        ArrayNum = ArrayMax = 0;
    }
};

class UnkType_10a2fb30 : public UnkType_10a2fb30_Object
{
public:
    unsigned char unk_28[0x34 - 0x28];
    UnkType_10a2fb30_Array unk_34;
    unsigned char unk_40[0x4c - 0x40];
    UnkType_10a2fb30_Array unk_4c;

    virtual ~UnkType_10a2fb30();
};

// UnkType_10a2fb30::~UnkType_10a2fb30
UnkType_10a2fb30::~UnkType_10a2fb30()
{
    Unk_10cd7a30();
}
