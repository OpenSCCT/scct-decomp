// skeletal_array_cleanup.cpp -- array or map template instance.

#include "../core/allocator_global.h"

// Method at VA 0x109d7530 of a dynamic array (data pointer at 0x00, count at 0x04): zeroes the
// count, frees the data through virtual slot 2 of the allocator global at VA 0x111c88a0 and clears
// the pointer. guess: an instance of the engine's TArray<T>::Empty. The class, member and method
// names are invented; the offsets and the address are the binary's.

class UnkType_109d7530
{
public:
    void Unk_109d7530();

private:
    void* unk_00;
    int unk_04;
};

// UnkType_109d7530::Unk_109d7530
void UnkType_109d7530::Unk_109d7530()
{
    unk_04 = 0;
    if ( unk_00 )
    {
        GUnk_111c88a0->Free(unk_00);
    }
    unk_00 = 0;
}

// Method at VA 0x109d7720 taking one unused argument: zeroes the count at 0x04, frees the data
// pointer at 0x00 (when set) through virtual slot 2 of the allocator global at VA 0x111c88a0 and
// clears it. The class, member and method names are invented; the offsets and the addresses are the
// binary's.

class UnkType_109d7720
{
public:
    void Unk_109d7720(int Unused);

private:
    void* unk_00;
    int unk_04;
};

// UnkType_109d7720::Unk_109d7720
void UnkType_109d7720::Unk_109d7720(int Unused)
{
    unk_04 = 0;
    if ( unk_00 )
    {
        GUnk_111c88a0->Free(unk_00);
    }
    unk_00 = 0;
}

// Method at VA 0x109d77d0 taking one unused argument: zeroes the count at 0x04, frees the data
// pointer at 0x00 (when set) through virtual slot 2 of the allocator global at VA 0x111c88a0 and
// clears it. The class, member and method names are invented; the offsets and the addresses are the
// binary's.

class UnkType_109d77d0
{
public:
    void Unk_109d77d0(int Unused);

private:
    void* unk_00;
    int unk_04;
};

// UnkType_109d77d0::Unk_109d77d0
void UnkType_109d77d0::Unk_109d77d0(int Unused)
{
    unk_04 = 0;
    if ( unk_00 )
    {
        GUnk_111c88a0->Free(unk_00);
    }
    unk_00 = 0;
}

// Method at VA 0x109d7800 taking one unused argument: zeroes the count at 0x04, frees the data
// pointer at 0x00 (when set) through virtual slot 2 of the allocator global at VA 0x111c88a0 and
// clears it. The class, member and method names are invented; the offsets and the addresses are the
// binary's.

class UnkType_109d7800
{
public:
    void Unk_109d7800(int Unused);

private:
    void* unk_00;
    int unk_04;
};

// UnkType_109d7800::Unk_109d7800
void UnkType_109d7800::Unk_109d7800(int Unused)
{
    unk_04 = 0;
    if ( unk_00 )
    {
        GUnk_111c88a0->Free(unk_00);
    }
    unk_00 = 0;
}

// Method at VA 0x109d7910 taking one unused argument: zeroes the count at 0x04, frees the data
// pointer at 0x00 (when set) through virtual slot 2 of the allocator global at VA 0x111c88a0 and
// clears it. The class, member and method names are invented; the offsets and the addresses are the
// binary's.

class UnkType_109d7910
{
public:
    void Unk_109d7910(int Unused);

private:
    void* unk_00;
    int unk_04;
};

// UnkType_109d7910::Unk_109d7910
void UnkType_109d7910::Unk_109d7910(int Unused)
{
    unk_04 = 0;
    if ( unk_00 )
    {
        GUnk_111c88a0->Free(unk_00);
    }
    unk_00 = 0;
}

// Method at VA 0x109d7980 taking one unused argument: zeroes the count at 0x04, frees the data
// pointer at 0x00 (when set) through virtual slot 2 of the allocator global at VA 0x111c88a0 and
// clears it. The class, member and method names are invented; the offsets and the addresses are the
// binary's.

class UnkType_109d7980
{
public:
    void Unk_109d7980(int Unused);

private:
    void* unk_00;
    int unk_04;
};

