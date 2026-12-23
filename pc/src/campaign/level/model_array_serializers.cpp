// model_array_serializers.cpp -- array or map template instance.

#include "../core/allocator_global.h"

// Free function at VA 0x109811a0: serialises the array of 4-byte elements its second argument
// refers to (data at 0x00, count at 0x04, capacity at 0x08) through the archive its first argument
// refers to: virtual slot 5 (vtable offset 0x14) with the byte sizes of the count and the capacity,
// the count through the free function at VA 0x10cd80b0, a reallocation to the count through virtual
// slot 1 of the allocator the global at VA 0x111c88a0 points to (tagged "FArray::INT") when the
// archive's value at 0x18 is set, and virtual slot 1 (vtable offset 0x04) with the data; returns
// the archive. The class, member and function names are invented; the offsets, the slots, the size,
// the tag and the addresses are the binary's.

class UnkType_109811a0_Archive
{
public:
    virtual void Malloc();
    virtual void Realloc(void* Data, int Size);
    virtual void Free();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5(int Size, int MaxSize);

    unsigned char unk_04[0x14];
    int unk_18;
};

class UnkType_109811a0
{
public:
    int* unk_00;
    int unk_04;
    int unk_08;
};

void Unk_10cd80b0(UnkType_109811a0_Archive& Archive, int& Count);

// Unk_109811a0
UnkType_109811a0_Archive& Unk_109811a0(UnkType_109811a0_Archive& Archive, UnkType_109811a0& Array)
{
    Archive.VirtualSlot5(Array.unk_04 * sizeof(int), Array.unk_08 * sizeof(int));
    Unk_10cd80b0(Archive, Array.unk_04);
    if ( Archive.unk_18 )
    {
        Array.unk_08 = Array.unk_04;
        Array.unk_00 = static_cast<int*>(GUnk_111c88a0->Realloc(
            Array.unk_00, Array.unk_04 * sizeof(int), L"FArray::INT"));
    }
    Archive.Realloc(Array.unk_00, Array.unk_04 * sizeof(int));
    return Archive;
}

// Free function at VA 0x109826d0: serialises the array of 0x1c-byte elements its second argument
// refers to (data at 0x00, count at 0x04, capacity at 0x08) through the archive its first argument
// refers to: virtual slot 5 (vtable offset 0x14) with the byte sizes of the count and the capacity;
// when the archive's value at 0x18 is set, reads a count through the free function at VA
// 0x10cd80b0, empties the array to it with the method at VA 0x10981350 and reads each new element
// (added with the allocation function at VA 0x10980540) through the free function at VA 0x1097ed20;
// otherwise writes the count and each element the same way. Returns the archive. The class, member
// and function names are invented; the offsets, the slot, the size and the addresses are the
// binary's.

class UnkType_109826d0_Item
{
public:
    unsigned char unk_00[0x1c];
};

class UnkType_109826d0_Archive
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5(int Size, int MaxSize);

    unsigned char unk_04[0x14];
    int unk_18;
};

class UnkType_109826d0
{
public:
    void Unk_10981350(int Slack);

    UnkType_109826d0_Item* unk_00;
    int unk_04;
    int unk_08;
};

void* operator new(unsigned int Size, UnkType_109826d0& Array);

void Unk_10cd80b0(UnkType_109826d0_Archive& Archive, int& Count);

UnkType_109826d0_Archive& Unk_1097ed20(UnkType_109826d0_Archive& Archive,
                                       UnkType_109826d0_Item& Value);

// Unk_109826d0
UnkType_109826d0_Archive& Unk_109826d0(UnkType_109826d0_Archive& Archive, UnkType_109826d0& Array)
{
    Archive.VirtualSlot5(Array.unk_04 * sizeof(UnkType_109826d0_Item),
                         Array.unk_08 * sizeof(UnkType_109826d0_Item));
    if ( Archive.unk_18 )
    {
        int Count;
        Unk_10cd80b0(Archive, Count);
        Array.Unk_10981350(Count);
        for ( int i = 0; i < Count; i++ )
        {
            Unk_1097ed20(Archive, *new(Array) UnkType_109826d0_Item);
        }
    }
    else
    {
        Unk_10cd80b0(Archive, Array.unk_04);
        for ( int i = 0; i < Array.unk_04; i++ )
        {
            Unk_1097ed20(Archive, Array.unk_00[i]);
        }
    }
    return Archive;
}

