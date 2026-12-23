// skeletal_array_serializers.cpp -- array or map template instance.

#include "../core/allocator_global.h"

// Free function at VA 0x109dc620 taking an archive and a dynamic array of 4-byte elements (data
// pointer at 0x00, count at 0x04): calls virtual slot 5 of the archive with the byte size of the
// count twice; when the word at 0x18 of the archive is set, reads a count through the function at
// VA 0x10cd80b0, passes 0 to the method at VA 0x109d7720 and appends that many elements, each time
// raising the count and calling the method at VA 0x10ccb3c0 with the element size; otherwise writes
// the count through VA 0x10cd80b0. Every element is passed to virtual slot 6 (vtable offset 0x18)
// of the archive. Returns the archive. guess: an instance of the engine's operator<< for a TArray.
// The class, member and function names are invented; the offsets, the slots and the addresses are
// the binary's.

class UnkType_109dc620_Object;

class UnkType_109dc620_Archive
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5(int Count, int Max);
    virtual UnkType_109dc620_Archive& VirtualSlot6(UnkType_109dc620_Object*& Object);

    unsigned char unk_04[0x18 - 0x04];
    int unk_18;
};

class UnkType_109dc620
{
public:
    void Unk_109d7720(int Slack);
    void Unk_10ccb3c0(int ElementSize);

    int Add()
    {
        int Index = unk_04;
        unk_04++;
        Unk_10ccb3c0(sizeof(UnkType_109dc620_Object*));
        return Index;
    }

    UnkType_109dc620_Object** unk_00;
    int unk_04;
};

void Unk_10cd80b0(UnkType_109dc620_Archive& Archive, int& Value);