// UnkType_109d7980::Unk_109d7980
void UnkType_109d7980::Unk_109d7980(int Unused)
{
    unk_04 = 0;
    if ( unk_00 )
    {
        GUnk_111c88a0->Free(unk_00);
    }
    unk_00 = 0;
}

// Method at VA 0x109d7c00 taking one unused argument: zeroes the count at 0x04, frees the data
// pointer at 0x00 (when set) through virtual slot 2 of the allocator global at VA 0x111c88a0 and
// clears it. The class, member and method names are invented; the offsets and the addresses are the
// binary's.

class UnkType_109d7c00
{
public:
    void Unk_109d7c00(int Unused);

private:
    void* unk_00;
    int unk_04;
};

// UnkType_109d7c00::Unk_109d7c00
void UnkType_109d7c00::Unk_109d7c00(int Unused)
{
    unk_04 = 0;
    if ( unk_00 )
    {
        GUnk_111c88a0->Free(unk_00);
    }
    unk_00 = 0;
}

// Method at VA 0x109d7d60 taking one unused argument: zeroes the count at 0x04, frees the data
// pointer at 0x00 (when set) through virtual slot 2 of the allocator global at VA 0x111c88a0 and
// clears it. The class, member and method names are invented; the offsets and the addresses are the
// binary's.

class UnkType_109d7d60
{
public:
    void Unk_109d7d60(int Unused);

private:
    void* unk_00;
    int unk_04;
};

// UnkType_109d7d60::Unk_109d7d60
void UnkType_109d7d60::Unk_109d7d60(int Unused)
{
    unk_04 = 0;
    if ( unk_00 )
    {
        GUnk_111c88a0->Free(unk_00);
    }
    unk_00 = 0;
}

// Method at VA 0x109dd540 of a dynamic array (data pointer at 0x00, count at 0x04, capacity at
// 0x08) of 0x18-byte elements: runs the destructor at VA 0x109da8e0 on every element, stores its
// argument as the capacity, zeroes the count and reallocates the data to the new capacity through
// the allocator global at VA 0x111c88a0 with the tag "FArray::AnalogTrack". guess: an instance of
// the engine's TArray<T>::Empty. The class, member and method names are invented; the offsets, the
// sizes and the addresses are the binary's.

class UnkType_109dd540_Element
{
public:
    ~UnkType_109dd540_Element();

private:
    unsigned char unk_00[0x18];
};

class UnkType_109dd540
{
public:
    void Unk_109dd540(int Slack);

private:
    UnkType_109dd540_Element* unk_00;
    int unk_04;
    int unk_08;
};

// UnkType_109dd540::Unk_109dd540
void UnkType_109dd540::Unk_109dd540(int Slack)
{
    for ( int i = 0; i < unk_04; i++ )
    {
        unk_00[i].~UnkType_109dd540_Element();
    }
    unk_08 = Slack;
    unk_04 = 0;
    unk_00 = (UnkType_109dd540_Element*)GUnk_111c88a0->Realloc(
        unk_00, Slack * sizeof(UnkType_109dd540_Element), L"FArray::AnalogTrack");
}

// Method at VA 0x109e4660 of a dynamic array (data pointer at 0x00, count at 0x04, capacity at
// 0x08) of 12-byte elements: frees the pointer at 0x08 of every element through virtual slot 2 of
// the allocator global at VA 0x111c88a0, stores its argument as the capacity, zeroes the count and
// reallocates the data through virtual slot 1 of the same object with the tag "FArray". guess: an
// instance of the engine's TArray<T>::Empty. The class, member and method names are invented; the
// offsets and the addresses are the binary's.

class UnkType_109e4660_Element
{
public:
    ~UnkType_109e4660_Element()
    {
        GUnk_111c88a0->Free(unk_08);
    }

private:
    int unk_00;
    int unk_04;
    void* unk_08;
};

class UnkType_109e4660
{
public:
    void Unk_109e4660(int Slack);

private:
    UnkType_109e4660_Element* unk_00;
    int unk_04;
    int unk_08;
};

// UnkType_109e4660::Unk_109e4660
void UnkType_109e4660::Unk_109e4660(int Slack)
{
    for ( int i = 0; i < unk_04; i++ )
    {
        unk_00[i].~UnkType_109e4660_Element();
    }
    unk_08 = Slack;
    unk_04 = 0;
    unk_00 = (UnkType_109e4660_Element*)GUnk_111c88a0->Realloc(
        unk_00, Slack * sizeof(UnkType_109e4660_Element), L"FArray");
}

