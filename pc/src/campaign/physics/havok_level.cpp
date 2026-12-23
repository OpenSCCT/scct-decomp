// havok_level.cpp -- constructor or destructor of UHkLevelData.

#include "physics_globals.h"
#include "../core/allocator_global.h"
#include "../render/render_globals.h"

// Method at VA 0x1098ad00: when the object at 0x28 is set, releases it (decrements its 16-bit count
// at 0x06, deleting it through its virtual destructor when that reaches 0), clears the pointer and
// calls the free function at VA 0x10ab6c00. The class, member and function names are invented; the
// offsets and the address are the binary's.

void Unk_10ab6c00();

class UnkType_1098ad00
{
public:
    void Unk_1098ad00();

private:
    unsigned char unk_00[0x28];
    UnkType_111f6870* unk_28;
};

// UnkType_1098ad00::Unk_1098ad00
void UnkType_1098ad00::Unk_1098ad00()
{
    if ( unk_28 )
    {
        unk_28->Release();
        unk_28 = 0;
        Unk_10ab6c00();
    }
}

// Method at VA 0x1098ad30: when the global at VA 0x111f6870 is set, releases the object at 0x28
// (decrements its 16-bit count at 0x06, deleting it through its virtual destructor when that
// reaches 0), clears it and calls the free function at VA 0x10ab6c00; then moves the global into
// 0x28 and clears it, and releases the object the global at VA 0x111f6874 points to the same way
// and clears that global. The class, member and function names are invented; the offsets and the
// addresses are the binary's.

class UnkType_1098ad30
{
public:
    void Unk_1098ad30();

private:
    unsigned char unk_00[0x28];
    UnkType_111f6870* unk_28;
};

// UnkType_1098ad30::Unk_1098ad30
void UnkType_1098ad30::Unk_1098ad30()
{
    if ( GUnk_111f6870 )
    {
        if ( unk_28 )
        {
            unk_28->Release();
            unk_28 = 0;
            Unk_10ab6c00();
        }
        unk_28 = GUnk_111f6870;
        GUnk_111f6870 = 0;
        if ( GUnk_111f6874 )
        {
            GUnk_111f6874->Release();
            GUnk_111f6874 = 0;
        }
    }
}

// File offset 0x8afa0, VA 0x1098afa0: it returns 0 when the pointer at offset 0x28 of this object
// is null. Otherwise it returns the word at offset 4 of the object that the pointer at offset 0x18
// of the object at offset 0xd0 of the object at offset 0x28 designates. The class, struct and
// method names are invented; the offset and the bytes are the binary's.

struct UnkType_1098afa0_Leaf
{
    int unk_00;
    int unk_04;
};

struct UnkType_1098afa0_Mid
{
    unsigned char unk_00[0x18];     // not read by this function
    UnkType_1098afa0_Leaf *unk_18;
};

struct UnkType_1098afa0_Outer
{
    unsigned char unk_00[0xd0];     // not read by this function
    UnkType_1098afa0_Mid *unk_d0;
};

class UnkType_1098afa0
{
public:
    int UnkGetDeep() const;

private:
    unsigned char unk_00[0x28];     // not read by this function
    UnkType_1098afa0_Outer *unk_28;
};

// UnkType_1098afa0::UnkGetDeep
int UnkType_1098afa0::UnkGetDeep() const
{
    if ( unk_28 == 0 )
    {
        return 0;
    }
    return unk_28->unk_d0->unk_18->unk_04;
}

// Method at VA 0x1098b180: increments the 16-bit count at 0x06 of the object its argument points to
// and appends the pointer to the array at 0x18 (count at 0x1c, capacity in the low 31 bits of
// 0x20), first growing it through the free function at VA 0x10dfc430 when it is full. The class,
// member and function names are invented; the offsets, the mask, the size and the address are the
// binary's.

class UnkType_1098b180_Item
{
public:
    virtual ~UnkType_1098b180_Item();

    unsigned short unk_04;
    unsigned short unk_06;
};

class UnkType_10dfc430_08b180;

void Unk_10dfc430(UnkType_10dfc430_08b180* Array, int ElementSize);

