// texture_streamer_files.cpp -- functions at file offsets 0x1ac240 to 0x1af880.

#include "../core/allocator_global.h"

// Thiscall method at VA 0x10aac240. Given a string, it compares it with the string leading each
// 0x38-byte entry of the array at 0x04 (an empty string standing in for one with no characters)
// through the function at VA 0x10ccae30, and returns the first entry that compares equal, or null.
// The class, method and member names are invented.

int Unk_10ccae30(const unsigned short* First, const unsigned short* Second);

class UnkType_10aac240_String
{
public:
    // UnkType_10aac240_String::operator*
    const unsigned short* operator*() const
    {
        return unk_4 ? unk_0 : L"";
    }

private:
    unsigned short* unk_0;
    int unk_4;
    int unk_8;
};

struct UnkType_10aac240_Entry
{
    UnkType_10aac240_String unk_00;
    char unk_0c[0x38 - 0x0c];
};

class UnkType_10aac240
{
public:
    UnkType_10aac240_Entry* Unk_10aac240(const unsigned short* Name);

private:
    int unk_00;
    UnkType_10aac240_Entry* unk_04;
    int unk_08;
};

// UnkType_10aac240::Unk_10aac240
UnkType_10aac240_Entry* UnkType_10aac240::Unk_10aac240(const unsigned short* Name)
{
    for ( int i = 0; i < unk_08; i++ )
    {
        if ( Unk_10ccae30(*unk_04[i].unk_00, Name) == 0 )
        {
            return &unk_04[i];
        }
    }
    return 0;
}

// Clears the dwords at offsets 0x00 to 0x24 of this, except the dwords at 0x28, 0x2c and 0x30,
// which it sets to -1, in the order the binary stores them, and returns this. File offset 0x1ac4b0,
// VA 0x10aac4b0. The class and method names are invented; the offsets are the binary's. The field
// types and the meanings are guesses.

class UnkType_10aac4b0
{
public:
    UnkType_10aac4b0 *UnkMethod_10aac4b0();

private:
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0c;
    int unk_10;
    int unk_14;
    int unk_18;
    int unk_1c;
    int unk_20;
    int unk_24;
    int unk_28;
    int unk_2c;
    int unk_30;
    int unk_34;
};

// UnkType_10aac4b0::UnkMethod_10aac4b0
UnkType_10aac4b0 *UnkType_10aac4b0::UnkMethod_10aac4b0()
{
    unk_00 = 0;
    unk_04 = 0;
    unk_08 = 0;
    unk_0c = 0;
    unk_10 = 0;
    unk_14 = 0;
    unk_34 = 0;
    unk_1c = 0;
    unk_18 = 0;
    unk_24 = 0;
    unk_20 = 0;
    unk_30 = -1;
    unk_2c = -1;
    unk_28 = -1;
    return this;
}

// Returns the dword at offset 0x68 of this and stores 1 there when the argument is zero, otherwise
// 0. File offset 0x1acbd0, VA 0x10aacbd0. The class and method names are invented; the offsets are
// the binary's. The meaning of the stored flag is a guess.

class UnkType_10aacbd0
{
public:
    int UnkMethod_10aacbd0(int value);

private:
    unsigned char unk_00[0x68];     // not read by this function
    int unk_68;
};

// UnkType_10aacbd0::UnkMethod_10aacbd0
int UnkType_10aacbd0::UnkMethod_10aacbd0(int value)
{
    int previous = unk_68;
    unk_68 = value == 0;
    return previous;
}

// Thiscall method at VA 0x10aad160. It allocates an 8-byte record through slot 0 of the allocator
// at VA 0x111c88a0 (tag "Stream") with both words zeroed. When its fourth argument indexes the
// pointer array at 0x00 (count at 0x04), it stores that element in the record's second word and the
// result of the element's virtual slot 3, called with the first three arguments, in the first. It
// returns the record. The class, method and member names are invented.

// operator new
inline void* operator new(unsigned int Size, const unsigned short* Tag)
{
    return GUnk_111c88a0->Malloc(Size, Tag);
}

