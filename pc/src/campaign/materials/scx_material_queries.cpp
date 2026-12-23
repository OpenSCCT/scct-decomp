// scx_material_queries.cpp -- virtual function 37 of USCX_canvas_material.

// Returns 1 when the byte at offset 0x8c of this is nonzero. File offset 0x110810, VA 0x10a10810.
// The class and method names are invented; the offset is the binary's.

class UnkType_10a10810
{
public:
    int TestUnk8CSet();

private:
    unsigned char unk_00[0x8c];     // not read by this function
    unsigned char unk_8c;
};

// UnkType_10a10810::TestUnk8CSet
int UnkType_10a10810::TestUnk8CSet()
{
    return unk_8c != 0;
}

// Returns 1 when the byte at offset 0x8c of this is zero. File offset 0x110820, VA 0x10a10820. The
// class and method names are invented; the offset is the binary's.

class UnkType_10a10820
{
public:
    int TestUnk8CClear();

private:
    unsigned char unk_00[0x8c];     // not read by this function
    unsigned char unk_8c;
};

// UnkType_10a10820::TestUnk8CClear
int UnkType_10a10820::TestUnk8CClear()
{
    return unk_8c == 0;
}

// Returns 1 when the dword at offset 0x50 of this is nonzero. File offset 0x1113e0, VA 0x10a113e0.
// The class and method names are invented; the offsets are the binary's.

class UnkType_10a113e0
{
public:
    int TestUnk50Set();

private:
    unsigned char unk_00[0x50];     // not read by this function
    int unk_50;
};

// UnkType_10a113e0::TestUnk50Set
int UnkType_10a113e0::TestUnk50Set()
{
    return unk_50 != 0;
}

// Returns bit 0 of the dword at offset 0x5c of this. File offset 0x1115a0, VA 0x10a115a0. The class
// and method names are invented; the offsets are the binary's.

class UnkType_10a115a0
{
public:
    int GetUnk5CBit0();

private:
    unsigned char unk_00[0x5c];     // not read by this function
    int unk_5c;
};

// UnkType_10a115a0::GetUnk5CBit0
int UnkType_10a115a0::GetUnk5CBit0()
{
    return unk_5c & 1;
}

// Returns bit 0 of the dword at offset 0x5c of this. File offset 0x1115d0, VA 0x10a115d0. The class
// and method names are invented; the offsets are the binary's.

class UnkType_10a115d0
{
public:
    int GetUnk5CBit0();

private:
    unsigned char unk_00[0x5c];     // not read by this function
    int unk_5c;
};

// UnkType_10a115d0::GetUnk5CBit0
int UnkType_10a115d0::GetUnk5CBit0()
{
    return unk_5c & 1;
}

// Returns 1 when the dword at offset 0x54 of this is nonzero. File offset 0x111a00, VA 0x10a11a00.
// The class and method names are invented; the offsets are the binary's.

class UnkType_10a11a00
{
public:
    int TestUnk54Set();

private:
    unsigned char unk_00[0x54];     // not read by this function
    int unk_54;
};

// UnkType_10a11a00::TestUnk54Set
int UnkType_10a11a00::TestUnk54Set()
{
    return unk_54 != 0;
}

// Returns 1 when the byte at offset 0x51 of this is zero. File offset 0x112820, VA 0x10a12820. The
// class and method names are invented; the offset is the binary's.

class UnkType_10a12820
{
public:
    int TestUnk51Clear();

private:
    unsigned char unk_00[0x51];     // not read by this function
    unsigned char unk_51;
};

// UnkType_10a12820::TestUnk51Clear
int UnkType_10a12820::TestUnk51Clear()
{
    return unk_51 == 0;
}

// Returns bit 0 of the dword at offset 0x4c of this. File offset 0x112de0, VA 0x10a12de0. The class
// and method names are invented; the offsets are the binary's.

class UnkType_10a12de0
{
public:
    int GetUnk4CBit0();

private:
    unsigned char unk_00[0x4c];     // not read by this function
    int unk_4c;
};

