// map_system.cpp -- functions at file offsets 0x2d5e90 to 0x2d8220.

#include "../../core/allocator_global.h"

// Method at VA 0x10bd5e90: for every 0x58-byte entry of the array at 0x2b4 (count at 0x2b8) whose
// pointer at 0x0c is set, passes the address of this object's 12 bytes at 0xe8 and 0 to the method
// at VA 0x10990230 of that pointer, then the address of the 12 bytes at 0xf4 to its method at VA
// 0x109903e0. The class, member and method names are invented; the offsets and the addresses are
// the binary's.

class UnkType_10bd5e90_0c
{
public:
    void Unk_10990230(int* First, int Flag);
    void Unk_109903e0(int* Second);
};

class UnkType_10bd5e90_Entry
{
public:
    unsigned char unk_00[0x0c];
    UnkType_10bd5e90_0c* unk_0c;
    unsigned char unk_10[0x58 - 0x10];
};

class UnkType_10bd5e90
{
public:
    void Unk_10bd5e90();

private:
    unsigned char unk_00[0xe8];
    int unk_e8[3];
    int unk_f4[3];
    unsigned char unk_100[0x2b4 - 0x100];
    UnkType_10bd5e90_Entry* unk_2b4;
    int unk_2b8;
};

// UnkType_10bd5e90::Unk_10bd5e90
void UnkType_10bd5e90::Unk_10bd5e90()
{
    for ( int Index = 0; Index < unk_2b8; Index++ )
    {
        UnkType_10bd5e90_Entry* Entry = &unk_2b4[Index];
        if ( Entry->unk_0c )
        {
            Entry->unk_0c->Unk_10990230(unk_e8, 0);
            Entry->unk_0c->Unk_109903e0(unk_f4);
        }
    }
}

// File offset 0x2d5ef0, VA 0x10bd5ef0: it returns 1 when any 0x58-byte entry of the array at offset
// 0x2b4 (count at 0x2b8) has a non-null word in its array at offset 0x24 (count at 0x28), else 0.
// The class, method and member names are invented; the offset and the bytes are the binary's.

struct UnkType_10bd5ef0_Group
{
    unsigned char unk_0[0x24];
    void** unk_24;
    int unk_28;
    unsigned char unk_2c[0x58 - 0x2c];
};

class UnkType_10bd5ef0
{
public:
    unsigned char unk_0[0x2b4];
    UnkType_10bd5ef0_Group* unk_2b4;
    int unk_2b8;

    int Unk_10bd5ef0();
};

// UnkType_10bd5ef0::Unk_10bd5ef0
int UnkType_10bd5ef0::Unk_10bd5ef0()
{
    for ( int i = 0; i < unk_2b8; i++ )
    {
        for ( int j = 0; j < unk_2b4[i].unk_28; j++ )
        {
            if ( unk_2b4[i].unk_24[j] != 0 )
            {
                return 1;
            }
        }
    }
    return 0;
}

// File offset 0x2d5f40, VA 0x10bd5f40: it returns 1 when the array of words its first argument
// describes (data pointer, count) contains its second argument, else 0. It does not read its this
// pointer. The class, method and member names are invented; the offset and the bytes are the
// binary's.

struct UnkType_10bd5f40_IntArray
{
    int* unk_0;
    int unk_4;
};

class UnkType_10bd5f40
{
public:
    int Unk_10bd5f40(const UnkType_10bd5f40_IntArray& Array, int Value);
};

// UnkType_10bd5f40::Unk_10bd5f40
int UnkType_10bd5f40::Unk_10bd5f40(const UnkType_10bd5f40_IntArray& Array, int Value)
{
    for ( int i = 0; i < Array.unk_4; i++ )
    {
        if ( Array.unk_0[i] == Value )
        {
            return 1;
        }
    }
    return 0;
}

