// sprinkler.cpp -- functions at file offsets 0x35c770 to 0x35d2f0.

// File offset 0x35c770, VA 0x10c5c770: it calls the method at 0x10bee290 and sets bit 7 of the word
// at 0x30 of the object at 0x404 when there is one. When the objects at 0x7c and 0x3fc are both
// set, it passes the first entry of the object at 0x7c's array at 0x28 with 0 to the method at
// 0x10a2e5f0 of the object at 0x3fc unless its method at 0x10a2c7a0 succeeds, calls its method at
// 0x10a2dbf0 with 0 and 1 and stores this object at its 0x114. It ends by setting the float at
// 0x470 to -1. The class, method, member and parameter names are invented; the offsets, the
// constants and the bytes are the binary's.

class UnkType_10c5c770;

class UnkType_10c5c770_Flags
{
public:
    unsigned char unk_0[0x30];
    int unk_30;
};

class UnkType_10c5c770_Level
{
public:
    unsigned char unk_0[0x28];
    int* unk_28;
};

class UnkType_10c5c770_Controller
{
public:
    int Unk_10a2c7a0();
    void Unk_10a2dbf0(int First, int Second);
    void Unk_10a2e5f0(int First, int Second);

    unsigned char unk_0[0x114];
    UnkType_10c5c770* unk_114;
};

class UnkType_10c5c770
{
public:
    void Unk_10bee290();
    void Unk_10c5c770();

    unsigned char unk_0[0x7c];
    UnkType_10c5c770_Level* unk_7c;
    unsigned char unk_80[0x37c];
    UnkType_10c5c770_Controller* unk_3fc;
    unsigned char unk_400[0x4];
    UnkType_10c5c770_Flags* unk_404;
    unsigned char unk_408[0x68];
    float unk_470;
};

// UnkType_10c5c770::Unk_10c5c770
void UnkType_10c5c770::Unk_10c5c770()
{
    Unk_10bee290();
    if ( unk_404 != 0 )
    {
        unk_404->unk_30 |= 0x80;
    }
    if ( unk_7c != 0 && unk_3fc != 0 )
    {
        if ( !unk_3fc->Unk_10a2c7a0() )
        {
            unk_3fc->Unk_10a2e5f0(unk_7c->unk_28[0], 0);
        }
        unk_3fc->Unk_10a2dbf0(0, 1);
        unk_3fc->unk_114 = this;
    }
    unk_470 = -1.0f;
}

// File offset 0x35c8b0, VA 0x10c5c8b0: it returns 1 when the byte at 0x43c is 1 and Value is among
// the words of the array at 0xc8 (data pointer, then count at 0xcc). The class, method, structure
// and member names are invented; the offsets and the bytes are the binary's.

struct UnkType_10c5c8b0_Array
{
    int FindItem(int Value) const
    {
        int Index;

        for ( Index = 0; Index < unk_4; Index++ )
        {
            if ( unk_0[Index] == Value )
            {
                return Index;
            }
        }
        return -1;
    }

    int* unk_0;
    int unk_4;
    int unk_8;
};

class UnkType_10c5c8b0
{
public:
    int Unk_10c5c8b0(int Value) const;

    unsigned char unk_0[0xc8];
    UnkType_10c5c8b0_Array unk_c8;
    unsigned char unk_d4[0x368];
    unsigned char unk_43c;
};

// UnkType_10c5c8b0::Unk_10c5c8b0
int UnkType_10c5c8b0::Unk_10c5c8b0(int Value) const
{
    if ( unk_43c == 1 && unk_c8.FindItem(Value) != -1 )
    {
        return 1;
    }
    return 0;
}

// File offset 0x35d2f0, VA 0x10c5d2f0: it returns 0 when the method at 0x10bee910 fails for (Ar,
// Second); otherwise it passes each of the objects at 0x44c and 0x450 that is set and has its word
// at 0x1d0 set to the method at 0x10993620 of Ar and returns 1. The class, method, member and
// parameter names are invented; the offsets and the bytes are the binary's.

class UnkType_10c5d2f0_Object
{
};

class UnkType_10c5d2f0_Item : public UnkType_10c5d2f0_Object
{
public:
    unsigned char unk_0[0x1d0];
    int unk_1d0;
};

class UnkType_10c5d2f0_Archive
{
public:
    void Unk_10993620(UnkType_10c5d2f0_Object* const& Object);
};

class UnkType_10c5d2f0
{
public:
    int Unk_10bee910(UnkType_10c5d2f0_Archive& Ar, int Second);
    int Unk_10c5d2f0(UnkType_10c5d2f0_Archive& Ar, int Second);

    unsigned char unk_0[0x44c];
    UnkType_10c5d2f0_Item* unk_44c;
    UnkType_10c5d2f0_Item* unk_450;
};

// UnkType_10c5d2f0::Unk_10c5d2f0
int UnkType_10c5d2f0::Unk_10c5d2f0(UnkType_10c5d2f0_Archive& Ar, int Second)
{
    if ( Unk_10bee910(Ar, Second) )
    {
        if ( unk_44c != 0 && unk_44c->unk_1d0 != 0 )
        {
            Ar.Unk_10993620(unk_44c);
        }
        if ( unk_450 != 0 && unk_450->unk_1d0 != 0 )
        {
            Ar.Unk_10993620(unk_450);
        }
        return 1;
    }
    return 0;
}
