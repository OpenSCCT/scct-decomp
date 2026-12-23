// unidentified_accessors.cpp -- one-line accessors of unnamed classes.

// Set, clear and read the byte flag at offset 0xb8, from the functions at VA 0x10d7d6d0-0x10d7d6f0.
// The class and method names are invented; the offset is the binary's.

class UnkType_10d7d6d0
{
public:
    void SetUnkB8();
    void ClearUnkB8();
    unsigned char GetUnkB8();

private:
    unsigned char unk_00[0xb8];     // not read by any function in this unit
    unsigned char unk_b8;
};

// UnkType_10d7d6d0::SetUnkB8
void UnkType_10d7d6d0::SetUnkB8()
{
    unk_b8 = 1;
}

// UnkType_10d7d6d0::ClearUnkB8
void UnkType_10d7d6d0::ClearUnkB8()
{
    unk_b8 = 0;
}

// UnkType_10d7d6d0::GetUnkB8
unsigned char UnkType_10d7d6d0::GetUnkB8()
{
    return unk_b8;
}

// Getters for the byte at offset 0x24 and the word at 0x20. The class and method names are
// invented; the offsets are the binary's.

class UnkType_10da2420
{
public:
    unsigned char GetUnk24();
    int GetUnk20();

private:
    unsigned char unk_00[0x20];    // not read by any function in this unit
    int unk_20;
    unsigned char unk_24;
};

// UnkType_10da2420::GetUnk24
unsigned char UnkType_10da2420::GetUnk24()
{
    return unk_24;
}

// UnkType_10da2420::GetUnk20
int UnkType_10da2420::GetUnk20()
{
    return unk_20;
}

// Returns the 16-bit field at offset 4. The class and method names are invented; the offset is the
// binary's.

class UnkType_10da4730
{
public:
    unsigned short GetUnk04();

private:
    unsigned char unk_00[0x4];    // not read by any function in this unit
    unsigned short unk_04;
};

// UnkType_10da4730::GetUnk04
unsigned short UnkType_10da4730::GetUnk04()
{
    return unk_04;
}

// Sets the byte flag at offset 4. The class and method names are invented; the offset is the
// binary's.

class UnkType_10da4810
{
public:
    void SetUnk04();

private:
    unsigned char unk_00[0x4];    // not read by any function in this unit
    unsigned char unk_04;
};

// UnkType_10da4810::SetUnk04
void UnkType_10da4810::SetUnk04()
{
    unk_04 = 1;
}

// Returns the word at offset 4. The class and method names are invented; the offset is the
// binary's.

class UnkType_10da7440
{
public:
    int GetUnk04();

private:
    unsigned char unk_00[0x4];    // not read by any function in this unit
    int unk_04;
};

// UnkType_10da7440::GetUnk04
int UnkType_10da7440::GetUnk04()
{
    return unk_04;
}

// Getters for the bytes at offsets 5 and 4. The class and method names are invented; the offsets
// are the binary's.

class UnkType_10da78e0
{
public:
    unsigned char GetUnk05();
    unsigned char GetUnk04();

private:
    unsigned char unk_00[0x4];    // not read by any function in this unit
    unsigned char unk_04;
    unsigned char unk_05;
};

// UnkType_10da78e0::GetUnk05
unsigned char UnkType_10da78e0::GetUnk05()
{
    return unk_05;
}

// UnkType_10da78e0::GetUnk04
unsigned char UnkType_10da78e0::GetUnk04()
{
    return unk_04;
}

// Set and get the byte at offset 0x14. The word getter before them, at VA 0x10db77e0, is matched
// elsewhere. The class and method names are invented; the offset is the binary's.

class UnkType_10db77f0
{
public:
    void SetUnk14(unsigned char Value);
    unsigned char GetUnk14();

private:
    unsigned char unk_00[0x14];    // not read by any function in this unit
    unsigned char unk_14;
};

