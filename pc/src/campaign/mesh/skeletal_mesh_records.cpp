// skeletal_mesh_records.cpp -- functions at file offsets 0xe4270 to 0x103260.

#include "../core/allocator_global.h"

// Constructor at VA 0x109e4270: constructs the member at 0x04 with the constructor at VA
// 0x10aa6d50, then zeroes the 16-bit values at 0x00 and 0x02. The class names are invented; the
// offsets and the address are the binary's.

class UnkType_109e4270_10aa6d50
{
public:
    UnkType_109e4270_10aa6d50();

private:
    int unk_00;
};

class UnkType_109e4270
{
public:
    UnkType_109e4270();

private:
    unsigned short unk_00;
    unsigned short unk_02;
    UnkType_109e4270_10aa6d50 unk_04;
};

// UnkType_109e4270::UnkType_109e4270
UnkType_109e4270::UnkType_109e4270()
{
    unk_00 = 0;
    unk_02 = 0;
}

// Destructor at VA 0x109e4e20: destroys the dynamic array at 0x3c (method at VA 0x109d9520, element
// size 0x10), the dynamic array at 0x30 (method at VA 0x109d9520, element size 0x10), the dynamic
// array at 0x1c (method at VA 0x109d9440, element size 0x10), the dynamic array at 0x4 (method at
// VA 0x10919a00, element size 4); each array is passed 0 and its count, then its data is freed
// through virtual slot 2 of the allocator global at VA 0x111c88a0. The class, member and method
// names are invented; the offsets and the addresses are the binary's.

class UnkType_109e4e20_Array1
{
public:
    ~UnkType_109e4e20_Array1()
    {
        Unk_10919a00(0, unk_04, 4);
        if ( unk_00 )
        {
            GUnk_111c88a0->Free(unk_00);
        }
        unk_00 = 0;
        unk_04 = unk_08 = 0;
    }