// File offset 0x2d5f70, VA 0x10bd5f70: it selects the 0x58-byte entry of the array at offset 0x2b4
// by the word its argument points to, and returns 1 when a non-null entry of that entry's pointer
// array at offset 0x24 (count at 0x28) has bit 0x2 set in its byte at offset 0x3d8, else 0. The
// class, method and member names are invented; the offset and the bytes are the binary's.

class UnkType_10bd5f70_Item
{
public:
    unsigned char unk_0[0x3d8];
    unsigned char unk_3d8;
};

struct UnkType_10bd5f70_Group
{
    unsigned char unk_0[0x24];
    UnkType_10bd5f70_Item** unk_24;
    int unk_28;
    unsigned char unk_2c[0x58 - 0x2c];
};

class UnkType_10bd5f70
{
public:
    unsigned char unk_0[0x2b4];
    UnkType_10bd5f70_Group* unk_2b4;

    int Unk_10bd5f70(const int& Index);
};

// UnkType_10bd5f70::Unk_10bd5f70
int UnkType_10bd5f70::Unk_10bd5f70(const int& Index)
{
    UnkType_10bd5f70_Group* Group = &unk_2b4[Index];
    for ( int i = 0; i < Group->unk_28; i++ )
    {
        if ( Group->unk_24[i] && ( Group->unk_24[i]->unk_3d8 & 2 ) )
        {
            return 1;
        }
    }
    return 0;
}

// A member function at VA 0x10bd6190 that stores its byte argument at 0x330 and then calls the
// member at VA 0x10bd60d0. The class, method and member names are invented; the offsets and
// addresses are the binary's.

class UnkType_10bd6190
{
public:
    void Unk_10bd60d0();
    void Unk_10bd6190(unsigned char Value);

private:
    unsigned char unk_000[0x330];
    unsigned char unk_330;
};

// UnkType_10bd6190::Unk_10bd6190
void UnkType_10bd6190::Unk_10bd6190(unsigned char Value)
{
    unk_330 = Value;
    Unk_10bd60d0();
}

// Method at VA 0x10bd6460 taking a name: passes it to the method at VA 0x1098fde0, makes a
// function-local static name L"BBRoom" on first use (through the name constructor at VA 0x10cd4790
// with 2), and calls the method at VA 0x10bd5e90 when the argument equals it. The class, member and
// method names are invented; the string and the addresses are the binary's.

class UnkType_10bd6460_Name
{
public:
    UnkType_10bd6460_Name(const unsigned short* Text, int FindType);

    int operator==(const UnkType_10bd6460_Name& Other) const
    {
        return unk_00 == Other.unk_00;
    }

private:
    int unk_00;
};

class UnkType_10bd6460
{
public:
    void Unk_10bd6460(UnkType_10bd6460_Name Name);
    void Unk_1098fde0(UnkType_10bd6460_Name Name);
    void Unk_10bd5e90();
};

// UnkType_10bd6460::Unk_10bd6460
void UnkType_10bd6460::Unk_10bd6460(UnkType_10bd6460_Name Name)
{
    Unk_1098fde0(Name);
    static UnkType_10bd6460_Name Room(L"BBRoom", 2);
    if ( Name == Room )
    {
        Unk_10bd5e90();
    }
}

// Method at VA 0x10bd7780: calls the method at VA 0x1098fd40, then for every 0x58-byte entry of the
// array at 0x2b4 (count at 0x2b8) whose word at 0x20 is set and whose word at 0x28 is zero, passes
// the address of the word at 0x20 to the method at VA 0x1099b960 of the entry's member at 0x24 and
// clears the word at 0x20. The class, member and method names are invented; the offsets and the
// addresses are the binary's.

class UnkType_10bd7780_24
{
public:
    void Unk_1099b960(int* Value);
};

class UnkType_10bd7780_Entry
{
public:
    unsigned char unk_00[0x20];
    int unk_20;
    UnkType_10bd7780_24 unk_24;
    unsigned char unk_25[0x28 - 0x25];
    int unk_28;
    unsigned char unk_2c[0x58 - 0x2c];
};

