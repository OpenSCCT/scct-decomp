// vertex_streams.cpp -- functions at file offsets 0x67ed0 to 0x69b50.

// Destructor at VA 0x10967ed0 of a class whose vtable is at VA 0x110beeb8: calls the method at VA
// 0x10cd7a30, then runs the destructor of the base class whose vtable is at VA 0x110bee58, each of
// which calls that method again, before the base destructor at VA 0x10cdc460. The class and method
// names are invented; the addresses are the binary's.

class UnkType_10967ed0_Base
{
public:
    virtual ~UnkType_10967ed0_Base();
    void Unk_10cd7a30();
};

class UnkType_110bee58 : public UnkType_10967ed0_Base
{
public:
    virtual ~UnkType_110bee58()
    {
        Unk_10cd7a30();
    }
};

class UnkType_10967ed0 : public UnkType_110bee58
{
public:
    virtual ~UnkType_10967ed0();
};

// UnkType_10967ed0::~UnkType_10967ed0
UnkType_10967ed0::~UnkType_10967ed0()
{
    Unk_10cd7a30();
}

// Constructor at VA 0x10968430 of a class whose vtable is at VA 0x110beeb8: runs the base
// constructor at VA 0x10cd7930 and stores its three arguments at 0x2c, 0x30 and 0x34. The class and
// member names are invented; the offsets and the addresses are the binary's.

class UnkType_10968430_Base
{
public:
    UnkType_10968430_Base();
    virtual void VirtualSlot0();

private:
    unsigned char unk_04[0x28];
};

class UnkType_10968430 : public UnkType_10968430_Base
{
public:
    UnkType_10968430(int Arg0, int Arg1, int Arg2);
    virtual void VirtualSlot0();

private:
    int unk_2c;
    int unk_30;
    int unk_34;
};

// UnkType_10968430::UnkType_10968430
UnkType_10968430::UnkType_10968430(int Arg0, int Arg1, int Arg2)
: unk_2c(Arg0)
, unk_30(Arg1)
, unk_34(Arg2)
{
}

// Method at VA 0x10968460: passes its archive argument to the method at VA 0x10cd9030 of its base
// class, then serialises the values at 0x28 and 0x2c (four bytes each, through virtual slot 1 of
// the archive) and those at 0x30 and 0x34 (four bytes each, through the archive method at VA
// 0x10967df0). The class, member and method names are invented; the offsets, the sizes, the slot
// and the addresses are the binary's.

class UnkType_10968460_Archive
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1(void* Data, int Size);

    void Unk_10967df0(void* Data, int Size);
};

class UnkType_10968460_Base
{
public:
    void Unk_10cd9030(UnkType_10968460_Archive& Archive);

private:
    unsigned char unk_00[0x28];
};

class UnkType_10968460 : public UnkType_10968460_Base
{
public:
    void Unk_10968460(UnkType_10968460_Archive& Archive);

private:
    int unk_28;
    int unk_2c;
    float unk_30;
    float unk_34;
};

// UnkType_10968460::Unk_10968460
void UnkType_10968460::Unk_10968460(UnkType_10968460_Archive& Archive)
{
    Unk_10cd9030(Archive);
    Archive.VirtualSlot1(&unk_28, 4);
    Archive.VirtualSlot1(&unk_2c, 4);
    Archive.Unk_10967df0(&unk_30, 4);
    Archive.Unk_10967df0(&unk_34, 4);
}

// Method at VA 0x10969070: passes its archive argument to the method at VA 0x10cd9030, then
// serialises the value at 0x28 (four bytes, through virtual slot 1 of the archive) and the member
// at 0x2c (through the free function at VA 0x10968a30). The class, member and function names are
// invented; the offsets, the size, the slot and the addresses are the binary's.

class UnkType_10969070_Archive
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1(void* Data, int Size);
};

class UnkType_10969070_2c
{
public:
    int unk_00;
};

UnkType_10969070_Archive& Unk_10968a30(UnkType_10969070_Archive& Archive,
                                       UnkType_10969070_2c& Value);

class UnkType_10969070
{
public:
    void Unk_10969070(UnkType_10969070_Archive& Archive);
    void Unk_10cd9030(UnkType_10969070_Archive& Archive);

private:
    unsigned char unk_00[0x28];
    int unk_28;
    UnkType_10969070_2c unk_2c;
};

