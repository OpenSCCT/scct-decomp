// havok_level_records.cpp -- functions at file offsets 0x8c6c0 to 0x8d250.

#include "../core/allocator_global.h"

// Free function at VA 0x1098c6c0: serialises the object its second argument refers to: the member
// at 0x00 through the free function at VA 0x1098c110, the member at 0x04 through the free function
// at VA 0x10cce480 on the archive that returns, and the value at 0x10 (four bytes, through virtual
// slot 1) on the archive that one returns, which it returns. The class, member and function names
// are invented; the offsets, the size, the slot and the addresses are the binary's.

class UnkType_1098c6c0_Archive
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1(void* Data, int Size);
};

class UnkType_1098c6c0_00
{
public:
    int unk_00;
};

class UnkType_1098c6c0_04
{
public:
    int unk_00;
    int unk_04;
    int unk_08;
};

UnkType_1098c6c0_Archive& Unk_1098c110(UnkType_1098c6c0_Archive& Archive,
                                       UnkType_1098c6c0_00& Value);

UnkType_1098c6c0_Archive& Unk_10cce480(UnkType_1098c6c0_Archive& Archive,
                                       UnkType_1098c6c0_04& Value);

class UnkType_1098c6c0
{
public:
    UnkType_1098c6c0_00 unk_00;
    UnkType_1098c6c0_04 unk_04;
    int unk_10;
};

// Unk_1098c6c0
UnkType_1098c6c0_Archive& Unk_1098c6c0(UnkType_1098c6c0_Archive& Archive, UnkType_1098c6c0& Value)
{
    UnkType_1098c6c0_Archive& Out = Unk_10cce480(Unk_1098c110(Archive, Value.unk_00), Value.unk_04);
    Out.VirtualSlot1(&Value.unk_10, 4);
    return Out;
}

// Method at VA 0x1098c760: unless bit 2 (0x4) of the value at 0x28 of the object its argument
// points to is set, passes the pointer, by reference, to the method at VA 0x1093aa40 of the member
// at 0x38. The class, member and method names are invented; the offsets, the bit and the address
// are the binary's.

class UnkType_1098c760_Item
{
public:
    unsigned char unk_00[0x28];
    int unk_28;
};

class UnkType_1098c760_1093aa40
{
public:
    void Unk_1093aa40(UnkType_1098c760_Item* const& Item);
};

class UnkType_1098c760
{
public:
    void Unk_1098c760(UnkType_1098c760_Item* Item);

private:
    unsigned char unk_00[0x38];
    UnkType_1098c760_1093aa40 unk_38;
};

// UnkType_1098c760::Unk_1098c760
void UnkType_1098c760::Unk_1098c760(UnkType_1098c760_Item* Item)
{
    if ( !( Item->unk_28 & 4 ) )
    {
        unk_38.Unk_1093aa40(Item);
    }
}

// Method at VA 0x1098c780: passes its argument to the method at VA 0x1098c560 of the members at
// 0x38 and 0x50. The class, member and method names are invented; the offsets and the address are
// the binary's.

class UnkType_1098c560_08c780
{
public:
    void Unk_1098c560(const int& Value);
};

class UnkType_1098c780
{
public:
    void Unk_1098c780(int Value);

private:
    unsigned char unk_00[0x38];
    UnkType_1098c560_08c780 unk_38;
    unsigned char unk_39[0x50 - 0x39];
    UnkType_1098c560_08c780 unk_50;
};

// UnkType_1098c780::Unk_1098c780
void UnkType_1098c780::Unk_1098c780(int Value)
{
    unk_38.Unk_1098c560(Value);
    unk_50.Unk_1098c560(Value);
}

// Method at VA 0x1098c7b0: unless bit 2 (0x4) of the value at 0x28 of the object its argument
// points to is set, passes the pointer, by reference, to the method at VA 0x1093aa40 of the member
// at 0x44. The class, member and method names are invented; the offsets, the bit and the address
// are the binary's.

class UnkType_1098c7b0_Item
{
public:
    unsigned char unk_00[0x28];
    int unk_28;
};

class UnkType_1098c7b0_1093aa40
{
public:
    void Unk_1093aa40(UnkType_1098c7b0_Item* const& Item);
};

class UnkType_1098c7b0
{
public:
    void Unk_1098c7b0(UnkType_1098c7b0_Item* Item);

private:
    unsigned char unk_00[0x44];
    UnkType_1098c7b0_1093aa40 unk_44;
};

// UnkType_1098c7b0::Unk_1098c7b0
void UnkType_1098c7b0::Unk_1098c7b0(UnkType_1098c7b0_Item* Item)
{
    if ( !( Item->unk_28 & 4 ) )
    {
        unk_44.Unk_1093aa40(Item);
    }
}

// Method at VA 0x1098c7d0: passes its argument by reference to the method at VA 0x1098c560 of the
// member at 0x44. The class, member and method names are invented; the offsets and the addresses
// are the binary's.

class UnkType_1098c7d0_1098c560
{
public:
    void Unk_1098c560(const int& Value);
};

class UnkType_1098c7d0
{
public:
    void Unk_1098c7d0(int Value);

private:
    unsigned char unk_00[0x44];
    UnkType_1098c7d0_1098c560 unk_44;
};