// UnkType_10db77f0::SetUnk14
void UnkType_10db77f0::SetUnk14(unsigned char Value)
{
    unk_14 = Value;
}

// UnkType_10db77f0::GetUnk14
unsigned char UnkType_10db77f0::GetUnk14()
{
    return unk_14;
}

// Methods on two leading byte fields of one class, from the functions at VA 0x10dbbd90-0x10dbbdc0.
// The class and method names are invented; the offsets are the binary's.

class UnkType_10dbbd90
{
public:
    unsigned char GetUnk01();
    unsigned char GetUnk00();
    void SetUnk00();
    unsigned char AlwaysTrue();

private:
    unsigned char unk_00;
    unsigned char unk_01;
};

// UnkType_10dbbd90::GetUnk01
unsigned char UnkType_10dbbd90::GetUnk01()
{
    return unk_01;
}

// UnkType_10dbbd90::GetUnk00
unsigned char UnkType_10dbbd90::GetUnk00()
{
    return unk_00;
}

// UnkType_10dbbd90::SetUnk00
//
// Sets the byte at offset 0 to 1.
void UnkType_10dbbd90::SetUnk00()
{
    unk_00 = 1;
}

// UnkType_10dbbd90::AlwaysTrue
//
// guess: a member of this class, from its place beside the others; it returns 1 and reads nothing.
unsigned char UnkType_10dbbd90::AlwaysTrue()
{
    return 1;
}

// Getters for three 16-bit fields at offsets 4, 6 and 8, from the functions at VA 0x10dc8070,
// 0x10dc8080 and 0x10dc80a0. The word getter between them, at VA 0x10dc8090, is matched elsewhere.
// The class and method names are invented; the offsets are the binary's.

class UnkType_10dc8070
{
public:
    unsigned short GetUnk04();
    unsigned short GetUnk06();
    unsigned short GetUnk08();

private:
    unsigned char unk_00[4];        // not read by any function in this unit
    unsigned short unk_04;
    unsigned short unk_06;
    unsigned short unk_08;
};

// UnkType_10dc8070::GetUnk04
unsigned short UnkType_10dc8070::GetUnk04()
{
    return unk_04;
}

// UnkType_10dc8070::GetUnk06
unsigned short UnkType_10dc8070::GetUnk06()
{
    return unk_06;
}

// UnkType_10dc8070::GetUnk08
unsigned short UnkType_10dc8070::GetUnk08()
{
    return unk_08;
}

// Returns the float at offset 0x28. The class and method names are invented; the offset is the
// binary's.

class UnkType_10dc8670
{
public:
    float GetUnk28();

private:
    unsigned char unk_00[0x28];    // not read by any function in this unit
    float unk_28;
};

// UnkType_10dc8670::GetUnk28
float UnkType_10dc8670::GetUnk28()
{
    return unk_28;
}

// Decrements the counter at offset 0xc. The class and method names are invented; the offset is the
// binary's.

class UnkType_10dcde80
{
public:
    void DecrementUnk0c();

private:
    unsigned char unk_00[0xc];    // not read by any function in this unit
    int unk_0c;
};

// UnkType_10dcde80::DecrementUnk0c
void UnkType_10dcde80::DecrementUnk0c()
{
    unk_0c--;
}

// A counter at offset 0x1c, raised and lowered by two methods. The class and method names are
// invented; the offsets are the binary's.

class UnkType_10dd2770
{
public:
    void IncrementUnk1c();
    void DecrementUnk1c();

private:
    unsigned char unk_00[0x1c];     // not read by any function in this unit
    int unk_1c;
};

// UnkType_10dd2770::IncrementUnk1c
void UnkType_10dd2770::IncrementUnk1c()
{
    unk_1c++;
}

// UnkType_10dd2770::DecrementUnk1c
void UnkType_10dd2770::DecrementUnk1c()
{
    unk_1c--;
}

// The low three bits of the byte at offset 0xa, and set and get the byte at 0x18. The class and
// method names are invented; the offsets and the mask are the binary's.

