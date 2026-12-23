// static_mesh_array_serializers.cpp -- array or map template instance.

#include "../core/allocator_global.h"

// Free function at VA 0x109be7e0 taking an archive and a dynamic array of 4-byte elements (data
// pointer at 0x00, count at 0x04): calls virtual slot 5 of the archive with the byte size of the
// count twice; when the word at 0x18 of the archive is set, reads a count through the function at
// VA 0x10cd80b0, passes 0 to the method at VA 0x109b7a30 and appends that many elements, each time
// raising the count and calling the method at VA 0x10ccb3c0 with the element size; otherwise writes
// the count through VA 0x10cd80b0. Every element is passed to virtual slot 6 (vtable offset 0x18)
// of the archive. Returns the archive. guess: an instance of the engine's operator<< for a TArray.
// The class, member and function names are invented; the offsets, the slots and the addresses are
// the binary's.

class UnkType_109be7e0_Object;

class UnkType_109be7e0_Archive
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5(int Count, int Max);
    virtual UnkType_109be7e0_Archive& VirtualSlot6(UnkType_109be7e0_Object*& Object);

    unsigned char unk_04[0x18 - 0x04];
    int unk_18;
};

class UnkType_109be7e0
{
public:
    void Unk_109b7a30(int Slack);
    void Unk_10ccb3c0(int ElementSize);

    int Add()
    {
        int Index = unk_04;
        unk_04++;
        Unk_10ccb3c0(sizeof(UnkType_109be7e0_Object*));
        return Index;
    }

    UnkType_109be7e0_Object** unk_00;
    int unk_04;
};

void Unk_10cd80b0(UnkType_109be7e0_Archive& Archive, int& Value);

// Unk_109be7e0
UnkType_109be7e0_Archive& Unk_109be7e0(UnkType_109be7e0_Archive& Archive, UnkType_109be7e0& Array)
{
    Archive.VirtualSlot5(Array.unk_04 * sizeof(UnkType_109be7e0_Object*),
                         Array.unk_04 * sizeof(UnkType_109be7e0_Object*));
    if ( Archive.unk_18 )
    {
        int Count;
        Unk_10cd80b0(Archive, Count);
        Array.Unk_109b7a30(0);
        for ( int i = 0; i < Count; i++ )
        {
            Archive.VirtualSlot6(Array.unk_00[Array.Add()]);
        }
    }
    else
    {
        Unk_10cd80b0(Archive, Array.unk_04);
        for ( int i = 0; i < Array.unk_04; i++ )
        {
            Archive.VirtualSlot6(Array.unk_00[i]);
        }
    }
    return Archive;
}

// Free function at VA 0x109bfcb0 taking an archive and an object: for the array of 16-bit values at
// 0x00 (count at 0x04) calls virtual slot 5 of the archive with twice the byte size, passes the
// count to the function at VA 0x10cd80b0, reallocates the array through the method at VA 0x10ccb3c0
// when the word at 0x18 of the archive is set and writes or reads the data through virtual slot 1;
// then returns the function at VA 0x109724f0 called with the archive and the member at 0x08. The
// class, member and function names are invented; the offsets, the slots and the addresses are the
// binary's.

class UnkType_109bfcb0_Archive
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

class UnkType_109bfcb0_Array
{
public:
    void Unk_10ccb3c0(int ElementSize);

    unsigned short* unk_00;
    int unk_04;
};

struct UnkType_109bfcb0
{
    UnkType_109bfcb0_Array unk_00;
    int unk_08;
};

UnkType_109bfcb0_Archive& Unk_10cd80b0(UnkType_109bfcb0_Archive& Archive, int& Value);

UnkType_109bfcb0_Archive& Unk_109724f0(UnkType_109bfcb0_Archive& Archive, int& Value);

// Unk_109bfcb0
UnkType_109bfcb0_Archive& Unk_109bfcb0(UnkType_109bfcb0_Archive& Archive, UnkType_109bfcb0& Object)
{
    Archive.VirtualSlot5(Object.unk_00.unk_04 * sizeof(unsigned short),
                         Object.unk_00.unk_04 * sizeof(unsigned short));
    Unk_10cd80b0(Archive, Object.unk_00.unk_04);
    if ( Archive.unk_18 )
    {
        Object.unk_00.Unk_10ccb3c0(sizeof(unsigned short));
    }
    Archive.VirtualSlot1(Object.unk_00.unk_00, Object.unk_00.unk_04 * sizeof(unsigned short));
    return Unk_109724f0(Archive, Object.unk_08);
}

