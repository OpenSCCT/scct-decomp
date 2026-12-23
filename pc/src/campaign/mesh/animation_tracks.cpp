// animation_tracks.cpp -- functions at file offsets 0xce390 to 0xe0e20.

#include "../core/allocator_global.h"

// Free function at VA 0x109ce390 taking an archive and a record: passes the three 16-bit counts at
// 0x00, 0x02 and 0x04 to virtual slot 1 of the archive with the size 2; when the word at 0x18 of
// the archive is set, allocates their sum in bytes for the pointer at 0x08 through virtual slot 0
// of the allocator global at VA 0x111c88a0 with the tag "AnalogTrackSmall"; then passes that block
// and its size to slot 1. Returns the archive. The class, member and function names are invented;
// the offsets, the slots and the address are the binary's.

class UnkType_109ce390_Archive
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1(void* Data, int Length);

    unsigned char unk_04[0x18 - 0x04];
    int unk_18;
};

struct UnkType_109ce390
{
    unsigned short unk_00;
    unsigned short unk_02;
    unsigned short unk_04;
    void* unk_08;
};

// Unk_109ce390
UnkType_109ce390_Archive& Unk_109ce390(UnkType_109ce390_Archive& Archive, UnkType_109ce390& Track)
{
    Archive.VirtualSlot1(&Track.unk_00, sizeof(Track.unk_00));
    Archive.VirtualSlot1(&Track.unk_02, sizeof(Track.unk_02));
    Archive.VirtualSlot1(&Track.unk_04, sizeof(Track.unk_04));
    int Size = Track.unk_04 + Track.unk_02 + Track.unk_00;
    if ( Archive.unk_18 )
    {
        Track.unk_08 = GUnk_111c88a0->Malloc(Size, L"AnalogTrackSmall");
    }
    Archive.VirtualSlot1(Track.unk_08, Size);
    return Archive;
}

// Destructor at VA 0x109da8e0: destroys the two-word dynamic array at 0x10 (method at VA
// 0x10ccb3f0, element size 1), the two-word dynamic array at 0x8 (method at VA 0x10ccb3f0, element
// size 1), the two-word dynamic array at 0x0 (method at VA 0x10ccb3f0, element size 1); each array
// is passed 0 and its count, then its data is freed through virtual slot 2 of the allocator global
// at VA 0x111c88a0. The class, member and method names are invented; the offsets and the addresses
// are the binary's.

class UnkType_109da8e0_Array1
{
public:
    ~UnkType_109da8e0_Array1()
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
};

class UnkType_109da8e0
{
public:
    ~UnkType_109da8e0();

private:
    UnkType_109da8e0_Array1 unk_00;
    UnkType_109da8e0_Array1 unk_08;
    UnkType_109da8e0_Array1 unk_10;
};

// UnkType_109da8e0::~UnkType_109da8e0
UnkType_109da8e0::~UnkType_109da8e0()
{
}

// Free function at VA 0x109e0d90 taking an archive and an object: passes the member at 0x00 to the
// function at VA 0x109dcc00 and the member at 0x08 to the function at VA 0x109dccb0, then for the
// byte array at 0x10 (count at 0x14) calls virtual slot 5 of the archive those return with twice
// the count, passes the count to the function at VA 0x10cd80b0, reallocates the array through the
// method at VA 0x10ccb3c0 when the word at 0x18 of the archive is set, writes or reads the data
// through virtual slot 1 and returns the archive. The class, member and function names are
// invented; the offsets, the slots and the addresses are the binary's.

class UnkType_109e0d90_Archive
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1(void* Data, int Length);
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5(int Count, int Max);

    unsigned char unk_04[0x18 - 0x04];
    int unk_18;
};

struct UnkType_109e0d90_First
{
    int unk_00;
    int unk_04;
};

struct UnkType_109e0d90_Second
{
    void* unk_00;
    int unk_04;
};

class UnkType_109e0d90_Bytes
{
public:
    void Unk_10ccb3c0(int ElementSize);

    unsigned char* unk_00;
    int unk_04;
};

struct UnkType_109e0d90
{
    UnkType_109e0d90_First unk_00;
    UnkType_109e0d90_Second unk_08;
    UnkType_109e0d90_Bytes unk_10;
};

UnkType_109e0d90_Archive& Unk_10cd80b0(UnkType_109e0d90_Archive& Archive, int& Value);

UnkType_109e0d90_Archive& Unk_109dcc00(UnkType_109e0d90_Archive& Archive,
                                       UnkType_109e0d90_First& Value);

UnkType_109e0d90_Archive& Unk_109dccb0(UnkType_109e0d90_Archive& Archive,
                                       UnkType_109e0d90_Second& Value);

// Unk_109e0d90
UnkType_109e0d90_Archive& Unk_109e0d90(UnkType_109e0d90_Archive& Archive, UnkType_109e0d90& Object)
{
    UnkType_109e0d90_Bytes& Bytes = Object.unk_10;
    UnkType_109e0d90_Archive& Result =
        Unk_109dccb0(Unk_109dcc00(Archive, Object.unk_00), Object.unk_08);
    Result.VirtualSlot5(Bytes.unk_04, Bytes.unk_04);
    Unk_10cd80b0(Result, Bytes.unk_04);
    if ( Result.unk_18 )
    {
        Bytes.Unk_10ccb3c0(1);
    }
    Result.VirtualSlot1(Bytes.unk_00, Bytes.unk_04);
    return Result;
}

// Destructor at VA 0x109e0e20: destroys the two-word dynamic array at 0x10 (method at VA
// 0x10ccb3f0, element size 1), the two-word dynamic array at 0x8 (method at VA 0x10ccb3f0, element
// size 6), the two-word dynamic array at 0x0 (method at VA 0x10ccb3f0, element size 8); each array
// is passed 0 and its count, then its data is freed through virtual slot 2 of the allocator global
// at VA 0x111c88a0. The class, member and method names are invented; the offsets and the addresses
// are the binary's.

class UnkType_109e0e20_Array1
{
public:
    ~UnkType_109e0e20_Array1()
    {
        Unk_10ccb3f0(0, unk_04, 8);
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

class UnkType_109e0e20_Array2
{
public:
    ~UnkType_109e0e20_Array2()
    {
        Unk_10ccb3f0(0, unk_04, 6);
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

class UnkType_109e0e20_Array3
{
public:
    ~UnkType_109e0e20_Array3()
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
};

class UnkType_109e0e20
{
public:
    ~UnkType_109e0e20();

private:
    UnkType_109e0e20_Array1 unk_00;
    UnkType_109e0e20_Array2 unk_08;
    UnkType_109e0e20_Array3 unk_10;
};

// UnkType_109e0e20::~UnkType_109e0e20
UnkType_109e0e20::~UnkType_109e0e20()
{
}