class UnkType_10de05b0
{
public:
    int GetUnk0aLowBits();
    void SetUnk18(unsigned char Value);
    unsigned char GetUnk18();

private:
    unsigned char unk_00[0xa];    // not read by any function in this unit
    unsigned char unk_0a;         // only its low three bits are read
    unsigned char unk_0b[0xd];    // not read by any function in this unit
    unsigned char unk_18;
};

// UnkType_10de05b0::GetUnk0aLowBits
int UnkType_10de05b0::GetUnk0aLowBits()
{
    return unk_0a & 7;
}

// UnkType_10de05b0::SetUnk18
void UnkType_10de05b0::SetUnk18(unsigned char Value)
{
    unk_18 = Value;
}

// UnkType_10de05b0::GetUnk18
unsigned char UnkType_10de05b0::GetUnk18()
{
    return unk_18;
}

// Set and get the word at offset 0xac, and a method that returns 0x10. The class and method names
// are invented; the offset and the constant are the binary's.

class UnkType_10de0670
{
public:
    void SetUnkAc(int Value);
    int GetUnkAc();
    unsigned short GetConstant10();

private:
    unsigned char unk_00[0xac];    // not read by any function in this unit
    int unk_ac;
};

// UnkType_10de0670::SetUnkAc
void UnkType_10de0670::SetUnkAc(int Value)
{
    unk_ac = Value;
}

// UnkType_10de0670::GetUnkAc
int UnkType_10de0670::GetUnkAc()
{
    return unk_ac;
}

// UnkType_10de0670::GetConstant10
//
// guess: a member of this class, from its place beside the others; it returns the 16-bit constant
// 0x10 and reads nothing.
unsigned short UnkType_10de0670::GetConstant10()
{
    return 0x10;
}

// A 16-bit counter at offset 0xc0, raised by one method and read by the next. The class and method
// names are invented; the offset is the binary's.

class UnkType_10de0aa0
{
public:
    void IncrementUnkC0();
    unsigned short GetUnkC0();

private:
    unsigned char unk_00[0xc0];    // not read by any function in this unit
    unsigned short unk_c0;
};

// UnkType_10de0aa0::IncrementUnkC0
void UnkType_10de0aa0::IncrementUnkC0()
{
    unk_c0++;
}

// UnkType_10de0aa0::GetUnkC0
unsigned short UnkType_10de0aa0::GetUnkC0()
{
    return unk_c0;
}

// Set and clear the byte flag at offset 0, from the functions at VA 0x10df5670 and 0x10df5680. The
// class and method names are invented; the offset is the binary's.

class UnkType_10df5670
{
public:
    void SetUnk00();
    void ClearUnk00();

private:
    unsigned char unk_00;
};

// UnkType_10df5670::SetUnk00
void UnkType_10df5670::SetUnk00()
{
    unk_00 = 1;
}

// UnkType_10df5670::ClearUnk00
void UnkType_10df5670::ClearUnk00()
{
    unk_00 = 0;
}

// Set and clear the byte flag at offset 6, from the functions at VA 0x10df5690 and 0x10df56a0. Both
// callers of the setter (VA 0x10df1d50 and 0x10df2180) first store a word at offset 0 of the same
// object. The class and method names are invented; the offsets are the binary's.

class UnkType_10df5690
{
public:
    unsigned char SetUnk06();
    void ClearUnk06();

private:
    int unk_00;                 // stored by both callers of SetUnk06
    unsigned char unk_04[2];    // not read by any function in this unit
    unsigned char unk_06;
};

// UnkType_10df5690::SetUnk06
//
// Sets the flag and returns 1: the retail code stores it from AL, the return register.
unsigned char UnkType_10df5690::SetUnk06()
{
    unk_06 = 1;
    return 1;
}

// UnkType_10df5690::ClearUnk06
void UnkType_10df5690::ClearUnk06()
{
    unk_06 = 0;
}
