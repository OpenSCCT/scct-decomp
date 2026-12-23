// base_turret.cpp -- functions at file offsets 0x358490 to 0x358fc0.

// File offset 0x358490, VA 0x10c58490: it returns 0 when the method at 0x10bee910 fails for (Ar,
// Second); otherwise it passes each of the objects at 0x454 and 0x458 that is set and has its word
// at 0x1d0 set to the method at 0x10993620 of Ar and returns 1. The class, method, member and
// parameter names are invented; the offsets and the bytes are the binary's.

class UnkType_10c58490_Object
{
};

class UnkType_10c58490_Item : public UnkType_10c58490_Object
{
public:
    unsigned char unk_0[0x1d0];
    int unk_1d0;
};

class UnkType_10c58490_Archive
{
public:
    void Unk_10993620(UnkType_10c58490_Object* const& Object);
};

class UnkType_10c58490
{
public:
    int Unk_10bee910(UnkType_10c58490_Archive& Ar, int Second);
    int Unk_10c58490(UnkType_10c58490_Archive& Ar, int Second);

    unsigned char unk_0[0x454];
    UnkType_10c58490_Item* unk_454;
    UnkType_10c58490_Item* unk_458;
};

// UnkType_10c58490::Unk_10c58490
int UnkType_10c58490::Unk_10c58490(UnkType_10c58490_Archive& Ar, int Second)
{
    if ( Unk_10bee910(Ar, Second) )
    {
        if ( unk_454 != 0 && unk_454->unk_1d0 != 0 )
        {
            Ar.Unk_10993620(unk_454);
        }
        if ( unk_458 != 0 && unk_458->unk_1d0 != 0 )
        {
            Ar.Unk_10993620(unk_458);
        }
        return 1;
    }
    return 0;
}

// File offset 0x358fc0, VA 0x10c58fc0: it calls the method at 0x10c57020; when the word at 0x4f8 is
// set and the name at 0x70 is clear, it copies the word at 0x4f8 to 0x488 and stores at 0x70 a
// function-local static name built once from the retail string "s_Alert" and 2 (constructor at
// 0x10cd4790). The class, method, member and local names are invented; the offsets, the string and
// the bytes are the binary's.

class UnkType_10c58fc0_Name
{
public:
    UnkType_10c58fc0_Name(const unsigned short* Text, int Flags);

    int unk_0;
};

class UnkType_10c58fc0
{
public:
    void Unk_10c57020();
    void Unk_10c58fc0();

    unsigned char unk_0[0x70];
    UnkType_10c58fc0_Name unk_70;
    unsigned char unk_74[0x414];
    int unk_488;
    unsigned char unk_48c[0x6c];
    int unk_4f8;
};

// UnkType_10c58fc0::Unk_10c58fc0
void UnkType_10c58fc0::Unk_10c58fc0()
{
    Unk_10c57020();
    if ( unk_4f8 != 0 && unk_70.unk_0 == 0 )
    {
        static UnkType_10c58fc0_Name AlertName(L"s_Alert", 2);
        unk_488 = unk_4f8;
        unk_70 = AlertName;
    }
}
