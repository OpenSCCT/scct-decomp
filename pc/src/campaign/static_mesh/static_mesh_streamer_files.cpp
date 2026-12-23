// static_mesh_streamer_files.cpp -- functions at file offsets 0x1c6090 to 0x1c6f50.

#include "../core/allocator_global.h"

// Returns the dword at offset 0x68 of this and stores 1 there when the argument is zero, otherwise
// 0. File offset 0x1c6090, VA 0x10ac6090. The class and method names are invented; the offsets are
// the binary's. The meaning of the stored flag is a guess.

class UnkType_10ac6090
{
public:
    int UnkMethod_10ac6090(int value);

private:
    unsigned char unk_00[0x68];     // not read by this function
    int unk_68;
};

// UnkType_10ac6090::UnkMethod_10ac6090
int UnkType_10ac6090::UnkMethod_10ac6090(int value)
{
    int previous = unk_68;
    unk_68 = value == 0;
    return previous;
}

// Fills the 5-dword output with the dword at offset 0x44 of this, a count of the elements of the
// 20-byte array at offset 0x4c whose byte at offset 0x0c has bit 0 clear (the count is taken over
// the number at offset 0x50), the dword at offset 0x38, and the dwords at offsets 0x16c and 0x68 of
// this. File offset 0x1c62d0, VA 0x10ac62d0. The class and method names are invented; the offsets
// are the binary's. The meanings of the fields are guesses.

class UnkType_10ac62d0Out
{
public:
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0c;
    int unk_10;
};

class UnkType_10ac62d0Elem
{
public:
    unsigned char unk_00[0x0c];     // not read by this function
    unsigned char unk_0c;
    unsigned char unk_0d[0x07];     // not read by this function
};

class UnkType_10ac62d0
{
public:
    void UnkMethod_10ac62d0(UnkType_10ac62d0Out *out);

private:
    unsigned char unk_00[0x38];     // not read by this function
    int unk_38;
    unsigned char unk_3c[0x08];     // not read by this function
    int unk_44;
    unsigned char unk_48[0x04];     // not read by this function
    UnkType_10ac62d0Elem *unk_4c;
    int unk_50;
    unsigned char unk_54[0x14];     // not read by this function
    int unk_68;
    unsigned char unk_6c[0x100];    // not read by this function
    int unk_16c;
};

// UnkType_10ac62d0::UnkMethod_10ac62d0
void UnkType_10ac62d0::UnkMethod_10ac62d0(UnkType_10ac62d0Out *out)
{
    int i;

    out->unk_00 = unk_44;
    out->unk_08 = unk_38;
    out->unk_04 = 0;
    for (i = 0; i < unk_50; i++)
        out->unk_04 += (unk_4c[i].unk_0c & 1) == 0;
    out->unk_0c = unk_16c;
    out->unk_10 = unk_68;
}

// Method at VA 0x10ac6b30 taking two unused arguments: returns, by value, an object built from the
// empty wide string by the constructor at VA 0x1090ba00. It does not use this. The class and method
// names are invented; the address is the binary's.

class UnkType_10ac6b30_1090ba00
{
public:
    UnkType_10ac6b30_1090ba00(const unsigned short* Text);
    ~UnkType_10ac6b30_1090ba00();

private:
    int unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_10ac6b30
{
public:
    UnkType_10ac6b30_1090ba00 Unk_10ac6b30(int Arg0, int Arg1);
};

// UnkType_10ac6b30::Unk_10ac6b30
UnkType_10ac6b30_1090ba00 UnkType_10ac6b30::Unk_10ac6b30(int Arg0, int Arg1)
{
    return UnkType_10ac6b30_1090ba00(L"");
}

// Thiscall method at VA 0x10ac6f50 of an array of pointers: unless the other array is this one, it
// appends each of the other array's elements, growing the data through slot 1 of the allocator at
// VA 0x111c88a0 (tag L"FArray") when the count passes the capacity. It returns this array. The
// class, method and member names are invented.

class UnkType_10ac6f50_Item;
class UnkType_10ac6f50;

void* operator new(unsigned int Size, UnkType_10ac6f50& Array);

class UnkType_10ac6f50
{
public:
    UnkType_10ac6f50& Unk_10ac6f50(const UnkType_10ac6f50& Other);

    // UnkType_10ac6f50::Add
    int Add(int Count, int ElementSize)
    {
        int Index = unk_4;
        if ( (unk_4 += Count) > unk_8 )
        {
            unk_8 = unk_4 + 3 * unk_4 / 8 + 2;
            unk_0 = (UnkType_10ac6f50_Item**)GUnk_111c88a0->Realloc(unk_0, unk_8 * ElementSize,
                                                                   L"FArray");
        }
        return Index;
    }

    UnkType_10ac6f50_Item** unk_0;
    int unk_4;
    int unk_8;
};

// operator new
inline void* operator new(unsigned int Size, UnkType_10ac6f50& Array)
{
    int Index = Array.Add(1, sizeof(UnkType_10ac6f50_Item*));
    return &Array.unk_0[Index];
}

// UnkType_10ac6f50::Unk_10ac6f50
UnkType_10ac6f50& UnkType_10ac6f50::Unk_10ac6f50(const UnkType_10ac6f50& Other)
{
    if ( this != &Other )
    {
        for ( int i = 0; i < Other.unk_4; i++ )
        {
            new(*this) UnkType_10ac6f50_Item*(Other.unk_0[i]);
        }
    }
    return *this;
}
