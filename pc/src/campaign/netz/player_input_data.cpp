// player_input_data.cpp -- functions at file offsets 0x19d670 to 0x1a1840.

// File offset 0x19d670, VA 0x10a9d670: guess: passes its argument to six of its members (at offsets
// 0x48, 0x2f4, 0xaf0, 0x1550, 0x19d4 and 0x13f8, methods at VA 0x10ae69e0, 0x10b037b0, 0x10b02c70,
// 0x10b01030, 0x10b00180 and VA 0x10affc40) and returns true only when all of them succeed. Every
// member is called. The class, member, parameter and callee names are invented; the offset and the
// bytes are the binary's.

class UnkType_10a9d670_PartA
{
public:
    bool Unk_10ae69e0(void* Arg);
};

class UnkType_10a9d670_PartB
{
public:
    bool Unk_10b037b0(void* Arg);
};

class UnkType_10a9d670_PartC
{
public:
    bool Unk_10b02c70(void* Arg);
};

class UnkType_10a9d670_PartD
{
public:
    bool Unk_10b01030(void* Arg);
};

class UnkType_10a9d670_PartE
{
public:
    bool Unk_10b00180(void* Arg);
};

class UnkType_10a9d670_PartF
{
public:
    bool Unk_10affc40(void* Arg);
};

class UnkType_10a9d670
{
public:
    unsigned char unk_0[0x48];
    UnkType_10a9d670_PartA unk_48;
    unsigned char unk_49[0x2f4 - 0x49];
    UnkType_10a9d670_PartB unk_2f4;
    unsigned char unk_2f5[0xaf0 - 0x2f5];
    UnkType_10a9d670_PartC unk_af0;
    unsigned char unk_af1[0x13f8 - 0xaf1];
    UnkType_10a9d670_PartF unk_13f8;
    unsigned char unk_13f9[0x1550 - 0x13f9];
    UnkType_10a9d670_PartD unk_1550;
    unsigned char unk_1551[0x19d4 - 0x1551];
    UnkType_10a9d670_PartE unk_19d4;

    bool Unk_10a9d670(void* Arg);
};

// UnkType_10a9d670::Unk_10a9d670
bool UnkType_10a9d670::Unk_10a9d670(void* Arg)
{
    bool Result = true;
    Result &= unk_48.Unk_10ae69e0(Arg);
    Result &= unk_2f4.Unk_10b037b0(Arg);
    Result &= unk_af0.Unk_10b02c70(Arg);
    Result &= unk_1550.Unk_10b01030(Arg);
    Result &= unk_19d4.Unk_10b00180(Arg);
    Result &= unk_13f8.Unk_10affc40(Arg);
    return Result;
}

// File offset 0x19d8d0, VA 0x10a9d8d0: for every index from its second argument to its third it
// reads two integers through its first argument's method at VA 0x10d9df90, the first preset to -1,
// and passes the argument, the first integer and the index to its own method at VA 0x10b02b60. The
// class, method and member names are invented; the offset and the bytes are the binary's.

class UnkType_10a9d8d0_Reader
{
public:
    void Unk_10d9df90(int* Value);
};

class UnkType_10a9d8d0
{
public:
    void Unk_10b02b60(UnkType_10a9d8d0_Reader* Reader, int Value, unsigned int Index);
    void Unk_10a9d8d0(UnkType_10a9d8d0_Reader* Reader, unsigned int First, unsigned int Last);
};

// UnkType_10a9d8d0::Unk_10a9d8d0
void UnkType_10a9d8d0::Unk_10a9d8d0(UnkType_10a9d8d0_Reader* Reader, unsigned int First,
    unsigned int Last)
{
    for ( unsigned int i = First; i <= Last; i++ )
    {
        int Value = -1;
        int Other;
        Reader->Unk_10d9df90(&Value);
        Reader->Unk_10d9df90(&Other);
        Unk_10b02b60(Reader, Value, i);
    }
}

