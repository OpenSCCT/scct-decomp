// character_manager.cpp -- functions at file offsets 0x1cd490 to 0x1ce020.

#include "../core/allocator_global.h"
#include "mesh_globals.h"

// Clears the eight dwords at offsets 0x00 to 0x1c of this. File offset 0x1cd490, VA 0x10acd490. The
// class and method names are invented; the offsets are the binary's.

class UnkType_10acd490
{
public:
    void ClearUnk00To1C();

private:
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0c;
    int unk_10;
    int unk_14;
    int unk_18;
    int unk_1c;
};

// UnkType_10acd490::ClearUnk00To1C
void UnkType_10acd490::ClearUnk00To1C()
{
    unk_00 = 0;
    unk_04 = 0;
    unk_08 = 0;
    unk_0c = 0;
    unk_10 = 0;
    unk_14 = 0;
    unk_18 = 0;
    unk_1c = 0;
}

// Clears the eight dwords at offsets 0x60 to 0x7c of this and sets the float at offset 0x80 to 1.0.
// File offset 0x1cd4c0, VA 0x10acd4c0. The class and method names are invented; the offsets are the
// binary's. The field types are guesses.

class UnkType_10acd4c0
{
public:
    void UnkMethod_10acd4c0();

private:
    unsigned char unk_00[0x60];     // not read by this function
    int unk_60;
    int unk_64;
    int unk_68;
    int unk_6c;
    int unk_70;
    int unk_74;
    int unk_78;
    int unk_7c;
    float unk_80;
};

// UnkType_10acd4c0::UnkMethod_10acd4c0
void UnkType_10acd4c0::UnkMethod_10acd4c0()
{
    unk_60 = 0;
    unk_64 = 0;
    unk_68 = 0;
    unk_6c = 0;
    unk_70 = 0;
    unk_74 = 0;
    unk_78 = 0;
    unk_7c = 0;
    unk_80 = 1.0f;
}

// Clears the dword at offset 0xa4 of this and returns this. File offset 0x1cddd0, VA 0x10acddd0.
// The class and method names are invented; the offsets are the binary's.

class UnkType_10acddd0
{
public:
    UnkType_10acddd0 *UnkMethod_10acddd0();

private:
    unsigned char unk_00[0xa4];     // not read by this function
    int unk_a4;
};

// UnkType_10acddd0::UnkMethod_10acddd0
UnkType_10acddd0 *UnkType_10acddd0::UnkMethod_10acddd0()
{
    unk_a4 = 0;
    return this;
}

// Returns the byte at offset 0x84 of this. File offset 0x1cde50, VA 0x10acde50. The class and
// method names are invented; the offsets are the binary's.

class UnkType_10acde50
{
public:
    unsigned char UnkMethod_10acde50();

private:
    unsigned char unk_00[0x84];     // not read by this function
    unsigned char unk_84;
};

// UnkType_10acde50::UnkMethod_10acde50
unsigned char UnkType_10acde50::UnkMethod_10acde50()
{
    return unk_84;
}

// Function at VA 0x10acde60 with no this pointer. It returns the object the global at VA 0x1120a9c4
// points to, creating it first if there is none (0x90 bytes from the allocator at VA 0x111c88a0,
// tag "mostCharacterManager"). The function name is invented; the tag is the binary's.

inline void* operator new(unsigned int Size, const unsigned short* Tag)
{
    return GUnk_111c88a0->Malloc(Size, Tag);
}

// Unk_10acde60
UnkType_1120a9c4* Unk_10acde60()
{
    if ( GUnk_1120a9c4 == 0 )
    {
        GUnk_1120a9c4 = new(L"mostCharacterManager") UnkType_1120a9c4;
    }
    return GUnk_1120a9c4;
}

// Thiscall method at VA 0x10ace020. When the byte at 0x84 is set, it decrements the count at 0x8c,
// deletes its argument (destructor at VA 0x10ad1180, memory freed through slot 2 of the allocator
// at VA 0x111c88a0), and when the global word at VA 0x11232828 and the words at 0x8c and 0x88 are
// all zero calls the method at VA 0x10acde30 and the function at VA 0x10acdfa0. The class, function
// and member names are invented.

inline void operator delete(void* Original)
{
    GUnk_111c88a0->Free(Original);
}

class UnkType_10ace020_Item
{
public:
    ~UnkType_10ace020_Item();
};

void Unk_10acdfa0();

class UnkType_10ace020
{
public:
    void Unk_10ace020(UnkType_10ace020_Item* Item);
    void Unk_10acde30();

private:
    char unk_00[0x84];
    bool unk_84;
    int unk_88;
    int unk_8c;
};

// UnkType_10ace020::Unk_10ace020
void UnkType_10ace020::Unk_10ace020(UnkType_10ace020_Item* Item)
{
    if ( unk_84 )
    {
        unk_8c--;
        delete Item;
        if ( GUnk_11232828 == 0 && unk_8c == 0 && unk_88 == 0 )
        {
            Unk_10acde30();
            Unk_10acdfa0();
        }
    }
}
