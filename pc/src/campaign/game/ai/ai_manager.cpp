// ai_manager.cpp -- functions at file offsets 0x2d9440 to 0x2dee20.

// File offset 0x2d9440, VA 0x10bd9440: it returns 0 when the object in the first word of a
// 0x64-byte entry of its argument's array at offset 0x4f0 (count at 0x4f4) has bit 0x40 set in its
// byte at offset 0x2c and bit 0x8 in its byte at offset 0x744; otherwise 1. It does not read its
// this pointer. The class, method and member names are invented; the offset and the bytes are the
// binary's.

class UnkType_10bd9440_Item
{
public:
    unsigned char unk_0[0x2c];
    unsigned char unk_2c;
    unsigned char unk_2d[0x744 - 0x2d];
    unsigned char unk_744;
};

struct UnkType_10bd9440_Entry
{
    UnkType_10bd9440_Item* unk_0;
    unsigned char unk_4[0x64 - 0x4];
};

class UnkType_10bd9440
{
public:
    unsigned char unk_0[0x4f0];
    UnkType_10bd9440_Entry* unk_4f0;
    int unk_4f4;

    int Unk_10bd9440(const UnkType_10bd9440* Object);
};

// UnkType_10bd9440::Unk_10bd9440
int UnkType_10bd9440::Unk_10bd9440(const UnkType_10bd9440* Object)
{
    int Result = 1;
    for ( int i = 0; i < Object->unk_4f4; i++ )
    {
        UnkType_10bd9440_Item* Item = Object->unk_4f0[i].unk_0;
        if ( ( Item->unk_2c & 0x40 ) && ( Item->unk_744 & 8 ) )
        {
            Result = 0;
            break;
        }
    }
    return Result;
}

// File offset 0x2d9f10, VA 0x10bd9f10: it returns 1 when the byte array at offset 0x3d8 (count at
// 0x3dc) contains its argument, else 0. The class, method and member names are invented; the offset
// and the bytes are the binary's.

class UnkType_10bd9f10
{
public:
    unsigned char unk_0[0x3d8];
    unsigned char* unk_3d8;
    int unk_3dc;

    int Unk_10bd9f10(int Value);
};

// UnkType_10bd9f10::Unk_10bd9f10
int UnkType_10bd9f10::Unk_10bd9f10(int Value)
{
    for ( int i = 0; i < unk_3dc; i++ )
    {
        if ( unk_3d8[i] == Value )
        {
            return 1;
        }
    }
    return 0;
}

// A member function at VA 0x10bdee00 that appends its argument to the array at 0x2f0: the array's
// member at VA 0x10bdbfb0, given 4 and 1, returns the new index, and the argument is stored in the
// array's data at that index. The class, method and member names are invented; the offsets and
// addresses are the binary's.

class UnkType_10bdbfb0
{
public:
    int Unk_10bdbfb0(int First, int Second);

    int* unk_00;
};

class UnkType_10bdee00
{
public:
    void Unk_10bdee00(int Value);

private:
    unsigned char unk_000[0x2f0];
    UnkType_10bdbfb0 unk_2f0;
};

// UnkType_10bdee00::Unk_10bdee00
void UnkType_10bdee00::Unk_10bdee00(int Value)
{
    int Index = unk_2f0.Unk_10bdbfb0(4, 1);
    unk_2f0.unk_00[Index] = Value;
}

// A member function at VA 0x10bdee20 that passes a reference to its argument to the member at VA
// 0x10bdc8e0 of the object at 0x2f0. The class, method and member names are invented; the offsets
// and addresses are the binary's.

class UnkType_10bdc8e0
{
public:
    void Unk_10bdc8e0(const int& Value);
};

class UnkType_10bdee20
{
public:
    void Unk_10bdee20(int Value);

private:
    unsigned char unk_000[0x2f0];
    UnkType_10bdc8e0 unk_2f0;
};

// UnkType_10bdee20::Unk_10bdee20
void UnkType_10bdee20::Unk_10bdee20(int Value)
{
    unk_2f0.Unk_10bdc8e0(Value);
}
