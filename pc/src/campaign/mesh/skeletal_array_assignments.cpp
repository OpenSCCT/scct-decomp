// skeletal_array_assignments.cpp -- array or map template instance.

#include "../core/allocator_global.h"

// Method at VA 0x109d8c50 assigning one dynamic array of bytes (data pointer at 0x00, count at
// 0x04, capacity at 0x08) to another one byte at a time: unless both are the same object, zeroes
// the count, frees the data through virtual slot 2 of the allocator global at VA 0x111c88a0 and
// clears the pointer, then appends every byte of the other, each time raising the count and calling
// the method at VA 0x10ccb3c0 with the element size 1; returns the array. The class, member and
// method names are invented; the offsets and the addresses are the binary's.

class UnkType_109d8c50
{
public:
    UnkType_109d8c50& Unk_109d8c50(const UnkType_109d8c50& Other);
    void Unk_10ccb3c0(int ElementSize);

    int Add()
    {
        int Index = unk_04;
        unk_04++;
        Unk_10ccb3c0(sizeof(unsigned char));
        return Index;
    }

    unsigned char* unk_00;
    int unk_04;
    int unk_08;
};

inline void* operator new(unsigned int, UnkType_109d8c50& Array)
{
    int Index = Array.Add();
    return &Array.unk_00[Index];
}

// UnkType_109d8c50::Unk_109d8c50
UnkType_109d8c50& UnkType_109d8c50::Unk_109d8c50(const UnkType_109d8c50& Other)
{
    if ( this != &Other )
    {
        unk_04 = 0;
        if ( unk_00 )
        {
            GUnk_111c88a0->Free(unk_00);
        }
        unk_00 = 0;
        for ( int i = 0; i < Other.unk_04; i++ )
        {
            new(*this) unsigned char(Other.unk_00[i]);
        }
    }
    return *this;
}

// Method at VA 0x109dc6d0 assigning one dynamic array of 4-byte words (data pointer at 0x00, count
// at 0x04, capacity at 0x08) to another one word at a time: unless both are the same object, zeroes
// the count, frees the data through virtual slot 2 of the allocator global at VA 0x111c88a0 and
// clears the pointer, then appends every word of the other, each time raising the count and calling
// the method at VA 0x10ccb3c0 with the element size 4; returns the array. The class, member and
// method names are invented; the offsets and the addresses are the binary's.

class UnkType_109dc6d0
{
public:
    UnkType_109dc6d0& Unk_109dc6d0(const UnkType_109dc6d0& Other);
    void Unk_10ccb3c0(int ElementSize);

    int Add()
    {
        int Index = unk_04;
        unk_04++;
        Unk_10ccb3c0(sizeof(int));
        return Index;
    }

    int* unk_00;
    int unk_04;
    int unk_08;
};

inline void* operator new(unsigned int, UnkType_109dc6d0& Array)
{
    int Index = Array.Add();
    return &Array.unk_00[Index];
}

// UnkType_109dc6d0::Unk_109dc6d0
UnkType_109dc6d0& UnkType_109dc6d0::Unk_109dc6d0(const UnkType_109dc6d0& Other)
{
    if ( this != &Other )
    {
        unk_04 = 0;
        if ( unk_00 )
        {
            GUnk_111c88a0->Free(unk_00);
        }
        unk_00 = 0;
        for ( int i = 0; i < Other.unk_04; i++ )
        {
            new(*this) int(Other.unk_00[i]);
        }
    }
    return *this;
}

// Method at VA 0x109dc830 assigning one dynamic array of 0x80-byte records (data pointer at 0x00,
// count at 0x04) to another one record at a time: unless both are the same object, zeroes the
// count, frees the data through virtual slot 2 of the allocator global at VA 0x111c88a0 and clears
// the pointer, then appends a copy of every record of the other, each time raising the count and
// calling the method at VA 0x10ccb3c0 with the element size; returns the array. The class, member
// and method names are invented; the offsets and the addresses are the binary's.

struct UnkType_109dc830_Record
{
    unsigned char unk_00[0x80];
};

class UnkType_109dc830
{
public:
    UnkType_109dc830& Unk_109dc830(const UnkType_109dc830& Other);
    void Unk_10ccb3c0(int ElementSize);

    int Add()
    {
        int Index = unk_04;
        unk_04++;
        Unk_10ccb3c0(sizeof(UnkType_109dc830_Record));
        return Index;
    }

    UnkType_109dc830_Record* unk_00;
    int unk_04;
};

