// model_array_cleanup.cpp -- array or map template instance.

#include "../core/allocator_global.h"

// Method at VA 0x10982140: empties an array of 0x18-byte elements (data at 0x00, count at 0x04,
// capacity at 0x08): destroys the array member at 0x04 of each (removes its 1-byte elements with
// the method at VA 0x10ccb3f0, frees its data through virtual slot 2 of the allocator the global at
// VA 0x111c88a0 points to and clears its data and count), sets the capacity to its argument and the
// count to 0, and reallocates the data through virtual slot 1 of the allocator, tagged "FArray".
// The class, member and method names are invented; the offsets, the sizes, the tag and the
// addresses are the binary's.

class UnkType_10ccb3f0_082140
{
public:
    ~UnkType_10ccb3f0_082140()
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

class UnkType_10ccb3f0_082140_Item
{
private:
    unsigned char unk_00[0x04];
    UnkType_10ccb3f0_082140 unk_04;
    unsigned char unk_10[0x08];
};

class UnkType_10982140
{
public:
    void Unk_10982140(int Slack);

private:
    UnkType_10ccb3f0_082140_Item* unk_00;
    int unk_04;
    int unk_08;
};

// UnkType_10982140::Unk_10982140
void UnkType_10982140::Unk_10982140(int Slack)
{
    for ( int i = 0; i < unk_04; i++ )
    {
        unk_00[i].~UnkType_10ccb3f0_082140_Item();
    }
    unk_08 = Slack;
    unk_04 = 0;
    unk_00 = static_cast<UnkType_10ccb3f0_082140_Item*>(GUnk_111c88a0->Realloc(
        unk_00, Slack * sizeof(UnkType_10ccb3f0_082140_Item), L"FArray"));
}

// Method at VA 0x10983660: empties an array of 0x10-byte elements (data at 0x00, count at 0x04,
// capacity at 0x08): destroys the array member at 0x04 of each (removes its 12-byte elements with
// the method at VA 0x10929260, frees its data through virtual slot 2 of the allocator the global at
// VA 0x111c88a0 points to and clears it), sets the capacity to its argument and the count to 0, and
// reallocates the data through virtual slot 1 of the allocator, tagged "FArray". The class, member
// and method names are invented; the offsets, the sizes, the tag and the addresses are the
// binary's.

class UnkType_10929260_083660
{
public:
    ~UnkType_10929260_083660()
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

class UnkType_10929260_083660_Item
{
private:
    unsigned char unk_00[0x04];
    UnkType_10929260_083660 unk_04;
};

class UnkType_10983660
{
public:
    void Unk_10983660(int Slack);

private:
    UnkType_10929260_083660_Item* unk_00;
    int unk_04;
    int unk_08;
};

// UnkType_10983660::Unk_10983660
void UnkType_10983660::Unk_10983660(int Slack)
{
    for ( int i = 0; i < unk_04; i++ )
    {
        unk_00[i].~UnkType_10929260_083660_Item();
    }
    unk_08 = Slack;
    unk_04 = 0;
    unk_00 = static_cast<UnkType_10929260_083660_Item*>(GUnk_111c88a0->Realloc(
        unk_00, Slack * sizeof(UnkType_10929260_083660_Item), L"FArray"));
}

// Method at VA 0x109837e0: empties an array of 0x2c-byte elements (data at 0x00, count at 0x04,
// capacity at 0x08): destroys the array member at 0x14 of each (removes its 2-byte elements with
// the method at VA 0x10907710, frees its data through virtual slot 2 of the allocator the global at
// VA 0x111c88a0 points to and clears it), sets the capacity to its argument and the count to 0, and
// reallocates the data through virtual slot 1 of the allocator, tagged "FArray". The class, member
// and method names are invented; the offsets, the sizes, the tag and the addresses are the
// binary's.

class UnkType_10907710_0837e0
{
public:
    ~UnkType_10907710_0837e0()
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

class UnkType_10907710_0837e0_Item
{
private:
    unsigned char unk_00[0x14];
    UnkType_10907710_0837e0 unk_14;
    unsigned char unk_20[0x0c];
};

class UnkType_109837e0
{
public:
    void Unk_109837e0(int Slack);

private:
    UnkType_10907710_0837e0_Item* unk_00;
    int unk_04;
    int unk_08;
};

// UnkType_109837e0::Unk_109837e0
void UnkType_109837e0::Unk_109837e0(int Slack)
{
    for ( int i = 0; i < unk_04; i++ )
    {
        unk_00[i].~UnkType_10907710_0837e0_Item();
    }
    unk_08 = Slack;
    unk_04 = 0;
    unk_00 = static_cast<UnkType_10907710_0837e0_Item*>(GUnk_111c88a0->Realloc(
        unk_00, Slack * sizeof(UnkType_10907710_0837e0_Item), L"FArray"));
}

// Method at VA 0x10983860: empties an array of 0x7c-byte elements (data at 0x00, count at 0x04,
// capacity at 0x08): destroys the array member at 0x24 of each (removes its 4-byte elements with
// the method at VA 0x10ccb3f0, frees its data through virtual slot 2 of the allocator the global at
// VA 0x111c88a0 points to and clears its data and count), sets the capacity to its argument and the
// count to 0, and reallocates the data through virtual slot 1 of the allocator, tagged "FArray".
// The class, member and method names are invented; the offsets, the sizes, the tag and the
// addresses are the binary's.

class UnkType_10ccb3f0_083860
{
public:
    ~UnkType_10ccb3f0_083860()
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

class UnkType_10ccb3f0_083860_Item
{
private:
    unsigned char unk_00[0x24];
    UnkType_10ccb3f0_083860 unk_24;
    unsigned char unk_30[0x4c];
};

class UnkType_10983860
{
public:
    void Unk_10983860(int Slack);

private:
    UnkType_10ccb3f0_083860_Item* unk_00;
    int unk_04;
    int unk_08;
};

// UnkType_10983860::Unk_10983860
void UnkType_10983860::Unk_10983860(int Slack)
{
    for ( int i = 0; i < unk_04; i++ )
    {
        unk_00[i].~UnkType_10ccb3f0_083860_Item();
    }
    unk_08 = Slack;
    unk_04 = 0;
    unk_00 = static_cast<UnkType_10ccb3f0_083860_Item*>(GUnk_111c88a0->Realloc(
        unk_00, Slack * sizeof(UnkType_10ccb3f0_083860_Item), L"FArray"));
}

// Method at VA 0x10984f00: empties an array of 0x80-byte elements (data at 0x00, count at 0x04,
// capacity at 0x08): destroys the array member at 0x70 of each (removes its elements with the
// method at VA 0x10983b20, frees its data through virtual slot 2 of the allocator the global at VA
// 0x111c88a0 points to and clears it), sets the capacity to its argument and the count to 0, and
// reallocates the data through virtual slot 1 of the allocator, tagged "FArray". The class, member
// and method names are invented; the offsets, the sizes, the tag and the addresses are the
// binary's.

class UnkType_10983b20_084f00
{
public:
    ~UnkType_10983b20_084f00()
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

class UnkType_10983b20_084f00_Item
{
private:
    unsigned char unk_00[0x70];
    UnkType_10983b20_084f00 unk_70;
    unsigned char unk_7c[0x04];
};

class UnkType_10984f00
{
public:
    void Unk_10984f00(int Slack);

private:
    UnkType_10983b20_084f00_Item* unk_00;
    int unk_04;
    int unk_08;
};

// UnkType_10984f00::Unk_10984f00
void UnkType_10984f00::Unk_10984f00(int Slack)
{
    for ( int i = 0; i < unk_04; i++ )
    {
        unk_00[i].~UnkType_10983b20_084f00_Item();
    }
    unk_08 = Slack;
    unk_04 = 0;
    unk_00 = static_cast<UnkType_10983b20_084f00_Item*>(GUnk_111c88a0->Realloc(
        unk_00, Slack * sizeof(UnkType_10983b20_084f00_Item), L"FArray"));
}
