// patrol_info.cpp -- functions at file offsets 0x10afc0 to 0x10b090.

#include "../../core/allocator_global.h"

// File offset 0x10afc0, VA 0x10a0afc0: a destructor: it destroys the arrays of 12-byte elements at
// offsets 0x1c and 0x10 (the method at VA 0x10929260 removes every element, the allocator at VA
// 0x111c88a0 frees each block). The class and member names are invented; the offset and the bytes
// are the binary's.

class UnkType_10a0afc0_Array
{
public:
    void* Data;
    int ArrayNum;
    int ArrayMax;

    void Unk_10929260(int Index, int Count, int ElementSize);

    ~UnkType_10a0afc0_Array()
    {
        Unk_10929260(0, ArrayNum, 12);
        if ( Data )
        {
            GUnk_111c88a0->Free(Data);
        }
        Data = 0;
        ArrayNum = ArrayMax = 0;
    }
};

class UnkType_10a0afc0
{
public:
    unsigned char unk_0[0x10];
    UnkType_10a0afc0_Array unk_10;
    UnkType_10a0afc0_Array unk_1c;

    ~UnkType_10a0afc0();
};

// UnkType_10a0afc0::~UnkType_10a0afc0
UnkType_10a0afc0::~UnkType_10a0afc0()
{
}

// File offset 0x10b090, VA 0x10a0b090: a destructor: it installs its class's virtual table, calls
// the base's method at VA 0x10cd7a30, destroys its three entries at offset 0x80, each holding two
// arrays of 12-byte elements (the method at VA 0x10929260 removes every element, the allocator at
// VA 0x111c88a0 frees the block), and runs the base destructor at VA 0x10cdc460. The class and
// member names are invented; the offset and the bytes are the binary's.

class UnkType_10a0b090_Object
{
public:
    virtual ~UnkType_10a0b090_Object();

    void Unk_10cd7a30();

    unsigned char unk_4[0x28 - 0x4];
};

class UnkType_10a0b090_Array
{
public:
    void* Data;
    int ArrayNum;
    int ArrayMax;

    void Unk_10929260(int Index, int Count, int ElementSize);

    ~UnkType_10a0b090_Array()
    {
        Unk_10929260(0, ArrayNum, 12);
        if ( Data )
        {
            GUnk_111c88a0->Free(Data);
        }
        Data = 0;
        ArrayNum = ArrayMax = 0;
    }
};

class UnkType_10a0b090_Entry
{
public:
    unsigned char unk_0[0x10];
    UnkType_10a0b090_Array unk_10;
    UnkType_10a0b090_Array unk_1c;
};

class UnkType_10a0b090 : public UnkType_10a0b090_Object
{
public:
    unsigned char unk_28[0x80 - 0x28];
    UnkType_10a0b090_Entry unk_80[3];

    virtual ~UnkType_10a0b090();
};

// UnkType_10a0b090::~UnkType_10a0b090
UnkType_10a0b090::~UnkType_10a0b090()
{
    Unk_10cd7a30();
}
