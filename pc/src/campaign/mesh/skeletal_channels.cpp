// skeletal_channels.cpp -- functions at file offsets 0xcc3b0 to 0xe88c0.

// File offset 0xcc3b0, VA 0x109cc3b0: it sets the eighteen words of this object at the offsets from
// 0 to 0x4c, except 8 and 0xc, to zero and returns this object. The class and method names are
// invented; the offset and the bytes are the binary's.

class UnkType_109cc3b0
{
public:
    UnkType_109cc3b0 *UnkClear();

private:
    int unk_00;
    int unk_04;
    unsigned char unk_08[0x8];      // not touched by this function
    int unk_10;
    int unk_14;
    int unk_18;
    int unk_1c;
    int unk_20;
    int unk_24;
    int unk_28;
    int unk_2c;
    int unk_30;
    int unk_34;
    int unk_38;
    int unk_3c;
    int unk_40;
    int unk_44;
    int unk_48;
    int unk_4c;
};

// UnkType_109cc3b0::UnkClear
UnkType_109cc3b0 *UnkType_109cc3b0::UnkClear()
{
    unk_00 = 0;
    unk_04 = 0;
    unk_1c = 0;
    unk_18 = 0;
    unk_14 = 0;
    unk_10 = 0;
    unk_2c = 0;
    unk_28 = 0;
    unk_24 = 0;
    unk_20 = 0;
    unk_3c = 0;
    unk_38 = 0;
    unk_34 = 0;
    unk_30 = 0;
    unk_4c = 0;
    unk_48 = 0;
    unk_44 = 0;
    unk_40 = 0;
    return this;
}

// Method at VA 0x109d09c0 taking an index: returns 0 unless the index is in 0..256; otherwise grows
// the array of 0x80-byte records at 0x94 (count at 0x98) one zeroed record at a time (method at VA
// 0x10ccb3c0 with the element size) until the index is inside it, and returns 1. The class, member
// and method names are invented; the offsets and the address are the binary's.

extern "C" void* __cdecl memset(void* Dest, int Value, unsigned int Count);
#pragma intrinsic(memset)

struct UnkType_109d09c0_Record
{
    unsigned char unk_00[0x80];
};

class UnkType_109d09c0_Array
{
public:
    void Unk_10ccb3c0(int ElementSize);

    void AddZeroed()
    {
        int Index = unk_04;
        unk_04 += 1;
        Unk_10ccb3c0(sizeof(UnkType_109d09c0_Record));
        memset(&unk_00[Index], 0, sizeof(UnkType_109d09c0_Record));
    }

    UnkType_109d09c0_Record* unk_00;
    int unk_04;
};

class UnkType_109d09c0
{
public:
    int Unk_109d09c0(int Index);

private:
    unsigned char unk_00[0x94];
    UnkType_109d09c0_Array unk_94;
};

// UnkType_109d09c0::Unk_109d09c0
int UnkType_109d09c0::Unk_109d09c0(int Index)
{
    if ( Index > 256 || Index < 0 )
    {
        return 0;
    }
    while ( unk_94.unk_04 <= Index )
    {
        unk_94.AddZeroed();
    }
    return 1;
}

// File offset 0x0d0c80, VA 0x109d0c80: when its first argument indexes the array of 0x80-byte
// entries at offset 0x94 (count at 0x98), it sets bit field 8 of the word at offset 0x28 of that
// entry from its second argument. The class, method and member names are invented; the offset and
// the bytes are the binary's.

struct UnkType_109d0c80_Entry
{
    unsigned char unk_0[0x28];
    unsigned int unk_28_0 : 7;
    unsigned int unk_28_7 : 1;
    unsigned int unk_28_8 : 1;
    unsigned char unk_2c[0x80 - 0x2c];
};

class UnkType_109d0c80
{
public:
    unsigned char unk_0[0x94];
    UnkType_109d0c80_Entry* unk_94;
    int unk_98;

    void Unk_109d0c80(int Index, int Value);
};

// UnkType_109d0c80::Unk_109d0c80
void UnkType_109d0c80::Unk_109d0c80(int Index, int Value)
{
    if ( unk_98 > Index && Index >= 0 )
    {
        unk_94[Index].unk_28_8 = Value;
    }
}

// File offset 0x0d0cf0, VA 0x109d0cf0: when its first argument indexes the array of 0x80-byte
// entries at offset 0x94 (count at 0x98), it sets bit field 7 of the word at offset 0x28 of that
// entry from its second argument. The class, method and member names are invented; the offset and
// the bytes are the binary's.