// Free function at VA 0x10983290: serialises the pointer array its second argument refers to (data
// at 0x00, count at 0x04, capacity at 0x08) through the archive its first argument refers to:
// virtual slot 5 (vtable offset 0x14) with the byte sizes of the count and the capacity; when the
// archive's value at 0x18 is set, reads a count through the free function at VA 0x10cd80b0, empties
// the array to it with the method at VA 0x10982030 and reads each new element (added with the
// allocation function at VA 0x109512e0) through virtual slot 6 (vtable offset 0x18); otherwise
// writes the count and each element the same way. Returns the archive. The class, member and
// function names are invented; the offsets, the slots and the addresses are the binary's.

class UnkType_10983290_Object;

class UnkType_10983290_Archive
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5(int Size, int MaxSize);
    virtual UnkType_10983290_Archive& VirtualSlot6(UnkType_10983290_Object*& Value);

    unsigned char unk_04[0x14];
    int unk_18;
};

class UnkType_10983290
{
public:
    void Unk_10982030(int Slack);

    UnkType_10983290_Object** unk_00;
    int unk_04;
    int unk_08;
};

void* operator new(unsigned int Size, UnkType_10983290& Array);

void Unk_10cd80b0(UnkType_10983290_Archive& Archive, int& Count);

// Unk_10983290
UnkType_10983290_Archive& Unk_10983290(UnkType_10983290_Archive& Archive, UnkType_10983290& Array)
{
    Archive.VirtualSlot5(Array.unk_04 * 4, Array.unk_08 * 4);
    if ( Archive.unk_18 )
    {
        int Count;
        Unk_10cd80b0(Archive, Count);
        Array.Unk_10982030(Count);
        for ( int i = 0; i < Count; i++ )
        {
            Archive.VirtualSlot6(*new(Array) UnkType_10983290_Object*);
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

// Free function at VA 0x10983410: serialises the array of 0x18-byte elements its second argument
// refers to (data at 0x00, count at 0x04, capacity at 0x08) through the archive its first argument
// refers to: virtual slot 5 (vtable offset 0x14) with the byte sizes of the count and the capacity;
// when the archive's value at 0x18 is set, reads a count through the free function at VA
// 0x10cd80b0, empties the array to it with the method at VA 0x10982140 and reads each new element
// (added with the allocation function at VA 0x10980f10) through the free function at VA 0x10982590;
// otherwise writes the count and each element the same way. Returns the archive. The class, member
// and function names are invented; the offsets, the slot, the size and the addresses are the
// binary's.

class UnkType_10982590_083410_04
{
public:
    UnkType_10982590_083410_04()
    : unk_00(0)
    , unk_04(0)
    {
    }

private:
    void* unk_00;
    int unk_04;
};

class UnkType_10982590_083410
{
public:
    void* unk_00;
    UnkType_10982590_083410_04 unk_04;
    int unk_0c;
    int unk_10;
    int unk_14;
};

class UnkType_10983410_Archive
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5(int Size, int MaxSize);

    unsigned char unk_04[0x14];
    int unk_18;
};

class UnkType_10983410
{
public:
    void Unk_10982140(int Slack);

    UnkType_10982590_083410* unk_00;
    int unk_04;
    int unk_08;
};

void* operator new(unsigned int Size, UnkType_10983410& Array);

void Unk_10cd80b0(UnkType_10983410_Archive& Archive, int& Count);

UnkType_10983410_Archive& Unk_10982590(UnkType_10983410_Archive& Archive,
                                       UnkType_10982590_083410& Value);

// Unk_10983410
UnkType_10983410_Archive& Unk_10983410(UnkType_10983410_Archive& Archive, UnkType_10983410& Array)
{
    Archive.VirtualSlot5(Array.unk_04 * sizeof(UnkType_10982590_083410),
                         Array.unk_08 * sizeof(UnkType_10982590_083410));
    if ( Archive.unk_18 )
    {
        int Count;
        Unk_10cd80b0(Archive, Count);
        Array.Unk_10982140(Count);
        for ( int i = 0; i < Count; i++ )
        {
            Unk_10982590(Archive, *new(Array) UnkType_10982590_083410);
        }
    }
    else
    {
        Unk_10cd80b0(Archive, Array.unk_04);
        for ( int i = 0; i < Array.unk_04; i++ )
        {
            Unk_10982590(Archive, Array.unk_00[i]);
        }
    }
    return Archive;
}

// Free function at VA 0x109834e0: serialises the array of 0x1c-byte elements its second argument
// refers to (data at 0x00, count at 0x04, capacity at 0x08) through the archive its first argument
// refers to: virtual slot 5 (vtable offset 0x14) with the byte sizes of the count and the capacity;
// when the archive's value at 0x18 is set, reads a count through the free function at VA
// 0x10cd80b0, empties the array to it with the method at VA 0x10982220 and reads each new element
// (added with the allocation function at VA 0x10980f60) through the free function at VA 0x109724f0;
// otherwise writes the count and each element the same way. Returns the archive. The class, member
// and function names are invented; the offsets, the slot, the size and the addresses are the
// binary's.

class UnkType_109834e0_Item
{
public:
    unsigned char unk_00[0x1c];
};

class UnkType_109834e0_Archive
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5(int Size, int MaxSize);

    unsigned char unk_04[0x14];
    int unk_18;
};

class UnkType_109834e0
{
public:
    void Unk_10982220(int Slack);

    UnkType_109834e0_Item* unk_00;
    int unk_04;
    int unk_08;
};

void* operator new(unsigned int Size, UnkType_109834e0& Array);

void Unk_10cd80b0(UnkType_109834e0_Archive& Archive, int& Count);

UnkType_109834e0_Archive& Unk_109724f0(UnkType_109834e0_Archive& Archive,
                                       UnkType_109834e0_Item& Value);

// Unk_109834e0
UnkType_109834e0_Archive& Unk_109834e0(UnkType_109834e0_Archive& Archive, UnkType_109834e0& Array)
{
    Archive.VirtualSlot5(Array.unk_04 * sizeof(UnkType_109834e0_Item),
                         Array.unk_08 * sizeof(UnkType_109834e0_Item));
    if ( Archive.unk_18 )
    {
        int Count;
        Unk_10cd80b0(Archive, Count);
        Array.Unk_10982220(Count);
        for ( int i = 0; i < Count; i++ )
        {
            Unk_109724f0(Archive, *new(Array) UnkType_109834e0_Item);
        }
    }
    else
    {
        Unk_10cd80b0(Archive, Array.unk_04);
        for ( int i = 0; i < Array.unk_04; i++ )
        {
            Unk_109724f0(Archive, Array.unk_00[i]);
        }
    }
    return Archive;
}

// Free function at VA 0x109835a0: serialises the array of 0x14-byte elements its second argument
// refers to (data at 0x00, count at 0x04, capacity at 0x08) through the archive its first argument
// refers to: virtual slot 5 (vtable offset 0x14) with the byte sizes of the count and the capacity;
// when the archive's value at 0x18 is set, reads a count through the free function at VA
// 0x10cd80b0, empties the array to it with the method at VA 0x109822a0 and reads each new element
// (added with the allocation function at VA 0x10980fb0) through the free function at VA 0x1097eb40;
// otherwise writes the count and each element the same way. Returns the archive. The class, member
// and function names are invented; the offsets, the slot, the size and the addresses are the
// binary's.

class UnkType_109835a0_Item
{
public:
    unsigned char unk_00[0x14];
};

class UnkType_109835a0_Archive
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5(int Size, int MaxSize);

    unsigned char unk_04[0x14];
    int unk_18;
};