// File offset 0x19da30, VA 0x10a9da30: for every index from its second argument to its third it
// reads two integers through its first argument's method at VA 0x10d9df90, the first preset to -1,
// and passes the argument, the first integer and the index to its own method at VA 0x10b00fa0. The
// class, method and member names are invented; the offset and the bytes are the binary's.

class UnkType_10a9da30_Reader
{
public:
    void Unk_10d9df90(int* Value);
};

class UnkType_10a9da30
{
public:
    void Unk_10b00fa0(UnkType_10a9da30_Reader* Reader, int Value, unsigned int Index);
    void Unk_10a9da30(UnkType_10a9da30_Reader* Reader, unsigned int First, unsigned int Last);
};

// UnkType_10a9da30::Unk_10a9da30
void UnkType_10a9da30::Unk_10a9da30(UnkType_10a9da30_Reader* Reader, unsigned int First,
    unsigned int Last)
{
    for ( unsigned int i = First; i <= Last; i++ )
    {
        int Value = -1;
        int Other;
        Reader->Unk_10d9df90(&Value);
        Reader->Unk_10d9df90(&Other);
        Unk_10b00fa0(Reader, Value, i);
    }
}

// File offset 0x19deb0, VA 0x10a9deb0: guess: passes its three arguments to six of its members (at
// offsets 0x48, 0x2f4, 0xaf0, 0x1550, 0x19d4 and 0x13f8, methods at VA 0x10a9d730, 0x10a9d7d0,
// 0x10a9d880, 0x10a9d9e0, 0x10a9da90 and 0x10a9d930). The class, member, parameter and callee names
// are invented; the offset and the bytes are the binary's.

class UnkType_10a9deb0_PartA
{
public:
    void Unk_10a9d730(void* First, void* Second, void* Third);
};

class UnkType_10a9deb0_PartB
{
public:
    void Unk_10a9d7d0(void* First, void* Second, void* Third);
};

class UnkType_10a9deb0_PartC
{
public:
    void Unk_10a9d880(void* First, void* Second, void* Third);
};

class UnkType_10a9deb0_PartD
{
public:
    void Unk_10a9d9e0(void* First, void* Second, void* Third);
};

class UnkType_10a9deb0_PartE
{
public:
    void Unk_10a9da90(void* First, void* Second, void* Third);
};

class UnkType_10a9deb0_PartF
{
public:
    void Unk_10a9d930(void* First, void* Second, void* Third);
};

class UnkType_10a9deb0
{
public:
    unsigned char unk_0[0x48];
    UnkType_10a9deb0_PartA unk_48;
    unsigned char unk_49[0x2f4 - 0x49];
    UnkType_10a9deb0_PartB unk_2f4;
    unsigned char unk_2f5[0xaf0 - 0x2f5];
    UnkType_10a9deb0_PartC unk_af0;
    unsigned char unk_af1[0x13f8 - 0xaf1];
    UnkType_10a9deb0_PartF unk_13f8;
    unsigned char unk_13f9[0x1550 - 0x13f9];
    UnkType_10a9deb0_PartD unk_1550;
    unsigned char unk_1551[0x19d4 - 0x1551];
    UnkType_10a9deb0_PartE unk_19d4;

    void Unk_10a9deb0(void* First, void* Second, void* Third);
};

// UnkType_10a9deb0::Unk_10a9deb0
void UnkType_10a9deb0::Unk_10a9deb0(void* First, void* Second, void* Third)
{
    unk_48.Unk_10a9d730(First, Second, Third);
    unk_2f4.Unk_10a9d7d0(First, Second, Third);
    unk_af0.Unk_10a9d880(First, Second, Third);
    unk_1550.Unk_10a9d9e0(First, Second, Third);
    unk_19d4.Unk_10a9da90(First, Second, Third);
    unk_13f8.Unk_10a9d930(First, Second, Third);
}