inline void* operator new(unsigned int, UnkType_109dc830& Array)
{
    int Index = Array.Add();
    return &Array.unk_00[Index];
}

// UnkType_109dc830::Unk_109dc830
UnkType_109dc830& UnkType_109dc830::Unk_109dc830(const UnkType_109dc830& Other)
{
    if ( this != &Other )
    {
        unk_04 = 0;
        if ( unk_00 )
        {
            GUnk_111c88a0->Free(unk_00);
        }
        unk_00 = 0;
        for ( int i = 0; i < Other.unk_04; i++ )
        {
            new(*this) UnkType_109dc830_Record(Other.unk_00[i]);
        }
    }
    return *this;
}

// Method at VA 0x109dc9a0 assigning one dynamic array of 0x3c-byte records (data pointer at 0x00,
// count at 0x04) to another one record at a time: unless both are the same object, zeroes the
// count, frees the data through virtual slot 2 of the allocator global at VA 0x111c88a0 and clears
// the pointer, then appends a copy of every record of the other, each time raising the count and
// calling the method at VA 0x10ccb3c0 with the element size; returns the array. The class, member
// and method names are invented; the offsets and the addresses are the binary's.

struct UnkType_109dc9a0_Record
{
    unsigned char unk_00[0x3c];
};

class UnkType_109dc9a0
{
public:
    UnkType_109dc9a0& Unk_109dc9a0(const UnkType_109dc9a0& Other);
    void Unk_10ccb3c0(int ElementSize);

    int Add()
    {
        int Index = unk_04;
        unk_04++;
        Unk_10ccb3c0(sizeof(UnkType_109dc9a0_Record));
        return Index;
    }

    UnkType_109dc9a0_Record* unk_00;
    int unk_04;
};

inline void* operator new(unsigned int, UnkType_109dc9a0& Array)
{
    int Index = Array.Add();
    return &Array.unk_00[Index];
}

// UnkType_109dc9a0::Unk_109dc9a0
UnkType_109dc9a0& UnkType_109dc9a0::Unk_109dc9a0(const UnkType_109dc9a0& Other)
{
    if ( this != &Other )
    {
        unk_04 = 0;
        if ( unk_00 )
        {
            GUnk_111c88a0->Free(unk_00);
        }
        unk_00 = 0;
        for ( int i = 0; i < Other.unk_04; i++ )
        {
            new(*this) UnkType_109dc9a0_Record(Other.unk_00[i]);
        }
    }
    return *this;
}

// Method at VA 0x109dcb10 assigning one dynamic array of 0x9c-byte records (data pointer at 0x00,
// count at 0x04) to another one record at a time: unless both are the same object, zeroes the
// count, frees the data through virtual slot 2 of the allocator global at VA 0x111c88a0 and clears
// the pointer, then appends a copy of every record of the other, each time raising the count and
// calling the method at VA 0x10ccb3c0 with the element size; returns the array. The class, member
// and method names are invented; the offsets and the addresses are the binary's.

struct UnkType_109dcb10_Record
{
    unsigned char unk_00[0x9c];
};

class UnkType_109dcb10
{
public:
    UnkType_109dcb10& Unk_109dcb10(const UnkType_109dcb10& Other);
    void Unk_10ccb3c0(int ElementSize);

    int Add()
    {
        int Index = unk_04;
        unk_04++;
        Unk_10ccb3c0(sizeof(UnkType_109dcb10_Record));
        return Index;
    }

    UnkType_109dcb10_Record* unk_00;
    int unk_04;
};

inline void* operator new(unsigned int, UnkType_109dcb10& Array)
{
    int Index = Array.Add();
    return &Array.unk_00[Index];
}

// UnkType_109dcb10::Unk_109dcb10
UnkType_109dcb10& UnkType_109dcb10::Unk_109dcb10(const UnkType_109dcb10& Other)
{
    if ( this != &Other )
    {
        unk_04 = 0;
        if ( unk_00 )
        {
            GUnk_111c88a0->Free(unk_00);
        }
        unk_00 = 0;
        for ( int i = 0; i < Other.unk_04; i++ )
        {
            new(*this) UnkType_109dcb10_Record(Other.unk_00[i]);
        }
    }
    return *this;
}

// Copy constructor at VA 0x109dcd40 of a dynamic array of 4-byte words (data pointer at 0x00, count
// at 0x04): clears the pointer, takes the other's count, calls the method at VA 0x10ccb3c0 with the
// element size 4 and copies every word. The class, member and method names are invented; the
// offsets and the address are the binary's.