// UnkType_10a12de0::GetUnk4CBit0
int UnkType_10a12de0::GetUnk4CBit0()
{
    return unk_4c & 1;
}

// Returns the complement of bit 0 of the dword at offset 0x4c of this. File offset 0x112df0, VA
// 0x10a12df0. The class and method names are invented; the offsets are the binary's.

class UnkType_10a12df0
{
public:
    int GetUnk4CBit0Not();

private:
    unsigned char unk_00[0x4c];     // not read by this function
    int unk_4c;
};

// UnkType_10a12df0::GetUnk4CBit0Not
int UnkType_10a12df0::GetUnk4CBit0Not()
{
    return ( ~unk_4c ) & 1;
}

// Returns bit 0 of the dword at offset 0x4c of this. File offset 0x112e00, VA 0x10a12e00. The class
// and method names are invented; the offsets are the binary's.

class UnkType_10a12e00
{
public:
    int GetUnk4CBit0();

private:
    unsigned char unk_00[0x4c];     // not read by this function
    int unk_4c;
};

// UnkType_10a12e00::GetUnk4CBit0
int UnkType_10a12e00::GetUnk4CBit0()
{
    return unk_4c & 1;
}

// Returns 1 when the dword at offset 0x4c of this is nonzero. File offset 0x113080, VA 0x10a13080.
// The class and method names are invented; the offsets are the binary's.

class UnkType_10a13080
{
public:
    int TestUnk4CSet();

private:
    unsigned char unk_00[0x4c];     // not read by this function
    int unk_4c;
};

// UnkType_10a13080::TestUnk4CSet
int UnkType_10a13080::TestUnk4CSet()
{
    return unk_4c != 0;
}

// Returns 1 when the dword at offset 0x4c of this is nonzero. File offset 0x1132c0, VA 0x10a132c0.
// The class and method names are invented; the offsets are the binary's.

class UnkType_10a132c0
{
public:
    int TestUnk4CSet();

private:
    unsigned char unk_00[0x4c];     // not read by this function
    int unk_4c;
};

// UnkType_10a132c0::TestUnk4CSet
int UnkType_10a132c0::TestUnk4CSet()
{
    return unk_4c != 0;
}

// Returns 1 when the dword at offset 0x4c of this is nonzero. File offset 0x113500, VA 0x10a13500.
// The class and method names are invented; the offsets are the binary's.

class UnkType_10a13500
{
public:
    int TestUnk4CSet();

private:
    unsigned char unk_00[0x4c];     // not read by this function
    int unk_4c;
};

// UnkType_10a13500::TestUnk4CSet
int UnkType_10a13500::TestUnk4CSet()
{
    return unk_4c != 0;
}

// Method at VA 0x10a144f0: assigns the wide string "Combine material", in double quotes, to the
// object its argument refers to through the method at VA 0x10907a00, and returns true. It does not
// use this. The class and method names are invented; the string and the addresses are the binary's.

class UnkType_10a144f0_10907a00
{
public:
    void Unk_10907a00(const unsigned short* Text);
};

class UnkType_10a144f0
{
public:
    bool Unk_10a144f0(UnkType_10a144f0_10907a00& Out);
};

// UnkType_10a144f0::Unk_10a144f0
bool UnkType_10a144f0::Unk_10a144f0(UnkType_10a144f0_10907a00& Out)
{
    Out.Unk_10907a00(L"\"Combine material\"");
    return true;
}

// Method at VA 0x10a14710: assigns the wide string "Depth material", in double quotes, to the
// object its argument refers to through the method at VA 0x10907a00, and returns true. It does not
// use this. The class and method names are invented; the string and the addresses are the binary's.

class UnkType_10a14710_10907a00
{
public:
    void Unk_10907a00(const unsigned short* Text);
};

class UnkType_10a14710
{
public:
    bool Unk_10a14710(UnkType_10a14710_10907a00& Out);
};

// UnkType_10a14710::Unk_10a14710
bool UnkType_10a14710::Unk_10a14710(UnkType_10a14710_10907a00& Out)
{
    Out.Unk_10907a00(L"\"Depth material\"");
    return true;
}