class UnkType_109835a0
{
public:
    void Unk_109822a0(int Slack);

    UnkType_109835a0_Item* unk_00;
    int unk_04;
    int unk_08;
};

void* operator new(unsigned int Size, UnkType_109835a0& Array);

void Unk_10cd80b0(UnkType_109835a0_Archive& Archive, int& Count);

UnkType_109835a0_Archive& Unk_1097eb40(UnkType_109835a0_Archive& Archive,
                                       UnkType_109835a0_Item& Value);

// Unk_109835a0
UnkType_109835a0_Archive& Unk_109835a0(UnkType_109835a0_Archive& Archive, UnkType_109835a0& Array)
{
    Archive.VirtualSlot5(Array.unk_04 * sizeof(UnkType_109835a0_Item),
                         Array.unk_08 * sizeof(UnkType_109835a0_Item));
    if ( Archive.unk_18 )
    {
        int Count;
        Unk_10cd80b0(Archive, Count);
        Array.Unk_109822a0(Count);
        for ( int i = 0; i < Count; i++ )
        {
            Unk_1097eb40(Archive, *new(Array) UnkType_109835a0_Item);
        }
    }
    else
    {
        Unk_10cd80b0(Archive, Array.unk_04);
        for ( int i = 0; i < Array.unk_04; i++ )
        {
            Unk_1097eb40(Archive, Array.unk_00[i]);
        }
    }
    return Archive;
}