class UnkType_10aad160_Item
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual int VirtualSlot3(int First, int Second, int Third);
};

struct UnkType_10aad160_Record
{
    // UnkType_10aad160_Record::UnkType_10aad160_Record
    UnkType_10aad160_Record()
        : unk_0(0), unk_4(0)
    {
    }

    int unk_0;
    UnkType_10aad160_Item* unk_4;
};

class UnkType_10aad160
{
public:
    UnkType_10aad160_Record* Unk_10aad160(int First, int Second, int Third, int Index);

private:
    UnkType_10aad160_Item** unk_00;
    int unk_04;
};

// UnkType_10aad160::Unk_10aad160
UnkType_10aad160_Record* UnkType_10aad160::Unk_10aad160(int First, int Second, int Third,
                                                        int Index)
{
    UnkType_10aad160_Record* Record = new(L"Stream") UnkType_10aad160_Record;
    if ( unk_04 > Index )
    {
        UnkType_10aad160_Item* Item = unk_00[Index];
        Record->unk_4 = Item;
        Record->unk_0 = Item->VirtualSlot3(First, Second, Third);
    }
    return Record;
}

// Fills the 5-dword output with the dword at offset 0x44 of this, a count of the elements of the
// 20-byte array at offset 0x4c whose byte at offset 0x0c has bit 0 clear (the count is taken over
// the number at offset 0x50), the dword at offset 0x38, and the dwords at offsets 0x16c and 0x68 of
// this. File offset 0x1ad340, VA 0x10aad340. The class and method names are invented; the offsets
// are the binary's. The meanings of the fields are guesses.

class UnkType_10aad340Out
{
public:
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0c;
    int unk_10;
};

class UnkType_10aad340Elem
{
public:
    unsigned char unk_00[0x0c];     // not read by this function
    unsigned char unk_0c;
    unsigned char unk_0d[0x07];     // not read by this function
};

class UnkType_10aad340
{
public:
    void UnkMethod_10aad340(UnkType_10aad340Out *out);

private:
    unsigned char unk_00[0x38];     // not read by this function
    int unk_38;
    unsigned char unk_3c[0x08];     // not read by this function
    int unk_44;
    unsigned char unk_48[0x04];     // not read by this function
    UnkType_10aad340Elem *unk_4c;
    int unk_50;
    unsigned char unk_54[0x14];     // not read by this function
    int unk_68;
    unsigned char unk_6c[0x100];    // not read by this function
    int unk_16c;
};

// UnkType_10aad340::UnkMethod_10aad340
void UnkType_10aad340::UnkMethod_10aad340(UnkType_10aad340Out *out)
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

// Method at VA 0x10aae640 taking two unused arguments: returns, by value, an object built from the
// empty wide string by the constructor at VA 0x1090ba00. It does not use this. The class and method
// names are invented; the address is the binary's.

class UnkType_10aae640_1090ba00
{
public:
    UnkType_10aae640_1090ba00(const unsigned short* Text);
    ~UnkType_10aae640_1090ba00();

private:
    int unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_10aae640
{
public:
    UnkType_10aae640_1090ba00 Unk_10aae640(int Arg0, int Arg1);
};

// UnkType_10aae640::Unk_10aae640
UnkType_10aae640_1090ba00 UnkType_10aae640::Unk_10aae640(int Arg0, int Arg1)
{
    return UnkType_10aae640_1090ba00(L"");
}

// Thiscall method at VA 0x10aae950 of an array of pointers: unless the other array is this one, it
// appends each of the other array's elements, growing the data through slot 1 of the allocator at
// VA 0x111c88a0 (tag L"FArray") when the count passes the capacity. It returns this array. The
// class, method and member names are invented.

class UnkType_10aae950_Item;
class UnkType_10aae950;

void* operator new(unsigned int Size, UnkType_10aae950& Array);

class UnkType_10aae950
{
public:
    UnkType_10aae950& Unk_10aae950(const UnkType_10aae950& Other);

