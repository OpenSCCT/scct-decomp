// static_mesh_array_removals.cpp -- array or map template instance.

#include "../core/allocator_global.h"

// Method at VA 0x109bffa0 of a dynamic array of 36-byte records taking an index and a count:
// destroys each record in that range (the two-word dynamic array at 0x00 of each: method at VA
// 0x10ccb3f0 with 0, its count and the element size 2, then frees its data through virtual slot 2
// of the allocator global at VA 0x111c88a0), then calls the method at VA 0x10ccb3f0 with the index,
// the count and the record size. guess: an instance of the engine's TArray<T>::Remove. The class,
// member and method names are invented; the offsets and the addresses are the binary's.

class UnkType_109bffa0_Array
{
public:
    ~UnkType_109bffa0_Array()
    {
        Unk_10ccb3f0(0, unk_04, 2);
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

struct UnkType_109bffa0_Record
{
    UnkType_109bffa0_Array unk_00;
    int unk_08;
    int unk_0c;
    int unk_10;
    int unk_14;
    int unk_18;
    int unk_1c;
    int unk_20;
};

class UnkType_109bffa0
{
public:
    void Unk_109bffa0(int Index, int Count);
    void Unk_10ccb3f0(int Index, int Count, int ElementSize);

private:
    UnkType_109bffa0_Record* unk_00;
    int unk_04;
};

// UnkType_109bffa0::Unk_109bffa0
void UnkType_109bffa0::Unk_109bffa0(int Index, int Count)
{
    for ( int i = Index; i < Index + Count; i++ )
    {
        unk_00[i].~UnkType_109bffa0_Record();
    }
    Unk_10ccb3f0(Index, Count, sizeof(UnkType_109bffa0_Record));
}

// Method at VA 0x109c0020 of a dynamic array of 40-byte records taking an index and a count:
// destroys each record in that range (the two-word dynamic array at 0x00 of each: method at VA
// 0x10ccb3f0 with 0, its count and the element size 2, then frees its data through virtual slot 2
// of the allocator global at VA 0x111c88a0), then calls the method at VA 0x109bf3a0 with the index,
// the count and the record size. guess: an instance of the engine's TArray<T>::Remove. The class,
// member and method names are invented; the offsets and the addresses are the binary's.

class UnkType_109c0020_Array
{
public:
    ~UnkType_109c0020_Array()
    {
        Unk_10ccb3f0(0, unk_04, 2);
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

struct UnkType_109c0020_Record
{
    UnkType_109c0020_Array unk_00;
    int unk_08;
    int unk_0c;
    int unk_10;
    int unk_14;
    int unk_18;
    int unk_1c;
    int unk_20;
    int unk_24;
};

class UnkType_109c0020
{
public:
    void Unk_109c0020(int Index, int Count);
    void Unk_109bf3a0(int Index, int Count, int ElementSize);

private:
    UnkType_109c0020_Record* unk_00;
    int unk_04;
};

// UnkType_109c0020::Unk_109c0020
void UnkType_109c0020::Unk_109c0020(int Index, int Count)
{
    for ( int i = Index; i < Index + Count; i++ )
    {
        unk_00[i].~UnkType_109c0020_Record();
    }
    Unk_109bf3a0(Index, Count, sizeof(UnkType_109c0020_Record));
}

// Method at VA 0x109c1190 of a dynamic array of 16-byte records taking an index and a count:
// destroys each record in that range (the dynamic array at 0x04 of each: method at VA 0x10966210
// with 0, its count and the element size 1, then frees its data through virtual slot 2 of the
// allocator global at VA 0x111c88a0), then calls the method at VA 0x109bf5b0 with the index, the
// count and the record size. guess: an instance of the engine's TArray<T>::Remove. The class,
// member and method names are invented; the offsets and the addresses are the binary's.

class UnkType_109c1190_Array
{
public:
    ~UnkType_109c1190_Array()
    {
        Unk_10966210(0, unk_04, 1);
        if ( unk_00 )
        {
            GUnk_111c88a0->Free(unk_00);
        }
        unk_00 = 0;
        unk_04 = unk_08 = 0;
    }

    void Unk_10966210(int Index, int Count, int ElementSize);

private:
    void* unk_00;
    int unk_04;
    int unk_08;
};

struct UnkType_109c1190_Record
{
    int unk_00;
    UnkType_109c1190_Array unk_04;
};

class UnkType_109c1190
{
public:
    void Unk_109c1190(int Index, int Count);
    void Unk_109bf5b0(int Index, int Count, int ElementSize);

private:
    UnkType_109c1190_Record* unk_00;
    int unk_04;
};

// UnkType_109c1190::Unk_109c1190
void UnkType_109c1190::Unk_109c1190(int Index, int Count)
{
    for ( int i = Index; i < Index + Count; i++ )
    {
        unk_00[i].~UnkType_109c1190_Record();
    }
    Unk_109bf5b0(Index, Count, sizeof(UnkType_109c1190_Record));
}

// Method at VA 0x109c61c0 of a dynamic array of 12-byte dynamic arrays taking an index and a count:
// destroys each element in that range (method at VA 0x109c1190 with 0 and its count, then frees its
// data through virtual slot 2 of the allocator global at VA 0x111c88a0), then calls the method at
// VA 0x109bf4e0 with the index, the count and the element size. guess: an instance of the engine's
// TArray<T>::Remove. The class, member and method names are invented; the offsets and the addresses
// are the binary's.

class UnkType_109c61c0_Element
{
public:
    ~UnkType_109c61c0_Element()
    {
        Unk_109c1190(0, unk_04);
        if ( unk_00 )
        {
            GUnk_111c88a0->Free(unk_00);
        }
        unk_00 = 0;
        unk_04 = unk_08 = 0;
    }

    void Unk_109c1190(int Index, int Count);

private:
    void* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_109c61c0
{
public:
    void Unk_109c61c0(int Index, int Count);
    void Unk_109bf4e0(int Index, int Count, int ElementSize);

private:
    UnkType_109c61c0_Element* unk_00;
    int unk_04;
    int unk_08;
};

// UnkType_109c61c0::Unk_109c61c0
void UnkType_109c61c0::Unk_109c61c0(int Index, int Count)
{
    for ( int i = Index; i < Index + Count; i++ )
    {
        unk_00[i].~UnkType_109c61c0_Element();
    }
    Unk_109bf4e0(Index, Count, sizeof(UnkType_109c61c0_Element));
}