class UnkType_10dfc430_08b180
{
public:
    void Add(UnkType_1098b180_Item* Item)
    {
        if ( unk_04 == (int)(unk_08 & 0x7fffffff) )
        {
            Unk_10dfc430(this, sizeof(UnkType_1098b180_Item*));
        }
        unk_00[unk_04] = Item;
        unk_04++;
    }

private:
    UnkType_1098b180_Item** unk_00;
    int unk_04;
    unsigned int unk_08;
};

class UnkType_1098b180
{
public:
    void Unk_1098b180(UnkType_1098b180_Item* Item);

private:
    unsigned char unk_00[0x18];
    UnkType_10dfc430_08b180 unk_18;
};

// UnkType_1098b180::Unk_1098b180
void UnkType_1098b180::Unk_1098b180(UnkType_1098b180_Item* Item)
{
    Item->unk_06++;
    unk_18.Add(Item);
}

// Method at VA 0x1098b3d0: calls the method at VA 0x10cd8ea0; then, when the object at 0x28 is set,
// releases it (decrements its 16-bit count at 0x06, deleting it through its virtual destructor when
// that reaches 0), clears the pointer and calls the free function at VA 0x10ab6c00. The class,
// member and function names are invented; the offsets and the addresses are the binary's.

class UnkType_1098b3d0
{
public:
    void Unk_1098b3d0();
    void Unk_10cd8ea0();

private:
    unsigned char unk_00[0x28];
    UnkType_111f6870* unk_28;
};

// UnkType_1098b3d0::Unk_1098b3d0
void UnkType_1098b3d0::Unk_1098b3d0()
{
    Unk_10cd8ea0();
    if ( unk_28 )
    {
        unk_28->Release();
        unk_28 = 0;
        Unk_10ab6c00();
    }
}

// Constructor at VA 0x1098d740 of a class whose vtable is at VA 0x110c1ff8: runs the inline
// constructor of its base class, which runs the base constructor at VA 0x10cd7930 and clears the
// values at 0x28-0x34; then clears the array members at 0x38, 0x44, 0x50 and 0x5c. The class and
// member names are invented; the offsets and the addresses are the binary's.

class UnkType_1098d740_Base
{
public:
    UnkType_1098d740_Base();
    virtual void VirtualSlot0();

private:
    unsigned char unk_04[0x24];
};

class UnkType_10cd7930_08d740 : public UnkType_1098d740_Base
{
public:
    UnkType_10cd7930_08d740()
    : unk_28(0)
    , unk_2c(0)
    , unk_30(0)
    , unk_34(0)
    {
    }

    virtual void VirtualSlot0();

private:
    int unk_28;
    int unk_2c;
    int unk_30;
    int unk_34;
};

class UnkType_10cd7930_08d740_Array
{
public:
    UnkType_10cd7930_08d740_Array()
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

class UnkType_1098d740 : public UnkType_10cd7930_08d740
{
public:
    UnkType_1098d740();
    virtual void VirtualSlot0();

private:
    UnkType_10cd7930_08d740_Array unk_38;
    UnkType_10cd7930_08d740_Array unk_44;
    UnkType_10cd7930_08d740_Array unk_50;
    UnkType_10cd7930_08d740_Array unk_5c;
};

// UnkType_1098d740::UnkType_1098d740
UnkType_1098d740::UnkType_1098d740()
{
}

// Method at VA 0x1098d790: passes its archive argument to the method at VA 0x10cd9030, then
// serialises the value at 0x34 (four bytes, through virtual slot 1), the 12-byte members at 0x38
// and 0x44 and, when the archive's value at 0x0c is at least 70, the one at 0x50 (through the free
// function at VA 0x10983290), the member at 0x5c (through the free function at VA 0x1098d600), the
// value at 0x2c and, again from version 70, the value at 0x30. The class, member and method names
// are invented; the offsets, the constant, the slot and the addresses are the binary's.

class UnkType_1098d790_Archive
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1(void* Data, int Size);

    int unk_04;
    int unk_08;
    int unk_0c;
};

class UnkType_1098d790_Vector
{
public:
    float X;
    float Y;
    float Z;
};

class UnkType_1098d790_5c
{
public:
    int unk_00;
};

UnkType_1098d790_Archive& Unk_10983290(UnkType_1098d790_Archive& Archive,
                                       UnkType_1098d790_Vector& Value);

