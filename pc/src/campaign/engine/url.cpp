// url.cpp -- functions at file offsets 0x1064f0 to 0x1d20b0.

#include "../core/allocator_global.h"
#include "../mesh/mesh_globals.h"

// File offset 0x1064f0, VA 0x10a064f0: a destructor: it destroys the strings at offsets 0x34, 0x1c,
// 0xc and 0 with the destructor at VA 0x1090ba70 and, between them, the array at offset 0x28 (its
// method at VA 0x1090d050 removes every element, the allocator at VA 0x111c88a0 frees the block).
// The class and member names are invented; the offset and the bytes are the binary's.

class UnkType_10a064f0_String
{
public:
    void* unk_0;
    int unk_4;
    int unk_8;

    ~UnkType_10a064f0_String();
};

class UnkType_10a064f0_Array
{
public:
    void* Data;
    int ArrayNum;
    int ArrayMax;

    void Unk_1090d050(int Index, int Count);

    ~UnkType_10a064f0_Array()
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

class UnkType_10a064f0
{
public:
    UnkType_10a064f0_String unk_0;
    UnkType_10a064f0_String unk_c;
    int unk_18;
    UnkType_10a064f0_String unk_1c;
    UnkType_10a064f0_Array unk_28;
    UnkType_10a064f0_String unk_34;

    ~UnkType_10a064f0();
};

// UnkType_10a064f0::~UnkType_10a064f0
UnkType_10a064f0::~UnkType_10a064f0()
{
}

// File offset 0x1329f0, VA 0x10a329f0: the assignment operator: it assigns the 12-byte members at
// offsets 0, 0xc, 0x1c and 0x34 with the method at VA 0x1090b9a0, the one at offset 0x28 with the
// method at VA 0x1091c650 and copies the words at offsets 0x18 and 0x40; it returns its object. The
// class, method and member names are invented; the offset and the bytes are the binary's.

class UnkType_10a329f0_Text
{
public:
    void* unk_0;
    int unk_4;
    int unk_8;

    UnkType_10a329f0_Text& operator=(const UnkType_10a329f0_Text& Other);
};

class UnkType_10a329f0_List
{
public:
    void* unk_0;
    int unk_4;
    int unk_8;

    UnkType_10a329f0_List& operator=(const UnkType_10a329f0_List& Other);
};

class UnkType_10a329f0
{
public:
    UnkType_10a329f0_Text unk_0;
    UnkType_10a329f0_Text unk_c;
    int unk_18;
    UnkType_10a329f0_Text unk_1c;
    UnkType_10a329f0_List unk_28;
    UnkType_10a329f0_Text unk_34;
    int unk_40;

    UnkType_10a329f0& operator=(const UnkType_10a329f0& Other);
};

// UnkType_10a329f0::operator=
UnkType_10a329f0& UnkType_10a329f0::operator=(const UnkType_10a329f0& Other)
{
    unk_0 = Other.unk_0;
    unk_c = Other.unk_c;
    unk_18 = Other.unk_18;
    unk_1c = Other.unk_1c;
    unk_28 = Other.unk_28;
    unk_34 = Other.unk_34;
    unk_40 = Other.unk_40;
    return *this;
}

// File offset 0x140e80, VA 0x10a40e80: the assignment operator: it assigns the 12-byte members at
// offsets 0, 0xc, 0x1c and 0x34 with the method at VA 0x109097e0, the one at offset 0x28 with the
// method at VA 0x1091c210 and copies the words at offsets 0x18 and 0x40; it returns its object. The
// class, method and member names are invented; the offset and the bytes are the binary's.

class UnkType_10a40e80_Text
{
public:
    void* unk_0;
    int unk_4;
    int unk_8;

    UnkType_10a40e80_Text& operator=(const UnkType_10a40e80_Text& Other);
};

class UnkType_10a40e80_List
{
public:
    void* unk_0;
    int unk_4;
    int unk_8;

    UnkType_10a40e80_List& operator=(const UnkType_10a40e80_List& Other);
};

class UnkType_10a40e80
{
public:
    UnkType_10a40e80_Text unk_0;
    UnkType_10a40e80_Text unk_c;
    int unk_18;
    UnkType_10a40e80_Text unk_1c;
    UnkType_10a40e80_List unk_28;
    UnkType_10a40e80_Text unk_34;
    int unk_40;