// UnkType_10969070::Unk_10969070
void UnkType_10969070::Unk_10969070(UnkType_10969070_Archive& Archive)
{
    Unk_10cd9030(Archive);
    Archive.VirtualSlot1(&unk_28, 4);
    Unk_10968a30(Archive, unk_2c);
}

// Constructor at VA 0x109690a0 of a class whose vtable is at VA 0x110bef68: runs the inline
// constructor of its base class, which runs the base constructor at VA 0x10cd7930 and sets the
// values at 0x2c, 0x30 and 0x34 to 12, 0 and 1; then clears the array member at 0x38. The class and
// member names are invented; the offsets, the constants and the addresses are the binary's.

class UnkType_109690a0_Base
{
public:
    UnkType_109690a0_Base();
    virtual void VirtualSlot0();

private:
    unsigned char unk_04[0x28];
};

class UnkType_10cd7930_0690a0 : public UnkType_109690a0_Base
{
public:
    UnkType_10cd7930_0690a0()
    : unk_2c(12)
    , unk_30(0)
    , unk_34(1)
    {
    }

    virtual void VirtualSlot0();

private:
    int unk_2c;
    int unk_30;
    int unk_34;
};

class UnkType_10cd7930_0690a0_Array
{
public:
    UnkType_10cd7930_0690a0_Array()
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

class UnkType_109690a0 : public UnkType_10cd7930_0690a0
{
public:
    UnkType_109690a0();
    virtual void VirtualSlot0();

private:
    UnkType_10cd7930_0690a0_Array unk_38;
};

// UnkType_109690a0::UnkType_109690a0
UnkType_109690a0::UnkType_109690a0()
{
}

// Method at VA 0x109690f0: serialises the object into the archive its argument refers to: first
// through the base class method at VA 0x10cd9030, then the values at 0x28 and 0x2c (four bytes
// each) through the archive's virtual slot 1 (vtable offset 0x04), the values at 0x30 and 0x34
// through the archive method at VA 0x10967df0, and the member at 0x38 through the free function at
// VA 0x10969150. The class, member and method names are invented; the offsets, the sizes and the
// addresses are the binary's.

class UnkType_109690f0_Archive
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1(void* Data, int Size);

    UnkType_109690f0_Archive& Unk_10967df0(void* Data, int Size);
};

class UnkType_109690f0_38
{
public:
    int unk_00;
};

UnkType_109690f0_Archive& Unk_10969150(UnkType_109690f0_Archive& Archive,
                                       UnkType_109690f0_38& Value);

class UnkType_109690f0_Base
{
public:
    void Unk_10cd9030(UnkType_109690f0_Archive& Archive);

private:
    unsigned char unk_00[0x28];
};

class UnkType_109690f0 : public UnkType_109690f0_Base
{
public:
    void Unk_109690f0(UnkType_109690f0_Archive& Archive);

private:
    int unk_28;
    int unk_2c;
    int unk_30;
    int unk_34;
    UnkType_109690f0_38 unk_38;
};

// UnkType_109690f0::Unk_109690f0
void UnkType_109690f0::Unk_109690f0(UnkType_109690f0_Archive& Archive)
{
    Unk_10cd9030(Archive);
    Archive.VirtualSlot1(&unk_28, 4);
    Archive.VirtualSlot1(&unk_2c, 4);
    Archive.Unk_10967df0(&unk_30, 4);
    Archive.Unk_10967df0(&unk_34, 4);
    Unk_10969150(Archive, unk_38);
}

// Constructor at VA 0x10969210: runs the base class constructor at VA 0x10cd7930, installs this
// class's vtable (VA 0x110befd0) and constructs the 12-byte member at 0x2c, whose inline
// constructor zeroes its three values. The class names are invented; the offsets and the addresses
// are the binary's.

