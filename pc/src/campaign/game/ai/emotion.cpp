// emotion.cpp -- functions at file offsets 0x321850 to 0x322b00.

#include "../../core/allocator_global.h"

// File offset 0x321850, VA 0x10c21850: it returns the index of the first byte equal to its argument
// in the byte array at offset 0x58 (count at offset 0x74), or -1. The class, method and member
// names are invented; the offset and the bytes are the binary's.

class UnkType_10c21850
{
public:
    unsigned char unk_0[0x58];
    unsigned char* unk_58;
    unsigned char unk_5c[0x74 - 0x5c];
    int unk_74;

    int Unk_10c21850(int Value);
};

// UnkType_10c21850::Unk_10c21850
int UnkType_10c21850::Unk_10c21850(int Value)
{
    int Result = -1;
    for ( int i = 0; i < unk_74; i++ )
    {
        if ( unk_58[i] == Value )
        {
            Result = i;
            break;
        }
    }
    return Result;
}

// File offset 0x321e70, VA 0x10c21e70: it returns 1 when the byte array at offset 0x58 (count at
// 0x74) contains its argument, else 0, by way of the index search at VA 0x10c21850. The class,
// method and member names are invented; the offset and the bytes are the binary's.

class UnkType_10c21e70
{
public:
    unsigned char unk_0[0x58];
    unsigned char* unk_58;
    unsigned char unk_5c[0x74 - 0x5c];
    int unk_74;

    // the function at VA 0x10c21850
    int Unk_10c21850(int Value)
    {
        int Result = -1;
        for ( int i = 0; i < unk_74; i++ )
        {
            if ( unk_58[i] == Value )
            {
                Result = i;
                break;
            }
        }
        return Result;
    }

    int Unk_10c21e70(int Value);
};

// UnkType_10c21e70::Unk_10c21e70
int UnkType_10c21e70::Unk_10c21e70(int Value)
{
    return Unk_10c21850(Value) >= 0;
}

// File offset 0x322b00, VA 0x10c22b00: it calls the method at 0x10c22910, empties the array at 0x94
// (count at 0x98, capacity at 0x9c) by reallocating its data to zero bytes through virtual slot 1
// of the allocator at 0x111c88a0 with the retail tag "FArray", and then, when the object at 0xa0 is
// set, calls its method at 0x10b7fd00 with 0 and with 1. The class, method and member names are
// invented; the offsets, the slot and the bytes are the binary's.

class UnkType_10c22b00_Child
{
public:
    void Unk_10b7fd00(int Value);
};

class UnkType_10c22b00
{
public:
    void Unk_10c22910();
    void Unk_10c22b00();

    unsigned char unk_0[0x94];
    void* unk_94;
    int unk_98;
    int unk_9c;
    UnkType_10c22b00_Child* unk_a0;
};

// UnkType_10c22b00::Unk_10c22b00
void UnkType_10c22b00::Unk_10c22b00()
{
    UnkType_10c22b00_Child* Child;

    Unk_10c22910();
    unk_98 = 0;
    unk_9c = 0;
    unk_94 = GUnk_111c88a0->Realloc(unk_94, 0, L"FArray");
    Child = unk_a0;
    if ( Child != 0 )
    {
        Child->Unk_10b7fd00(0);
        Child->Unk_10b7fd00(1);
    }
}
