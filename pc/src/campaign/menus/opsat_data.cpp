// opsat_data.cpp -- functions at file offsets 0x22c7b0 to 0x22de00.

// File offset 0x22c7b0, VA 0x10b2c7b0: a three-way comparison of two objects: 0 when either is
// null, otherwise ordered by the byte at offset 0x3c (larger first) and then by the word at offset
// 0x40 (smaller first). It has no this pointer. The class, method and member names are invented;
// the offset and the bytes are the binary's.

class UnkType_10b2c7b0
{
public:
    unsigned char unk_0[0x3c];
    unsigned char unk_3c;
    unsigned char unk_3d[3];
    int unk_40;

    static int Unk_10b2c7b0(const UnkType_10b2c7b0* A, const UnkType_10b2c7b0* B);
};

// UnkType_10b2c7b0::Unk_10b2c7b0
int UnkType_10b2c7b0::Unk_10b2c7b0(const UnkType_10b2c7b0* A, const UnkType_10b2c7b0* B)
{
    if ( !A || !B )
    {
        return 0;
    }
    if ( A->unk_3c > B->unk_3c )
    {
        return 1;
    }
    if ( A->unk_3c < B->unk_3c )
    {
        return -1;
    }
    if ( A->unk_40 > B->unk_40 )
    {
        return -1;
    }
    return A->unk_40 < B->unk_40;
}

// Destructor of the class at VA 0x10b2d9c0, which destroys two 12-byte members at 0x00 and 0x0c
// with the destructor at VA 0x1090ba70. The class names are invented; the offsets and the member
// destructor's address are the binary's.

class UnkType_1090ba70
{
public:
    ~UnkType_1090ba70();

private:
    int unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_10b2d9c0
{
public:
    ~UnkType_10b2d9c0();

private:
    UnkType_1090ba70 unk_00;
    UnkType_1090ba70 unk_0c;
};

// UnkType_10b2d9c0::~UnkType_10b2d9c0
UnkType_10b2d9c0::~UnkType_10b2d9c0()
{
}

// The assignment operator at VA 0x10b2db30 of a 0x50-byte class: it assigns the four strings at
// 0x00, 0x0c, 0x18 and 0x24 with the string assignment at VA 0x109097e0, copies the bytes at 0x30,
// 0x31 and 0x3c and the ints at 0x34, 0x38 and 0x40, assigns the string at 0x44 and returns this.
// The class and member names are invented; the offsets and addresses are the binary's.

class UnkType_10b2db30_String
{
public:
    UnkType_10b2db30_String& operator=(const UnkType_10b2db30_String& Other);

private:
    int unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_10b2db30
{
public:
    UnkType_10b2db30& operator=(const UnkType_10b2db30& Other);

private:
    UnkType_10b2db30_String unk_00;
    UnkType_10b2db30_String unk_0c;
    UnkType_10b2db30_String unk_18;
    UnkType_10b2db30_String unk_24;
    unsigned char unk_30;
    unsigned char unk_31;
    int unk_34;
    int unk_38;
    unsigned char unk_3c;
    int unk_40;
    UnkType_10b2db30_String unk_44;
};

// UnkType_10b2db30::operator=
UnkType_10b2db30& UnkType_10b2db30::operator=(const UnkType_10b2db30& Other)
{
    unk_00 = Other.unk_00;
    unk_0c = Other.unk_0c;
    unk_18 = Other.unk_18;
    unk_24 = Other.unk_24;
    unk_30 = Other.unk_30;
    unk_31 = Other.unk_31;
    unk_34 = Other.unk_34;
    unk_38 = Other.unk_38;
    unk_3c = Other.unk_3c;
    unk_40 = Other.unk_40;
    unk_44 = Other.unk_44;
    return *this;
}

// Destructor of the class at VA 0x10b2ddb0, which destroys three 12-byte members. The class names
// are invented; the offsets and the member destructor's address (VA 0x1090ba70) are the binary's.

class UnkType_10b2ddb0
{
public:
    ~UnkType_10b2ddb0();

private:
    int unk_00;
    int unk_04;
    UnkType_1090ba70 unk_08;
    UnkType_1090ba70 unk_14;
    UnkType_1090ba70 unk_20;
};

// UnkType_10b2ddb0::~UnkType_10b2ddb0
UnkType_10b2ddb0::~UnkType_10b2ddb0()
{
}

// The copy constructor at VA 0x10b2de00 of a 0x50-byte class: it copies the four strings at 0x00,
// 0x0c, 0x18 and 0x24 with the string copy constructor at VA 0x1090b9a0, the bytes at 0x30, 0x31
// and 0x3c, the ints at 0x34, 0x38 and 0x40, and the string at 0x44. The class and member names are
// invented; the offsets and addresses are the binary's.

class UnkType_10b2de00_String
{
public:
    UnkType_10b2de00_String(const UnkType_10b2de00_String& Other);

private:
    int unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_10b2de00
{
public:
    UnkType_10b2de00(const UnkType_10b2de00& Other);

private:
    UnkType_10b2de00_String unk_00;
    UnkType_10b2de00_String unk_0c;
    UnkType_10b2de00_String unk_18;
    UnkType_10b2de00_String unk_24;
    unsigned char unk_30;
    unsigned char unk_31;
    int unk_34;
    int unk_38;
    unsigned char unk_3c;
    int unk_40;
    UnkType_10b2de00_String unk_44;
};

// UnkType_10b2de00::UnkType_10b2de00
UnkType_10b2de00::UnkType_10b2de00(const UnkType_10b2de00& Other)
    : unk_00(Other.unk_00),
      unk_0c(Other.unk_0c),
      unk_18(Other.unk_18),
      unk_24(Other.unk_24),
      unk_30(Other.unk_30),
      unk_31(Other.unk_31),
      unk_34(Other.unk_34),
      unk_38(Other.unk_38),
      unk_3c(Other.unk_3c),
      unk_40(Other.unk_40),
      unk_44(Other.unk_44)
{
}
