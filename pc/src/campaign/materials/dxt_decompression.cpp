// dxt_decompression.cpp -- functions at file offsets 0x1aba50 to 0x1abef0.

#include "../core/allocator_global.h"
#include "../core/core_globals.h"

// Destructor at VA 0x10aaba50 of a class whose vtable (VA 0x110d9e18) holds one entry: frees the
// pointer at 0x08 through virtual slot 2 (vtable offset 0x08) of the object the global at VA
// 0x111c88a0 points to. The class, member and global names are invented; the offsets and the
// addresses are the binary's.

class UnkType_10aaba50
{
public:
    virtual ~UnkType_10aaba50();

private:
    int unk_04;
    void* unk_08;
};

// UnkType_10aaba50::~UnkType_10aaba50
UnkType_10aaba50::~UnkType_10aaba50()
{
    GUnk_111c88a0->Free(unk_08);
}

// Thiscall method at VA 0x10aabb00. It frees the buffer at 0x08 through slot 2 of the allocator at
// VA 0x111c88a0 when set, allocates a new one of (0x10 times 0x14) words through slot 0 (tag
// "DXT"), writes "Error allocating decompressed byte storage" through the variadic method at VA
// 0x10cce100 of the object the global at VA 0x11230558 points to when that fails, and fills the
// buffer with zeros through the function at VA 0x10ccad40. The class, method and member names are
// invented; the strings are the binary's.

void Unk_10ccad40(void* Dest, int Value, int Count);

class UnkType_10aabb00
{
public:
    void Unk_10aabb00();

private:
    int unk_00;
    int unk_04;
    void* unk_08;
    int unk_0c;
    int unk_10;
    int unk_14;
};

// UnkType_10aabb00::Unk_10aabb00
void UnkType_10aabb00::Unk_10aabb00()
{
    if ( unk_08 )
    {
        GUnk_111c88a0->Free(unk_08);
        unk_08 = 0;
    }
    unk_08 = GUnk_111c88a0->Malloc(unk_10 * unk_14 * 4, L"DXT");
    if ( !unk_08 )
    {
        GUnk_11230558->Unk_10cce100(L"Error allocating decompressed byte storage\n");
    }
    Unk_10ccad40(unk_08, 0, unk_10 * unk_14 * 4);
}

// Thiscall method at VA 0x10aabef0. By the format word at 0x0c (3, 7 or 8) it writes "Decompressing
// image format: DXT1", "DXT3" or "DXT5" through the variadic method at VA 0x10cce100 of the object
// the global at VA 0x11230558 points to, then calls the matching method at VA 0x10aabb70,
// 0x10aabc50 or 0x10aabd80. The class, method and member names are invented; the strings are the
// binary's.

class UnkType_10aabef0
{
public:
    void Unk_10aabef0();
    void Unk_10aabb70();
    void Unk_10aabc50();
    void Unk_10aabd80();

private:
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0c;
};

// UnkType_10aabef0::Unk_10aabef0
void UnkType_10aabef0::Unk_10aabef0()
{
    switch ( unk_0c )
    {
    case 3:
        GUnk_11230558->Unk_10cce100(L"Decompressing image format:  DXT1\n");
        Unk_10aabb70();
        break;
    case 7:
        GUnk_11230558->Unk_10cce100(L"Decompressing image format:  DXT3\n");
        Unk_10aabc50();
        break;
    case 8:
        GUnk_11230558->Unk_10cce100(L"Decompressing image format:  DXT5\n");
        Unk_10aabd80();
        break;
    }
}