    // UnkType_10aae950::Add
    int Add(int Count, int ElementSize)
    {
        int Index = unk_4;
        if ( (unk_4 += Count) > unk_8 )
        {
            unk_8 = unk_4 + 3 * unk_4 / 8 + 2;
            unk_0 = (UnkType_10aae950_Item**)GUnk_111c88a0->Realloc(unk_0, unk_8 * ElementSize,
                                                                   L"FArray");
        }
        return Index;
    }

    UnkType_10aae950_Item** unk_0;
    int unk_4;
    int unk_8;
};

// operator new
inline void* operator new(unsigned int Size, UnkType_10aae950& Array)
{
    int Index = Array.Add(1, sizeof(UnkType_10aae950_Item*));
    return &Array.unk_0[Index];
}

// UnkType_10aae950::Unk_10aae950
UnkType_10aae950& UnkType_10aae950::Unk_10aae950(const UnkType_10aae950& Other)
{
    if ( this != &Other )
    {
        for ( int i = 0; i < Other.unk_4; i++ )
        {
            new(*this) UnkType_10aae950_Item*(Other.unk_0[i]);
        }
    }
    return *this;
}

// Assignment operator at VA 0x10aaec80. It assigns the two 0x0c-byte members at 0x00 and 0x0c
// through their assignment operator (VA 0x1090b9a0), copies the eight words from 0x18 to 0x34, and
// returns this. The class and member names are invented.

class UnkType_10aaec80_1090b9a0
{
public:
    UnkType_10aaec80_1090b9a0& operator=(const UnkType_10aaec80_1090b9a0& Other);

private:
    int unk_0;
    int unk_4;
    int unk_8;
};

class UnkType_10aaec80
{
public:
    UnkType_10aaec80& operator=(const UnkType_10aaec80& Other);

private:
    UnkType_10aaec80_1090b9a0 unk_00;
    UnkType_10aaec80_1090b9a0 unk_0c;
    int unk_18;
    int unk_1c;
    int unk_20;
    int unk_24;
    int unk_28;
    int unk_2c;
    int unk_30;
    int unk_34;
};

// UnkType_10aaec80::operator=
UnkType_10aaec80& UnkType_10aaec80::operator=(const UnkType_10aaec80& Other)
{
    unk_00 = Other.unk_00;
    unk_0c = Other.unk_0c;
    unk_18 = Other.unk_18;
    unk_1c = Other.unk_1c;
    unk_20 = Other.unk_20;
    unk_24 = Other.unk_24;
    unk_28 = Other.unk_28;
    unk_2c = Other.unk_2c;
    unk_30 = Other.unk_30;
    unk_34 = Other.unk_34;
    return *this;
}

// Destructor at VA 0x10aaf880 of a class whose only member is an array of object pointers at 0x00.
// The body deletes every object through its virtual destructor; the array is then destroyed: its
// method at VA 0x10aadf30 removes all its 4-byte elements, its data is freed through slot 2 of the
// allocator at VA 0x111c88a0, and its three words are cleared. The class, method and member names
// are invented.

class UnkType_10aaf880_Item
{
public:
    virtual ~UnkType_10aaf880_Item();
};

class UnkType_10aadf30
{
public:
    // UnkType_10aadf30::~UnkType_10aadf30
    ~UnkType_10aadf30()
    {
        Unk_10aadf30(0, unk_4, 4);
        if ( unk_0 )
        {
            GUnk_111c88a0->Free(unk_0);
        }
        unk_0 = 0;
        unk_4 = unk_8 = 0;
    }

    void Unk_10aadf30(int Index, int Count, int ElementSize);

    UnkType_10aaf880_Item** unk_0;
    int unk_4;
    int unk_8;
};

class UnkType_10aaf880
{
public:
    ~UnkType_10aaf880();

private:
    UnkType_10aadf30 unk_0;
};

// UnkType_10aaf880::~UnkType_10aaf880
UnkType_10aaf880::~UnkType_10aaf880()
{
    for ( int i = 0; i < unk_0.unk_4; i++ )
    {
        delete unk_0.unk_0[i];
    }
}
