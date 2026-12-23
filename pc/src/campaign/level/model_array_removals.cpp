// model_array_removals.cpp -- array or map template instance.

#include "../core/allocator_global.h"

// Method at VA 0x10982890: removes the elements in the range its arguments give (first index,
// count) from an array of 0x18-byte elements: destroys the array member at 0x04 of each (removes
// its 1-byte elements with the method at VA 0x10ccb3f0, frees its data through virtual slot 2 of
// the allocator the global at VA 0x111c88a0 points to and clears its data and count), then passes
// the range and the element size to the method at VA 0x109817e0. The class, member and method names
// are invented; the offsets, the sizes and the addresses are the binary's.

class UnkType_10ccb3f0_082890
{
public:
    ~UnkType_10ccb3f0_082890()
    {
        Unk_10ccb3f0(0, unk_04, 1);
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
    int unk_08;
};

class UnkType_10ccb3f0_082890_Item
{
private:
    unsigned char unk_00[0x04];
    UnkType_10ccb3f0_082890 unk_04;
    unsigned char unk_10[0x08];
};

class UnkType_10982890
{
public:
    void Unk_10982890(int Index, int Count);
    void Unk_109817e0(int Index, int Count, int ElementSize);

private:
    UnkType_10ccb3f0_082890_Item* unk_00;
    int unk_04;
    int unk_08;
};

// UnkType_10982890::Unk_10982890
void UnkType_10982890::Unk_10982890(int Index, int Count)
{
    for ( int i = Index; i < Index + Count; i++ )
    {
        unk_00[i].~UnkType_10ccb3f0_082890_Item();
    }
    Unk_109817e0(Index, Count, sizeof(UnkType_10ccb3f0_082890_Item));
}

// Method at VA 0x10983b20: removes the elements in the range its arguments give (first index,
// count) from an array of 0x10-byte elements: destroys the array member at 0x04 of each (removes
// its 12-byte elements with the method at VA 0x10929260, frees its data through virtual slot 2 of
// the allocator the global at VA 0x111c88a0 points to and clears it), then passes the range and the
// element size to the method at VA 0x10981450. The class, member and method names are invented; the
// offsets, the sizes and the addresses are the binary's.

class UnkType_10929260_083b20
{
public:
    ~UnkType_10929260_083b20()
    {
        Unk_10929260(0, unk_04, 12);
        if ( unk_00 )
        {
            GUnk_111c88a0->Free(unk_00);
        }
        unk_00 = 0;
        unk_04 = unk_08 = 0;
    }