    void Unk_10919a00(int Index, int Count, int ElementSize);

private:
    void* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_109e4e20_Array2
{
public:
    ~UnkType_109e4e20_Array2()
    {
        Unk_109d9440(0, unk_04, 0x10);
        if ( unk_00 )
        {
            GUnk_111c88a0->Free(unk_00);
        }
        unk_00 = 0;
        unk_04 = unk_08 = 0;
    }

    void Unk_109d9440(int Index, int Count, int ElementSize);

private:
    void* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_109e4e20_Array3
{
public:
    ~UnkType_109e4e20_Array3()
    {
        Unk_109d9520(0, unk_04, 0x10);
        if ( unk_00 )
        {
            GUnk_111c88a0->Free(unk_00);
        }
        unk_00 = 0;
        unk_04 = unk_08 = 0;
    }

    void Unk_109d9520(int Index, int Count, int ElementSize);

private:
    void* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_109e4e20
{
public:
    ~UnkType_109e4e20();

private:
    unsigned char unk_00[0x04];
    UnkType_109e4e20_Array1 unk_04;
    unsigned char unk_10[0x1c - 0x10];
    UnkType_109e4e20_Array2 unk_1c;
    unsigned char unk_28[0x30 - 0x28];
    UnkType_109e4e20_Array3 unk_30;
    UnkType_109e4e20_Array3 unk_3c;
};

// UnkType_109e4e20::~UnkType_109e4e20
UnkType_109e4e20::~UnkType_109e4e20()
{
}

// Destructor at VA 0x109ebb20: destroys the dynamic array at 0x30 (method at VA 0x109e0c70 with 0
// and its count, then frees its data), the 12-byte member at 0x24 (frees its pointer at 0x08) and
// the dynamic array at 0x18 like the first, all through virtual slot 2 of the allocator global at
// VA 0x111c88a0. The class, member and method names are invented; the offsets and the addresses are
// the binary's.

class UnkType_109ebb20_List
{
public:
    ~UnkType_109ebb20_List()
    {
        Unk_109e0c70(0, unk_04);
        if ( unk_00 )
        {
            GUnk_111c88a0->Free(unk_00);
        }
        unk_00 = 0;
        unk_04 = unk_08 = 0;
    }

    void Unk_109e0c70(int Index, int Count);

private:
    void* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_109ebb20_Block
{
public:
    ~UnkType_109ebb20_Block()
    {
        GUnk_111c88a0->Free(unk_08);
    }

private:
    int unk_00;
    int unk_04;
    void* unk_08;
};

class UnkType_109ebb20
{
public:
    ~UnkType_109ebb20();

private:
    unsigned char unk_00[0x18];
    UnkType_109ebb20_List unk_18;
    UnkType_109ebb20_Block unk_24;
    UnkType_109ebb20_List unk_30;
};

// UnkType_109ebb20::~UnkType_109ebb20
UnkType_109ebb20::~UnkType_109ebb20()
{
}

// Method at VA 0x109ec090: empties the dynamic array at 0x78 (zeroes its count, frees its data
// through virtual slot 2 of the allocator global at VA 0x111c88a0 and clears the pointer), then
// calls the method at VA 0x109e9330 of the dynamic array at 0x80 with 0. The class, member and
// method names are invented; the offsets and the addresses are the binary's.

class UnkType_109ec090_List
{
public:
    void Empty()
    {
        unk_04 = 0;
        if ( unk_00 )
        {
            GUnk_111c88a0->Free(unk_00);
        }
        unk_00 = 0;
    }

private:
    void* unk_00;
    int unk_04;
};

class UnkType_109ec090_Records
{
public:
    void Unk_109e9330(int Slack);
};

class UnkType_109ec090
{
public:
    void Unk_109ec090();

private:
    unsigned char unk_00[0x78];
    UnkType_109ec090_List unk_78;
    UnkType_109ec090_Records unk_80;
};

// UnkType_109ec090::Unk_109ec090
void UnkType_109ec090::Unk_109ec090()
{
    unk_78.Empty();
    unk_80.Unk_109e9330(0);
}

// Destructor at VA 0x109f3640: destroys the dynamic arrays at 0x70 (method at VA 0x10907710,
// element size 2) and 0x44 (method at VA 0x109d9640, element size 0x24), then the record at 0x18:
// frees its pointer at 0x0c, clears it and the count at 0x10, and destroys its dynamic array at
// 0x00 (method at VA 0x109d9db0, element size 8). Each destroyed array is passed 0 and its count
// and then has its data freed, all through virtual slot 2 of the allocator global at VA 0x111c88a0.
// The class, member and method names are invented; the offsets and the addresses are the binary's.

class UnkType_109f3640_Pairs
{
public:
    ~UnkType_109f3640_Pairs()
    {
        Unk_109d9db0(0, unk_04, 8);
        if ( unk_00 )
        {
            GUnk_111c88a0->Free(unk_00);
        }
        unk_00 = 0;
        unk_04 = unk_08 = 0;
    }

    void Unk_109d9db0(int Index, int Count, int ElementSize);

private:
    void* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_109f3640_Table
{
public:
    ~UnkType_109f3640_Table()
    {
        if ( unk_0c )
        {
            GUnk_111c88a0->Free(unk_0c);
        }
        unk_0c = 0;
        unk_10 = 0;
    }

private:
    UnkType_109f3640_Pairs unk_00;
    void* unk_0c;
    int unk_10;
};

class UnkType_109f3640_Records
{
public:
    ~UnkType_109f3640_Records()
    {
        Unk_109d9640(0, unk_04, 0x24);
        if ( unk_00 )
        {
            GUnk_111c88a0->Free(unk_00);
        }
        unk_00 = 0;
        unk_04 = unk_08 = 0;
    }

    void Unk_109d9640(int Index, int Count, int ElementSize);

private:
    void* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_109f3640_Text
{
public:
    ~UnkType_109f3640_Text()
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

class UnkType_109f3640
{
public:
    ~UnkType_109f3640();

private:
    unsigned char unk_00[0x18];
    UnkType_109f3640_Table unk_18;
    unsigned char unk_2c[0x44 - 0x2c];
    UnkType_109f3640_Records unk_44;
    unsigned char unk_50[0x70 - 0x50];
    UnkType_109f3640_Text unk_70;
};

// UnkType_109f3640::~UnkType_109f3640
UnkType_109f3640::~UnkType_109f3640()
{
}

// File offset 0x100c50, VA 0x10a00c50: a destructor: it destroys the array at offset 0x30 (its
// method at VA 0x109fe690 removes every element) and the array of 2-byte elements at offset 0x18
// (method at VA 0x10907710), the allocator at VA 0x111c88a0 freeing each block. The class and
// member names are invented; the offset and the bytes are the binary's.

class UnkType_10a00c50_ArrayWords
{
public:
    void* Data;
    int ArrayNum;
    int ArrayMax;

    void Unk_10907710(int Index, int Count, int ElementSize);

    ~UnkType_10a00c50_ArrayWords()
    {
        Unk_10907710(0, ArrayNum, 2);
        if ( Data )
        {
            GUnk_111c88a0->Free(Data);
        }
        Data = 0;
        ArrayNum = ArrayMax = 0;
    }
};

class UnkType_10a00c50_ArrayItems
{
public:
    void* Data;
    int ArrayNum;
    int ArrayMax;

    void Unk_109fe690(int Index, int Count);

    ~UnkType_10a00c50_ArrayItems()
    {
        Unk_109fe690(0, ArrayNum);
        if ( Data )
        {
            GUnk_111c88a0->Free(Data);
        }
        Data = 0;
        ArrayNum = ArrayMax = 0;
    }
};

class UnkType_10a00c50
{
public:
    unsigned char unk_0[0x18];
    UnkType_10a00c50_ArrayWords unk_18;
    unsigned char unk_24[0x30 - 0x24];
    UnkType_10a00c50_ArrayItems unk_30;

    ~UnkType_10a00c50();
};

// UnkType_10a00c50::~UnkType_10a00c50
UnkType_10a00c50::~UnkType_10a00c50()
{
}

// Clears the dwords at offsets 0x00 to 0x24 of this, except the one at 0x0c, and returns this. File
// offset 0x103260, VA 0x10a03260. The class and method names are invented; the offsets are the
// binary's.

class UnkType_10a03260
{
public:
    UnkType_10a03260 *UnkMethod_10a03260();

private:
    int unk_00;
    int unk_04;
    int unk_08;
    unsigned char unk_0c[4];        // not written by this function
    int unk_10;
    int unk_14;
    int unk_18;
    int unk_1c;
    int unk_20;
    int unk_24;
};

// UnkType_10a03260::UnkMethod_10a03260
UnkType_10a03260 *UnkType_10a03260::UnkMethod_10a03260()
{
    unk_00 = 0;
    unk_04 = 0;
    unk_08 = 0;
    unk_10 = 0;
    unk_14 = 0;
    unk_18 = 0;
    unk_1c = 0;
    unk_20 = 0;
    unk_24 = 0;
    return this;
}
