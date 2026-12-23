// static_mesh_array_cleanup.cpp -- array or map template instance.

#include "../core/allocator_global.h"

// Method at VA 0x109b7a30 taking one unused argument: zeroes the count at 0x04, frees the data
// pointer at 0x00 (when set) through virtual slot 2 of the allocator global at VA 0x111c88a0 and
// clears it. The class, member and method names are invented; the offsets and the addresses are the
// binary's.

class UnkType_109b7a30
{
public:
    void Unk_109b7a30(int Unused);

private:
    void* unk_00;
    int unk_04;
};

// UnkType_109b7a30::Unk_109b7a30
void UnkType_109b7a30::Unk_109b7a30(int Unused)
{
    unk_04 = 0;
    if ( unk_00 )
    {
        GUnk_111c88a0->Free(unk_00);
    }
    unk_00 = 0;
}

// Method at VA 0x109b8220 of a dynamic array of wide characters (data pointer at 0x00, count at
// 0x04, capacity at 0x08): when the capacity differs from the count, sets it to the count and
// reallocates the data through virtual slot 1 of the allocator global at VA 0x111c88a0 with the tag
// "FArray::_WORD". guess: the engine's TArray<TCHAR>::Shrink. The class, member and method names
// are invented; the offsets and the addresses are the binary's.

class UnkType_109b8220
{
public:
    void Unk_109b8220();
    void Realloc()
    {
        unk_00 = (unsigned short*)GUnk_111c88a0->Realloc(
            unk_00, unk_08 * sizeof(unsigned short), L"FArray::_WORD");
    }

private:
    unsigned short* unk_00;
    int unk_04;
    int unk_08;
};

// UnkType_109b8220::Unk_109b8220
void UnkType_109b8220::Unk_109b8220()
{
    if ( unk_08 != unk_04 )
    {
        unk_08 = unk_04;
        Realloc();
    }
}

// Method at VA 0x109b82a0 taking one unused argument: zeroes the count at 0x04, frees the data
// pointer at 0x00 (when set) through virtual slot 2 of the allocator global at VA 0x111c88a0 and
// clears it. The class, member and method names are invented; the offsets and the addresses are the
// binary's.

class UnkType_109b82a0
{
public:
    void Unk_109b82a0(int Unused);

private:
    void* unk_00;
    int unk_04;
};

// UnkType_109b82a0::Unk_109b82a0
void UnkType_109b82a0::Unk_109b82a0(int Unused)
{
    unk_04 = 0;
    if ( unk_00 )
    {
        GUnk_111c88a0->Free(unk_00);
    }
    unk_00 = 0;
}

// Method at VA 0x109b8310 taking one unused argument: zeroes the count at 0x04, frees the data
// pointer at 0x00 (when set) through virtual slot 2 of the allocator global at VA 0x111c88a0 and
// clears it. The class, member and method names are invented; the offsets and the addresses are the
// binary's.

class UnkType_109b8310
{
public:
    void Unk_109b8310(int Unused);

private:
    void* unk_00;
    int unk_04;
};

// UnkType_109b8310::Unk_109b8310
void UnkType_109b8310::Unk_109b8310(int Unused)
{
    unk_04 = 0;
    if ( unk_00 )
    {
        GUnk_111c88a0->Free(unk_00);
    }
    unk_00 = 0;
}

// Method at VA 0x109be8e0 taking one unused argument: zeroes the count at 0x04, frees the data
// pointer at 0x00 (when set) through virtual slot 2 of the allocator global at VA 0x111c88a0 and
// clears it. The class, member and method names are invented; the offsets and the addresses are the
// binary's.

class UnkType_109be8e0
{
public:
    void Unk_109be8e0(int Unused);

private:
    void* unk_00;
    int unk_04;
};

// UnkType_109be8e0::Unk_109be8e0
void UnkType_109be8e0::Unk_109be8e0(int Unused)
{
    unk_04 = 0;
    if ( unk_00 )
    {
        GUnk_111c88a0->Free(unk_00);
    }
    unk_00 = 0;
}

// Method at VA 0x109bf870 of a dynamic array of 0x28-byte records (data pointer at 0x00, count at
// 0x04, capacity at 0x08) taking a capacity: destroys every record (the two-word dynamic array at
// 0x00 of each: method at VA 0x10ccb3f0 with 0, its count and the element size 2, then frees its
// data through virtual slot 2 of the allocator global at VA 0x111c88a0), zeroes the count, stores
// the argument as the capacity and reallocates the data through virtual slot 1 of the same object
// with the tag "FArray". guess: an instance of the engine's TArray<T>::Empty. The class, member and
// method names are invented; the offsets and the addresses are the binary's.

class UnkType_109bf870_Array
{
public:
    ~UnkType_109bf870_Array()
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

struct UnkType_109bf870_Record
{
    UnkType_109bf870_Array unk_00;
    int unk_08;
    int unk_0c;
    int unk_10;
    int unk_14;
    int unk_18;
    int unk_1c;
    int unk_20;
    int unk_24;
};

class UnkType_109bf870
{
public:
    void Unk_109bf870(int Slack);

private:
    UnkType_109bf870_Record* unk_00;
    int unk_04;
    int unk_08;
};

// UnkType_109bf870::Unk_109bf870
void UnkType_109bf870::Unk_109bf870(int Slack)
{
    for ( int i = 0; i < unk_04; i++ )
    {
        unk_00[i].~UnkType_109bf870_Record();
    }
    unk_04 = 0;
    unk_08 = Slack;
    unk_00 = (UnkType_109bf870_Record*)GUnk_111c88a0->Realloc(
        unk_00, Slack * sizeof(UnkType_109bf870_Record), L"FArray");
}

// Method at VA 0x109c46f0 of a dynamic array of 12-byte dynamic arrays: destroys every element
// (method at VA 0x109beb60 with 0, its count and the element size 4, then frees its data through
// virtual slot 2 of the allocator global at VA 0x111c88a0), zeroes the count, stores its argument
// as the capacity and calls the method at VA 0x109b8030 with the element size. guess: an instance
// of the engine's TArray<T>::Empty. The class, member and method names are invented; the offsets
// and the addresses are the binary's.

class UnkType_109c46f0_Element
{
public:
    ~UnkType_109c46f0_Element()
    {
        Unk_109beb60(0, unk_04, 4);
        if ( unk_00 )
        {
            GUnk_111c88a0->Free(unk_00);
        }
        unk_00 = 0;
        unk_04 = unk_08 = 0;
    }

    void Unk_109beb60(int Index, int Count, int ElementSize);

private:
    void* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_109c46f0
{
public:
    void Unk_109c46f0(int Slack);
    void Unk_109b8030(int ElementSize);

private:
    UnkType_109c46f0_Element* unk_00;
    int unk_04;
    int unk_08;
};

// UnkType_109c46f0::Unk_109c46f0
void UnkType_109c46f0::Unk_109c46f0(int Slack)
{
    for ( int i = 0; i < unk_04; i++ )
    {
        unk_00[i].~UnkType_109c46f0_Element();
    }
    unk_04 = 0;
    unk_08 = Slack;
    Unk_109b8030(sizeof(UnkType_109c46f0_Element));
}