// Free function at VA 0x10984300: serialises the array of 16-byte elements its second argument
// refers to (data at 0x00, count at 0x04, capacity at 0x08) through the archive its first argument
// refers to; each element is a pointer at 0x00, serialised through virtual slot 6 (vtable offset
// 0x18), and an array at 0x04 (cleared by an inline constructor), serialised through the free
// function at VA 0x10969150 on the archive that slot returns. First virtual slot 5 (vtable offset
// 0x14) gets the byte sizes of the count and the capacity; when the archive's value at 0x18 is set,
// a count is read through the free function at VA 0x10cd80b0, the array emptied to it with the
// method at VA 0x10983660 and each new element added with the allocation function at VA 0x10980e60;
// otherwise the count and each element are written the same way. Returns the archive. The class,
// member and function names are invented; the offsets, the slots, the size and the addresses are
// the binary's.

class UnkType_10984300_Object;

class UnkType_10969150_084300
{
public:
    UnkType_10969150_084300()
    : unk_00(0)
    , unk_04(0)
    , unk_08(0)
    {
    }

private:
    void* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_10980e60_084300
{
public:
    UnkType_10984300_Object* unk_00;
    UnkType_10969150_084300 unk_04;
};

class UnkType_10984300_Archive
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5(int Size, int MaxSize);
    virtual UnkType_10984300_Archive& VirtualSlot6(UnkType_10984300_Object*& Value);

    unsigned char unk_04[0x14];
    int unk_18;
};

class UnkType_10984300
{
public:
    void Unk_10983660(int Slack);

    UnkType_10980e60_084300* unk_00;
    int unk_04;
    int unk_08;
};

void* operator new(unsigned int Size, UnkType_10984300& Array);

void Unk_10cd80b0(UnkType_10984300_Archive& Archive, int& Count);

UnkType_10984300_Archive& Unk_10969150(UnkType_10984300_Archive& Archive,
                                       UnkType_10969150_084300& Value);

// Unk_10984300
UnkType_10984300_Archive& Unk_10984300(UnkType_10984300_Archive& Archive, UnkType_10984300& Array)
{
    Archive.VirtualSlot5(Array.unk_04 * sizeof(UnkType_10980e60_084300),
                         Array.unk_08 * sizeof(UnkType_10980e60_084300));
    if ( Archive.unk_18 )
    {
        int Count;
        Unk_10cd80b0(Archive, Count);
        Array.Unk_10983660(Count);
        for ( int i = 0; i < Count; i++ )
        {
            UnkType_10980e60_084300* Item = new(Array) UnkType_10980e60_084300;
            Unk_10969150(Archive.VirtualSlot6(Item->unk_00), Item->unk_04);
        }
    }
    else
    {
        Unk_10cd80b0(Archive, Array.unk_04);
        for ( int i = 0; i < Array.unk_04; i++ )
        {
            UnkType_10980e60_084300& Item = Array.unk_00[i];
            Unk_10969150(Archive.VirtualSlot6(Item.unk_00), Item.unk_04);
        }
    }
    return Archive;
}

// Free function at VA 0x10984430: serialises the array of 0x2c-byte elements its second argument
// refers to (data at 0x00, count at 0x04, capacity at 0x08) through the archive its first argument
// refers to: virtual slot 5 (vtable offset 0x14) with the byte sizes of the count and the capacity;
// when the archive's value at 0x18 is set, reads a count through the free function at VA
// 0x10cd80b0, empties the array to it with the method at VA 0x109837e0 and reads each new element
// (added with the allocation function at VA 0x10981050 and built by the constructor at VA
// 0x10aa6d50) through the free function at VA 0x10aa73c0; otherwise writes the count and each
// element the same way. Returns the archive. The class, member and function names are invented; the
// offsets, the slot, the size and the addresses are the binary's.

