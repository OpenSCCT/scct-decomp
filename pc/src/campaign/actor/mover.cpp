// mover.cpp -- virtual function 52 of AMover.

// File offset 0xaf7e0, VA 0x109af7e0: it returns the array at offset 0x41c when its argument is
// nonzero or when one of its four words is nonzero, and 0 otherwise. The class and method names are
// invented; the offset and the bytes are the binary's.

class UnkType_109af7e0
{
public:
    int *UnkFindNonZero(unsigned char Flag);

private:
    unsigned char unk_00[0x41c];    // not read by this function
    int unk_41c[4];
};

// UnkType_109af7e0::UnkFindNonZero
int *UnkType_109af7e0::UnkFindNonZero(unsigned char Flag)
{
    if ( Flag != 0 )
    {
        return unk_41c;
    }
    for ( int i = 0; i < 4; ++i )
    {
        if ( unk_41c[i] != 0 )
        {
            return unk_41c;
        }
    }
    return 0;
}

// File offset 0xaf820, VA 0x109af820: it returns by value the 12-byte value at offset 0xe8 of the
// object at offset 0x44c, or of its own object when that pointer is null. It pops one more argument
// it never reads. The class, method and member names are invented; the offset and the bytes are the
// binary's.

struct UnkType_109af820_Triple
{
    int unk_0;
    int unk_4;
    int unk_8;
};

class UnkType_109af820
{
public:
    unsigned char unk_0[0xe8];
    UnkType_109af820_Triple unk_e8;
    unsigned char unk_f4[0x44c - 0xf4];
    UnkType_109af820* unk_44c;

    UnkType_109af820_Triple Unk_109af820(int Unused) const;
};

// UnkType_109af820::Unk_109af820
UnkType_109af820_Triple UnkType_109af820::Unk_109af820(int Unused) const
{
    if ( unk_44c )
    {
        return unk_44c->unk_e8;
    }
    return unk_e8;
}

// File offset 0xaf8d0, VA 0x109af8d0: it copies the block at offset 0xe8 to offset 0x3cc and the
// block at offset 0xf4 to offset 0x3f0. The class and method names are invented; the offset and the
// bytes are the binary's.

struct UnkType_109af8d0_Triple
{
    int unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_109af8d0
{
public:
    void UnkCopyVecs();

private:
    unsigned char unk_00[0xe8];     // not read by this function
    UnkType_109af8d0_Triple unk_e8;
    UnkType_109af8d0_Triple unk_f4;
    unsigned char unk_100[0x2cc];   // not read by this function
    UnkType_109af8d0_Triple unk_3cc;
    unsigned char unk_3d8[0x18];    // not read by this function
    UnkType_109af8d0_Triple unk_3f0;
};

// UnkType_109af8d0::UnkCopyVecs
void UnkType_109af8d0::UnkCopyVecs()
{
    unk_3cc = unk_e8;
    unk_3f0 = unk_f4;
}

// File offset 0xb0320, VA 0x109b0320: it returns 1 when the word at offset 0x430 is nonzero, and 0
// otherwise. The class and method names are invented; the offset and the bytes are the binary's.

class UnkType_109b0320
{
public:
    int UnkHas430() const;

private:
    unsigned char unk_00[0x430];    // not read by this function
    int unk_430;
};

// UnkType_109b0320::UnkHas430
int UnkType_109b0320::UnkHas430() const
{
    return unk_430 != 0;
}

// File offset 0x192cc0, VA 0x10a92cc0: guess: passes its argument on by the mode byte at offset
// 0x4c (mode 2 to virtual slot 87, mode 5 to the method at VA 0x10a7fb50, mode 6 to the method at
// VA 0x10a928f0), then, when its object at 0x288 has a non-zero low word at 0x28, 0x2c or 0x30 and
// the flag at bit 24 of 0x2c is clear, to its method at VA 0x10a8b6c0. The class, member, parameter
// and callee names are invented; the offset and the bytes are the binary's.

class UnkType_10a92cc0_Target
{
public:
    unsigned char unk_0[0x28];
    int unk_28;
    int unk_2c;
    int unk_30;
};

class UnkType_10a92cc0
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
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual void VirtualSlot87(float Value, int Flag);

    unsigned char unk_4[0x2c - 0x4];
    unsigned int unk_2c_0 : 24;
    unsigned int unk_2c_24 : 1;
    unsigned char unk_30[0x4c - 0x30];
    unsigned char unk_4c;
    unsigned char unk_4d[0x288 - 0x4d];
    UnkType_10a92cc0_Target* unk_288;

    void Unk_10a92cc0(float Value);
    void Unk_10a7fb50(float Value);
    void Unk_10a928f0(float Value);
    void Unk_10a8b6c0(float Value);
};

// UnkType_10a92cc0::Unk_10a92cc0
void UnkType_10a92cc0::Unk_10a92cc0(float Value)
{
    switch ( unk_4c )
    {
    case 2:
        VirtualSlot87(Value, 0);
        break;
    case 5:
        Unk_10a7fb50(Value);
        break;
    case 6:
        Unk_10a928f0(Value);
        break;
    }
    if ( unk_288
        && ((unk_288->unk_28 & 0xffff) || (unk_288->unk_2c & 0xffff) || (unk_288->unk_30 & 0xffff))
        && !unk_2c_24 )
    {
        Unk_10a8b6c0(Value);
    }
}