    void Unk_10929260(int Index, int Count, int ElementSize);

private:
    void* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_10929260_083b20_Item
{
private:
    unsigned char unk_00[0x04];
    UnkType_10929260_083b20 unk_04;
};

class UnkType_10983b20
{
public:
    void Unk_10983b20(int Index, int Count);
    void Unk_10981450(int Index, int Count, int ElementSize);

private:
    UnkType_10929260_083b20_Item* unk_00;
    int unk_04;
    int unk_08;
};

// UnkType_10983b20::Unk_10983b20
void UnkType_10983b20::Unk_10983b20(int Index, int Count)
{
    for ( int i = Index; i < Index + Count; i++ )
    {
        unk_00[i].~UnkType_10929260_083b20_Item();
    }
    Unk_10981450(Index, Count, sizeof(UnkType_10929260_083b20_Item));
}

// Method at VA 0x10983ba0: removes the elements in the range its arguments give (first index,
// count) from an array of 0x7c-byte elements: destroys the array member at 0x24 of each (removes
// its 4-byte elements with the method at VA 0x10ccb3f0, frees its data through virtual slot 2 of
// the allocator the global at VA 0x111c88a0 points to and clears its data and count), then passes
// the range and the element size to the method at VA 0x10981680. The class, member and method names
// are invented; the offsets, the sizes and the addresses are the binary's.

class UnkType_10ccb3f0_083ba0
{
public:
    ~UnkType_10ccb3f0_083ba0()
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
    int unk_08;
};

class UnkType_10ccb3f0_083ba0_Item
{
private:
    unsigned char unk_00[0x24];
    UnkType_10ccb3f0_083ba0 unk_24;
    unsigned char unk_30[0x4c];
};

class UnkType_10983ba0
{
public:
    void Unk_10983ba0(int Index, int Count);
    void Unk_10981680(int Index, int Count, int ElementSize);

private:
    UnkType_10ccb3f0_083ba0_Item* unk_00;
    int unk_04;
    int unk_08;
};

// UnkType_10983ba0::Unk_10983ba0
void UnkType_10983ba0::Unk_10983ba0(int Index, int Count)
{
    for ( int i = Index; i < Index + Count; i++ )
    {
        unk_00[i].~UnkType_10ccb3f0_083ba0_Item();
    }
    Unk_10981680(Index, Count, sizeof(UnkType_10ccb3f0_083ba0_Item));
}

// Method at VA 0x10983c20: removes the elements in the range its arguments give (first index,
// count) from an array of 0x2c-byte elements: destroys the array member at 0x14 of each (removes
// its 2-byte elements with the method at VA 0x10907710, frees its data through virtual slot 2 of
// the allocator the global at VA 0x111c88a0 points to and clears it), then passes the range and the
// element size to the method at VA 0x10981a20. The class, member and method names are invented; the
// offsets, the sizes and the addresses are the binary's.

class UnkType_10907710_083c20
{
public:
    ~UnkType_10907710_083c20()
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

class UnkType_10907710_083c20_Item
{
private:
    unsigned char unk_00[0x14];
    UnkType_10907710_083c20 unk_14;
    unsigned char unk_20[0x0c];
};

class UnkType_10983c20
{
public:
    void Unk_10983c20(int Index, int Count);
    void Unk_10981a20(int Index, int Count, int ElementSize);

private:
    UnkType_10907710_083c20_Item* unk_00;
    int unk_04;
    int unk_08;
};

// UnkType_10983c20::Unk_10983c20
void UnkType_10983c20::Unk_10983c20(int Index, int Count)
{
    for ( int i = Index; i < Index + Count; i++ )
    {
        unk_00[i].~UnkType_10907710_083c20_Item();
    }
    Unk_10981a20(Index, Count, sizeof(UnkType_10907710_083c20_Item));
}

// Method at VA 0x10984f80: removes the elements in the range its arguments give (first index,
// count) from an array of 0x80-byte elements: destroys the array member at 0x70 of each (removes
// its elements with the method at VA 0x10983b20, frees its data through virtual slot 2 of the
// allocator the global at VA 0x111c88a0 points to and clears it), then passes the range and the
// element size to the method at VA 0x109814e0. The class, member and method names are invented; the
// offsets, the sizes and the addresses are the binary's.

class UnkType_10983b20_084f80
{
public:
    ~UnkType_10983b20_084f80()
    {
        Unk_10983b20(0, unk_04);
        if ( unk_00 )
        {
            GUnk_111c88a0->Free(unk_00);
        }
        unk_00 = 0;
        unk_04 = unk_08 = 0;
    }

    void Unk_10983b20(int Index, int Count);

private:
    void* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_10983b20_084f80_Item
{
private:
    unsigned char unk_00[0x70];
    UnkType_10983b20_084f80 unk_70;
    unsigned char unk_7c[0x04];
};

class UnkType_10984f80
{
public:
    void Unk_10984f80(int Index, int Count);
    void Unk_109814e0(int Index, int Count, int ElementSize);

private:
    UnkType_10983b20_084f80_Item* unk_00;
    int unk_04;
    int unk_08;
};

// UnkType_10984f80::Unk_10984f80
void UnkType_10984f80::Unk_10984f80(int Index, int Count)
{
    for ( int i = Index; i < Index + Count; i++ )
    {
        unk_00[i].~UnkType_10983b20_084f80_Item();
    }
    Unk_109814e0(Index, Count, sizeof(UnkType_10983b20_084f80_Item));
}