class UnkType_1090ba70_069210
{
public:
    UnkType_1090ba70_069210()
    : unk_00(0)
    , unk_04(0)
    , unk_08(0)
    {
    }

private:
    int unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_10969210_10cd7930
{
public:
    UnkType_10969210_10cd7930();

    virtual void VirtualSlot0();

private:
    unsigned char unk_04[0x28];
};

class UnkType_10969210 : public UnkType_10969210_10cd7930
{
public:
    UnkType_10969210();

private:
    UnkType_1090ba70_069210 unk_2c;
};

// UnkType_10969210::UnkType_10969210
UnkType_10969210::UnkType_10969210()
{
}

// Constructor at VA 0x10969370 of a class whose vtable is at VA 0x110bf030: runs the inline
// constructor of its base class, which runs the base constructor at VA 0x10cd7930 and sets the
// values at 0x2c, 0x30 and 0x34 to 44, 0 and 4; then clears the array member at 0x38. The class and
// member names are invented; the offsets, the constants and the addresses are the binary's.

class UnkType_10969370_Base
{
public:
    UnkType_10969370_Base();
    virtual void VirtualSlot0();

private:
    unsigned char unk_04[0x28];
};

class UnkType_10cd7930_069370 : public UnkType_10969370_Base
{
public:
    UnkType_10cd7930_069370()
    : unk_2c(44)
    , unk_30(0)
    , unk_34(4)
    {
    }

    virtual void VirtualSlot0();

private:
    int unk_2c;
    int unk_30;
    int unk_34;
};

class UnkType_10cd7930_069370_Array
{
public:
    UnkType_10cd7930_069370_Array()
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

class UnkType_10969370 : public UnkType_10cd7930_069370
{
public:
    UnkType_10969370();
    virtual void VirtualSlot0();

private:
    UnkType_10cd7930_069370_Array unk_38;
};

// UnkType_10969370::UnkType_10969370
UnkType_10969370::UnkType_10969370()
{
}

// Method at VA 0x109693c0: serialises the object into the archive its argument refers to: first
// through the base class method at VA 0x10cd9030, then the values at 0x28 and 0x2c (four bytes
// each) through the archive's virtual slot 1 (vtable offset 0x04), the values at 0x30 and 0x34
// through the archive method at VA 0x10967df0, and the member at 0x38 through the free function at
// VA 0x10969420. The class, member and method names are invented; the offsets, the sizes and the
// addresses are the binary's.

class UnkType_109693c0_Archive
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1(void* Data, int Size);

    UnkType_109693c0_Archive& Unk_10967df0(void* Data, int Size);
};

class UnkType_109693c0_38
{
public:
    int unk_00;
};

UnkType_109693c0_Archive& Unk_10969420(UnkType_109693c0_Archive& Archive,
                                       UnkType_109693c0_38& Value);

class UnkType_109693c0_Base
{
public:
    void Unk_10cd9030(UnkType_109693c0_Archive& Archive);

private:
    unsigned char unk_00[0x28];
};

class UnkType_109693c0 : public UnkType_109693c0_Base
{
public:
    void Unk_109693c0(UnkType_109693c0_Archive& Archive);

private:
    int unk_28;
    int unk_2c;
    int unk_30;
    int unk_34;
    UnkType_109693c0_38 unk_38;
};

// UnkType_109693c0::Unk_109693c0
void UnkType_109693c0::Unk_109693c0(UnkType_109693c0_Archive& Archive)
{
    Unk_10cd9030(Archive);
    Archive.VirtualSlot1(&unk_28, 4);
    Archive.VirtualSlot1(&unk_2c, 4);
    Archive.Unk_10967df0(&unk_30, 4);
    Archive.Unk_10967df0(&unk_34, 4);
    Unk_10969420(Archive, unk_38);
}

// Constructor at VA 0x10969680 of a class whose vtable is at VA 0x110bf098: runs the inline
// constructor of its base class, which runs the base constructor at VA 0x10cd7930 and sets the
// values at 0x2c, 0x30 and 0x34 to 4, 0 and 2; then clears the array member at 0x38. The class and
// member names are invented; the offsets, the constants and the addresses are the binary's.

class UnkType_10969680_Base
{
public:
    UnkType_10969680_Base();
    virtual void VirtualSlot0();

private:
    unsigned char unk_04[0x28];
};

class UnkType_10cd7930_069680 : public UnkType_10969680_Base
{
public:
    UnkType_10cd7930_069680()
    : unk_2c(4)
    , unk_30(0)
    , unk_34(2)
    {
    }