    UnkType_10a40e80& operator=(const UnkType_10a40e80& Other);
};

// UnkType_10a40e80::operator=
UnkType_10a40e80& UnkType_10a40e80::operator=(const UnkType_10a40e80& Other)
{
    unk_0 = Other.unk_0;
    unk_c = Other.unk_c;
    unk_18 = Other.unk_18;
    unk_1c = Other.unk_1c;
    unk_28 = Other.unk_28;
    unk_34 = Other.unk_34;
    unk_40 = Other.unk_40;
    return *this;
}

// Function at VA 0x10ad1730 with no this pointer. It assigns L"" to the nine global strings at VA
// 0x1120a9e4, 0x1120a9f0, 0x1120a9fc, 0x1120aa08, 0x1120aa14, 0x1120aa20, 0x1120aa2c, 0x1120aa38
// and 0x1120aa50 through the method at VA 0x10907a00. The function name is invented.

// Unk_10ad1730
void Unk_10ad1730()
{
    GUnk_1120a9e4.Unk_10907a00(L"");
    GUnk_1120a9f0.Unk_10907a00(L"");
    GUnk_1120a9fc.Unk_10907a00(L"");
    GUnk_1120aa08.Unk_10907a00(L"");
    GUnk_1120aa14.Unk_10907a00(L"");
    GUnk_1120aa20.Unk_10907a00(L"");
    GUnk_1120aa2c.Unk_10907a00(L"");
    GUnk_1120aa38.Unk_10907a00(L"");
    GUnk_1120aa50.Unk_10907a00(L"");
}

// Thiscall method at VA 0x10ad1930. Given a string, it compares it with every string in the array
// of 12-byte strings at 0x28 (an empty string standing in for one with no characters) through the
// function at VA 0x10ccae30, and returns 1 when one compares equal, 0 otherwise. The class, method
// and member names are invented.

int Unk_10ccae30(const unsigned short* First, const unsigned short* Second);

class UnkType_10ad1930_String
{
public:
    // UnkType_10ad1930_String::operator*
    const unsigned short* operator*() const
    {
        return unk_4 ? unk_0 : L"";
    }

private:
    unsigned short* unk_0;
    int unk_4;
    int unk_8;
};

class UnkType_10ad1930
{
public:
    int Unk_10ad1930(const unsigned short* Name);

private:
    char unk_00[0x28];
    UnkType_10ad1930_String* unk_28;
    int unk_2c;
};

// UnkType_10ad1930::Unk_10ad1930
int UnkType_10ad1930::Unk_10ad1930(const unsigned short* Name)
{
    for ( int i = 0; i < unk_2c; i++ )
    {
        if ( Unk_10ccae30(*unk_28[i], Name) == 0 )
        {
            return 1;
        }
    }
    return 0;
}

// Free function at VA 0x10ad2090: returns, by value, a copy of the global at VA 0x1120aa44, made
// with the 12-byte class's copy constructor at VA 0x1090b9a0. The class, function and global names
// are invented; the addresses are the binary's.

// Unk_10ad2090
UnkType_1120aa44 Unk_10ad2090()
{
    return GUnk_1120aa44;
}

// Function at VA 0x10ad20b0 with no this pointer. It serializes an object through an archive: the
// strings at 0x00, 0x0c, 0x1c and 0x34 through the function at VA 0x10cce480, the member at 0x28
// through the function at VA 0x109f32a0, then the words at 0x18 and 0x40 through the archive's slot
// 1 with 4 bytes each. It returns the archive. The class, function and member names are invented.

class UnkType_10ad20b0_Archive
{
public:
    virtual ~UnkType_10ad20b0_Archive();
    virtual void Serialize(void* Data, int Length);
};

// operator<<
inline UnkType_10ad20b0_Archive& operator<<(UnkType_10ad20b0_Archive& Ar, int& Value)
{
    Ar.Serialize(&Value, 4);
    return Ar;
}

struct UnkType_10ad20b0_String
{
    unsigned short* unk_0;
    int unk_4;
    int unk_8;
};

struct UnkType_10ad20b0_Other
{
    int unk_0;
    int unk_4;
    int unk_8;
};

UnkType_10ad20b0_Archive& operator<<(UnkType_10ad20b0_Archive& Ar, UnkType_10ad20b0_String& Value);

UnkType_10ad20b0_Archive& operator<<(UnkType_10ad20b0_Archive& Ar, UnkType_10ad20b0_Other& Value);

struct UnkType_10ad20b0
{
    UnkType_10ad20b0_String unk_00;
    UnkType_10ad20b0_String unk_0c;
    int unk_18;
    UnkType_10ad20b0_String unk_1c;
    UnkType_10ad20b0_Other unk_28;
    UnkType_10ad20b0_String unk_34;
    int unk_40;
};

// Unk_10ad20b0
UnkType_10ad20b0_Archive& Unk_10ad20b0(UnkType_10ad20b0_Archive& Ar, UnkType_10ad20b0& Value)
{
    Ar << Value.unk_00 << Value.unk_0c << Value.unk_1c << Value.unk_34 << Value.unk_28
       << Value.unk_18 << Value.unk_40;
    return Ar;
}
