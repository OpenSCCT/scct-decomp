// skeletal_array_removals.cpp -- array or map template instance.

#include "../core/allocator_global.h"

// Method at VA 0x109e0c70 of a dynamic array of 12-byte records taking an index and a count: frees
// the pointer at 0x08 of each record in that range through virtual slot 2 of the allocator global
// at VA 0x111c88a0, then calls the method at VA 0x109da290 with the index, the count and the record
// size. guess: an instance of the engine's TArray<T>::Remove. The class, member and method names
// are invented; the offsets and the addresses are the binary's.

class UnkType_109e0c70_Record
{
public:
    ~UnkType_109e0c70_Record()
    {
        GUnk_111c88a0->Free(unk_08);
    }

private:
    int unk_00;
    int unk_04;
    void* unk_08;
};

class UnkType_109e0c70
{
public:
    void Unk_109e0c70(int Index, int Count);
    void Unk_109da290(int Index, int Count, int ElementSize);

private:
    UnkType_109e0c70_Record* unk_00;
    int unk_04;
};

// UnkType_109e0c70::Unk_109e0c70
void UnkType_109e0c70::Unk_109e0c70(int Index, int Count)
{
    for ( int i = Index; i < Index + Count; i++ )
    {
        unk_00[i].~UnkType_109e0c70_Record();
    }
    Unk_109da290(Index, Count, sizeof(UnkType_109e0c70_Record));
}

// Method at VA 0x109eb8a0 of a dynamic array of 16-byte records taking an index and a count:
// destroys each record in that range (the two-word dynamic array at 0x00 of each: method at VA
// 0x10ccb3f0 with 0, its count and the element size 4, then frees its data through virtual slot 2
// of the allocator global at VA 0x111c88a0), then calls the method at VA 0x10ccb3f0 with the index,
// the count and the record size. guess: an instance of the engine's TArray<T>::Remove. The class,
// member and method names are invented; the offsets and the addresses are the binary's.

class UnkType_109eb8a0_Array
{
public:
    ~UnkType_109eb8a0_Array()
    {
        Unk_10ccb3f0(0, unk_04, 4);
        if ( unk_00 )
        {
            GUnk_111c88a0->Free(unk_00);
        }
        unk_00 = 0;
        unk_04 = 0;
    }

    void Unk_10ccb3f0(int Index, int Count, int ElementSize);

private:
    void* unk_00;
    int unk_04;
};

struct UnkType_109eb8a0_Record
{
    UnkType_109eb8a0_Array unk_00;
    int unk_08;
    int unk_0c;
};

class UnkType_109eb8a0
{
public:
    void Unk_109eb8a0(int Index, int Count);
    void Unk_10ccb3f0(int Index, int Count, int ElementSize);

private:
    UnkType_109eb8a0_Record* unk_00;
    int unk_04;
};

// UnkType_109eb8a0::Unk_109eb8a0
void UnkType_109eb8a0::Unk_109eb8a0(int Index, int Count)
{
    for ( int i = Index; i < Index + Count; i++ )
    {
        unk_00[i].~UnkType_109eb8a0_Record();
    }
    Unk_10ccb3f0(Index, Count, sizeof(UnkType_109eb8a0_Record));
}

// Method at VA 0x109eb920 of a dynamic array of 16-byte records taking an index and a count:
// destroys each record in that range (the dynamic array at 0x00 of each: method at VA 0x10907710
// with 0, its count and the element size 2, then frees its data through virtual slot 2 of the
// allocator global at VA 0x111c88a0), then calls the method at VA 0x109e0590 with the index, the
// count and the record size. guess: an instance of the engine's TArray<T>::Remove. The class,
// member and method names are invented; the offsets and the addresses are the binary's.

class UnkType_109eb920_Array
{
public:
    ~UnkType_109eb920_Array()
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

struct UnkType_109eb920_Record
{
    UnkType_109eb920_Array unk_00;
    int unk_0c;
};

class UnkType_109eb920
{
public:
    void Unk_109eb920(int Index, int Count);
    void Unk_109e0590(int Index, int Count, int ElementSize);

private:
    UnkType_109eb920_Record* unk_00;
    int unk_04;
};

// UnkType_109eb920::Unk_109eb920
void UnkType_109eb920::Unk_109eb920(int Index, int Count)
{
    for ( int i = Index; i < Index + Count; i++ )
    {
        unk_00[i].~UnkType_109eb920_Record();
    }
    Unk_109e0590(Index, Count, sizeof(UnkType_109eb920_Record));
}

// Method at VA 0x109f33e0 of a dynamic array of 0x30-byte records taking an index and a count:
// destroys each record in that range (the dynamic array at 0x18 of each: method at VA 0x10907710
// with 0, its count and the element size 2, then frees its data through virtual slot 2 of the
// allocator global at VA 0x111c88a0), then calls the method at VA 0x10ccb3f0 with the index, the
// count and the record size. guess: an instance of the engine's TArray<T>::Remove. The class,
// member and method names are invented; the offsets and the addresses are the binary's.

class UnkType_109f33e0_Array
{
public:
    ~UnkType_109f33e0_Array()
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

struct UnkType_109f33e0_Record
{
    unsigned char unk_00[0x18];
    UnkType_109f33e0_Array unk_18;
    unsigned char unk_24[0x30 - 0x24];
};

class UnkType_109f33e0
{
public:
    void Unk_109f33e0(int Index, int Count);
    void Unk_10ccb3f0(int Index, int Count, int ElementSize);

private:
    UnkType_109f33e0_Record* unk_00;
    int unk_04;
};

// UnkType_109f33e0::Unk_109f33e0
void UnkType_109f33e0::Unk_109f33e0(int Index, int Count)
{
    for ( int i = Index; i < Index + Count; i++ )
    {
        unk_00[i].~UnkType_109f33e0_Record();
    }
    Unk_10ccb3f0(Index, Count, sizeof(UnkType_109f33e0_Record));
}