class UnkType_10bd7780
{
public:
    void Unk_10bd7780();
    void Unk_1098fd40();

private:
    unsigned char unk_00[0x2b4];
    UnkType_10bd7780_Entry* unk_2b4;
    int unk_2b8;
};

// UnkType_10bd7780::Unk_10bd7780
void UnkType_10bd7780::Unk_10bd7780()
{
    Unk_1098fd40();
    for ( int Index = 0; Index < unk_2b8; Index++ )
    {
        UnkType_10bd7780_Entry* Entry = &unk_2b4[Index];
        if ( Entry->unk_20 && !Entry->unk_28 )
        {
            Entry->unk_24.Unk_1099b960(&Entry->unk_20);
            Entry->unk_20 = 0;
        }
    }
}

// A member function at VA 0x10bd7cd0 that calls two other members on the same object, at VA
// 0x10a93130 and VA 0x10bd77e0. The class and method names are invented; the addresses are the
// binary's.

class UnkType_10bd7cd0
{
public:
    void Unk_10a93130();
    void Unk_10bd77e0();
    void Unk_10bd7cd0();
};

// UnkType_10bd7cd0::Unk_10bd7cd0
void UnkType_10bd7cd0::Unk_10bd7cd0()
{
    Unk_10a93130();
    Unk_10bd77e0();
}

// Destructor at VA 0x10bd7dd0 of a class without a vtable: destroys the dynamic array at 0x0c
// (contents removed through the method at VA 0x10bd7540, element size 4; data freed through slot 2
// of the allocator at VA 0x111c88a0; three words cleared), then the string at 0x00 (destructor at
// VA 0x1090ba70). The class, member and method names are invented; the offsets and the addresses
// are the binary's.

class UnkType_10bd7dd0_String
{
public:
    ~UnkType_10bd7dd0_String();

private:
    unsigned short* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_10bd7dd0_Array
{
public:
    ~UnkType_10bd7dd0_Array()
    {
        Unk_10bd7540(0, unk_04, 4);
        if ( unk_00 )
        {
            GUnk_111c88a0->Free(unk_00);
        }
        unk_00 = 0;
        unk_04 = unk_08 = 0;
    }

    void Unk_10bd7540(int Index, int Count, int ElementSize);

    void* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_10bd7dd0
{
public:
    ~UnkType_10bd7dd0();

private:
    UnkType_10bd7dd0_String unk_00;
    UnkType_10bd7dd0_Array unk_0c;
};

// UnkType_10bd7dd0::~UnkType_10bd7dd0
UnkType_10bd7dd0::~UnkType_10bd7dd0()
{
}

// Destructor at VA 0x10bd8220 of a class without a vtable: destroys the dynamic array at 0x0c
// (contents removed through the method at VA 0x10bd8070; data freed through slot 2 of the allocator
// at VA 0x111c88a0; three words cleared), then the string at 0x00 (destructor at VA 0x1090ba70).
// The class, member and method names are invented; the offsets and the addresses are the binary's.

class UnkType_10bd8220_String
{
public:
    ~UnkType_10bd8220_String();

private:
    unsigned short* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_10bd8220_Array
{
public:
    ~UnkType_10bd8220_Array()
    {
        Unk_10bd8070(0, unk_04);
        if ( unk_00 )
        {
            GUnk_111c88a0->Free(unk_00);
        }
        unk_00 = 0;
        unk_04 = unk_08 = 0;
    }

    void Unk_10bd8070(int Index, int Count);

    void* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_10bd8220
{
public:
    ~UnkType_10bd8220();

private:
    UnkType_10bd8220_String unk_00;
    UnkType_10bd8220_Array unk_0c;
};

// UnkType_10bd8220::~UnkType_10bd8220
UnkType_10bd8220::~UnkType_10bd8220()
{
}