struct UnkType_109d0cf0_Entry
{
    unsigned char unk_0[0x28];
    unsigned int unk_28_0 : 7;
    unsigned int unk_28_7 : 1;
    unsigned int unk_28_8 : 1;
    unsigned char unk_2c[0x80 - 0x2c];
};

class UnkType_109d0cf0
{
public:
    unsigned char unk_0[0x94];
    UnkType_109d0cf0_Entry* unk_94;
    int unk_98;

    void Unk_109d0cf0(int Index, int Value);
};

// UnkType_109d0cf0::Unk_109d0cf0
void UnkType_109d0cf0::Unk_109d0cf0(int Index, int Value)
{
    if ( unk_98 > Index && Index >= 0 )
    {
        unk_94[Index].unk_28_7 = Value;
    }
}

// File offset 0xd0d30, VA 0x109d0d30: it sets bit 9 of the word at offset 0x28 of element i of the
// array at offset 0x94, when i is in range. The class and method names are invented; the offset and
// the bytes are the binary's.

struct UnkType_109d0d30_Elem
{
    unsigned char unk_00[0x0c];     // not read by these functions
    float unk_0c;
    unsigned char unk_10[0x8];      // not read by these functions
    float unk_18;
    unsigned char unk_1c[0xc];      // not read by these functions
    int unk_28;
    unsigned char unk_2c[0x54];     // not read by these functions
};

class UnkType_109d0d30
{
public:
    void UnkSetBit9(int Index);

private:
    unsigned char unk_00[0x94];     // not read by these functions
    UnkType_109d0d30_Elem *unk_94;
    int unk_98;
};

// UnkType_109d0d30::UnkSetBit9
void UnkType_109d0d30::UnkSetBit9(int Index)
{
    if ( unk_98 > Index && Index >= 0 )
    {
        unk_94[Index].unk_28 |= 0x200;
    }
}

// Method at VA 0x109d19a0 taking a source and a target index: when the source is inside the array
// of 0x80-byte records at 0x94 (count at 0x98), the target is not negative and the method at VA
// 0x109d09c0 makes room for it, copies the source record over the target record, and when the
// source index is 0 stores 1.0 in the float at 0x30 of the target. The class, member and method
// names are invented; the offsets and the address are the binary's.

struct UnkType_109d19a0_Record
{
    unsigned char unk_00[0x30];
    float unk_30;
    unsigned char unk_34[0x80 - 0x34];
};

class UnkType_109d19a0
{
public:
    void Unk_109d19a0(int Source, int Target);
    int Unk_109d09c0(int Index);

private:
    unsigned char unk_00[0x94];
    UnkType_109d19a0_Record* unk_94;
    int unk_98;
};

// UnkType_109d19a0::Unk_109d19a0
void UnkType_109d19a0::Unk_109d19a0(int Source, int Target)
{
    if ( Source >= 0 && Source < unk_98 && Target >= 0 && Unk_109d09c0(Target) )
    {
        unk_94[Target] = unk_94[Source];
        if ( Source == 0 )
        {
            unk_94[Target].unk_30 = 1.0f;
        }
    }
}

// Method at VA 0x109d1af0: for an index within the 128-byte entry array at 0x94 (count at 0x98),
// reads the byte at 0x44 of that entry as a second index and, when it is within the pointer array
// at 0x78 (count at 0x7c) and the pointer there is set, returns it; otherwise returns the value at
// 0x210 of the object virtual slot 34 (vtable offset 0x88) returns. The class, member and method
// names are invented; the offsets, the sizes and the slot are the binary's.

class UnkType_109d1af0_Entry
{
public:
    unsigned char unk_00[0x44];
    unsigned char unk_44;
    unsigned char unk_45[0x80 - 0x45];
};

class UnkType_109d1af0_Default
{
public:
    unsigned char unk_000[0x210];
    void* unk_210;
};

class UnkType_109d1af0
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual UnkType_109d1af0_Default* VirtualSlot34();

    void* Unk_109d1af0(int Index);

private:
    unsigned char unk_04[0x74];
    void** unk_78;
    int unk_7c;
    unsigned char unk_80[0x14];
    UnkType_109d1af0_Entry* unk_94;
    int unk_98;
};

// UnkType_109d1af0::Unk_109d1af0
void* UnkType_109d1af0::Unk_109d1af0(int Index)
{
    if ( Index >= 0 && Index < unk_98 )
    {
        int Slot = unk_94[Index].unk_44;
        if ( Slot > -1 && unk_7c > Slot && unk_78[Slot] )
        {
            return unk_78[Slot];
        }
        return VirtualSlot34()->unk_210;
    }
    return VirtualSlot34()->unk_210;
}

