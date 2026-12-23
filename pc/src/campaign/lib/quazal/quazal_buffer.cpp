// quazal_buffer.cpp -- functions at file offsets 0x4cdd70 to 0x4ce260.

// File offset 0x4cdd70, VA 0x10dcdd70: it compares two objects that each hold a byte pointer at 0x8
// and a length at 0xc: they are equal when the lengths agree and the bytes do. The class, method
// and member names are invented; the offsets and the bytes are the binary's.

extern "C" int __cdecl memcmp(const void* First, const void* Second, unsigned int Count);
#pragma intrinsic(memcmp)

class UnkType_10dcdd70
{
public:
    bool Unk_10dcdd70(const UnkType_10dcdd70& Other) const;

    unsigned char unk_0[0x8];
    const unsigned char* unk_8;
    unsigned int unk_c;
};

// UnkType_10dcdd70::Unk_10dcdd70
bool UnkType_10dcdd70::Unk_10dcdd70(const UnkType_10dcdd70& Other) const
{
    if ( unk_c == Other.unk_c )
    {
        return memcmp(Other.unk_8, unk_8, unk_c) == 0;
    }
    return false;
}

// File offset 0x4ce030, VA 0x10dce030: the virtual destructor passes the result of the function at
// 0x10d8b460, called with the pointer at offset 8 and 1, to the function at 0x10d8b550 and then
// runs the base destructor at 0x10da4690. The class, function and member names are invented; the
// offset and the bytes are the binary's.

void* Unk_10d8b460(void* Block, int Kind);

void Unk_10d8b550(void* Block);

class UnkType_10dce030_Base
{
public:
    int unk_4;

    virtual ~UnkType_10dce030_Base();
};

class UnkType_10dce030 : public UnkType_10dce030_Base
{
public:
    void* unk_8;

    virtual ~UnkType_10dce030();
};

// UnkType_10dce030::~UnkType_10dce030
UnkType_10dce030::~UnkType_10dce030()
{
    Unk_10d8b550(Unk_10d8b460(unk_8, 1));
}

// File offset 0x4ce220, VA 0x10dce220: it calls the method at 0x10dce120 with the ints at offsets 8
// and 0xc of Other and -1, and returns this object. The class, method and parameter names are
// invented; the offset and the bytes are the binary's.

class UnkType_10dce220
{
public:
    int unk_0;
    int unk_4;
    int unk_8;
    int unk_c;

    void Unk_10dce120(int First, int Second, int Count);
    UnkType_10dce220& Unk_10dce220(const UnkType_10dce220& Other);
};

// UnkType_10dce220::Unk_10dce220
UnkType_10dce220& UnkType_10dce220::Unk_10dce220(const UnkType_10dce220& Other)
{
    Unk_10dce120(Other.unk_8, Other.unk_c, -1);
    return *this;
}

// File offset 0x4ce240, VA 0x10dce240: it calls the method at 0x10dce120 with the ints at offsets 8
// and 0xc of Other and -1, and returns this object; the same bytes as 0x4ce220. The class, method
// and parameter names are invented; the offset and the bytes are the binary's.

class UnkType_10dce240
{
public:
    int unk_0;
    int unk_4;
    int unk_8;
    int unk_c;

    void Unk_10dce120(int First, int Second, int Count);
    UnkType_10dce240& Unk_10dce240(const UnkType_10dce240& Other);
};

// UnkType_10dce240::Unk_10dce240
UnkType_10dce240& UnkType_10dce240::Unk_10dce240(const UnkType_10dce240& Other)
{
    Unk_10dce120(Other.unk_8, Other.unk_c, -1);
    return *this;
}

// File offset 0x4ce260, VA 0x10dce260: it stores the result of the method at 0x10dcdde0, called
// with the int at offset 0xc and Value, in a local byte and passes its address, 1 and -1 to the
// method at 0x10dce120. The class, method, member, variable and parameter names are invented; the
// offset and the bytes are the binary's.

class UnkType_10dce260
{
public:
    int unk_0;
    int unk_4;
    int unk_8;
    int unk_c;

    char Unk_10dcdde0(int First, int Second);
    void Unk_10dce120(const char* Data, int Size, int Count);
    void Unk_10dce260(int Value);
};

// UnkType_10dce260::Unk_10dce260
void UnkType_10dce260::Unk_10dce260(int Value)
{
    char Byte = Unk_10dcdde0(unk_c, Value);

    Unk_10dce120(&Byte, 1, -1);
}