class UnkType_10aa6d50
{
public:
    UnkType_10aa6d50();

private:
    unsigned char unk_00[0x2c];
};

class UnkType_10984430_Archive
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5(int Size, int MaxSize);

    unsigned char unk_04[0x14];
    int unk_18;
};

class UnkType_10984430
{
public:
    void Unk_109837e0(int Slack);

    UnkType_10aa6d50* unk_00;
    int unk_04;
    int unk_08;
};

void* operator new(unsigned int Size, UnkType_10984430& Array);

void Unk_10cd80b0(UnkType_10984430_Archive& Archive, int& Count);

UnkType_10984430_Archive& Unk_10aa73c0(UnkType_10984430_Archive& Archive, UnkType_10aa6d50& Value);

// Unk_10984430
UnkType_10984430_Archive& Unk_10984430(UnkType_10984430_Archive& Archive, UnkType_10984430& Array)
{
    Archive.VirtualSlot5(Array.unk_04 * sizeof(UnkType_10aa6d50),
                         Array.unk_08 * sizeof(UnkType_10aa6d50));
    if ( Archive.unk_18 )
    {
        int Count;
        Unk_10cd80b0(Archive, Count);
        Array.Unk_109837e0(Count);
        for ( int i = 0; i < Count; i++ )
        {
            Unk_10aa73c0(Archive, *new(Array) UnkType_10aa6d50);
        }
    }
    else
    {
        Unk_10cd80b0(Archive, Array.unk_04);
        for ( int i = 0; i < Array.unk_04; i++ )
        {
            Unk_10aa73c0(Archive, Array.unk_00[i]);
        }
    }
    return Archive;
}

// Free function at VA 0x109844f0: serialises the array of 0x7c-byte elements its second argument
// refers to (data at 0x00, count at 0x04, capacity at 0x08) through the archive its first argument
// refers to: virtual slot 5 (vtable offset 0x14) with the byte sizes of the count and the capacity;
// when the archive's value at 0x18 is set, reads a count through the free function at VA
// 0x10cd80b0, empties the array to it with the method at VA 0x10983860 and reads each new element
// (added with the allocation function at VA 0x10981140 and built by the constructor at VA
// 0x10982540) through the free function at VA 0x1097f520; otherwise writes the count and each
// element the same way. Returns the archive. The class, member and function names are invented; the
// offsets, the slot, the size and the addresses are the binary's.

class UnkType_10982540
{
public:
    UnkType_10982540();

private:
    unsigned char unk_00[0x7c];
};

class UnkType_109844f0_Archive
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5(int Size, int MaxSize);

    unsigned char unk_04[0x14];
    int unk_18;
};

class UnkType_109844f0
{
public:
    void Unk_10983860(int Slack);

    UnkType_10982540* unk_00;
    int unk_04;
    int unk_08;
};

void* operator new(unsigned int Size, UnkType_109844f0& Array);

void Unk_10cd80b0(UnkType_109844f0_Archive& Archive, int& Count);

UnkType_109844f0_Archive& Unk_1097f520(UnkType_109844f0_Archive& Archive, UnkType_10982540& Value);

// Unk_109844f0
UnkType_109844f0_Archive& Unk_109844f0(UnkType_109844f0_Archive& Archive, UnkType_109844f0& Array)
{
    Archive.VirtualSlot5(Array.unk_04 * sizeof(UnkType_10982540),
                         Array.unk_08 * sizeof(UnkType_10982540));
    if ( Archive.unk_18 )
    {
        int Count;
        Unk_10cd80b0(Archive, Count);
        Array.Unk_10983860(Count);
        for ( int i = 0; i < Count; i++ )
        {
            Unk_1097f520(Archive, *new(Array) UnkType_10982540);
        }
    }
    else
    {
        Unk_10cd80b0(Archive, Array.unk_04);
        for ( int i = 0; i < Array.unk_04; i++ )
        {
            Unk_1097f520(Archive, Array.unk_00[i]);
        }
    }
    return Archive;
}