    virtual void VirtualSlot0();

private:
    int unk_2c;
    int unk_30;
    int unk_34;
};

class UnkType_10cd7930_069680_Array
{
public:
    UnkType_10cd7930_069680_Array()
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

class UnkType_10969680 : public UnkType_10cd7930_069680
{
public:
    UnkType_10969680();
    virtual void VirtualSlot0();

private:
    UnkType_10cd7930_069680_Array unk_38;
};

// UnkType_10969680::UnkType_10969680
UnkType_10969680::UnkType_10969680()
{
}

// Method at VA 0x109696d0: serialises the object into the archive its argument refers to: first
// through the base class method at VA 0x10cd9030, then the values at 0x28 and 0x2c (four bytes
// each) through the archive's virtual slot 1 (vtable offset 0x04), the values at 0x30 and 0x34
// through the archive method at VA 0x10967df0, and the member at 0x38 through the free function at
// VA 0x10969730. The class, member and method names are invented; the offsets, the sizes and the
// addresses are the binary's.

class UnkType_109696d0_Archive
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1(void* Data, int Size);

    UnkType_109696d0_Archive& Unk_10967df0(void* Data, int Size);
};

class UnkType_109696d0_38
{
public:
    int unk_00;
};

UnkType_109696d0_Archive& Unk_10969730(UnkType_109696d0_Archive& Archive,
                                       UnkType_109696d0_38& Value);

class UnkType_109696d0_Base
{
public:
    void Unk_10cd9030(UnkType_109696d0_Archive& Archive);

private:
    unsigned char unk_00[0x28];
};

class UnkType_109696d0 : public UnkType_109696d0_Base
{
public:
    void Unk_109696d0(UnkType_109696d0_Archive& Archive);

private:
    int unk_28;
    int unk_2c;
    int unk_30;
    int unk_34;
    UnkType_109696d0_38 unk_38;
};

// UnkType_109696d0::Unk_109696d0
void UnkType_109696d0::Unk_109696d0(UnkType_109696d0_Archive& Archive)
{
    Unk_10cd9030(Archive);
    Archive.VirtualSlot1(&unk_28, 4);
    Archive.VirtualSlot1(&unk_2c, 4);
    Archive.Unk_10967df0(&unk_30, 4);
    Archive.Unk_10967df0(&unk_34, 4);
    Unk_10969730(Archive, unk_38);
}

// Constructor at VA 0x109698d0 of a class whose vtable is at VA 0x110bf100: runs the inline
// constructor of its base class, which runs the base constructor at VA 0x10cd7930 and sets the
// values at 0x2c, 0x30 and 0x34 to 8, 0 and 3; then clears the array member at 0x38. The class and
// member names are invented; the offsets, the constants and the addresses are the binary's.

class UnkType_109698d0_Base
{
public:
    UnkType_109698d0_Base();
    virtual void VirtualSlot0();

private:
    unsigned char unk_04[0x28];
};

class UnkType_10cd7930_0698d0 : public UnkType_109698d0_Base
{
public:
    UnkType_10cd7930_0698d0()
    : unk_2c(8)
    , unk_30(0)
    , unk_34(3)
    {
    }

    virtual void VirtualSlot0();

private:
    int unk_2c;
    int unk_30;
    int unk_34;
};

class UnkType_10cd7930_0698d0_Array
{
public:
    UnkType_10cd7930_0698d0_Array()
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

class UnkType_109698d0 : public UnkType_10cd7930_0698d0
{
public:
    UnkType_109698d0();
    virtual void VirtualSlot0();

private:
    UnkType_10cd7930_0698d0_Array unk_38;
};

// UnkType_109698d0::UnkType_109698d0
UnkType_109698d0::UnkType_109698d0()
{
}

// Method at VA 0x10969920: serialises the object into the archive its argument refers to: first
// through the base class method at VA 0x10cd9030, then the values at 0x28 and 0x2c (four bytes
// each) through the archive's virtual slot 1 (vtable offset 0x04), the values at 0x30 and 0x34
// through the archive method at VA 0x10967df0, and the member at 0x38 through the free function at
// VA 0x10969980. The class, member and method names are invented; the offsets, the sizes and the
// addresses are the binary's.

class UnkType_10969920_Archive
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1(void* Data, int Size);

