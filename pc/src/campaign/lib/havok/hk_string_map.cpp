// hk_string_map.cpp -- functions at file offsets 0x6ed7e0 to 0x6edb50.

#include "memory_global.h"

// Thiscall method at VA 0x10fed7e0: stores a value under a string key in an open-addressing hash
// table. The block at 0x00 holds three arrays of (mask at 0x08 + 1) ints: the key hashes (-1 marks
// a free slot), the key pointers and the values; the count is at 0x04. The hash is h * 31 + c over
// the key's characters, without the sign bit. The table grows through the method at VA 0x10fedb50
// when the count is more than half the mask, and keys are compared with the function at VA
// 0x10dffc00. The class, method and member names are invented; the offsets and addresses are the
// binary's.

int Unk_10dffc00(const char* First, const char* Second);

// guess: the string hash, h * 31 + c over the characters.
inline int HashString(const char* String)
{
    int Hash;
    int i;

    Hash = 0;
    for ( i = 0; String[i] != 0; i++ )
    {
        Hash = Hash * 31 + String[i];
    }
    return Hash;
}

class UnkType_10fed7e0
{
public:
    void Unk_10fed7e0(const char* Key, int Value);
    void Unk_10fedb50(int Count);

private:
    int* unk_0;
    int unk_4;
    int unk_8;
};

// UnkType_10fed7e0::Unk_10fed7e0
void UnkType_10fed7e0::Unk_10fed7e0(const char* Key, int Value)
{
    int Hash;
    int i;

    Hash = HashString(Key) & 0x7fffffff;
    if ( unk_4 * 2 > unk_8 )
    {
        Unk_10fedb50(unk_8 * 2 + 2);
    }
    i = Hash & unk_8;
    while ( unk_0[i] != -1 )
    {
        if ( unk_0[i] == Hash && Unk_10dffc00(Key, (const char*)unk_0[unk_8 + 1 + i]) == 0 )
        {
            goto Found;
        }
        i = ( i + 1 ) & unk_8;
    }
    unk_4++;
Found:
    unk_0[i] = Hash;
    unk_0[unk_8 + 1 + i] = (int)Key;
    unk_0[( unk_8 + 1 ) * 2 + i] = Value;
}

// Constructor at VA 0x10fedaf0: allocates a block of 0xc0 bytes (16 slots of three ints) with tag
// 0x12 from the allocator at VA 0x1131b3d8, fills its first 0x40 bytes with 0xff through the
// function at VA 0x10dffeb0, clears the count at 0x04 and stores the slot mask 0xf at 0x08. The
// class, method and member names are invented; the offsets, sizes and addresses are the binary's.

void Unk_10dffeb0(void* Dest, int Value, unsigned int Count);

class UnkType_10fedaf0_Table
{
public:
    UnkType_10fedaf0_Table();

private:
    int* unk_0;
    int unk_4;
    int unk_8;
};

// UnkType_10fedaf0_Table::UnkType_10fedaf0_Table
UnkType_10fedaf0_Table::UnkType_10fedaf0_Table()
{
    unk_0 = (int*)GUnk_1131b3d8->VirtualSlot4(0xc0, 0x12);
    Unk_10dffeb0(unk_0, 0xff, 0x40);
    unk_4 = 0;
    unk_8 = 0xf;
}

// Destructor at VA 0x10fedb30: frees the block at 0x00 through the allocator at VA 0x1131b3d8,
// giving its size, (mask at 0x08 + 1) slots of three ints, and tag 0x12. The class, method and
// member names are invented; the offsets and addresses are the binary's.

class UnkType_10fedb30_Table
{
public:
    ~UnkType_10fedb30_Table();

private:
    int* unk_0;
    int unk_4;
    int unk_8;
};

// UnkType_10fedb30_Table::~UnkType_10fedb30_Table
UnkType_10fedb30_Table::~UnkType_10fedb30_Table()
{
    GUnk_1131b3d8->VirtualSlot5(unk_0, ( unk_8 + 1 ) * 3 * sizeof(int), 0x12);
}

// Thiscall method at VA 0x10fedb50: replaces the block at 0x00 with a new one of Count slots of
// three ints (tag 0x12, allocator at VA 0x1131b3d8), fills the first array with 0xff, clears the
// count at 0x04 and stores the mask Count - 1 at 0x08. It then passes the second and third ints of
// every old slot whose first int is not -1 to the method at VA 0x10fed7e0 and frees the old block.
// The class, method and member names are invented; the offsets and addresses are the binary's.

class UnkType_10fedb50
{
public:
    void Unk_10fedb50(int Count);
    void Unk_10fed7e0(int First, int Second);

private:
    int* unk_0;
    int unk_4;
    int unk_8;
};

// UnkType_10fedb50::Unk_10fedb50
void UnkType_10fedb50::Unk_10fedb50(int Count)
{
    int* Old;
    int OldCount;
    int i;

    Old = unk_0;
    OldCount = unk_8 + 1;
    unk_0 = (int*)GUnk_1131b3d8->VirtualSlot4(Count * 3 * sizeof(int), 0x12);
    Unk_10dffeb0(unk_0, 0xff, Count * sizeof(int));
    unk_4 = 0;
    unk_8 = Count - 1;
    for ( i = 0; i < OldCount; i++ )
    {
        if ( Old[i] != -1 )
        {
            Unk_10fed7e0(Old[OldCount + i], Old[OldCount * 2 + i]);
        }
    }
    GUnk_1131b3d8->VirtualSlot5(Old, OldCount * 3 * sizeof(int), 0x12);
}