// File offset 0xd54a0, VA 0x109d54a0: it stores its float argument at offset 0xc of element i of
// the array at offset 0x94, when i is in range. The class and method names are invented; the offset
// and the bytes are the binary's.

struct UnkType_109d54a0_Elem
{
    unsigned char unk_00[0x0c];     // not read by these functions
    float unk_0c;
    unsigned char unk_10[0x8];      // not read by these functions
    float unk_18;
    unsigned char unk_1c[0xc];      // not read by these functions
    int unk_28;
    unsigned char unk_2c[0x54];     // not read by these functions
};

class UnkType_109d54a0
{
public:
    void UnkSetAt0c(int Index, float Value);

private:
    unsigned char unk_00[0x94];     // not read by these functions
    UnkType_109d54a0_Elem *unk_94;
    int unk_98;
};

// UnkType_109d54a0::UnkSetAt0c
void UnkType_109d54a0::UnkSetAt0c(int Index, float Value)
{
    if ( Index >= 0 && Index < unk_98 )
    {
        unk_94[Index].unk_0c = Value;
    }
}

// File offset 0xd55d0, VA 0x109d55d0: it stores its float argument at offset 0x18 of element i of
// the array at offset 0x94, when i is in range. The class and method names are invented; the offset
// and the bytes are the binary's.

struct UnkType_109d55d0_Elem
{
    unsigned char unk_00[0x0c];     // not read by these functions
    float unk_0c;
    unsigned char unk_10[0x8];      // not read by these functions
    float unk_18;
    unsigned char unk_1c[0xc];      // not read by these functions
    int unk_28;
    unsigned char unk_2c[0x54];     // not read by these functions
};

class UnkType_109d55d0
{
public:
    void UnkSetAt18(int Index, float Value);

private:
    unsigned char unk_00[0x94];     // not read by these functions
    UnkType_109d55d0_Elem *unk_94;
    int unk_98;
};

// UnkType_109d55d0::UnkSetAt18
void UnkType_109d55d0::UnkSetAt18(int Index, float Value)
{
    if ( Index >= 0 && Index < unk_98 )
    {
        unk_94[Index].unk_18 = Value;
    }
}

// File offset 0xd7300, VA 0x109d7300: it returns the word at offset 0xc of the element at the index
// in its second argument of the array that the pointer at offset 0x1c of its first argument
// designates, or 0 for a null first argument. The class, struct and method names are invented; the
// offset and the bytes are the binary's.

struct UnkType_109d7300_Elem
{
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0c;
};

struct UnkType_109d7300_Obj
{
    unsigned char unk_00[0x1c];     // not read by this function
    UnkType_109d7300_Elem *unk_1c;
};

class UnkType_109d7300
{
public:
    int UnkGetElement(const UnkType_109d7300_Obj *Obj, int Index) const;
};

// UnkType_109d7300::UnkGetElement
int UnkType_109d7300::UnkGetElement(const UnkType_109d7300_Obj *Obj, int Index) const
{
    if ( Obj != 0 )
    {
        return Obj->unk_1c[Index].unk_0c;
    }
    return 0;
}

// File offset 0xe88c0, VA 0x109e88c0: it sets the words of this object at offsets 0 to 0x14, 0x1c
// to 0x28 and 0x30 to 0x44 to zero, the word at 0x18 to 30.0, the byte at 0x2c to zero, and returns
// this object. The class and method names are invented; the offset and the bytes are the binary's.

class UnkType_109e88c0
{
public:
    UnkType_109e88c0 *UnkClear();

private:
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0c;
    int unk_10;
    int unk_14;
    float unk_18;
    int unk_1c;
    int unk_20;
    int unk_24;
    int unk_28;
    unsigned char unk_2c;
    int unk_30;
    int unk_34;
    int unk_38;
    int unk_3c;
    int unk_40;
    int unk_44;
};

// UnkType_109e88c0::UnkClear
UnkType_109e88c0 *UnkType_109e88c0::UnkClear()
{
    unk_00 = 0;
    unk_04 = 0;
    unk_08 = 0;
    unk_0c = 0;
    unk_10 = 0;
    unk_14 = 0;
    unk_18 = 30.0f;
    unk_1c = 0;
    unk_20 = 0;
    unk_24 = 0;
    unk_28 = 0;
    unk_2c = 0;
    unk_30 = 0;
    unk_34 = 0;
    unk_38 = 0;
    unk_3c = 0;
    unk_40 = 0;
    unk_44 = 0;
    return this;
}