// File offset 0x19e280, VA 0x10a9e280: it passes each of the six 0x154-byte members at offsets 0x4,
// 0x158, 0x2ac, 0x400, 0x554 and 0x6a8 to its argument's method at VA 0x10d9e050. The class, method
// and member names are invented; the offset and the bytes are the binary's.

struct UnkType_10a9e280_Element
{
    unsigned char unk_0[0x154];
};

class UnkType_10a9e280_Reader
{
public:
    void Unk_10d9e050(UnkType_10a9e280_Element* Element);
};

class UnkType_10a9e280
{
public:
    unsigned char unk_0[0x4];
    UnkType_10a9e280_Element unk_4;
    UnkType_10a9e280_Element unk_158;
    UnkType_10a9e280_Element unk_2ac;
    UnkType_10a9e280_Element unk_400;
    UnkType_10a9e280_Element unk_554;
    UnkType_10a9e280_Element unk_6a8;

    void Unk_10a9e280(UnkType_10a9e280_Reader* Reader);
};

// UnkType_10a9e280::Unk_10a9e280
void UnkType_10a9e280::Unk_10a9e280(UnkType_10a9e280_Reader* Reader)
{
    Reader->Unk_10d9e050(&unk_4);
    Reader->Unk_10d9e050(&unk_158);
    Reader->Unk_10d9e050(&unk_2ac);
    Reader->Unk_10d9e050(&unk_400);
    Reader->Unk_10d9e050(&unk_554);
    Reader->Unk_10d9e050(&unk_6a8);
}

// Copies the five dwords at the argument to the member at offset 0x90 of this. File offset
// 0x1a0c30, VA 0x10aa0c30. The class and method names are invented; the offsets are the binary's,
// and the block type is a guess.

class UnkBlock_10aa0c30
{
public:
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0c;
    int unk_10;
};

class UnkType_10aa0c30
{
public:
    void UnkMethod_10aa0c30(UnkBlock_10aa0c30 *Src);

private:
    unsigned char unk_00[0x90];     // not read by this function
    UnkBlock_10aa0c30 unk_90;
};

// UnkType_10aa0c30::UnkMethod_10aa0c30
void UnkType_10aa0c30::UnkMethod_10aa0c30(UnkBlock_10aa0c30 *Src)
{
    unk_90 = *Src;
}

// Copies the five dwords of the member at offset 0x90 of this to the argument. File offset
// 0x1a0c60, VA 0x10aa0c60. The class and method names are invented; the offsets are the binary's,
// and the block type is a guess.

class UnkBlock_10aa0c60
{
public:
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0c;
    int unk_10;
};

class UnkType_10aa0c60
{
public:
    void UnkMethod_10aa0c60(UnkBlock_10aa0c60 *Dst);

private:
    unsigned char unk_00[0x90];     // not read by this function
    UnkBlock_10aa0c60 unk_90;
};

// UnkType_10aa0c60::UnkMethod_10aa0c60
void UnkType_10aa0c60::UnkMethod_10aa0c60(UnkBlock_10aa0c60 *Dst)
{
    *Dst = unk_90;
}

// Returns the float at offset 0x19d8 of this. File offset 0x1a1830, VA 0x10aa1830. The class and
// method names are invented; the offsets are the binary's.

class UnkType_10aa1830
{
public:
    float GetUnk19D8();

private:
    unsigned char unk_00[0x19d8];   // not read by this function
    float unk_19d8;
};

// UnkType_10aa1830::GetUnk19D8
float UnkType_10aa1830::GetUnk19D8()
{
    return unk_19d8;
}

// Returns the float at offset 0x1b2c of this. File offset 0x1a1840, VA 0x10aa1840. The class and
// method names are invented; the offsets are the binary's.

class UnkType_10aa1840
{
public:
    float GetUnk1B2C();

private:
    unsigned char unk_00[0x1b2c];   // not read by this function
    float unk_1b2c;
};

// UnkType_10aa1840::GetUnk1B2C
float UnkType_10aa1840::GetUnk1B2C()
{
    return unk_1b2c;
}
