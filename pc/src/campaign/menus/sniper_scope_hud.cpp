// sniper_scope_hud.cpp -- functions at file offsets 0x26ee10 to 0x26fd60.

// A member function at VA 0x10b6ee10 that clears the byte at 0x15 and, when the int at 0x1c is not
// zero, passes it and three zeros to the member at VA 0x10ad5820 of the object the pointer at 0x10
// refers to; it returns true. The class, method and member names are invented; the offsets and
// addresses are the binary's.

class UnkType_10ad5820
{
public:
    void Unk_10ad5820(int Value, int First, int Second, int Third);
};

class UnkType_10b6ee10
{
public:
    bool Unk_10b6ee10();

private:
    unsigned char unk_00[0x10];
    UnkType_10ad5820* unk_10;
    unsigned char unk_14;
    unsigned char unk_15;
    unsigned char unk_16[0x1c - 0x16];
    int unk_1c;
};

// UnkType_10b6ee10::Unk_10b6ee10
bool UnkType_10b6ee10::Unk_10b6ee10()
{
    unk_15 = 0;
    if ( unk_1c )
    {
        unk_10->Unk_10ad5820(unk_1c, 0, 0, 0);
    }
    return true;
}

// A member function at VA 0x10b6fd60 that clears the bytes at 0x34 and 0x0c and, when the int at
// 0x14 is not zero, passes it, 0, 1 and 0 to the member at VA 0x10ad5820 of the object the pointer
// at 0x08 refers to. The class, method and member names are invented; the offsets and addresses are
// the binary's.

class UnkType_10b6fd60
{
public:
    void Unk_10b6fd60();

private:
    int unk_00;
    int unk_04;
    UnkType_10ad5820* unk_08;
    unsigned char unk_0c;
    unsigned char unk_0d[3];
    int unk_10;
    int unk_14;
    unsigned char unk_18[0x34 - 0x18];
    unsigned char unk_34;
};

// UnkType_10b6fd60::Unk_10b6fd60
void UnkType_10b6fd60::Unk_10b6fd60()
{
    unk_34 = 0;
    unk_0c = 0;
    if ( unk_14 )
    {
        unk_08->Unk_10ad5820(unk_14, 0, 1, 0);
    }
}