// Unk_109dc620
UnkType_109dc620_Archive& Unk_109dc620(UnkType_109dc620_Archive& Archive, UnkType_109dc620& Array)
{
    Archive.VirtualSlot5(Array.unk_04 * sizeof(UnkType_109dc620_Object*),
                         Array.unk_04 * sizeof(UnkType_109dc620_Object*));
    if ( Archive.unk_18 )
    {
        int Count;
        Unk_10cd80b0(Archive, Count);
        Array.Unk_109d7720(0);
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

// Free function at VA 0x109dc8e0 taking an archive and a dynamic array of 0x3c-byte elements (data
// pointer at 0x00, count at 0x04): calls virtual slot 5 of the archive with the byte size of the
// count twice; when the word at 0x18 of the archive is set, reads a count through the function at
// VA 0x10cd80b0, passes 0 to the method at VA 0x109d77d0, and that many times appends one element
// (count plus one, then the method at VA 0x10ccb3c0 with the element size) and passes it to the
// function at VA 0x109ce120; otherwise writes the count through VA 0x10cd80b0 and passes every
// element to VA 0x109ce120. Returns the archive. The class, member and function names are invented;
// the offsets, the slot and the addresses are the binary's.

class UnkType_109dc8e0_Archive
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

struct UnkType_109dc8e0_Element
{
    unsigned char unk_00[0x3c];
};

class UnkType_109dc8e0
{
public:
    void Unk_109d77d0(int Slack);
    void Unk_10ccb3c0(int ElementSize);

    int Add()
    {
        int Index = unk_04;
        unk_04 += 1;
        Unk_10ccb3c0(sizeof(UnkType_109dc8e0_Element));
        return Index;
    }

    UnkType_109dc8e0_Element* unk_00;
    int unk_04;
};

UnkType_109dc8e0_Archive& Unk_10cd80b0(UnkType_109dc8e0_Archive& Archive, int& Value);

UnkType_109dc8e0_Archive& Unk_109ce120(UnkType_109dc8e0_Archive& Archive,
                                       UnkType_109dc8e0_Element& Element);

// Unk_109dc8e0
UnkType_109dc8e0_Archive& Unk_109dc8e0(UnkType_109dc8e0_Archive& Archive, UnkType_109dc8e0& Array)
{
    Archive.VirtualSlot5(Array.unk_04 * sizeof(UnkType_109dc8e0_Element),
                         Array.unk_04 * sizeof(UnkType_109dc8e0_Element));
    if ( Archive.unk_18 )
    {
        int NewNum;
        Unk_10cd80b0(Archive, NewNum);
        Array.Unk_109d77d0(0);
        for ( int i = 0; i < NewNum; i++ )
        {
            Unk_109ce120(Archive, Array.unk_00[Array.Add()]);
        }
    }
    else
    {
        Unk_10cd80b0(Archive, Array.unk_04);
        for ( int i = 0; i < Array.unk_04; i++ )
        {
            Unk_109ce120(Archive, Array.unk_00[i]);
        }
    }
    return Archive;
}

// Free function at VA 0x109dca40 taking an archive and a dynamic array of 0x9c-byte elements (data
// pointer at 0x00, count at 0x04): calls virtual slot 5 of the archive with the byte size of the
// count twice; when the word at 0x18 of the archive is set, reads a count through the function at
// VA 0x10cd80b0, passes 0 to the method at VA 0x109d7800, and that many times appends one element
// (count plus one, then the method at VA 0x10ccb3c0 with the element size) and passes it to the
// function at VA 0x109ca160; otherwise writes the count through VA 0x10cd80b0 and passes every
// element to VA 0x109ca160. Returns the archive. The class, member and function names are invented;
// the offsets, the slot and the addresses are the binary's.

class UnkType_109dca40_Archive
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

struct UnkType_109dca40_Element
{
    unsigned char unk_00[0x9c];
};

class UnkType_109dca40
{
public:
    void Unk_109d7800(int Slack);
    void Unk_10ccb3c0(int ElementSize);

    int Add()
    {
        int Index = unk_04;
        unk_04 += 1;
        Unk_10ccb3c0(sizeof(UnkType_109dca40_Element));
        return Index;
    }

    UnkType_109dca40_Element* unk_00;
    int unk_04;
};

UnkType_109dca40_Archive& Unk_10cd80b0(UnkType_109dca40_Archive& Archive, int& Value);

UnkType_109dca40_Archive& Unk_109ca160(UnkType_109dca40_Archive& Archive,
                                       UnkType_109dca40_Element& Element);

// Unk_109dca40
UnkType_109dca40_Archive& Unk_109dca40(UnkType_109dca40_Archive& Archive, UnkType_109dca40& Array)
{
    Archive.VirtualSlot5(Array.unk_04 * sizeof(UnkType_109dca40_Element),
                         Array.unk_04 * sizeof(UnkType_109dca40_Element));
    if ( Archive.unk_18 )
    {
        int NewNum;
        Unk_10cd80b0(Archive, NewNum);
        Array.Unk_109d7800(0);
        for ( int i = 0; i < NewNum; i++ )
        {
            Unk_109ca160(Archive, Array.unk_00[Array.Add()]);
        }
    }
    else
    {
        Unk_10cd80b0(Archive, Array.unk_04);
        for ( int i = 0; i < Array.unk_04; i++ )
        {
            Unk_109ca160(Archive, Array.unk_00[i]);
        }
    }
    return Archive;
}

// Free function at VA 0x109dccb0 taking an archive and an array of 6-byte elements (data pointer at
// 0x00, count at 0x04): calls virtual slot 5 of the archive with twice the byte size, passes the
// count to the function at VA 0x10cd80b0, reallocates the array through the method at VA 0x10ccb3c0
// when the word at 0x18 of the archive is set, writes or reads the data through virtual slot 1 and
// returns the archive. guess: the engine's operator<< for a TArray. The class, member and function
// names are invented; the offsets, the slots and the addresses are the binary's.

class UnkType_109dccb0_Archive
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

struct UnkType_109dccb0_Element
{
    unsigned short unk_00;
    unsigned short unk_02;
    unsigned short unk_04;
};

class UnkType_109dccb0
{
public:
    void Unk_10ccb3c0(int ElementSize);

    UnkType_109dccb0_Element* unk_00;
    int unk_04;
};

UnkType_109dccb0_Archive& Unk_10cd80b0(UnkType_109dccb0_Archive& Archive, int& Value);

// Unk_109dccb0
UnkType_109dccb0_Archive& Unk_109dccb0(UnkType_109dccb0_Archive& Archive, UnkType_109dccb0& Array)
{
    Archive.VirtualSlot5(Array.unk_04 * sizeof(UnkType_109dccb0_Element),
                         Array.unk_04 * sizeof(UnkType_109dccb0_Element));
    Unk_10cd80b0(Archive, Array.unk_04);
    if ( Archive.unk_18 )
    {
        Array.Unk_10ccb3c0(sizeof(UnkType_109dccb0_Element));
    }
    Archive.VirtualSlot1(Array.unk_00, Array.unk_04 * sizeof(UnkType_109dccb0_Element));
    return Archive;
}

// Free function at VA 0x109e1140 taking an archive and an object: for the array of 32-bit values at
// 0x00 (count at 0x04) calls virtual slot 5 of the archive with twice the byte size, passes the
// count to the function at VA 0x10cd80b0, reallocates the array through the method at VA 0x10ccb3c0
// when the word at 0x18 of the archive is set and writes or reads the data through virtual slot 1;
// then passes the members at 0x08 and 0x0c to virtual slot 6 and returns the archive. The class,
// member and function names are invented; the offsets, the slots and the addresses are the
// binary's.

class UnkType_109e1140_Archive
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1(void* Data, int Length);
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5(int Count, int Max);
    virtual void VirtualSlot6(int& Value);

    unsigned char unk_04[0x18 - 0x04];
    int unk_18;
};

class UnkType_109e1140_Array
{
public:
    void Unk_10ccb3c0(int ElementSize);

    int* unk_00;
    int unk_04;
};

struct UnkType_109e1140
{
    UnkType_109e1140_Array unk_00;
    int unk_08;
    int unk_0c;
};

UnkType_109e1140_Archive& Unk_10cd80b0(UnkType_109e1140_Archive& Archive, int& Value);

// Unk_109e1140
UnkType_109e1140_Archive& Unk_109e1140(UnkType_109e1140_Archive& Archive, UnkType_109e1140& Object)
{
    Archive.VirtualSlot5(Object.unk_00.unk_04 * sizeof(int), Object.unk_00.unk_04 * sizeof(int));
    Unk_10cd80b0(Archive, Object.unk_00.unk_04);
    if ( Archive.unk_18 )
    {
        Object.unk_00.Unk_10ccb3c0(sizeof(int));
    }
    Archive.VirtualSlot1(Object.unk_00.unk_00, Object.unk_00.unk_04 * sizeof(int));
    Archive.VirtualSlot6(Object.unk_08);
    Archive.VirtualSlot6(Object.unk_0c);
    return Archive;
}

// Free function at VA 0x109e3030 taking an archive and a dynamic array of 0x30-byte elements (data
// pointer at 0x00, count at 0x04, capacity at 0x08): calls virtual slot 5 of the archive with the
// byte sizes of the count and the capacity; when the word at 0x18 of the archive is set, reads a
// count through the function at VA 0x10cd80b0, passes it to the method at VA 0x109dd690, and reads
// that many elements, each placed by the allocation function at VA 0x109d8850 and passed to the
// function at VA 0x109ce790; otherwise writes the count through VA 0x10cd80b0 and passes every
// element to VA 0x109ce790. Returns the archive. guess: an instance of the engine's operator<< for
// a TArray. The class, member and function names are invented; the offsets, the slot and the
// addresses are the binary's.

class UnkType_109e3030_Archive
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

struct UnkType_109e3030_Element
{
    unsigned char unk_00[0x30];
};

class UnkType_109e3030
{
public:
    void Unk_109dd690(int Slack);

    UnkType_109e3030_Element* unk_00;
    int unk_04;
    int unk_08;
};

UnkType_109e3030_Archive& Unk_10cd80b0(UnkType_109e3030_Archive& Archive, int& Value);

UnkType_109e3030_Archive& Unk_109ce790(UnkType_109e3030_Archive& Archive,
                                       UnkType_109e3030_Element& Element);

void* operator new(unsigned int Size, UnkType_109e3030& Array);

// Unk_109e3030
UnkType_109e3030_Archive& Unk_109e3030(UnkType_109e3030_Archive& Archive, UnkType_109e3030& Array)
{
    Archive.VirtualSlot5(Array.unk_04 * sizeof(UnkType_109e3030_Element),
                         Array.unk_08 * sizeof(UnkType_109e3030_Element));
    if ( Archive.unk_18 )
    {
        int NewNum;
        Unk_10cd80b0(Archive, NewNum);
        Array.Unk_109dd690(NewNum);
        for ( int i = 0; i < NewNum; i++ )
        {
            Unk_109ce790(Archive, *new(Array) UnkType_109e3030_Element);
        }
    }
    else
    {
        Unk_10cd80b0(Archive, Array.unk_04);
        for ( int i = 0; i < Array.unk_04; i++ )
        {
            Unk_109ce790(Archive, Array.unk_00[i]);
        }
    }
    return Archive;
}

// Free function at VA 0x109e44a0 taking an archive and a dynamic array of 0x24-byte elements (data
// pointer at 0x00, count at 0x04, capacity at 0x08): calls virtual slot 5 of the archive with the
// byte sizes of the count and the capacity; when the word at 0x18 of the archive is set, reads a
// count through the function at VA 0x10cd80b0, passes it to the method at VA 0x109df700, and reads
// that many elements, each placed by the allocation function at VA 0x109da450 and passed to the
// function at VA 0x109cd540; otherwise writes the count through VA 0x10cd80b0 and passes every
// element to VA 0x109cd540. Returns the archive. guess: an instance of the engine's operator<< for
// a TArray. The class, member and function names are invented; the offsets, the slot and the
// addresses are the binary's.

class UnkType_109e44a0_Archive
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

struct UnkType_109e44a0_Element
{
    unsigned char unk_00[0x24];
};

class UnkType_109e44a0
{
public:
    void Unk_109df700(int Slack);

    UnkType_109e44a0_Element* unk_00;
    int unk_04;
    int unk_08;
};

UnkType_109e44a0_Archive& Unk_10cd80b0(UnkType_109e44a0_Archive& Archive, int& Value);

UnkType_109e44a0_Archive& Unk_109cd540(UnkType_109e44a0_Archive& Archive,
                                       UnkType_109e44a0_Element& Element);

void* operator new(unsigned int Size, UnkType_109e44a0& Array);

// Unk_109e44a0
UnkType_109e44a0_Archive& Unk_109e44a0(UnkType_109e44a0_Archive& Archive, UnkType_109e44a0& Array)
{
    Archive.VirtualSlot5(Array.unk_04 * sizeof(UnkType_109e44a0_Element),
                         Array.unk_08 * sizeof(UnkType_109e44a0_Element));
    if ( Archive.unk_18 )
    {
        int NewNum;
        Unk_10cd80b0(Archive, NewNum);
        Array.Unk_109df700(NewNum);
        for ( int i = 0; i < NewNum; i++ )
        {
            Unk_109cd540(Archive, *new(Array) UnkType_109e44a0_Element);
        }
    }
    else
    {
        Unk_10cd80b0(Archive, Array.unk_04);
        for ( int i = 0; i < Array.unk_04; i++ )
        {
            Unk_109cd540(Archive, Array.unk_00[i]);
        }
    }
    return Archive;
}

// Free function at VA 0x109e45a0 taking an archive and a dynamic array of 0x10-byte elements (data
// pointer at 0x00, count at 0x04, capacity at 0x08): calls virtual slot 5 of the archive with the
// byte sizes of the count and the capacity; when the word at 0x18 of the archive is set, reads a
// count through the function at VA 0x10cd80b0, passes it to the method at VA 0x109df7b0, and reads
// that many elements, each placed by the allocation function at VA 0x109da4a0 and passed to the
// function at VA 0x109cdda0; otherwise writes the count through VA 0x10cd80b0 and passes every
// element to VA 0x109cdda0. Returns the archive. guess: an instance of the engine's operator<< for
// a TArray. The class, member and function names are invented; the offsets, the slot and the
// addresses are the binary's.

class UnkType_109e45a0_Archive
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

struct UnkType_109e45a0_Element
{
    unsigned char unk_00[0x10];
};

class UnkType_109e45a0
{
public:
    void Unk_109df7b0(int Slack);

    UnkType_109e45a0_Element* unk_00;
    int unk_04;
    int unk_08;
};

UnkType_109e45a0_Archive& Unk_10cd80b0(UnkType_109e45a0_Archive& Archive, int& Value);

UnkType_109e45a0_Archive& Unk_109cdda0(UnkType_109e45a0_Archive& Archive,
                                       UnkType_109e45a0_Element& Element);

void* operator new(unsigned int Size, UnkType_109e45a0& Array);

// Unk_109e45a0
UnkType_109e45a0_Archive& Unk_109e45a0(UnkType_109e45a0_Archive& Archive, UnkType_109e45a0& Array)
{
    Archive.VirtualSlot5(Array.unk_04 * sizeof(UnkType_109e45a0_Element),
                         Array.unk_08 * sizeof(UnkType_109e45a0_Element));
    if ( Archive.unk_18 )
    {
        int NewNum;
        Unk_10cd80b0(Archive, NewNum);
        Array.Unk_109df7b0(NewNum);
        for ( int i = 0; i < NewNum; i++ )
        {
            Unk_109cdda0(Archive, *new(Array) UnkType_109e45a0_Element);
        }
    }
    else
    {
        Unk_10cd80b0(Archive, Array.unk_04);
        for ( int i = 0; i < Array.unk_04; i++ )
        {
            Unk_109cdda0(Archive, Array.unk_00[i]);
        }
    }
    return Archive;
}

// Free function at VA 0x109e46c0 taking an archive and a dynamic array of 8-byte elements (data
// pointer at 0x00, count at 0x04, capacity at 0x08): calls virtual slot 5 of the archive with the
// byte sizes of the count and the capacity; when the word at 0x18 of the archive is set, reads a
// count through the function at VA 0x10cd80b0, passes it to the method at VA 0x109df8c0, and reads
// that many elements, each placed by the allocation function at VA 0x109da550; otherwise writes the
// count and every element. Each element passes the fields at 0x00 and 0x04 to virtual slot 1.
// Returns the archive. guess: an instance of the engine's operator<< for a TArray. The class,
// member and function names are invented; the offsets, the slots and the addresses are the
// binary's.

class UnkType_109e46c0_Archive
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

struct UnkType_109e46c0_Element
{
    int unk_00;
    int unk_04;
};

// operator<<
inline UnkType_109e46c0_Archive& operator<<(UnkType_109e46c0_Archive& Archive,
                                        UnkType_109e46c0_Element& Element)
{
    Archive.VirtualSlot1(&Element.unk_00, sizeof(Element.unk_00));
    Archive.VirtualSlot1(&Element.unk_04, sizeof(Element.unk_04));
    return Archive;
}

class UnkType_109e46c0
{
public:
    void Unk_109df8c0(int Slack);

    UnkType_109e46c0_Element* unk_00;
    int unk_04;
    int unk_08;
};

UnkType_109e46c0_Archive& Unk_10cd80b0(UnkType_109e46c0_Archive& Archive, int& Value);

void* operator new(unsigned int Size, UnkType_109e46c0& Array);

// Unk_109e46c0
UnkType_109e46c0_Archive& Unk_109e46c0(UnkType_109e46c0_Archive& Archive, UnkType_109e46c0& Array)
{
    Archive.VirtualSlot5(Array.unk_04 * sizeof(UnkType_109e46c0_Element),
                         Array.unk_08 * sizeof(UnkType_109e46c0_Element));
    if ( Archive.unk_18 )
    {
        int NewNum;
        Unk_10cd80b0(Archive, NewNum);
        Array.Unk_109df8c0(NewNum);
        for ( int i = 0; i < NewNum; i++ )
        {
            Archive << *new(Array) UnkType_109e46c0_Element;
        }
    }
    else
    {
        Unk_10cd80b0(Archive, Array.unk_04);
        for ( int i = 0; i < Array.unk_04; i++ )
        {
            Archive << Array.unk_00[i];
        }
    }
    return Archive;
}

// Free function at VA 0x109e4790 taking an archive and a dynamic array of 0x10-byte elements (data
// pointer at 0x00, count at 0x04, capacity at 0x08): calls virtual slot 5 of the archive with the
// byte sizes of the count and the capacity; when the word at 0x18 of the archive is set, reads a
// count through the function at VA 0x10cd80b0, passes it to the method at VA 0x109df940, and reads
// that many elements, each placed by the allocation function at VA 0x109da5a0 and passed to the
// function at VA 0x109ce940; otherwise writes the count through VA 0x10cd80b0 and passes every
// element to VA 0x109ce940. Returns the archive. guess: an instance of the engine's operator<< for
// a TArray. The class, member and function names are invented; the offsets, the slot and the
// addresses are the binary's.

class UnkType_109e4790_Archive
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

struct UnkType_109e4790_Element
{
    unsigned char unk_00[0x10];
};

class UnkType_109e4790
{
public:
    void Unk_109df940(int Slack);

    UnkType_109e4790_Element* unk_00;
    int unk_04;
    int unk_08;
};

UnkType_109e4790_Archive& Unk_10cd80b0(UnkType_109e4790_Archive& Archive, int& Value);

UnkType_109e4790_Archive& Unk_109ce940(UnkType_109e4790_Archive& Archive,
                                       UnkType_109e4790_Element& Element);

void* operator new(unsigned int Size, UnkType_109e4790& Array);

// Unk_109e4790
UnkType_109e4790_Archive& Unk_109e4790(UnkType_109e4790_Archive& Archive, UnkType_109e4790& Array)
{
    Archive.VirtualSlot5(Array.unk_04 * sizeof(UnkType_109e4790_Element),
                         Array.unk_08 * sizeof(UnkType_109e4790_Element));
    if ( Archive.unk_18 )
    {
        int NewNum;
        Unk_10cd80b0(Archive, NewNum);
        Array.Unk_109df940(NewNum);
        for ( int i = 0; i < NewNum; i++ )
        {
            Unk_109ce940(Archive, *new(Array) UnkType_109e4790_Element);
        }
    }
    else
    {
        Unk_10cd80b0(Archive, Array.unk_04);
        for ( int i = 0; i < Array.unk_04; i++ )
        {
            Unk_109ce940(Archive, Array.unk_00[i]);
        }
    }
    return Archive;
}

// Free function at VA 0x109e49d0 taking an archive and a dynamic array of 8-byte elements (data
// pointer at 0x00, count at 0x04, capacity at 0x08): calls virtual slot 5 of the archive with the
// byte sizes of the count and the capacity; when the word at 0x18 of the archive is set, reads a
// count through the function at VA 0x10cd80b0, passes it to the method at VA 0x109e0050, and reads
// that many elements, each placed by the allocation function at VA 0x109da640; otherwise writes the
// count and every element. Each element passes the fields at 0x04 and 0x05 to virtual slot 1.
// Returns the archive. guess: an instance of the engine's operator<< for a TArray. The class,
// member and function names are invented; the offsets, the slots and the addresses are the
// binary's.

class UnkType_109e49d0_Archive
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

struct UnkType_109e49d0_Element
{
    unsigned char unk_00[0x04];
    unsigned char unk_04;
    unsigned char unk_05;
    unsigned char unk_06[0x08 - 0x06];
};

// operator<<
inline UnkType_109e49d0_Archive& operator<<(UnkType_109e49d0_Archive& Archive,
                                        UnkType_109e49d0_Element& Element)
{
    Archive.VirtualSlot1(&Element.unk_04, sizeof(Element.unk_04));
    Archive.VirtualSlot1(&Element.unk_05, sizeof(Element.unk_05));
    return Archive;
}

class UnkType_109e49d0
{
public:
    void Unk_109e0050(int Slack);

    UnkType_109e49d0_Element* unk_00;
    int unk_04;
    int unk_08;
};

UnkType_109e49d0_Archive& Unk_10cd80b0(UnkType_109e49d0_Archive& Archive, int& Value);

void* operator new(unsigned int Size, UnkType_109e49d0& Array);

// Unk_109e49d0
UnkType_109e49d0_Archive& Unk_109e49d0(UnkType_109e49d0_Archive& Archive, UnkType_109e49d0& Array)
{
    Archive.VirtualSlot5(Array.unk_04 * sizeof(UnkType_109e49d0_Element),
                         Array.unk_08 * sizeof(UnkType_109e49d0_Element));
    if ( Archive.unk_18 )
    {
        int NewNum;
        Unk_10cd80b0(Archive, NewNum);
        Array.Unk_109e0050(NewNum);
        for ( int i = 0; i < NewNum; i++ )
        {
            Archive << *new(Array) UnkType_109e49d0_Element;
        }
    }
    else
    {
        Unk_10cd80b0(Archive, Array.unk_04);
        for ( int i = 0; i < Array.unk_04; i++ )
        {
            Archive << Array.unk_00[i];
        }
    }
    return Archive;
}

// Free function at VA 0x109e8bb0 taking an archive and a dynamic array of 0x10-byte elements (data
// pointer at 0x00, count at 0x04, capacity at 0x08): calls virtual slot 5 of the archive with the
// byte sizes of the count and the capacity; when the word at 0x18 of the archive is set, reads a
// count through the function at VA 0x10cd80b0, passes it to the method at VA 0x109e2760, and reads
// that many elements, each placed by the allocation function at VA 0x109dead0 and passed to the
// function at VA 0x109cdd10; otherwise writes the count through VA 0x10cd80b0 and passes every
// element to VA 0x109cdd10. Returns the archive. guess: an instance of the engine's operator<< for
// a TArray. The class, member and function names are invented; the offsets, the slot and the
// addresses are the binary's.

class UnkType_109e8bb0_Archive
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

struct UnkType_109e8bb0_Element
{
    unsigned char unk_00[0x10];
};

class UnkType_109e8bb0
{
public:
    void Unk_109e2760(int Slack);

    UnkType_109e8bb0_Element* unk_00;
    int unk_04;
    int unk_08;
};

UnkType_109e8bb0_Archive& Unk_10cd80b0(UnkType_109e8bb0_Archive& Archive, int& Value);

UnkType_109e8bb0_Archive& Unk_109cdd10(UnkType_109e8bb0_Archive& Archive,
                                       UnkType_109e8bb0_Element& Element);

void* operator new(unsigned int Size, UnkType_109e8bb0& Array);

// Unk_109e8bb0
UnkType_109e8bb0_Archive& Unk_109e8bb0(UnkType_109e8bb0_Archive& Archive, UnkType_109e8bb0& Array)
{
    Archive.VirtualSlot5(Array.unk_04 * sizeof(UnkType_109e8bb0_Element),
                         Array.unk_08 * sizeof(UnkType_109e8bb0_Element));
    if ( Archive.unk_18 )
    {
        int NewNum;
        Unk_10cd80b0(Archive, NewNum);
        Array.Unk_109e2760(NewNum);
        for ( int i = 0; i < NewNum; i++ )
        {
            Unk_109cdd10(Archive, *new(Array) UnkType_109e8bb0_Element);
        }
    }
    else
    {
        Unk_10cd80b0(Archive, Array.unk_04);
        for ( int i = 0; i < Array.unk_04; i++ )
        {
            Unk_109cdd10(Archive, Array.unk_00[i]);
        }
    }
    return Archive;
}

// Free function at VA 0x109e8ce0 taking an archive and a dynamic array of 0x14-byte elements (data
// pointer at 0x00, count at 0x04, capacity at 0x08): calls virtual slot 5 of the archive with the
// byte sizes of the count and the capacity; when the word at 0x18 of the archive is set, reads a
// count through the function at VA 0x10cd80b0, passes it to the method at VA 0x109e2790, and reads
// that many elements, each placed by the allocation function at VA 0x109deb20 and passed to the
// function at VA 0x109cdd50; otherwise writes the count through VA 0x10cd80b0 and passes every
// element to VA 0x109cdd50. Returns the archive. guess: an instance of the engine's operator<< for
// a TArray. The class, member and function names are invented; the offsets, the slot and the
// addresses are the binary's.

class UnkType_109e8ce0_Archive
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

struct UnkType_109e8ce0_Element
{
    unsigned char unk_00[0x14];
};

class UnkType_109e8ce0
{
public:
    void Unk_109e2790(int Slack);

    UnkType_109e8ce0_Element* unk_00;
    int unk_04;
    int unk_08;
};

UnkType_109e8ce0_Archive& Unk_10cd80b0(UnkType_109e8ce0_Archive& Archive, int& Value);

UnkType_109e8ce0_Archive& Unk_109cdd50(UnkType_109e8ce0_Archive& Archive,
                                       UnkType_109e8ce0_Element& Element);

void* operator new(unsigned int Size, UnkType_109e8ce0& Array);

// Unk_109e8ce0
UnkType_109e8ce0_Archive& Unk_109e8ce0(UnkType_109e8ce0_Archive& Archive, UnkType_109e8ce0& Array)
{
    Archive.VirtualSlot5(Array.unk_04 * sizeof(UnkType_109e8ce0_Element),
                         Array.unk_08 * sizeof(UnkType_109e8ce0_Element));
    if ( Archive.unk_18 )
    {
        int NewNum;
        Unk_10cd80b0(Archive, NewNum);
        Array.Unk_109e2790(NewNum);
        for ( int i = 0; i < NewNum; i++ )
        {
            Unk_109cdd50(Archive, *new(Array) UnkType_109e8ce0_Element);
        }
    }
    else
    {
        Unk_10cd80b0(Archive, Array.unk_04);
        for ( int i = 0; i < Array.unk_04; i++ )
        {
            Unk_109cdd50(Archive, Array.unk_00[i]);
        }
    }
    return Archive;
}

// Free function at VA 0x109e8e20 taking an archive and a dynamic array of 0x78-byte elements (data
// pointer at 0x00, count at 0x04, capacity at 0x08): calls virtual slot 5 of the archive with the
// byte sizes of the count and the capacity; when the word at 0x18 of the archive is set, reads a
// count through the function at VA 0x10cd80b0, passes it to the method at VA 0x109e27d0, and reads
// that many elements, each placed by the allocation function at VA 0x109deb70 and passed to the
// function at VA 0x109cd890; otherwise writes the count through VA 0x10cd80b0 and passes every
// element to VA 0x109cd890. Returns the archive. guess: an instance of the engine's operator<< for
// a TArray. The class, member and function names are invented; the offsets, the slot and the
// addresses are the binary's.

class UnkType_109e8e20_Archive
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

struct UnkType_109e8e20_Element
{
    unsigned char unk_00[0x78];
};

class UnkType_109e8e20
{
public:
    void Unk_109e27d0(int Slack);

    UnkType_109e8e20_Element* unk_00;
    int unk_04;
    int unk_08;
};

UnkType_109e8e20_Archive& Unk_10cd80b0(UnkType_109e8e20_Archive& Archive, int& Value);

UnkType_109e8e20_Archive& Unk_109cd890(UnkType_109e8e20_Archive& Archive,
                                       UnkType_109e8e20_Element& Element);

void* operator new(unsigned int Size, UnkType_109e8e20& Array);

// Unk_109e8e20
UnkType_109e8e20_Archive& Unk_109e8e20(UnkType_109e8e20_Archive& Archive, UnkType_109e8e20& Array)
{
    Archive.VirtualSlot5(Array.unk_04 * sizeof(UnkType_109e8e20_Element),
                         Array.unk_08 * sizeof(UnkType_109e8e20_Element));
    if ( Archive.unk_18 )
    {
        int NewNum;
        Unk_10cd80b0(Archive, NewNum);
        Array.Unk_109e27d0(NewNum);
        for ( int i = 0; i < NewNum; i++ )
        {
            Unk_109cd890(Archive, *new(Array) UnkType_109e8e20_Element);
        }
    }
    else
    {
        Unk_10cd80b0(Archive, Array.unk_04);
        for ( int i = 0; i < Array.unk_04; i++ )
        {
            Unk_109cd890(Archive, Array.unk_00[i]);
        }
    }
    return Archive;
}

// Free function at VA 0x109e8f40 taking an archive and a dynamic array of 0x88-byte elements (data
// pointer at 0x00, count at 0x04, capacity at 0x08): calls virtual slot 5 of the archive with the
// byte sizes of the count and the capacity; when the word at 0x18 of the archive is set, reads a
// count through the function at VA 0x10cd80b0, passes it to the method at VA 0x109e2800, and reads
// that many elements, each placed by the allocation function at VA 0x109debc0 and passed to the
// function at VA 0x109cda60; otherwise writes the count through VA 0x10cd80b0 and passes every
// element to VA 0x109cda60. Returns the archive. guess: an instance of the engine's operator<< for
// a TArray. The class, member and function names are invented; the offsets, the slot and the
// addresses are the binary's.

class UnkType_109e8f40_Archive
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

struct UnkType_109e8f40_Element
{
    unsigned char unk_00[0x88];
};

class UnkType_109e8f40
{
public:
    void Unk_109e2800(int Slack);

    UnkType_109e8f40_Element* unk_00;
    int unk_04;
    int unk_08;
};

UnkType_109e8f40_Archive& Unk_10cd80b0(UnkType_109e8f40_Archive& Archive, int& Value);

UnkType_109e8f40_Archive& Unk_109cda60(UnkType_109e8f40_Archive& Archive,
                                       UnkType_109e8f40_Element& Element);

void* operator new(unsigned int Size, UnkType_109e8f40& Array);

// Unk_109e8f40
UnkType_109e8f40_Archive& Unk_109e8f40(UnkType_109e8f40_Archive& Archive, UnkType_109e8f40& Array)
{
    Archive.VirtualSlot5(Array.unk_04 * sizeof(UnkType_109e8f40_Element),
                         Array.unk_08 * sizeof(UnkType_109e8f40_Element));
    if ( Archive.unk_18 )
    {
        int NewNum;
        Unk_10cd80b0(Archive, NewNum);
        Array.Unk_109e2800(NewNum);
        for ( int i = 0; i < NewNum; i++ )
        {
            Unk_109cda60(Archive, *new(Array) UnkType_109e8f40_Element);
        }
    }
    else
    {
        Unk_10cd80b0(Archive, Array.unk_04);
        for ( int i = 0; i < Array.unk_04; i++ )
        {
            Unk_109cda60(Archive, Array.unk_00[i]);
        }
    }
    return Archive;
}

// Free function at VA 0x109e9070 taking an archive and a dynamic array of 8-byte elements (data
// pointer at 0x00, count at 0x04, capacity at 0x08): calls virtual slot 5 of the archive with the
// byte sizes of the count and the capacity; when the word at 0x18 of the archive is set, reads a
// count through the function at VA 0x10cd80b0, passes it to the method at VA 0x109e2840, and reads
// that many elements, each placed by the allocation function at VA 0x109dec20; otherwise writes the
// count and every element. Each element passes the fields at 0x00 and 0x04 to virtual slot 1.
// Returns the archive. guess: an instance of the engine's operator<< for a TArray. The class,
// member and function names are invented; the offsets, the slots and the addresses are the
// binary's.

class UnkType_109e9070_Archive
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

struct UnkType_109e9070_Element
{
    int unk_00;
    int unk_04;
};

// operator<<
inline UnkType_109e9070_Archive& operator<<(UnkType_109e9070_Archive& Archive,
                                        UnkType_109e9070_Element& Element)
{
    Archive.VirtualSlot1(&Element.unk_00, sizeof(Element.unk_00));
    Archive.VirtualSlot1(&Element.unk_04, sizeof(Element.unk_04));
    return Archive;
}

class UnkType_109e9070
{
public:
    void Unk_109e2840(int Slack);

    UnkType_109e9070_Element* unk_00;
    int unk_04;
    int unk_08;
};

UnkType_109e9070_Archive& Unk_10cd80b0(UnkType_109e9070_Archive& Archive, int& Value);

void* operator new(unsigned int Size, UnkType_109e9070& Array);

// Unk_109e9070
UnkType_109e9070_Archive& Unk_109e9070(UnkType_109e9070_Archive& Archive, UnkType_109e9070& Array)
{
    Archive.VirtualSlot5(Array.unk_04 * sizeof(UnkType_109e9070_Element),
                         Array.unk_08 * sizeof(UnkType_109e9070_Element));
    if ( Archive.unk_18 )
    {
        int NewNum;
        Unk_10cd80b0(Archive, NewNum);
        Array.Unk_109e2840(NewNum);
        for ( int i = 0; i < NewNum; i++ )
        {
            Archive << *new(Array) UnkType_109e9070_Element;
        }
    }
    else
    {
        Unk_10cd80b0(Archive, Array.unk_04);
        for ( int i = 0; i < Array.unk_04; i++ )
        {
            Archive << Array.unk_00[i];
        }
    }
    return Archive;
}

// Free function at VA 0x109e91a0 taking an archive and a dynamic array of 0xc-byte elements (data
// pointer at 0x00, count at 0x04, capacity at 0x08): calls virtual slot 5 of the archive with the
// byte sizes of the count and the capacity; when the word at 0x18 of the archive is set, reads a
// count through the function at VA 0x10cd80b0, passes it to the method at VA 0x109e4660, and reads
// that many elements, each placed by the allocation function at VA 0x109e0ce0 and passed to the
// function at VA 0x109ce390; otherwise writes the count through VA 0x10cd80b0 and passes every
// element to VA 0x109ce390. Returns the archive. guess: an instance of the engine's operator<< for
// a TArray. The class, member and function names are invented; the offsets, the slot and the
// addresses are the binary's.

class UnkType_109e91a0_Archive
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

struct UnkType_109e91a0_Element
{
    UnkType_109e91a0_Element() : unk_08(0)
    {
    }

    unsigned char unk_00[0x08];
    int unk_08;
};

class UnkType_109e91a0
{
public:
    void Unk_109e4660(int Slack);

    UnkType_109e91a0_Element* unk_00;
    int unk_04;
    int unk_08;
};

UnkType_109e91a0_Archive& Unk_10cd80b0(UnkType_109e91a0_Archive& Archive, int& Value);

UnkType_109e91a0_Archive& Unk_109ce390(UnkType_109e91a0_Archive& Archive,
                                       UnkType_109e91a0_Element& Element);

void* operator new(unsigned int Size, UnkType_109e91a0& Array);

// Unk_109e91a0
UnkType_109e91a0_Archive& Unk_109e91a0(UnkType_109e91a0_Archive& Archive, UnkType_109e91a0& Array)
{
    Archive.VirtualSlot5(Array.unk_04 * sizeof(UnkType_109e91a0_Element),
                         Array.unk_08 * sizeof(UnkType_109e91a0_Element));
    if ( Archive.unk_18 )
    {
        int NewNum;
        Unk_10cd80b0(Archive, NewNum);
        Array.Unk_109e4660(NewNum);
        for ( int i = 0; i < NewNum; i++ )
        {
            Unk_109ce390(Archive, *new(Array) UnkType_109e91a0_Element);
        }
    }
    else
    {
        Unk_10cd80b0(Archive, Array.unk_04);
        for ( int i = 0; i < Array.unk_04; i++ )
        {
            Unk_109ce390(Archive, Array.unk_00[i]);
        }
    }
    return Archive;
}

// Free function at VA 0x109e9440 taking an archive and a dynamic array of 16-byte elements (data
// pointer at 0x00, count at 0x04, capacity at 0x08): calls virtual slot 5 of the archive with the
// byte sizes of the count and the capacity and passes the count to the function at VA 0x10cd80b0;
// when the word at 0x18 of the archive is set, makes the capacity the count and reallocates the
// data through virtual slot 1 of the allocator global at VA 0x111c88a0 with the tag "FArray"; then
// writes or reads all the data through virtual slot 1 of the archive and returns it. The class,
// member and function names are invented; the offsets, the slots and the addresses are the
// binary's.

class UnkType_109e9440_Archive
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

struct UnkType_109e9440_Element
{
    unsigned char unk_00[0x10];
};

class UnkType_109e9440
{
public:
    UnkType_109e9440_Element* unk_00;
    int unk_04;
    int unk_08;
};

UnkType_109e9440_Archive& Unk_10cd80b0(UnkType_109e9440_Archive& Archive, int& Value);

// Unk_109e9440
UnkType_109e9440_Archive& Unk_109e9440(UnkType_109e9440_Archive& Archive, UnkType_109e9440& Array)
{
    Archive.VirtualSlot5(Array.unk_04 * sizeof(UnkType_109e9440_Element),
                         Array.unk_08 * sizeof(UnkType_109e9440_Element));
    Unk_10cd80b0(Archive, Array.unk_04);
    if ( Archive.unk_18 )
    {
        Array.unk_08 = Array.unk_04;
        Array.unk_00 = (UnkType_109e9440_Element*)GUnk_111c88a0->Realloc(
            Array.unk_00, Array.unk_04 * sizeof(UnkType_109e9440_Element), L"FArray");
    }
    Archive.Realloc(Array.unk_00, Array.unk_04 * sizeof(UnkType_109e9440_Element));
    return Archive;
}

// Free function at VA 0x109e94b0 taking an archive and a dynamic array of 48-byte elements (data
// pointer at 0x00, count at 0x04, capacity at 0x08): calls virtual slot 5 of the archive with the
// byte sizes of the count and the capacity and passes the count to the function at VA 0x10cd80b0;
// when the word at 0x18 of the archive is set, makes the capacity the count and reallocates the
// data through virtual slot 1 of the allocator global at VA 0x111c88a0 with the tag "FArray"; then
// writes or reads all the data through virtual slot 1 of the archive and returns it. The class,
// member and function names are invented; the offsets, the slots and the addresses are the
// binary's.

class UnkType_109e94b0_Archive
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

struct UnkType_109e94b0_Element
{
    unsigned char unk_00[0x30];
};

class UnkType_109e94b0
{
public:
    UnkType_109e94b0_Element* unk_00;
    int unk_04;
    int unk_08;
};

UnkType_109e94b0_Archive& Unk_10cd80b0(UnkType_109e94b0_Archive& Archive, int& Value);

// Unk_109e94b0
UnkType_109e94b0_Archive& Unk_109e94b0(UnkType_109e94b0_Archive& Archive, UnkType_109e94b0& Array)
{
    Archive.VirtualSlot5(Array.unk_04 * sizeof(UnkType_109e94b0_Element),
                         Array.unk_08 * sizeof(UnkType_109e94b0_Element));
    Unk_10cd80b0(Archive, Array.unk_04);
    if ( Archive.unk_18 )
    {
        Array.unk_08 = Array.unk_04;
        Array.unk_00 = (UnkType_109e94b0_Element*)GUnk_111c88a0->Realloc(
            Array.unk_00, Array.unk_04 * sizeof(UnkType_109e94b0_Element), L"FArray");
    }
    Archive.Realloc(Array.unk_00, Array.unk_04 * sizeof(UnkType_109e94b0_Element));
    return Archive;
}

// Free function at VA 0x109e9530 taking an archive and a dynamic array of 0x20-byte elements (data
// pointer at 0x00, count at 0x04, capacity at 0x08): calls virtual slot 5 of the archive with the
// byte sizes of the count and the capacity; when the word at 0x18 of the archive is set, reads a
// count through the function at VA 0x10cd80b0, passes it to the method at VA 0x109e3630, and reads
// that many elements, each placed by the allocation function at VA 0x109ded70 and passed to the
// function at VA 0x109ce440; otherwise writes the count through VA 0x10cd80b0 and passes every
// element to VA 0x109ce440. Returns the archive. guess: an instance of the engine's operator<< for
// a TArray. The class, member and function names are invented; the offsets, the slot and the
// addresses are the binary's.

class UnkType_109e9530_Archive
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

struct UnkType_109e9530_Element
{
    unsigned char unk_00[0x20];
};

class UnkType_109e9530
{
public:
    void Unk_109e3630(int Slack);

    UnkType_109e9530_Element* unk_00;
    int unk_04;
    int unk_08;
};

UnkType_109e9530_Archive& Unk_10cd80b0(UnkType_109e9530_Archive& Archive, int& Value);

UnkType_109e9530_Archive& Unk_109ce440(UnkType_109e9530_Archive& Archive,
                                       UnkType_109e9530_Element& Element);

void* operator new(unsigned int Size, UnkType_109e9530& Array);

// Unk_109e9530
UnkType_109e9530_Archive& Unk_109e9530(UnkType_109e9530_Archive& Archive, UnkType_109e9530& Array)
{
    Archive.VirtualSlot5(Array.unk_04 * sizeof(UnkType_109e9530_Element),
                         Array.unk_08 * sizeof(UnkType_109e9530_Element));
    if ( Archive.unk_18 )
    {
        int NewNum;
        Unk_10cd80b0(Archive, NewNum);
        Array.Unk_109e3630(NewNum);
        for ( int i = 0; i < NewNum; i++ )
        {
            Unk_109ce440(Archive, *new(Array) UnkType_109e9530_Element);
        }
    }
    else
    {
        Unk_10cd80b0(Archive, Array.unk_04);
        for ( int i = 0; i < Array.unk_04; i++ )
        {
            Unk_109ce440(Archive, Array.unk_00[i]);
        }
    }
    return Archive;
}

// Free function at VA 0x109e9a90 taking an archive and a dynamic array of 0x10-byte elements (data
// pointer at 0x00, count at 0x04, capacity at 0x08): calls virtual slot 5 of the archive with the
// byte sizes of the count and the capacity; when the word at 0x18 of the archive is set, reads a
// count through the function at VA 0x10cd80b0, passes it to the method at VA 0x109e37b0, and reads
// that many elements, each placed by the allocation function at VA 0x109dee60 and passed to the
// function at VA 0x109ce4c0; otherwise writes the count through VA 0x10cd80b0 and passes every
// element to VA 0x109ce4c0. Returns the archive. guess: an instance of the engine's operator<< for
// a TArray. The class, member and function names are invented; the offsets, the slot and the
// addresses are the binary's.

class UnkType_109e9a90_Archive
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

struct UnkType_109e9a90_Element
{
    unsigned char unk_00[0x10];
};

class UnkType_109e9a90
{
public:
    void Unk_109e37b0(int Slack);

    UnkType_109e9a90_Element* unk_00;
    int unk_04;
    int unk_08;
};

UnkType_109e9a90_Archive& Unk_10cd80b0(UnkType_109e9a90_Archive& Archive, int& Value);

UnkType_109e9a90_Archive& Unk_109ce4c0(UnkType_109e9a90_Archive& Archive,
                                       UnkType_109e9a90_Element& Element);

void* operator new(unsigned int Size, UnkType_109e9a90& Array);

// Unk_109e9a90
UnkType_109e9a90_Archive& Unk_109e9a90(UnkType_109e9a90_Archive& Archive, UnkType_109e9a90& Array)
{
    Archive.VirtualSlot5(Array.unk_04 * sizeof(UnkType_109e9a90_Element),
                         Array.unk_08 * sizeof(UnkType_109e9a90_Element));
    if ( Archive.unk_18 )
    {
        int NewNum;
        Unk_10cd80b0(Archive, NewNum);
        Array.Unk_109e37b0(NewNum);
        for ( int i = 0; i < NewNum; i++ )
        {
            Unk_109ce4c0(Archive, *new(Array) UnkType_109e9a90_Element);
        }
    }
    else
    {
        Unk_10cd80b0(Archive, Array.unk_04);
        for ( int i = 0; i < Array.unk_04; i++ )
        {
            Unk_109ce4c0(Archive, Array.unk_00[i]);
        }
    }
    return Archive;
}

// Free function at VA 0x109e9c90 taking an archive and a dynamic array of 0x10-byte elements (data
// pointer at 0x00, count at 0x04, capacity at 0x08): calls virtual slot 5 of the archive with the
// byte sizes of the count and the capacity; when the word at 0x18 of the archive is set, reads a
// count through the function at VA 0x10cd80b0, passes it to the method at VA 0x109e3830, and reads
// that many elements, each placed by the allocation function at VA 0x109deeb0 and passed to the
// function at VA 0x109ce500; otherwise writes the count through VA 0x10cd80b0 and passes every
// element to VA 0x109ce500. Returns the archive. guess: an instance of the engine's operator<< for
// a TArray. The class, member and function names are invented; the offsets, the slot and the
// addresses are the binary's.

class UnkType_109e9c90_Archive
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

struct UnkType_109e9c90_Element
{
    unsigned char unk_00[0x10];
};

class UnkType_109e9c90
{
public:
    void Unk_109e3830(int Slack);

    UnkType_109e9c90_Element* unk_00;
    int unk_04;
    int unk_08;
};

UnkType_109e9c90_Archive& Unk_10cd80b0(UnkType_109e9c90_Archive& Archive, int& Value);

UnkType_109e9c90_Archive& Unk_109ce500(UnkType_109e9c90_Archive& Archive,
                                       UnkType_109e9c90_Element& Element);

void* operator new(unsigned int Size, UnkType_109e9c90& Array);

// Unk_109e9c90
UnkType_109e9c90_Archive& Unk_109e9c90(UnkType_109e9c90_Archive& Archive, UnkType_109e9c90& Array)
{
    Archive.VirtualSlot5(Array.unk_04 * sizeof(UnkType_109e9c90_Element),
                         Array.unk_08 * sizeof(UnkType_109e9c90_Element));
    if ( Archive.unk_18 )
    {
        int NewNum;
        Unk_10cd80b0(Archive, NewNum);
        Array.Unk_109e3830(NewNum);
        for ( int i = 0; i < NewNum; i++ )
        {
            Unk_109ce500(Archive, *new(Array) UnkType_109e9c90_Element);
        }
    }
    else
    {
        Unk_10cd80b0(Archive, Array.unk_04);
        for ( int i = 0; i < Array.unk_04; i++ )
        {
            Unk_109ce500(Archive, Array.unk_00[i]);
        }
    }
    return Archive;
}

// Free function at VA 0x109e9e90 taking an archive and a dynamic array of 0x48-byte elements (data
// pointer at 0x00, count at 0x04, capacity at 0x08): calls virtual slot 5 of the archive with the
// byte sizes of the count and the capacity; when the word at 0x18 of the archive is set, reads a
// count through the function at VA 0x10cd80b0, passes it to the method at VA 0x10992120, and reads
// that many elements, each placed by the allocation function at VA 0x109def00 and passed to the
// function at VA 0x109ce690; otherwise writes the count through VA 0x10cd80b0 and passes every
// element to VA 0x109ce690. Returns the archive. guess: an instance of the engine's operator<< for
// a TArray. The class, member and function names are invented; the offsets, the slot and the
// addresses are the binary's.

class UnkType_109e9e90_Archive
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

struct UnkType_109e9e90_Element
{
    unsigned char unk_00[0x48];
};

class UnkType_109e9e90
{
public:
    void Unk_10992120(int Slack);

    UnkType_109e9e90_Element* unk_00;
    int unk_04;
    int unk_08;
};

UnkType_109e9e90_Archive& Unk_10cd80b0(UnkType_109e9e90_Archive& Archive, int& Value);

UnkType_109e9e90_Archive& Unk_109ce690(UnkType_109e9e90_Archive& Archive,
                                       UnkType_109e9e90_Element& Element);

void* operator new(unsigned int Size, UnkType_109e9e90& Array);

// Unk_109e9e90
UnkType_109e9e90_Archive& Unk_109e9e90(UnkType_109e9e90_Archive& Archive, UnkType_109e9e90& Array)
{
    Archive.VirtualSlot5(Array.unk_04 * sizeof(UnkType_109e9e90_Element),
                         Array.unk_08 * sizeof(UnkType_109e9e90_Element));
    if ( Archive.unk_18 )
    {
        int NewNum;
        Unk_10cd80b0(Archive, NewNum);
        Array.Unk_10992120(NewNum);
        for ( int i = 0; i < NewNum; i++ )
        {
            Unk_109ce690(Archive, *new(Array) UnkType_109e9e90_Element);
        }
    }
    else
    {
        Unk_10cd80b0(Archive, Array.unk_04);
        for ( int i = 0; i < Array.unk_04; i++ )
        {
            Unk_109ce690(Archive, Array.unk_00[i]);
        }
    }
    return Archive;
}

// Free function at VA 0x109e9f60 taking an archive and a dynamic array of 0x40-byte elements (data
// pointer at 0x00, count at 0x04, capacity at 0x08): calls virtual slot 5 of the archive with the
// byte sizes of the count and the capacity; when the word at 0x18 of the archive is set, reads a
// count through the function at VA 0x10cd80b0, passes it to the method at VA 0x109e3980, and reads
// that many elements, each placed by the allocation function at VA 0x109def50 and passed to the
// function at VA 0x109ce2a0; otherwise writes the count through VA 0x10cd80b0 and passes every
// element to VA 0x109ce2a0. Returns the archive. guess: an instance of the engine's operator<< for
// a TArray. The class, member and function names are invented; the offsets, the slot and the
// addresses are the binary's.

class UnkType_109e9f60_Archive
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

struct UnkType_109e9f60_Element
{
    unsigned char unk_00[0x40];
};

class UnkType_109e9f60
{
public:
    void Unk_109e3980(int Slack);

    UnkType_109e9f60_Element* unk_00;
    int unk_04;
    int unk_08;
};

UnkType_109e9f60_Archive& Unk_10cd80b0(UnkType_109e9f60_Archive& Archive, int& Value);

UnkType_109e9f60_Archive& Unk_109ce2a0(UnkType_109e9f60_Archive& Archive,
                                       UnkType_109e9f60_Element& Element);

void* operator new(unsigned int Size, UnkType_109e9f60& Array);

// Unk_109e9f60
UnkType_109e9f60_Archive& Unk_109e9f60(UnkType_109e9f60_Archive& Archive, UnkType_109e9f60& Array)
{
    Archive.VirtualSlot5(Array.unk_04 * sizeof(UnkType_109e9f60_Element),
                         Array.unk_08 * sizeof(UnkType_109e9f60_Element));
    if ( Archive.unk_18 )
    {
        int NewNum;
        Unk_10cd80b0(Archive, NewNum);
        Array.Unk_109e3980(NewNum);
        for ( int i = 0; i < NewNum; i++ )
        {
            Unk_109ce2a0(Archive, *new(Array) UnkType_109e9f60_Element);
        }
    }
    else
    {
        Unk_10cd80b0(Archive, Array.unk_04);
        for ( int i = 0; i < Array.unk_04; i++ )
        {
            Unk_109ce2a0(Archive, Array.unk_00[i]);
        }
    }
    return Archive;
}

// Free function at VA 0x109ea020 taking an archive and a dynamic array of 4-byte elements (data
// pointer at 0x00, count at 0x04, capacity at 0x08): calls virtual slot 5 of the archive with the
// byte sizes of the count and the capacity; when the word at 0x18 of the archive is set, reads a
// count through the function at VA 0x10cd80b0, passes it to the method at VA 0x109e3a50, and reads
// that many elements, each placed by the allocation function at VA 0x109deff0; otherwise writes the
// count and every element. Each element passes the fields at 0x00 and 0x02 to virtual slot 1.
// Returns the archive. guess: an instance of the engine's operator<< for a TArray. The class,
// member and function names are invented; the offsets, the slots and the addresses are the
// binary's.

class UnkType_109ea020_Archive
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

struct UnkType_109ea020_Element
{
    unsigned short unk_00;
    unsigned short unk_02;
};

// operator<<
inline UnkType_109ea020_Archive& operator<<(UnkType_109ea020_Archive& Archive,
                                        UnkType_109ea020_Element& Element)
{
    Archive.VirtualSlot1(&Element.unk_00, sizeof(Element.unk_00));
    Archive.VirtualSlot1(&Element.unk_02, sizeof(Element.unk_02));
    return Archive;
}

class UnkType_109ea020
{
public:
    void Unk_109e3a50(int Slack);

    UnkType_109ea020_Element* unk_00;
    int unk_04;
    int unk_08;
};

UnkType_109ea020_Archive& Unk_10cd80b0(UnkType_109ea020_Archive& Archive, int& Value);

void* operator new(unsigned int Size, UnkType_109ea020& Array);

// Unk_109ea020
UnkType_109ea020_Archive& Unk_109ea020(UnkType_109ea020_Archive& Archive, UnkType_109ea020& Array)
{
    Archive.VirtualSlot5(Array.unk_04 * sizeof(UnkType_109ea020_Element),
                         Array.unk_08 * sizeof(UnkType_109ea020_Element));
    if ( Archive.unk_18 )
    {
        int NewNum;
        Unk_10cd80b0(Archive, NewNum);
        Array.Unk_109e3a50(NewNum);
        for ( int i = 0; i < NewNum; i++ )
        {
            Archive << *new(Array) UnkType_109ea020_Element;
        }
    }
    else
    {
        Unk_10cd80b0(Archive, Array.unk_04);
        for ( int i = 0; i < Array.unk_04; i++ )
        {
            Archive << Array.unk_00[i];
        }
    }
    return Archive;
}

// Free function at VA 0x109ea100 taking an archive and a dynamic array of 0x10-byte elements (data
// pointer at 0x00, count at 0x04, capacity at 0x08): calls virtual slot 5 of the archive with the
// byte sizes of the count and the capacity; when the word at 0x18 of the archive is set, reads a
// count through the function at VA 0x10cd80b0, passes it to the method at VA 0x109e2ee0, and reads
// that many elements, each placed by the allocation function at VA 0x109df040 and passed to the
// function at VA 0x109cdcd0; otherwise writes the count through VA 0x10cd80b0 and passes every
// element to VA 0x109cdcd0. Returns the archive. guess: an instance of the engine's operator<< for
// a TArray. The class, member and function names are invented; the offsets, the slot and the
// addresses are the binary's.

class UnkType_109ea100_Archive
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

struct UnkType_109ea100_Element
{
    unsigned char unk_00[0x10];
};

class UnkType_109ea100
{
public:
    void Unk_109e2ee0(int Slack);

    UnkType_109ea100_Element* unk_00;
    int unk_04;
    int unk_08;
};

UnkType_109ea100_Archive& Unk_10cd80b0(UnkType_109ea100_Archive& Archive, int& Value);

UnkType_109ea100_Archive& Unk_109cdcd0(UnkType_109ea100_Archive& Archive,
                                       UnkType_109ea100_Element& Element);

void* operator new(unsigned int Size, UnkType_109ea100& Array);

// Unk_109ea100
UnkType_109ea100_Archive& Unk_109ea100(UnkType_109ea100_Archive& Archive, UnkType_109ea100& Array)
{
    Archive.VirtualSlot5(Array.unk_04 * sizeof(UnkType_109ea100_Element),
                         Array.unk_08 * sizeof(UnkType_109ea100_Element));
    if ( Archive.unk_18 )
    {
        int NewNum;
        Unk_10cd80b0(Archive, NewNum);
        Array.Unk_109e2ee0(NewNum);
        for ( int i = 0; i < NewNum; i++ )
        {
            Unk_109cdcd0(Archive, *new(Array) UnkType_109ea100_Element);
        }
    }
    else
    {
        Unk_10cd80b0(Archive, Array.unk_04);
        for ( int i = 0; i < Array.unk_04; i++ )
        {
            Unk_109cdcd0(Archive, Array.unk_00[i]);
        }
    }
    return Archive;
}

// Free function at VA 0x109ea230 taking an archive and a dynamic array of 0x1c-byte elements (data
// pointer at 0x00, count at 0x04, capacity at 0x08): calls virtual slot 5 of the archive with the
// byte sizes of the count and the capacity; when the word at 0x18 of the archive is set, reads a
// count through the function at VA 0x10cd80b0, passes it to the method at VA 0x109e2f10, and reads
// that many elements, each placed by the allocation function at VA 0x109df090 and passed to the
// function at VA 0x109cd820; otherwise writes the count through VA 0x10cd80b0 and passes every
// element to VA 0x109cd820. Returns the archive. guess: an instance of the engine's operator<< for
// a TArray. The class, member and function names are invented; the offsets, the slot and the
// addresses are the binary's.

class UnkType_109ea230_Archive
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

struct UnkType_109ea230_Element
{
    unsigned char unk_00[0x1c];
};

class UnkType_109ea230
{
public:
    void Unk_109e2f10(int Slack);

    UnkType_109ea230_Element* unk_00;
    int unk_04;
    int unk_08;
};

UnkType_109ea230_Archive& Unk_10cd80b0(UnkType_109ea230_Archive& Archive, int& Value);

UnkType_109ea230_Archive& Unk_109cd820(UnkType_109ea230_Archive& Archive,
                                       UnkType_109ea230_Element& Element);

void* operator new(unsigned int Size, UnkType_109ea230& Array);

// Unk_109ea230
UnkType_109ea230_Archive& Unk_109ea230(UnkType_109ea230_Archive& Archive, UnkType_109ea230& Array)
{
    Archive.VirtualSlot5(Array.unk_04 * sizeof(UnkType_109ea230_Element),
                         Array.unk_08 * sizeof(UnkType_109ea230_Element));
    if ( Archive.unk_18 )
    {
        int NewNum;
        Unk_10cd80b0(Archive, NewNum);
        Array.Unk_109e2f10(NewNum);
        for ( int i = 0; i < NewNum; i++ )
        {
            Unk_109cd820(Archive, *new(Array) UnkType_109ea230_Element);
        }
    }
    else
    {
        Unk_10cd80b0(Archive, Array.unk_04);
        for ( int i = 0; i < Array.unk_04; i++ )
        {
            Unk_109cd820(Archive, Array.unk_00[i]);
        }
    }
    return Archive;
}

// Free function at VA 0x109ea350 taking an archive and a dynamic array of 8-byte elements (data
// pointer at 0x00, count at 0x04, capacity at 0x08): calls virtual slot 5 of the archive with the
// byte sizes of the count and the capacity; when the word at 0x18 of the archive is set, reads a
// count through the function at VA 0x10cd80b0, passes it to the method at VA 0x109e2f40, and reads
// that many elements, each placed by the allocation function at VA 0x109df0e0; otherwise writes the
// count and every element. Each element passes the fields at 0x00 and 0x04 to virtual slot 1.
// Returns the archive. guess: an instance of the engine's operator<< for a TArray. The class,
// member and function names are invented; the offsets, the slots and the addresses are the
// binary's.

class UnkType_109ea350_Archive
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

struct UnkType_109ea350_Element
{
    int unk_00;
    int unk_04;
};

// operator<<
inline UnkType_109ea350_Archive& operator<<(UnkType_109ea350_Archive& Archive,
                                        UnkType_109ea350_Element& Element)
{
    Archive.VirtualSlot1(&Element.unk_00, sizeof(Element.unk_00));
    Archive.VirtualSlot1(&Element.unk_04, sizeof(Element.unk_04));
    return Archive;
}

class UnkType_109ea350
{
public:
    void Unk_109e2f40(int Slack);

    UnkType_109ea350_Element* unk_00;
    int unk_04;
    int unk_08;
};

UnkType_109ea350_Archive& Unk_10cd80b0(UnkType_109ea350_Archive& Archive, int& Value);

void* operator new(unsigned int Size, UnkType_109ea350& Array);

// Unk_109ea350
UnkType_109ea350_Archive& Unk_109ea350(UnkType_109ea350_Archive& Archive, UnkType_109ea350& Array)
{
    Archive.VirtualSlot5(Array.unk_04 * sizeof(UnkType_109ea350_Element),
                         Array.unk_08 * sizeof(UnkType_109ea350_Element));
    if ( Archive.unk_18 )
    {
        int NewNum;
        Unk_10cd80b0(Archive, NewNum);
        Array.Unk_109e2f40(NewNum);
        for ( int i = 0; i < NewNum; i++ )
        {
            Archive << *new(Array) UnkType_109ea350_Element;
        }
    }
    else
    {
        Unk_10cd80b0(Archive, Array.unk_04);
        for ( int i = 0; i < Array.unk_04; i++ )
        {
            Archive << Array.unk_00[i];
        }
    }
    return Archive;
}

// Free function at VA 0x109ea480 taking an archive and a dynamic array of 0x4c-byte elements (data
// pointer at 0x00, count at 0x04, capacity at 0x08): calls virtual slot 5 of the archive with the
// byte sizes of the count and the capacity; when the word at 0x18 of the archive is set, reads a
// count through the function at VA 0x10cd80b0, passes it to the method at VA 0x109e3c40, and reads
// that many elements, each placed by the allocation function at VA 0x109df130 and passed to the
// function at VA 0x109ce540; otherwise writes the count through VA 0x10cd80b0 and passes every
// element to VA 0x109ce540. Returns the archive. guess: an instance of the engine's operator<< for
// a TArray. The class, member and function names are invented; the offsets, the slot and the
// addresses are the binary's.

class UnkType_109ea480_Archive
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

struct UnkType_109ea480_Element
{
    unsigned char unk_00[0x4c];
};

class UnkType_109ea480
{
public:
    void Unk_109e3c40(int Slack);

    UnkType_109ea480_Element* unk_00;
    int unk_04;
    int unk_08;
};

UnkType_109ea480_Archive& Unk_10cd80b0(UnkType_109ea480_Archive& Archive, int& Value);

UnkType_109ea480_Archive& Unk_109ce540(UnkType_109ea480_Archive& Archive,
                                       UnkType_109ea480_Element& Element);

void* operator new(unsigned int Size, UnkType_109ea480& Array);

// Unk_109ea480
UnkType_109ea480_Archive& Unk_109ea480(UnkType_109ea480_Archive& Archive, UnkType_109ea480& Array)
{
    Archive.VirtualSlot5(Array.unk_04 * sizeof(UnkType_109ea480_Element),
                         Array.unk_08 * sizeof(UnkType_109ea480_Element));
    if ( Archive.unk_18 )
    {
        int NewNum;
        Unk_10cd80b0(Archive, NewNum);
        Array.Unk_109e3c40(NewNum);
        for ( int i = 0; i < NewNum; i++ )
        {
            Unk_109ce540(Archive, *new(Array) UnkType_109ea480_Element);
        }
    }
    else
    {
        Unk_10cd80b0(Archive, Array.unk_04);
        for ( int i = 0; i < Array.unk_04; i++ )
        {
            Unk_109ce540(Archive, Array.unk_00[i]);
        }
    }
    return Archive;
}

// Free function at VA 0x109ea5b0 taking an archive and a dynamic array of 0x10-byte elements (data
// pointer at 0x00, count at 0x04, capacity at 0x08): calls virtual slot 5 of the archive with the
// byte sizes of the count and the capacity; when the word at 0x18 of the archive is set, reads a
// count through the function at VA 0x10cd80b0, passes it to the method at VA 0x109e3d90, and reads
// that many elements, each placed by the allocation function at VA 0x109df1d0 and passed to the
// function at VA 0x109ce220; otherwise writes the count through VA 0x10cd80b0 and passes every
// element to VA 0x109ce220. Returns the archive. guess: an instance of the engine's operator<< for
// a TArray. The class, member and function names are invented; the offsets, the slot and the
// addresses are the binary's.

class UnkType_109ea5b0_Archive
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

struct UnkType_109ea5b0_Element
{
    unsigned char unk_00[0x10];
};

class UnkType_109ea5b0
{
public:
    void Unk_109e3d90(int Slack);

    UnkType_109ea5b0_Element* unk_00;
    int unk_04;
    int unk_08;
};

UnkType_109ea5b0_Archive& Unk_10cd80b0(UnkType_109ea5b0_Archive& Archive, int& Value);

UnkType_109ea5b0_Archive& Unk_109ce220(UnkType_109ea5b0_Archive& Archive,
                                       UnkType_109ea5b0_Element& Element);

void* operator new(unsigned int Size, UnkType_109ea5b0& Array);

// Unk_109ea5b0
UnkType_109ea5b0_Archive& Unk_109ea5b0(UnkType_109ea5b0_Archive& Archive, UnkType_109ea5b0& Array)
{
    Archive.VirtualSlot5(Array.unk_04 * sizeof(UnkType_109ea5b0_Element),
                         Array.unk_08 * sizeof(UnkType_109ea5b0_Element));
    if ( Archive.unk_18 )
    {
        int NewNum;
        Unk_10cd80b0(Archive, NewNum);
        Array.Unk_109e3d90(NewNum);
        for ( int i = 0; i < NewNum; i++ )
        {
            Unk_109ce220(Archive, *new(Array) UnkType_109ea5b0_Element);
        }
    }
    else
    {
        Unk_10cd80b0(Archive, Array.unk_04);
        for ( int i = 0; i < Array.unk_04; i++ )
        {
            Unk_109ce220(Archive, Array.unk_00[i]);
        }
    }
    return Archive;
}

// Free function at VA 0x109ea780 taking an archive and a dynamic array of 0x18-byte elements (data
// pointer at 0x00, count at 0x04, capacity at 0x08): calls virtual slot 5 of the archive with the
// byte sizes of the count and the capacity; when the word at 0x18 of the archive is set, reads a
// count through the function at VA 0x10cd80b0, passes it to the method at VA 0x109dd540, and reads
// that many elements, each placed by the allocation function at VA 0x109d8800 and passed to the
// function at VA 0x109e42c0; otherwise writes the count through VA 0x10cd80b0 and passes every
// element to VA 0x109e42c0. Returns the archive. guess: an instance of the engine's operator<< for
// a TArray. The class, member and function names are invented; the offsets, the slot and the
// addresses are the binary's.

class UnkType_109ea780_Archive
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

struct UnkType_109ea780_Element
{
    UnkType_109ea780_Element() : unk_00(0), unk_04(0), unk_08(0), unk_0c(0), unk_10(0), unk_14(0)
    {
    }

    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0c;
    int unk_10;
    int unk_14;
};

class UnkType_109ea780
{
public:
    void Unk_109dd540(int Slack);

    UnkType_109ea780_Element* unk_00;
    int unk_04;
    int unk_08;
};

UnkType_109ea780_Archive& Unk_10cd80b0(UnkType_109ea780_Archive& Archive, int& Value);

UnkType_109ea780_Archive& Unk_109e42c0(UnkType_109ea780_Archive& Archive,
                                       UnkType_109ea780_Element& Element);

void* operator new(unsigned int Size, UnkType_109ea780& Array);

// Unk_109ea780
UnkType_109ea780_Archive& Unk_109ea780(UnkType_109ea780_Archive& Archive, UnkType_109ea780& Array)
{
    Archive.VirtualSlot5(Array.unk_04 * sizeof(UnkType_109ea780_Element),
                         Array.unk_08 * sizeof(UnkType_109ea780_Element));
    if ( Archive.unk_18 )
    {
        int NewNum;
        Unk_10cd80b0(Archive, NewNum);
        Array.Unk_109dd540(NewNum);
        for ( int i = 0; i < NewNum; i++ )
        {
            Unk_109e42c0(Archive, *new(Array) UnkType_109ea780_Element);
        }
    }
    else
    {
        Unk_10cd80b0(Archive, Array.unk_04);
        for ( int i = 0; i < Array.unk_04; i++ )
        {
            Unk_109e42c0(Archive, Array.unk_00[i]);
        }
    }
    return Archive;
}

// Free function at VA 0x109eb070 taking an archive and a dynamic array of 0x10-byte elements (data
// pointer at 0x00, count at 0x04, capacity at 0x08): calls virtual slot 5 of the archive with the
// byte sizes of the count and the capacity; when the word at 0x18 of the archive is set, reads a
// count through the function at VA 0x10cd80b0, passes it to the method at VA 0x109e4430, and reads
// that many elements, each placed by the allocation function at VA 0x109da400 and passed to the
// function at VA 0x109ca120; otherwise writes the count through VA 0x10cd80b0 and passes every
// element to VA 0x109ca120. Returns the archive. guess: an instance of the engine's operator<< for
// a TArray. The class, member and function names are invented; the offsets, the slot and the
// addresses are the binary's.

class UnkType_109eb070_Archive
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

struct UnkType_109eb070_Element
{
    unsigned char unk_00[0x10];
};

class UnkType_109eb070
{
public:
    void Unk_109e4430(int Slack);

    UnkType_109eb070_Element* unk_00;
    int unk_04;
    int unk_08;
};

UnkType_109eb070_Archive& Unk_10cd80b0(UnkType_109eb070_Archive& Archive, int& Value);

UnkType_109eb070_Archive& Unk_109ca120(UnkType_109eb070_Archive& Archive,
                                       UnkType_109eb070_Element& Element);

void* operator new(unsigned int Size, UnkType_109eb070& Array);

// Unk_109eb070
UnkType_109eb070_Archive& Unk_109eb070(UnkType_109eb070_Archive& Archive, UnkType_109eb070& Array)
{
    Archive.VirtualSlot5(Array.unk_04 * sizeof(UnkType_109eb070_Element),
                         Array.unk_08 * sizeof(UnkType_109eb070_Element));
    if ( Archive.unk_18 )
    {
        int NewNum;
        Unk_10cd80b0(Archive, NewNum);
        Array.Unk_109e4430(NewNum);
        for ( int i = 0; i < NewNum; i++ )
        {
            Unk_109ca120(Archive, *new(Array) UnkType_109eb070_Element);
        }
    }
    else
    {
        Unk_10cd80b0(Archive, Array.unk_04);
        for ( int i = 0; i < Array.unk_04; i++ )
        {
            Unk_109ca120(Archive, Array.unk_00[i]);
        }
    }
    return Archive;
}

// Free function at VA 0x109f2bf0 taking an archive and a dynamic array of 0x18-byte elements (data
// pointer at 0x00, count at 0x04, capacity at 0x08): calls virtual slot 5 of the archive with the
// byte sizes of the count and the capacity; when the word at 0x18 of the archive is set, reads a
// count through the function at VA 0x10cd80b0, passes it to the method at VA 0x109eabd0, and reads
// that many elements, each placed by the allocation function at VA 0x109d87b0 and passed to the
// function at VA 0x109e0d90; otherwise writes the count through VA 0x10cd80b0 and passes every
// element to VA 0x109e0d90. Returns the archive. guess: an instance of the engine's operator<< for
// a TArray. The class, member and function names are invented; the offsets, the slot and the
// addresses are the binary's.

class UnkType_109f2bf0_Archive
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

struct UnkType_109f2bf0_Element
{
    UnkType_109f2bf0_Element() : unk_00(0), unk_04(0), unk_08(0), unk_0c(0), unk_10(0), unk_14(0)
    {
    }

    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0c;
    int unk_10;
    int unk_14;
};

class UnkType_109f2bf0
{
public:
    void Unk_109eabd0(int Slack);

    UnkType_109f2bf0_Element* unk_00;
    int unk_04;
    int unk_08;
};

UnkType_109f2bf0_Archive& Unk_10cd80b0(UnkType_109f2bf0_Archive& Archive, int& Value);

UnkType_109f2bf0_Archive& Unk_109e0d90(UnkType_109f2bf0_Archive& Archive,
                                       UnkType_109f2bf0_Element& Element);

void* operator new(unsigned int Size, UnkType_109f2bf0& Array);

// Unk_109f2bf0
UnkType_109f2bf0_Archive& Unk_109f2bf0(UnkType_109f2bf0_Archive& Archive, UnkType_109f2bf0& Array)
{
    Archive.VirtualSlot5(Array.unk_04 * sizeof(UnkType_109f2bf0_Element),
                         Array.unk_08 * sizeof(UnkType_109f2bf0_Element));
    if ( Archive.unk_18 )
    {
        int NewNum;
        Unk_10cd80b0(Archive, NewNum);
        Array.Unk_109eabd0(NewNum);
        for ( int i = 0; i < NewNum; i++ )
        {
            Unk_109e0d90(Archive, *new(Array) UnkType_109f2bf0_Element);
        }
    }
    else
    {
        Unk_10cd80b0(Archive, Array.unk_04);
        for ( int i = 0; i < Array.unk_04; i++ )
        {
            Unk_109e0d90(Archive, Array.unk_00[i]);
        }
    }
    return Archive;
}

// Free function at VA 0x109f32a0 taking an archive and a dynamic array of 0xc-byte elements (data
// pointer at 0x00, count at 0x04, capacity at 0x08): calls virtual slot 5 of the archive with the
// byte sizes of the count and the capacity; when the word at 0x18 of the archive is set, reads a
// count through the function at VA 0x10cd80b0, passes it to the method at VA 0x1090d670, and reads
// that many elements, each placed by the allocation function at VA 0x10966d00 and passed to the
// function at VA 0x10cce480; otherwise writes the count through VA 0x10cd80b0 and passes every
// element to VA 0x10cce480. Returns the archive. guess: an instance of the engine's operator<< for
// a TArray. The class, member and function names are invented; the offsets, the slot and the
// addresses are the binary's.

class UnkType_109f32a0_Archive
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

struct UnkType_109f32a0_Element
{
    UnkType_109f32a0_Element() : unk_00(0), unk_04(0), unk_08(0)
    {
    }

    int unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_109f32a0
{
public:
    void Unk_1090d670(int Slack);

    UnkType_109f32a0_Element* unk_00;
    int unk_04;
    int unk_08;
};

UnkType_109f32a0_Archive& Unk_10cd80b0(UnkType_109f32a0_Archive& Archive, int& Value);

UnkType_109f32a0_Archive& Unk_10cce480(UnkType_109f32a0_Archive& Archive,
                                       UnkType_109f32a0_Element& Element);

void* operator new(unsigned int Size, UnkType_109f32a0& Array);

// Unk_109f32a0
UnkType_109f32a0_Archive& Unk_109f32a0(UnkType_109f32a0_Archive& Archive, UnkType_109f32a0& Array)
{
    Archive.VirtualSlot5(Array.unk_04 * sizeof(UnkType_109f32a0_Element),
                         Array.unk_08 * sizeof(UnkType_109f32a0_Element));
    if ( Archive.unk_18 )
    {
        int NewNum;
        Unk_10cd80b0(Archive, NewNum);
        Array.Unk_1090d670(NewNum);
        for ( int i = 0; i < NewNum; i++ )
        {
            Unk_10cce480(Archive, *new(Array) UnkType_109f32a0_Element);
        }
    }
    else
    {
        Unk_10cd80b0(Archive, Array.unk_04);
        for ( int i = 0; i < Array.unk_04; i++ )
        {
            Unk_10cce480(Archive, Array.unk_00[i]);
        }
    }
    return Archive;
}

// Free function at VA 0x109fce90 taking an archive and a dynamic array of 0xc-byte elements (data
// pointer at 0x00, count at 0x04, capacity at 0x08): calls virtual slot 5 of the archive with the
// byte sizes of the count and the capacity; when the word at 0x18 of the archive is set, reads a
// count through the function at VA 0x10cd80b0, passes it to the method at VA 0x109f2cc0, and reads
// that many elements, each placed by the allocation function at VA 0x109df180 and passed to the
// function at VA 0x109e45a0; otherwise writes the count through VA 0x10cd80b0 and passes every
// element to VA 0x109e45a0. Returns the archive. guess: an instance of the engine's operator<< for
// a TArray. The class, member and function names are invented; the offsets, the slot and the
// addresses are the binary's.

class UnkType_109fce90_Archive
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

struct UnkType_109fce90_Element
{
    UnkType_109fce90_Element() : unk_00(0), unk_04(0), unk_08(0)
    {
    }

    int unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_109fce90
{
public:
    void Unk_109f2cc0(int Slack);

    UnkType_109fce90_Element* unk_00;
    int unk_04;
    int unk_08;
};

UnkType_109fce90_Archive& Unk_10cd80b0(UnkType_109fce90_Archive& Archive, int& Value);

UnkType_109fce90_Archive& Unk_109e45a0(UnkType_109fce90_Archive& Archive,
                                       UnkType_109fce90_Element& Element);

void* operator new(unsigned int Size, UnkType_109fce90& Array);

// Unk_109fce90
UnkType_109fce90_Archive& Unk_109fce90(UnkType_109fce90_Archive& Archive, UnkType_109fce90& Array)
{
    Archive.VirtualSlot5(Array.unk_04 * sizeof(UnkType_109fce90_Element),
                         Array.unk_08 * sizeof(UnkType_109fce90_Element));
    if ( Archive.unk_18 )
    {
        int NewNum;
        Unk_10cd80b0(Archive, NewNum);
        Array.Unk_109f2cc0(NewNum);
        for ( int i = 0; i < NewNum; i++ )
        {
            Unk_109e45a0(Archive, *new(Array) UnkType_109fce90_Element);
        }
    }
    else
    {
        Unk_10cd80b0(Archive, Array.unk_04);
        for ( int i = 0; i < Array.unk_04; i++ )
        {
            Unk_109e45a0(Archive, Array.unk_00[i]);
        }
    }
    return Archive;
}

// Free function at VA 0x109fcf60 taking an archive and a dynamic array of 0x48-byte elements (data
// pointer at 0x00, count at 0x04, capacity at 0x08): calls virtual slot 5 of the archive with the
// byte sizes of the count and the capacity; when the word at 0x18 of the archive is set, reads a
// count through the function at VA 0x10cd80b0, passes it to the method at VA 0x109f2d40, and reads
// that many elements, each placed by the allocation function at VA 0x109df2c0 and passed to the
// function at VA 0x109f1990; otherwise writes the count through VA 0x10cd80b0 and passes every
// element to VA 0x109f1990. Returns the archive. guess: an instance of the engine's operator<< for
// a TArray. The class, member and function names are invented; the offsets, the slot and the
// addresses are the binary's.

class UnkType_109fcf60_Archive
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

class UnkType_109fcf60_Element
{
public:
    UnkType_109fcf60_Element();

private:
    unsigned char unk_00[0x48];
};

class UnkType_109fcf60
{
public:
    void Unk_109f2d40(int Slack);

    UnkType_109fcf60_Element* unk_00;
    int unk_04;
    int unk_08;
};

UnkType_109fcf60_Archive& Unk_10cd80b0(UnkType_109fcf60_Archive& Archive, int& Value);

UnkType_109fcf60_Archive& Unk_109f1990(UnkType_109fcf60_Archive& Archive,
                                       UnkType_109fcf60_Element& Element);

void* operator new(unsigned int Size, UnkType_109fcf60& Array);

// Unk_109fcf60
UnkType_109fcf60_Archive& Unk_109fcf60(UnkType_109fcf60_Archive& Archive, UnkType_109fcf60& Array)
{
    Archive.VirtualSlot5(Array.unk_04 * sizeof(UnkType_109fcf60_Element),
                         Array.unk_08 * sizeof(UnkType_109fcf60_Element));
    if ( Archive.unk_18 )
    {
        int NewNum;
        Unk_10cd80b0(Archive, NewNum);
        Array.Unk_109f2d40(NewNum);
        for ( int i = 0; i < NewNum; i++ )
        {
            Unk_109f1990(Archive, *new(Array) UnkType_109fcf60_Element);
        }
    }
    else
    {
        Unk_10cd80b0(Archive, Array.unk_04);
        for ( int i = 0; i < Array.unk_04; i++ )
        {
            Unk_109f1990(Archive, Array.unk_00[i]);
        }
    }
    return Archive;
}

// Free function at VA 0x109fd3d0 taking an archive and a dynamic array of 0x18-byte elements (data
// pointer at 0x00, count at 0x04, capacity at 0x08): calls virtual slot 5 of the archive with the
// byte sizes of the count and the capacity; when the word at 0x18 of the archive is set, reads a
// count through the function at VA 0x10cd80b0, passes it to the method at VA 0x109f3530, and reads
// that many elements, each placed by the allocation function at VA 0x109da5f0 and passed to the
// function at VA 0x109eaf60; otherwise writes the count through VA 0x10cd80b0 and passes every
// element to VA 0x109eaf60. Returns the archive. guess: an instance of the engine's operator<< for
// a TArray. The class, member and function names are invented; the offsets, the slot and the
// addresses are the binary's.

class UnkType_109fd3d0_Archive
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

struct UnkType_109fd3d0_Element
{
    UnkType_109fd3d0_Element() : unk_0c(0), unk_10(0), unk_14(0)
    {
    }

    unsigned char unk_00[0x0c];
    int unk_0c;
    int unk_10;
    int unk_14;
};

class UnkType_109fd3d0
{
public:
    void Unk_109f3530(int Slack);

    UnkType_109fd3d0_Element* unk_00;
    int unk_04;
    int unk_08;
};

UnkType_109fd3d0_Archive& Unk_10cd80b0(UnkType_109fd3d0_Archive& Archive, int& Value);

UnkType_109fd3d0_Archive& Unk_109eaf60(UnkType_109fd3d0_Archive& Archive,
                                       UnkType_109fd3d0_Element& Element);

void* operator new(unsigned int Size, UnkType_109fd3d0& Array);

// Unk_109fd3d0
UnkType_109fd3d0_Archive& Unk_109fd3d0(UnkType_109fd3d0_Archive& Archive, UnkType_109fd3d0& Array)
{
    Archive.VirtualSlot5(Array.unk_04 * sizeof(UnkType_109fd3d0_Element),
                         Array.unk_08 * sizeof(UnkType_109fd3d0_Element));
    if ( Archive.unk_18 )
    {
        int NewNum;
        Unk_10cd80b0(Archive, NewNum);
        Array.Unk_109f3530(NewNum);
        for ( int i = 0; i < NewNum; i++ )
        {
            Unk_109eaf60(Archive, *new(Array) UnkType_109fd3d0_Element);
        }
    }
    else
    {
        Unk_10cd80b0(Archive, Array.unk_04);
        for ( int i = 0; i < Array.unk_04; i++ )
        {
            Unk_109eaf60(Archive, Array.unk_00[i]);
        }
    }
    return Archive;
}

// Free function at VA 0x109fe530 taking an archive and a dynamic array of 0x3c-byte elements (data
// pointer at 0x00, count at 0x04, capacity at 0x08): calls virtual slot 5 of the archive with the
// byte sizes of the count and the capacity; when the word at 0x18 of the archive is set, reads a
// count through the function at VA 0x10cd80b0, passes it to the method at VA 0x109fd0b0, and reads
// that many elements, each placed by the allocation function at VA 0x109df270 and passed to the
// function at VA 0x109f36f0; otherwise writes the count through VA 0x10cd80b0 and passes every
// element to VA 0x109f36f0. Returns the archive. guess: an instance of the engine's operator<< for
// a TArray. The class, member and function names are invented; the offsets, the slot and the
// addresses are the binary's.

class UnkType_109fe530_Archive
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

struct UnkType_109fe530_Element
{
    UnkType_109fe530_Element() : unk_18(0), unk_1c(0), unk_20(0), unk_2c(0), unk_30(0), unk_34(0),
                             unk_38(0)
    {
    }

    unsigned char unk_00[0x18];
    int unk_18;
    int unk_1c;
    int unk_20;
    unsigned char unk_24[0x2c - 0x24];
    int unk_2c;
    int unk_30;
    int unk_34;
    int unk_38;
};

class UnkType_109fe530
{
public:
    void Unk_109fd0b0(int Slack);

    UnkType_109fe530_Element* unk_00;
    int unk_04;
    int unk_08;
};

UnkType_109fe530_Archive& Unk_10cd80b0(UnkType_109fe530_Archive& Archive, int& Value);

UnkType_109fe530_Archive& Unk_109f36f0(UnkType_109fe530_Archive& Archive,
                                       UnkType_109fe530_Element& Element);

void* operator new(unsigned int Size, UnkType_109fe530& Array);

// Unk_109fe530
UnkType_109fe530_Archive& Unk_109fe530(UnkType_109fe530_Archive& Archive, UnkType_109fe530& Array)
{
    Archive.VirtualSlot5(Array.unk_04 * sizeof(UnkType_109fe530_Element),
                         Array.unk_08 * sizeof(UnkType_109fe530_Element));
    if ( Archive.unk_18 )
    {
        int NewNum;
        Unk_10cd80b0(Archive, NewNum);
        Array.Unk_109fd0b0(NewNum);
        for ( int i = 0; i < NewNum; i++ )
        {
            Unk_109f36f0(Archive, *new(Array) UnkType_109fe530_Element);
        }
    }
    else
    {
        Unk_10cd80b0(Archive, Array.unk_04);
        for ( int i = 0; i < Array.unk_04; i++ )
        {
            Unk_109f36f0(Archive, Array.unk_00[i]);
        }
    }
    return Archive;
}
