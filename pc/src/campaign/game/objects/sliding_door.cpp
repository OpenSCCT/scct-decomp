// sliding_door.cpp -- functions at file offsets 0x33bb60 to 0x33be70.

// A member function at VA 0x10c3bb60 that calls the member at VA 0x10bf1160, clears bit 9 (0x200)
// of the flags at 0x28 and sets it in the flags at 0x30. The class, method and member names are
// invented; the offsets and addresses are the binary's.

class UnkType_10c3bb60
{
public:
    void Unk_10bf1160();
    void Unk_10c3bb60();

private:
    unsigned char unk_00[0x28];
    unsigned int unk_28;
    int unk_2c;
    unsigned int unk_30;
};

// UnkType_10c3bb60::Unk_10c3bb60
void UnkType_10c3bb60::Unk_10c3bb60()
{
    Unk_10bf1160();
    unk_28 &= ~0x200;
    unk_30 |= 0x200;
}

// A member function at VA 0x10c3bb90 that calls the member at VA 0x10bf0380 and then clears bit 9
// (0x200) of the flags at 0x30. The class, method and member names are invented; the offsets and
// addresses are the binary's.

class UnkType_10c3bb90
{
public:
    void Unk_10bf0380();
    void Unk_10c3bb90();

private:
    unsigned char unk_00[0x30];
    unsigned int unk_30;
};

// UnkType_10c3bb90::Unk_10c3bb90
void UnkType_10c3bb90::Unk_10c3bb90()
{
    Unk_10bf0380();
    unk_30 &= ~0x200;
}

// File offset 0x33be70, VA 0x10c3be70: With Other set, it returns 0 when either function at
// 0x10c3bd00 or 0x10c3bd60 accepts Other and the byte at 0x41c is 2; otherwise it clears bit 9 of
// the word at 0x28 and sets bit 9 of the word at 0x30 first. It returns what the method at
// 0x10bef890 gives for (Other, Second). The class, function, method, member, local and parameter
// names are invented; the offsets, the constants and the bytes are the binary's.

class UnkType_10c3be70_Other;

int Unk_10c3bd00(UnkType_10c3be70_Other* Other);

int Unk_10c3bd60(UnkType_10c3be70_Other* Other);

class UnkType_10c3be70
{
public:
    int Unk_10bef890(UnkType_10c3be70_Other* Other, int Second);
    int Unk_10c3be70(UnkType_10c3be70_Other* Other, int Second);

    unsigned char unk_0[0x28];
    int unk_28;
    unsigned char unk_2c[0x4];
    int unk_30;
    unsigned char unk_34[0x3e8];
    unsigned char unk_41c;
};

// UnkType_10c3be70::Unk_10c3be70
int UnkType_10c3be70::Unk_10c3be70(UnkType_10c3be70_Other* Other, int Second)
{
    int First;
    int Next;

    if ( Other == 0 )
    {
        return Unk_10bef890(Other, Second);
    }
    First = Unk_10c3bd00(Other);
    Next = Unk_10c3bd60(Other);
    if ( (First || Next) && unk_41c == 2 )
    {
        return 0;
    }
    unk_28 &= ~0x200;
    unk_30 |= 0x200;
    return Unk_10bef890(Other, Second);
}