    UnkType_10969920_Archive& Unk_10967df0(void* Data, int Size);
};

class UnkType_10969920_38
{
public:
    int unk_00;
};

UnkType_10969920_Archive& Unk_10969980(UnkType_10969920_Archive& Archive,
                                       UnkType_10969920_38& Value);

class UnkType_10969920_Base
{
public:
    void Unk_10cd9030(UnkType_10969920_Archive& Archive);

private:
    unsigned char unk_00[0x28];
};

class UnkType_10969920 : public UnkType_10969920_Base
{
public:
    void Unk_10969920(UnkType_10969920_Archive& Archive);

private:
    int unk_28;
    int unk_2c;
    int unk_30;
    int unk_34;
    UnkType_10969920_38 unk_38;
};

// UnkType_10969920::Unk_10969920
void UnkType_10969920::Unk_10969920(UnkType_10969920_Archive& Archive)
{
    Unk_10cd9030(Archive);
    Archive.VirtualSlot1(&unk_28, 4);
    Archive.VirtualSlot1(&unk_2c, 4);
    Archive.Unk_10967df0(&unk_30, 4);
    Archive.Unk_10967df0(&unk_34, 4);
    Unk_10969980(Archive, unk_38);
}

// Constructor at VA 0x10969b00 of a class whose vtable is at VA 0x110bf168: runs the inline
// constructor of its base class, which runs the base constructor at VA 0x10cd7930 and sets the
// values at 0x2c, 0x30 and 0x34 to 40, 0 and 5; then clears the array member at 0x38. The class and
// member names are invented; the offsets, the constants and the addresses are the binary's.

class UnkType_10969b00_Base
{
public:
    UnkType_10969b00_Base();
    virtual void VirtualSlot0();

private:
    unsigned char unk_04[0x28];
};

class UnkType_10cd7930_069b00 : public UnkType_10969b00_Base
{
public:
    UnkType_10cd7930_069b00()
    : unk_2c(40)
    , unk_30(0)
    , unk_34(5)
    {
    }

    virtual void VirtualSlot0();

private:
    int unk_2c;
    int unk_30;
    int unk_34;
};

class UnkType_10cd7930_069b00_Array
{
public:
    UnkType_10cd7930_069b00_Array()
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

class UnkType_10969b00 : public UnkType_10cd7930_069b00
{
public:
    UnkType_10969b00();
    virtual void VirtualSlot0();

private:
    UnkType_10cd7930_069b00_Array unk_38;
};

// UnkType_10969b00::UnkType_10969b00
UnkType_10969b00::UnkType_10969b00()
{
}

// Method at VA 0x10969b50: serialises the object into the archive its argument refers to: first
// through the base class method at VA 0x10cd9030, then the values at 0x28 and 0x2c (four bytes
// each) through the archive's virtual slot 1 (vtable offset 0x04), the values at 0x30 and 0x34
// through the archive method at VA 0x10967df0, and the member at 0x38 through the free function at
// VA 0x10969bb0. The class, member and method names are invented; the offsets, the sizes and the
// addresses are the binary's.

class UnkType_10969b50_Archive
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1(void* Data, int Size);

    UnkType_10969b50_Archive& Unk_10967df0(void* Data, int Size);
};

class UnkType_10969b50_38
{
public:
    int unk_00;
};

UnkType_10969b50_Archive& Unk_10969bb0(UnkType_10969b50_Archive& Archive,
                                       UnkType_10969b50_38& Value);

class UnkType_10969b50_Base
{
public:
    void Unk_10cd9030(UnkType_10969b50_Archive& Archive);

private:
    unsigned char unk_00[0x28];
};

class UnkType_10969b50 : public UnkType_10969b50_Base
{
public:
    void Unk_10969b50(UnkType_10969b50_Archive& Archive);

private:
    int unk_28;
    int unk_2c;
    int unk_30;
    int unk_34;
    UnkType_10969b50_38 unk_38;
};

// UnkType_10969b50::Unk_10969b50
void UnkType_10969b50::Unk_10969b50(UnkType_10969b50_Archive& Archive)
{
    Unk_10cd9030(Archive);
    Archive.VirtualSlot1(&unk_28, 4);
    Archive.VirtualSlot1(&unk_2c, 4);
    Archive.Unk_10967df0(&unk_30, 4);
    Archive.Unk_10967df0(&unk_34, 4);
    Unk_10969bb0(Archive, unk_38);
}