// Free function at VA 0x109c07a0 taking an archive and a dynamic array of 0x1c-byte elements (data
// pointer at 0x00, count at 0x04, capacity at 0x08): calls virtual slot 5 of the archive with the
// byte sizes of the count and the capacity; when the word at 0x18 of the archive is set, reads a
// count through the function at VA 0x10cd80b0, passes it to the method at VA 0x109bfda0, and reads
// that many elements, each placed by the allocation function at VA 0x109bf640 and passed to the
// function at VA 0x109b67f0; otherwise writes the count through VA 0x10cd80b0 and passes every
// element to VA 0x109b67f0. Returns the archive. guess: an instance of the engine's operator<< for
// a TArray. The class, member and function names are invented; the offsets, the slot and the
// addresses are the binary's.

class UnkType_109c07a0_Archive
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5(int Count, int Max);

    unsigned char unk_04[0x18 - 0x04];
    int unk_18;
};

struct UnkType_109c07a0_Element
{
    unsigned char unk_00[0x1c];
};

class UnkType_109c07a0
{
public:
    void Unk_109bfda0(int Slack);

    UnkType_109c07a0_Element* unk_00;
    int unk_04;
    int unk_08;
};

UnkType_109c07a0_Archive& Unk_10cd80b0(UnkType_109c07a0_Archive& Archive, int& Value);

UnkType_109c07a0_Archive& Unk_109b67f0(UnkType_109c07a0_Archive& Archive,
                                       UnkType_109c07a0_Element& Element);

void* operator new(unsigned int Size, UnkType_109c07a0& Array);

// Unk_109c07a0
UnkType_109c07a0_Archive& Unk_109c07a0(UnkType_109c07a0_Archive& Archive, UnkType_109c07a0& Array)
{
    Archive.VirtualSlot5(Array.unk_04 * sizeof(UnkType_109c07a0_Element),
                         Array.unk_08 * sizeof(UnkType_109c07a0_Element));
    if ( Archive.unk_18 )
    {
        int NewNum;
        Unk_10cd80b0(Archive, NewNum);
        Array.Unk_109bfda0(NewNum);
        for ( int i = 0; i < NewNum; i++ )
        {
            Unk_109b67f0(Archive, *new(Array) UnkType_109c07a0_Element);
        }
    }
    else
    {
        Unk_10cd80b0(Archive, Array.unk_04);
        for ( int i = 0; i < Array.unk_04; i++ )
        {
            Unk_109b67f0(Archive, Array.unk_00[i]);
        }
    }
    return Archive;
}

// Free function at VA 0x109c0860 taking an archive and a dynamic array of 0x1c-byte elements (data
// pointer at 0x00, count at 0x04, capacity at 0x08): calls virtual slot 5 of the archive with the
// byte sizes of the count and the capacity; when the word at 0x18 of the archive is set, reads a
// count through the function at VA 0x10cd80b0, passes it to the method at VA 0x109bf7c0, and reads
// that many elements, each placed by the allocation function at VA 0x109beed0 and passed to the
// function at VA 0x109b6b70; otherwise writes the count through VA 0x10cd80b0 and passes every
// element to VA 0x109b6b70. Returns the archive. guess: an instance of the engine's operator<< for
// a TArray. The class, member and function names are invented; the offsets, the slot and the
// addresses are the binary's.

class UnkType_109c0860_Archive
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5(int Count, int Max);

    unsigned char unk_04[0x18 - 0x04];
    int unk_18;
};

class UnkType_109c0860_Element
{
public:
    UnkType_109c0860_Element();

private:
    unsigned char unk_00[0x1c];
};

class UnkType_109c0860
{
public:
    void Unk_109bf7c0(int Slack);

    UnkType_109c0860_Element* unk_00;
    int unk_04;
    int unk_08;
};

UnkType_109c0860_Archive& Unk_10cd80b0(UnkType_109c0860_Archive& Archive, int& Value);

UnkType_109c0860_Archive& Unk_109b6b70(UnkType_109c0860_Archive& Archive,
                                       UnkType_109c0860_Element& Element);

void* operator new(unsigned int Size, UnkType_109c0860& Array);

// Unk_109c0860
UnkType_109c0860_Archive& Unk_109c0860(UnkType_109c0860_Archive& Archive, UnkType_109c0860& Array)
{
    Archive.VirtualSlot5(Array.unk_04 * sizeof(UnkType_109c0860_Element),
                         Array.unk_08 * sizeof(UnkType_109c0860_Element));
    if ( Archive.unk_18 )
    {
        int NewNum;
        Unk_10cd80b0(Archive, NewNum);
        Array.Unk_109bf7c0(NewNum);
        for ( int i = 0; i < NewNum; i++ )
        {
            Unk_109b6b70(Archive, *new(Array) UnkType_109c0860_Element);
        }
    }
    else
    {
        Unk_10cd80b0(Archive, Array.unk_04);
        for ( int i = 0; i < Array.unk_04; i++ )
        {
            Unk_109b6b70(Archive, Array.unk_00[i]);
        }
    }
    return Archive;
}