UnkType_1098d790_Archive& Unk_1098d600(UnkType_1098d790_Archive& Archive,
                                       UnkType_1098d790_5c& Value);

class UnkType_1098d790
{
public:
    void Unk_1098d790(UnkType_1098d790_Archive& Archive);
    void Unk_10cd9030(UnkType_1098d790_Archive& Archive);

private:
    unsigned char unk_00[0x2c];
    int unk_2c;
    int unk_30;
    int unk_34;
    UnkType_1098d790_Vector unk_38;
    UnkType_1098d790_Vector unk_44;
    UnkType_1098d790_Vector unk_50;
    UnkType_1098d790_5c unk_5c;
};

// UnkType_1098d790::Unk_1098d790
void UnkType_1098d790::Unk_1098d790(UnkType_1098d790_Archive& Archive)
{
    Unk_10cd9030(Archive);
    Archive.VirtualSlot1(&unk_34, 4);
    Unk_10983290(Unk_10983290(Archive, unk_38), unk_44);
    if ( Archive.unk_0c >= 70 )
    {
        Unk_10983290(Archive, unk_50);
    }
    Unk_1098d600(Archive, unk_5c);
    Archive.VirtualSlot1(&unk_2c, 4);
    if ( Archive.unk_0c >= 70 )
    {
        Archive.VirtualSlot1(&unk_30, 4);
    }
}

// Destructor at VA 0x1098d850 of a class whose vtable is at VA 0x110c1ff8: calls the method at VA
// 0x10cd7a30; destroys the array members at 0x5c (removes its elements with the method at VA
// 0x1098d5b0), 0x50, 0x44 and 0x38 (each removes its 4-byte elements with the method at VA
// 0x10929a90), freeing each one's data through virtual slot 2 of the allocator the global at VA
// 0x111c88a0 points to and clearing it; then runs the base destructor at VA 0x10cdc460. The class,
// member and method names are invented; the offsets, the size and the addresses are the binary's.

class UnkType_1098d5b0_08d850
{
public:
    ~UnkType_1098d5b0_08d850()
    {
        Unk_1098d5b0(0, unk_04);
        if ( unk_00 )
        {
            GUnk_111c88a0->Free(unk_00);
        }
        unk_00 = 0;
        unk_04 = unk_08 = 0;
    }

    void Unk_1098d5b0(int Index, int Count);

private:
    void* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_10929a90_08d850
{
public:
    ~UnkType_10929a90_08d850()
    {
        Unk_10929a90(0, unk_04, 4);
        if ( unk_00 )
        {
            GUnk_111c88a0->Free(unk_00);
        }
        unk_00 = 0;
        unk_04 = unk_08 = 0;
    }

    void Unk_10929a90(int Index, int Count, int ElementSize);

private:
    void* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_1098d850_Base
{
public:
    virtual ~UnkType_1098d850_Base();
    void Unk_10cd7a30();

private:
    unsigned char unk_04[0x34];
};

class UnkType_1098d850 : public UnkType_1098d850_Base
{
public:
    virtual ~UnkType_1098d850();

private:
    UnkType_10929a90_08d850 unk_38;
    UnkType_10929a90_08d850 unk_44;
    UnkType_10929a90_08d850 unk_50;
    UnkType_1098d5b0_08d850 unk_5c;
};

// UnkType_1098d850::~UnkType_1098d850
UnkType_1098d850::~UnkType_1098d850()
{
    Unk_10cd7a30();
}

// Function at VA 0x10ab6c00 with no this pointer. It deletes every object in the global pointer
// array at VA 0x111fa7f8 through its virtual destructor, then empties the array: count and capacity
// cleared and the data reallocated to zero bytes through slot 1 of the allocator at VA 0x111c88a0
// (tag "FArray"). The function name is invented; the tag is the binary's.

// Unk_10ab6c00
void Unk_10ab6c00()
{
    for ( int i = 0; i < GUnk_111fa7f8.unk_4; i++ )
    {
        delete GUnk_111fa7f8.unk_0[i];
    }
    GUnk_111fa7f8.unk_4 = 0;
    GUnk_111fa7f8.unk_8 = 0;
    GUnk_111fa7f8.unk_0 =
        (UnkType_111fa7f8_Item**)GUnk_111c88a0->Realloc(GUnk_111fa7f8.unk_0, 0, L"FArray");
}