// Method at VA 0x109eab00 of a dynamic array of 16-byte records (data pointer at 0x00, count at
// 0x04, capacity at 0x08) taking a capacity: destroys every record (the dynamic array at 0x00 of
// each: method at VA 0x10907710 with 0, its count and the element size 2, then frees its data
// through virtual slot 2 of the allocator global at VA 0x111c88a0), zeroes the count, stores the
// argument as the capacity and reallocates the data through virtual slot 1 of the same object with
// the tag "FArray". guess: an instance of the engine's TArray<T>::Empty. The class, member and
// method names are invented; the offsets and the addresses are the binary's.

class UnkType_109eab00_Array
{
public:
    ~UnkType_109eab00_Array()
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

struct UnkType_109eab00_Record
{
    UnkType_109eab00_Array unk_00;
    int unk_0c;
};

class UnkType_109eab00
{
public:
    void Unk_109eab00(int Slack);

private:
    UnkType_109eab00_Record* unk_00;
    int unk_04;
    int unk_08;
};

// UnkType_109eab00::Unk_109eab00
void UnkType_109eab00::Unk_109eab00(int Slack)
{
    for ( int i = 0; i < unk_04; i++ )
    {
        unk_00[i].~UnkType_109eab00_Record();
    }
    unk_04 = 0;
    unk_08 = Slack;
    unk_00 = (UnkType_109eab00_Record*)GUnk_111c88a0->Realloc(
        unk_00, Slack * sizeof(UnkType_109eab00_Record), L"FArray");
}

// Method at VA 0x109eabd0 of a dynamic array (data pointer at 0x00, count at 0x04, capacity at
// 0x08) of 0x18-byte elements: runs the destructor at VA 0x109e0e20 on every element, stores its
// argument as the capacity, zeroes the count and reallocates the data to the new capacity through
// the allocator global at VA 0x111c88a0 with the tag "FArray". guess: an instance of the engine's
// TArray<T>::Empty. The class, member and method names are invented; the offsets, the sizes and the
// addresses are the binary's.

class UnkType_109eabd0_Element
{
public:
    ~UnkType_109eabd0_Element();

private:
    unsigned char unk_00[0x18];
};

class UnkType_109eabd0
{
public:
    void Unk_109eabd0(int Slack);

private:
    UnkType_109eabd0_Element* unk_00;
    int unk_04;
    int unk_08;
};

// UnkType_109eabd0::Unk_109eabd0
void UnkType_109eabd0::Unk_109eabd0(int Slack)
{
    for ( int i = 0; i < unk_04; i++ )
    {
        unk_00[i].~UnkType_109eabd0_Element();
    }
    unk_08 = Slack;
    unk_04 = 0;
    unk_00 = (UnkType_109eabd0_Element*)GUnk_111c88a0->Realloc(
        unk_00, Slack * sizeof(UnkType_109eabd0_Element), L"FArray");
}

// Method at VA 0x109f2a30 of a dynamic array of 0x30-byte records (data pointer at 0x00, count at
// 0x04) taking one argument it does not read: destroys every record (the dynamic array at 0x18 of
// each: method at VA 0x10907710 with 0, its count and the element size 2, then frees its data),
// zeroes the count and frees the data, all through virtual slot 2 of the allocator global at VA
// 0x111c88a0. guess: an instance of the engine's TArray<T>::Empty. The class, member and method
// names are invented; the offsets and the addresses are the binary's.

class UnkType_109f2a30_Array
{
public:
    ~UnkType_109f2a30_Array()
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

struct UnkType_109f2a30_Record
{
    unsigned char unk_00[0x18];
    UnkType_109f2a30_Array unk_18;
    unsigned char unk_24[0x30 - 0x24];
};

class UnkType_109f2a30
{
public:
    void Unk_109f2a30(int Slack);

private:
    UnkType_109f2a30_Record* unk_00;
    int unk_04;
};

// UnkType_109f2a30::Unk_109f2a30
void UnkType_109f2a30::Unk_109f2a30(int)
{
    for ( int i = 0; i < unk_04; i++ )
    {
        unk_00[i].~UnkType_109f2a30_Record();
    }
    unk_04 = 0;
    if ( unk_00 )
    {
        GUnk_111c88a0->Free(unk_00);
    }
    unk_00 = 0;
}

// Method at VA 0x109f2cc0 of a dynamic array of 12-byte dynamic arrays (data pointer at 0x00, count
// at 0x04, capacity at 0x08) taking a capacity: destroys every element (method at VA 0x109d9760
// with 0, its count and the element size 0x10, then frees its data through virtual slot 2 of the
// allocator global at VA 0x111c88a0), zeroes the count, stores the argument as the capacity and
// reallocates the data through virtual slot 1 of the same object with the tag "FArray". guess: an
// instance of the engine's TArray<T>::Empty. The class, member and method names are invented; the
// offsets and the addresses are the binary's.

class UnkType_109f2cc0_Array
{
public:
    ~UnkType_109f2cc0_Array()
    {
        Unk_109d9760(0, unk_04, 0x10);
        if ( unk_00 )
        {
            GUnk_111c88a0->Free(unk_00);
        }
        unk_00 = 0;
        unk_04 = unk_08 = 0;
    }

