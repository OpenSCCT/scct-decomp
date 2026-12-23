// model_records.cpp -- functions at file offsets 0x7eb40 to 0x83d60.

#include "../core/allocator_global.h"

// Free function at VA 0x1097eb40: serialises the object its second argument refers to: the values
// at 0x00, 0x04 and 0x08 through the free function at VA 0x10cd80b0, each through the archive the
// previous call returns, and then the eight bytes at 0x0c through virtual slot 1 (vtable offset
// 0x04) of the last archive, which it returns. The class, member and function names are invented;
// the offsets, the size and the address are the binary's.

class UnkType_1097eb40_Archive
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1(void* Data, int Size);
};

UnkType_1097eb40_Archive& Unk_10cd80b0(UnkType_1097eb40_Archive& Archive, int& Value);

class UnkType_1097eb40
{
public:
    int unk_00;
    int unk_04;
    int unk_08;
    unsigned char unk_0c[8];
};

// Unk_1097eb40
UnkType_1097eb40_Archive& Unk_1097eb40(UnkType_1097eb40_Archive& Archive, UnkType_1097eb40& Value)
{
    UnkType_1097eb40_Archive& Out =
        Unk_10cd80b0(Unk_10cd80b0(Unk_10cd80b0(Archive, Value.unk_00), Value.unk_04), Value.unk_08);
    Out.VirtualSlot1(Value.unk_0c, 8);
    return Out;
}

// Free function at VA 0x10982590: serialises the object its second argument refers to: the pointer
// at 0x00 through virtual slot 6 (vtable offset 0x18) of the archive its first argument refers to,
// then, through the archive that returns, the byte array at 0x04 (data pointer at 0x04, count at
// 0x08: virtual slot 5 with the count twice, the count through the free function at VA 0x10cd80b0,
// the method at VA 0x10ccb3c0 with element size 1 when the archive's value at 0x18 is set, and
// virtual slot 1 with the data) and the values at 0x0c and 0x10; finally the value at 0x14 through
// the first archive, which it returns. The class, member and function names are invented; the
// offsets, the slots, the sizes and the addresses are the binary's.

class UnkType_10982590_Object;

class UnkType_10982590_Archive
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1(void* Data, int Size);
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5(int Size, int MaxSize);
    virtual UnkType_10982590_Archive& VirtualSlot6(UnkType_10982590_Object*& Value);

    unsigned char unk_04[0x14];
    int unk_18;
};

class UnkType_10982590_Bytes
{
public:
    void Unk_10ccb3c0(int ElementSize);

    unsigned char* unk_00;
    int unk_04;
};

void Unk_10cd80b0(UnkType_10982590_Archive& Archive, int& Count);

class UnkType_10982590
{
public:
    UnkType_10982590_Object* unk_00;
    UnkType_10982590_Bytes unk_04;
    int unk_0c;
    int unk_10;
    int unk_14;
};

// Unk_10982590
UnkType_10982590_Archive& Unk_10982590(UnkType_10982590_Archive& Archive, UnkType_10982590& Value)
{
    UnkType_10982590_Archive& Out = Archive.VirtualSlot6(Value.unk_00);
    Out.VirtualSlot5(Value.unk_04.unk_04, Value.unk_04.unk_04);
    Unk_10cd80b0(Out, Value.unk_04.unk_04);
    if ( Out.unk_18 )
    {
        Value.unk_04.Unk_10ccb3c0(1);
    }
    Out.VirtualSlot1(Value.unk_04.unk_00, Value.unk_04.unk_04);
    Out.VirtualSlot1(&Value.unk_0c, 4);
    Out.VirtualSlot1(&Value.unk_10, 4);
    Archive.VirtualSlot1(&Value.unk_14, 4);
    return Archive;
}

// Destructor at VA 0x10983d60: destroys the array member at 0x74 (4-byte elements removed with the
// method at VA 0x10929170) then the array member at 0x68 (4-byte elements removed with the method
// at VA 0x10929a90), freeing each array's data through virtual slot 2 of the allocator the global
// at VA 0x111c88a0 points to and clearing it. The class, member and method names are invented; the
// offsets, the sizes and the addresses are the binary's.

class UnkType_10929a90_083d60
{
public:
    ~UnkType_10929a90_083d60()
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

class UnkType_10929170_083d60
{
public:
    ~UnkType_10929170_083d60()
    {
        Unk_10929170(0, unk_04, 4);
        if ( unk_00 )
        {
            GUnk_111c88a0->Free(unk_00);
        }
        unk_00 = 0;
        unk_04 = unk_08 = 0;
    }

    void Unk_10929170(int Index, int Count, int ElementSize);

private:
    void* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_10983d60
{
public:
    ~UnkType_10983d60();

private:
    unsigned char unk_00[0x68];
    UnkType_10929a90_083d60 unk_68;
    UnkType_10929170_083d60 unk_74;
};

// UnkType_10983d60::~UnkType_10983d60
UnkType_10983d60::~UnkType_10983d60()
{
}
