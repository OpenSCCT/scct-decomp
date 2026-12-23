// model_array_shrinks.cpp -- functions at file offsets 0x80600 to 0x81ec0.

#include "../core/allocator_global.h"

// Method at VA 0x10980600: when the capacity at 0x08 of an array of 4-byte elements (data at 0x00,
// count at 0x04) differs from the count, sets it to the count and reallocates the data through
// virtual slot 1 of the allocator the global at VA 0x111c88a0 points to, tagged "FArray::INT". The
// class, member and method names are invented; the offsets, the size, the tag and the address are
// the binary's.

class UnkType_10980600
{
public:
    void Unk_10980600();

private:
    int* unk_00;
    int unk_04;
    int unk_08;
};

// UnkType_10980600::Unk_10980600
void UnkType_10980600::Unk_10980600()
{
    if ( unk_08 != unk_04 )
    {
        unk_08 = unk_04;
        unk_00 = static_cast<int*>(GUnk_111c88a0->Realloc(
            unk_00, unk_04 * sizeof(int), L"FArray::INT"));
    }
}

// Method at VA 0x10980630: when the capacity at 0x08 of an array of 12-byte elements (data at 0x00,
// count at 0x04) differs from the count, sets it to the count and reallocates the data through
// virtual slot 1 of the allocator the global at VA 0x111c88a0 points to, tagged "FArray::FVector".
// The class, member and method names are invented; the offsets, the size, the tag and the address
// are the binary's.

class UnkType_10980630_Vector
{
public:
    float X;
    float Y;
    float Z;
};

class UnkType_10980630
{
public:
    void Unk_10980630();

private:
    UnkType_10980630_Vector* unk_00;
    int unk_04;
    int unk_08;
};

// UnkType_10980630::Unk_10980630
void UnkType_10980630::Unk_10980630()
{
    if ( unk_08 != unk_04 )
    {
        unk_08 = unk_04;
        unk_00 = static_cast<UnkType_10980630_Vector*>(GUnk_111c88a0->Realloc(
            unk_00, unk_04 * sizeof(UnkType_10980630_Vector), L"FArray::FVector"));
    }
}

// Method at VA 0x10981de0: when the capacity at 0x08 of an array of 416-byte elements (data at
// 0x00, count at 0x04) differs from the count, sets it to the count and reallocates the data
// through virtual slot 1 of the allocator the global at VA 0x111c88a0 points to, tagged "FArray".
// The class, member and method names are invented; the offsets, the size, the tag and the address
// are the binary's.

class UnkType_10981de0_Item
{
private:
    unsigned char unk_00[0x1a0];
};

class UnkType_10981de0
{
public:
    void Unk_10981de0();

private:
    UnkType_10981de0_Item* unk_00;
    int unk_04;
    int unk_08;
};

// UnkType_10981de0::Unk_10981de0
void UnkType_10981de0::Unk_10981de0()
{
    if ( unk_08 != unk_04 )
    {
        unk_08 = unk_04;
        unk_00 = static_cast<UnkType_10981de0_Item*>(GUnk_111c88a0->Realloc(
            unk_00, unk_04 * sizeof(UnkType_10981de0_Item), L"FArray"));
    }
}

// Method at VA 0x10981e10: when the capacity at 0x08 of an array of 128-byte elements (data at
// 0x00, count at 0x04) differs from the count, sets it to the count and reallocates the data
// through virtual slot 1 of the allocator the global at VA 0x111c88a0 points to, tagged "FArray".
// The class, member and method names are invented; the offsets, the size, the tag and the address
// are the binary's.

class UnkType_10981e10_Item
{
private:
    unsigned char unk_00[0x80];
};

class UnkType_10981e10
{
public:
    void Unk_10981e10();

private:
    UnkType_10981e10_Item* unk_00;
    int unk_04;
    int unk_08;
};

// UnkType_10981e10::Unk_10981e10
void UnkType_10981e10::Unk_10981e10()
{
    if ( unk_08 != unk_04 )
    {
        unk_08 = unk_04;
        unk_00 = static_cast<UnkType_10981e10_Item*>(GUnk_111c88a0->Realloc(
            unk_00, unk_04 * sizeof(UnkType_10981e10_Item), L"FArray"));
    }
}

// Method at VA 0x10981e40: when the capacity at 0x08 of an array of 8-byte elements (data at 0x00,
// count at 0x04) differs from the count, sets it to the count and reallocates the data through
// virtual slot 1 of the allocator the global at VA 0x111c88a0 points to, tagged "FArray". The
// class, member and method names are invented; the offsets, the size, the tag and the address are
// the binary's.

class UnkType_10981e40_Item
{
private:
    unsigned char unk_00[0x08];
};

class UnkType_10981e40
{
public:
    void Unk_10981e40();

private:
    UnkType_10981e40_Item* unk_00;
    int unk_04;
    int unk_08;
};

// UnkType_10981e40::Unk_10981e40
void UnkType_10981e40::Unk_10981e40()
{
    if ( unk_08 != unk_04 )
    {
        unk_08 = unk_04;
        unk_00 = static_cast<UnkType_10981e40_Item*>(GUnk_111c88a0->Realloc(
            unk_00, unk_04 * sizeof(UnkType_10981e40_Item), L"FArray"));
    }
}

// Method at VA 0x10981e90: when the capacity at 0x08 of an array of 124-byte elements (data at
// 0x00, count at 0x04) differs from the count, sets it to the count and reallocates the data
// through virtual slot 1 of the allocator the global at VA 0x111c88a0 points to, tagged "FArray".
// The class, member and method names are invented; the offsets, the size, the tag and the address
// are the binary's.

class UnkType_10981e90_Item
{
private:
    unsigned char unk_00[0x7c];
};

class UnkType_10981e90
{
public:
    void Unk_10981e90();

private:
    UnkType_10981e90_Item* unk_00;
    int unk_04;
    int unk_08;
};

// UnkType_10981e90::Unk_10981e90
void UnkType_10981e90::Unk_10981e90()
{
    if ( unk_08 != unk_04 )
    {
        unk_08 = unk_04;
        unk_00 = static_cast<UnkType_10981e90_Item*>(GUnk_111c88a0->Realloc(
            unk_00, unk_04 * sizeof(UnkType_10981e90_Item), L"FArray"));
    }
}

// Method at VA 0x10981ec0: when the capacity at 0x08 of an array of 28-byte elements (data at 0x00,
// count at 0x04) differs from the count, sets it to the count and reallocates the data through
// virtual slot 1 of the allocator the global at VA 0x111c88a0 points to, tagged "FArray". The
// class, member and method names are invented; the offsets, the size, the tag and the address are
// the binary's.

class UnkType_10981ec0_Item
{
private:
    unsigned char unk_00[0x1c];
};

class UnkType_10981ec0
{
public:
    void Unk_10981ec0();

private:
    UnkType_10981ec0_Item* unk_00;
    int unk_04;
    int unk_08;
};

// UnkType_10981ec0::Unk_10981ec0
void UnkType_10981ec0::Unk_10981ec0()
{
    if ( unk_08 != unk_04 )
    {
        unk_08 = unk_04;
        unk_00 = static_cast<UnkType_10981ec0_Item*>(GUnk_111c88a0->Realloc(
            unk_00, unk_04 * sizeof(UnkType_10981ec0_Item), L"FArray"));
    }
}