// UnkType_1098c7d0::Unk_1098c7d0
void UnkType_1098c7d0::Unk_1098c7d0(int Value)
{
    unk_44.Unk_1098c560(Value);
}

// Method at VA 0x1098c7e0: unless bit 2 (0x4) of the value at 0x28 of the object its argument
// points to is set, passes the pointer, by reference, to the method at VA 0x1098c4f0 of the member
// at 0x50. The class, member and method names are invented; the offsets, the bit and the address
// are the binary's.

class UnkType_1098c7e0_Item
{
public:
    unsigned char unk_00[0x28];
    int unk_28;
};

class UnkType_1098c7e0_1098c4f0
{
public:
    void Unk_1098c4f0(UnkType_1098c7e0_Item* const& Item);
};

class UnkType_1098c7e0
{
public:
    void Unk_1098c7e0(UnkType_1098c7e0_Item* Item);

private:
    unsigned char unk_00[0x50];
    UnkType_1098c7e0_1098c4f0 unk_50;
};

// UnkType_1098c7e0::Unk_1098c7e0
void UnkType_1098c7e0::Unk_1098c7e0(UnkType_1098c7e0_Item* Item)
{
    if ( !( Item->unk_28 & 4 ) )
    {
        unk_50.Unk_1098c4f0(Item);
    }
}

// Destructor at VA 0x1098cac0 of a 0x40-byte class: destroys the array members at 0x34 and 0x28
// (elements removed with the method at VA 0x1098c800, data freed through virtual slot 2 of the
// allocator the global at VA 0x111c88a0 points to), then the 12-byte member at 0x00 with its
// destructor at VA 0x1090ba70. The class, member and method names are invented; the offsets and the
// addresses are the binary's.

class UnkType_1090ba70
{
public:
    ~UnkType_1090ba70();

private:
    int unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_1098c800_08cac0
{
public:
    ~UnkType_1098c800_08cac0()
    {
        Unk_1098c800(0, unk_04);
        if ( unk_00 )
        {
            GUnk_111c88a0->Free(unk_00);
        }
        unk_00 = 0;
        unk_04 = unk_08 = 0;
    }

    void Unk_1098c800(int Index, int Count);

private:
    void* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_1098cac0
{
public:
    ~UnkType_1098cac0();

private:
    UnkType_1090ba70 unk_00;
    unsigned char unk_0c[0x1c];
    UnkType_1098c800_08cac0 unk_28;
    UnkType_1098c800_08cac0 unk_34;
};

// UnkType_1098cac0::~UnkType_1098cac0
UnkType_1098cac0::~UnkType_1098cac0()
{
}

// File offset 0x8d230, VA 0x1098d230: it sets the words at offsets 0, 4, 8, 0x28, 0x2c, 0x30, 0x34,
// 0x38 and 0x3c of this object to zero and returns this object. The class and method names are
// invented; the offset and the bytes are the binary's.

class UnkType_1098d230
{
public:
    UnkType_1098d230 *UnkClear();

private:
    int unk_00;
    int unk_04;
    int unk_08;
    unsigned char unk_0c[0x1c];     // not touched by this function
    int unk_28;
    int unk_2c;
    int unk_30;
    int unk_34;
    int unk_38;
    int unk_3c;
};

// UnkType_1098d230::UnkClear
UnkType_1098d230 *UnkType_1098d230::UnkClear()
{
    unk_00 = 0;
    unk_04 = 0;
    unk_08 = 0;
    unk_28 = 0;
    unk_2c = 0;
    unk_30 = 0;
    unk_34 = 0;
    unk_38 = 0;
    unk_3c = 0;
    return this;
}

// Free function at VA 0x1098d250: serialises the object its second argument refers to: the member
// at 0x00 through the free function at VA 0x10cce480, the member at 0x0c through the free function
// at VA 0x109724f0 and the members at 0x28 and 0x34 through the free function at VA 0x1098c9c0,
// each on the archive the previous one returns; returns the last archive. The class, member and
// function names are invented; the offsets and the addresses are the binary's.

class UnkType_1098d250_Archive;

class UnkType_1098d250_00
{
public:
    void* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_1098d250_0c
{
public:
    void* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_1098d250_28
{
public:
    void* unk_00;
    int unk_04;
    int unk_08;
};

UnkType_1098d250_Archive& Unk_10cce480(UnkType_1098d250_Archive& Archive,
                                       UnkType_1098d250_00& Value);

UnkType_1098d250_Archive& Unk_109724f0(UnkType_1098d250_Archive& Archive,
                                       UnkType_1098d250_0c& Value);

UnkType_1098d250_Archive& Unk_1098c9c0(UnkType_1098d250_Archive& Archive,
                                       UnkType_1098d250_28& Value);

class UnkType_1098d250
{
public:
    UnkType_1098d250_00 unk_00;
    UnkType_1098d250_0c unk_0c;
    unsigned char unk_18[0x28 - 0x18];
    UnkType_1098d250_28 unk_28;
    UnkType_1098d250_28 unk_34;
};

// Unk_1098d250
UnkType_1098d250_Archive& Unk_1098d250(UnkType_1098d250_Archive& Archive, UnkType_1098d250& Value)
{
    return Unk_1098c9c0(Unk_1098c9c0(Unk_109724f0(Unk_10cce480(Archive, Value.unk_00),
                                                  Value.unk_0c),
                                     Value.unk_28),
                        Value.unk_34);
}