class UnkType_109dcd40_Base
{
public:
    UnkType_109dcd40_Base(int Count, int ElementSize)
        : unk_00(0), unk_04(Count)
    {
        Unk_10ccb3c0(ElementSize);
    }

    void Unk_10ccb3c0(int ElementSize);

protected:
    void* unk_00;
    int unk_04;
};

class UnkType_109dcd40 : public UnkType_109dcd40_Base
{
public:
    UnkType_109dcd40(const UnkType_109dcd40& Other);
};

// UnkType_109dcd40::UnkType_109dcd40
UnkType_109dcd40::UnkType_109dcd40(const UnkType_109dcd40& Other)
    : UnkType_109dcd40_Base(Other.unk_04, sizeof(int))
{
    for ( int i = 0; i < unk_04; i++ )
    {
        ((int*)unk_00)[i] = ((int*)Other.unk_00)[i];
    }
}

// Method at VA 0x109e93b0 assigning one dynamic array of 16-byte records (data pointer at 0x00,
// count at 0x04) to another: unless both are the same object, calls the method at VA 0x109e9330
// with the other's count, then appends a copy of every record of the other, each time raising the
// count and calling the method at VA 0x10ccb3c0 with the element size; a record copies its 8-byte
// array at 0x00 through the copy constructor at VA 0x109dcd40 and the two words after it. Returns
// the array. The class, member and method names are invented; the offsets and the addresses are the
// binary's.

class UnkType_109e93b0_Array
{
public:
    UnkType_109e93b0_Array(const UnkType_109e93b0_Array& Other);

private:
    int* unk_00;
    int unk_04;
};

struct UnkType_109e93b0_Record
{
    UnkType_109e93b0_Array unk_00;
    int unk_08;
    int unk_0c;
};

class UnkType_109e93b0
{
public:
    UnkType_109e93b0& Unk_109e93b0(const UnkType_109e93b0& Other);
    void Unk_109e9330(int Slack);
    void Unk_10ccb3c0(int ElementSize);

    int Add()
    {
        int Index = unk_04;
        unk_04++;
        Unk_10ccb3c0(sizeof(UnkType_109e93b0_Record));
        return Index;
    }

    UnkType_109e93b0_Record* unk_00;
    int unk_04;
};

inline void* operator new(unsigned int, UnkType_109e93b0& Array)
{
    int Index = Array.Add();
    return &Array.unk_00[Index];
}

// UnkType_109e93b0::Unk_109e93b0
UnkType_109e93b0& UnkType_109e93b0::Unk_109e93b0(const UnkType_109e93b0& Other)
{
    if ( this != &Other )
    {
        Unk_109e9330(Other.unk_04);
        for ( int i = 0; i < Other.unk_04; i++ )
        {
            new(*this) UnkType_109e93b0_Record(Other.unk_00[i]);
        }
    }
    return *this;
}

// Method at VA 0x109fe4b0 assigning one dynamic array of 0x78-byte records (data pointer at 0x00,
// count at 0x04) to another: unless both are the same object, calls the method at VA 0x109fd030
// with the other's count, then appends a copy of every record of the other made by the copy
// constructor at VA 0x109eaa00, each time raising the count and calling the method at VA 0x10ccb3c0
// with the element size; returns the array. The class, member and method names are invented; the
// offsets and the addresses are the binary's.

class UnkType_109fe4b0_Record
{
public:
    UnkType_109fe4b0_Record(const UnkType_109fe4b0_Record& Other);

private:
    unsigned char unk_00[0x78];
};

class UnkType_109fe4b0
{
public:
    UnkType_109fe4b0& Unk_109fe4b0(const UnkType_109fe4b0& Other);
    void Unk_109fd030(int Slack);
    void Unk_10ccb3c0(int ElementSize);

    int Add()
    {
        int Index = unk_04;
        unk_04++;
        Unk_10ccb3c0(sizeof(UnkType_109fe4b0_Record));
        return Index;
    }

    UnkType_109fe4b0_Record* unk_00;
    int unk_04;
};

inline void* operator new(unsigned int, UnkType_109fe4b0& Array)
{
    int Index = Array.Add();
    return &Array.unk_00[Index];
}

// UnkType_109fe4b0::Unk_109fe4b0
UnkType_109fe4b0& UnkType_109fe4b0::Unk_109fe4b0(const UnkType_109fe4b0& Other)
{
    if ( this != &Other )
    {
        Unk_109fd030(Other.unk_04);
        for ( int i = 0; i < Other.unk_04; i++ )
        {
            new(*this) UnkType_109fe4b0_Record(Other.unk_00[i]);
        }
    }
    return *this;
}