// Free function at VA 0x109c1060 taking an archive and a dynamic array of 4-byte elements (data
// pointer at 0x00, count at 0x04, capacity at 0x08): calls virtual slot 5 of the archive with the
// byte sizes of the count and the capacity and passes the count to the function at VA 0x10cd80b0;
// when the word at 0x18 of the archive is set, makes the capacity the count and reallocates the
// data through virtual slot 1 of the allocator global at VA 0x111c88a0 with the tag
// "FArray::DWORD"; then writes or reads all the data through virtual slot 1 of the archive and
// returns it. The class, member and function names are invented; the offsets, the slots and the
// addresses are the binary's.

class UnkType_109c1060_Archive
{
public:
    virtual void Malloc();
    virtual void Realloc(void* Data, int Length);
    virtual void Free();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5(int Count, int Max);

    unsigned char unk_04[0x18 - 0x04];
    int unk_18;
};

struct UnkType_109c1060_Element
{
    unsigned char unk_00[0x4];
};

class UnkType_109c1060
{
public:
    UnkType_109c1060_Element* unk_00;
    int unk_04;
    int unk_08;
};

UnkType_109c1060_Archive& Unk_10cd80b0(UnkType_109c1060_Archive& Archive, int& Value);

// Unk_109c1060
UnkType_109c1060_Archive& Unk_109c1060(UnkType_109c1060_Archive& Archive, UnkType_109c1060& Array)
{
    Archive.VirtualSlot5(Array.unk_04 * sizeof(UnkType_109c1060_Element),
                         Array.unk_08 * sizeof(UnkType_109c1060_Element));
    Unk_10cd80b0(Archive, Array.unk_04);
    if ( Archive.unk_18 )
    {
        Array.unk_08 = Array.unk_04;
        Array.unk_00 = (UnkType_109c1060_Element*)GUnk_111c88a0->Realloc(
            Array.unk_00, Array.unk_04 * sizeof(UnkType_109c1060_Element), L"FArray::DWORD");
    }
    Archive.Realloc(Array.unk_00, Array.unk_04 * sizeof(UnkType_109c1060_Element));
    return Archive;
}

// Free function at VA 0x109c10d0 taking an archive and a dynamic array of 0x84-byte elements (data
// pointer at 0x00, count at 0x04, capacity at 0x08): calls virtual slot 5 of the archive with the
// byte sizes of the count and the capacity; when the word at 0x18 of the archive is set, reads a
// count through the function at VA 0x10cd80b0, passes it to the method at VA 0x109c00e0, and reads
// that many elements, each placed by the allocation function at VA 0x109b86d0 and passed to the
// function at VA 0x109b6ab0; otherwise writes the count through VA 0x10cd80b0 and passes every
// element to VA 0x109b6ab0. Returns the archive. guess: an instance of the engine's operator<< for
// a TArray. The class, member and function names are invented; the offsets, the slot and the
// addresses are the binary's.

class UnkType_109c10d0_Archive
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5(int Count, int Max);

    unsigned char unk_04[0x18 - 0x04];
    int unk_18;
};

struct UnkType_109c10d0_Element
{
    unsigned char unk_00[0x84];
};

class UnkType_109c10d0
{
public:
    void Unk_109c00e0(int Slack);

    UnkType_109c10d0_Element* unk_00;
    int unk_04;
    int unk_08;
};

UnkType_109c10d0_Archive& Unk_10cd80b0(UnkType_109c10d0_Archive& Archive, int& Value);

UnkType_109c10d0_Archive& Unk_109b6ab0(UnkType_109c10d0_Archive& Archive,
                                       UnkType_109c10d0_Element& Element);

void* operator new(unsigned int Size, UnkType_109c10d0& Array);

// Unk_109c10d0
UnkType_109c10d0_Archive& Unk_109c10d0(UnkType_109c10d0_Archive& Archive, UnkType_109c10d0& Array)
{
    Archive.VirtualSlot5(Array.unk_04 * sizeof(UnkType_109c10d0_Element),
                         Array.unk_08 * sizeof(UnkType_109c10d0_Element));
    if ( Archive.unk_18 )
    {
        int NewNum;
        Unk_10cd80b0(Archive, NewNum);
        Array.Unk_109c00e0(NewNum);
        for ( int i = 0; i < NewNum; i++ )
        {
            Unk_109b6ab0(Archive, *new(Array) UnkType_109c10d0_Element);
        }
    }
    else
    {
        Unk_10cd80b0(Archive, Array.unk_04);
        for ( int i = 0; i < Array.unk_04; i++ )
        {
            Unk_109b6ab0(Archive, Array.unk_00[i]);
        }
    }
    return Archive;
}