    void Unk_109d9760(int Index, int Count, int ElementSize);

private:
    void* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_109f2cc0
{
public:
    void Unk_109f2cc0(int Slack);

private:
    UnkType_109f2cc0_Array* unk_00;
    int unk_04;
    int unk_08;
};

// UnkType_109f2cc0::Unk_109f2cc0
void UnkType_109f2cc0::Unk_109f2cc0(int Slack)
{
    for ( int i = 0; i < unk_04; i++ )
    {
        unk_00[i].~UnkType_109f2cc0_Array();
    }
    unk_04 = 0;
    unk_08 = Slack;
    unk_00 = (UnkType_109f2cc0_Array*)GUnk_111c88a0->Realloc(
        unk_00, Slack * sizeof(UnkType_109f2cc0_Array), L"FArray");
}

// Method at VA 0x109f2d40 of a dynamic array (data pointer at 0x00, count at 0x04, capacity at
// 0x08) of 0x48-byte elements: runs the destructor at VA 0x109e4e20 on every element, stores its
// argument as the capacity, zeroes the count and reallocates the data to the new capacity through
// the allocator global at VA 0x111c88a0 with the tag "FArray". guess: an instance of the engine's
// TArray<T>::Empty. The class, member and method names are invented; the offsets, the sizes and the
// addresses are the binary's.

class UnkType_109f2d40_Element
{
public:
    ~UnkType_109f2d40_Element();

private:
    unsigned char unk_00[0x48];
};

class UnkType_109f2d40
{
public:
    void Unk_109f2d40(int Slack);

private:
    UnkType_109f2d40_Element* unk_00;
    int unk_04;
    int unk_08;
};

// UnkType_109f2d40::Unk_109f2d40
void UnkType_109f2d40::Unk_109f2d40(int Slack)
{
    for ( int i = 0; i < unk_04; i++ )
    {
        unk_00[i].~UnkType_109f2d40_Element();
    }
    unk_08 = Slack;
    unk_04 = 0;
    unk_00 = (UnkType_109f2d40_Element*)GUnk_111c88a0->Realloc(
        unk_00, Slack * sizeof(UnkType_109f2d40_Element), L"FArray");
}

// Destructor at VA 0x109f3370 of a two-member array (data pointer at 0x00, count at 0x04): calls
// the method at VA 0x109eb8a0 with 0 and the count, frees the data (when set) through virtual slot
// 2 of the allocator global at VA 0x111c88a0, then zeroes both members. The class, member and
// method names are invented; the offsets and the addresses are the binary's.

class UnkType_109f3370
{
public:
    ~UnkType_109f3370();
    void Unk_109eb8a0(int Index, int Count);

private:
    void* unk_00;
    int unk_04;
};

// UnkType_109f3370::~UnkType_109f3370
UnkType_109f3370::~UnkType_109f3370()
{
    Unk_109eb8a0(0, unk_04);
    if ( unk_00 )
    {
        GUnk_111c88a0->Free(unk_00);
    }
    unk_00 = 0;
    unk_04 = 0;
}

// Method at VA 0x109fd0b0 of a dynamic array (data pointer at 0x00, count at 0x04, capacity at
// 0x08) of 0x3c-byte elements: runs the destructor at VA 0x109ebb20 on every element, stores its
// argument as the capacity, zeroes the count and reallocates the data to the new capacity through
// the allocator global at VA 0x111c88a0 with the tag "FArray". guess: an instance of the engine's
// TArray<T>::Empty. The class, member and method names are invented; the offsets, the sizes and the
// addresses are the binary's.

class UnkType_109fd0b0_Element
{
public:
    ~UnkType_109fd0b0_Element();

private:
    unsigned char unk_00[0x3c];
};

class UnkType_109fd0b0
{
public:
    void Unk_109fd0b0(int Slack);

private:
    UnkType_109fd0b0_Element* unk_00;
    int unk_04;
    int unk_08;
};

// UnkType_109fd0b0::Unk_109fd0b0
void UnkType_109fd0b0::Unk_109fd0b0(int Slack)
{
    for ( int i = 0; i < unk_04; i++ )
    {
        unk_00[i].~UnkType_109fd0b0_Element();
    }
    unk_08 = Slack;
    unk_04 = 0;
    unk_00 = (UnkType_109fd0b0_Element*)GUnk_111c88a0->Realloc(
        unk_00, Slack * sizeof(UnkType_109fd0b0_Element), L"FArray");
}

// Destructor at VA 0x109fd320 of a two-member array (data pointer at 0x00, count at 0x04): calls
// the method at VA 0x109f33e0 with 0 and the count, frees the data (when set) through virtual slot
// 2 of the allocator global at VA 0x111c88a0, then zeroes both members. The class, member and
// method names are invented; the offsets and the addresses are the binary's.

class UnkType_109fd320
{
public:
    ~UnkType_109fd320();
    void Unk_109f33e0(int Index, int Count);

private:
    void* unk_00;
    int unk_04;
};

// UnkType_109fd320::~UnkType_109fd320
UnkType_109fd320::~UnkType_109fd320()
{
    Unk_109f33e0(0, unk_04);
    if ( unk_00 )
    {
        GUnk_111c88a0->Free(unk_00);
    }
    unk_00 = 0;
    unk_04 = 0;
}

// Destructor at VA 0x109fe620 of a two-member array (data pointer at 0x00, count at 0x04): calls
// the method at VA 0x109fd4a0 with 0 and the count, frees the data (when set) through virtual slot
// 2 of the allocator global at VA 0x111c88a0, then zeroes both members. The class, member and
// method names are invented; the offsets and the addresses are the binary's.

class UnkType_109fe620
{
public:
    ~UnkType_109fe620();
    void Unk_109fd4a0(int Index, int Count);

private:
    void* unk_00;
    int unk_04;
};

// UnkType_109fe620::~UnkType_109fe620
UnkType_109fe620::~UnkType_109fe620()
{
    Unk_109fd4a0(0, unk_04);
    if ( unk_00 )
    {
        GUnk_111c88a0->Free(unk_00);
    }
    unk_00 = 0;
    unk_04 = 0;
}

// Method at VA 0x109fe6e0 of a dynamic array (data pointer at 0x00, count at 0x04, capacity at
// 0x08) of 0x88-byte elements: runs the destructor at VA 0x109f3640 on every element, stores its
// argument as the capacity, zeroes the count and reallocates the data to the new capacity through
// the allocator global at VA 0x111c88a0 with the tag "FArray". guess: an instance of the engine's
// TArray<T>::Empty. The class, member and method names are invented; the offsets, the sizes and the
// addresses are the binary's.

class UnkType_109fe6e0_Element
{
public:
    ~UnkType_109fe6e0_Element();

private:
    unsigned char unk_00[0x88];
};

class UnkType_109fe6e0
{
public:
    void Unk_109fe6e0(int Slack);

private:
    UnkType_109fe6e0_Element* unk_00;
    int unk_04;
    int unk_08;
};

// UnkType_109fe6e0::Unk_109fe6e0
void UnkType_109fe6e0::Unk_109fe6e0(int Slack)
{
    for ( int i = 0; i < unk_04; i++ )
    {
        unk_00[i].~UnkType_109fe6e0_Element();
    }
    unk_08 = Slack;
    unk_04 = 0;
    unk_00 = (UnkType_109fe6e0_Element*)GUnk_111c88a0->Realloc(
        unk_00, Slack * sizeof(UnkType_109fe6e0_Element), L"FArray");
}
