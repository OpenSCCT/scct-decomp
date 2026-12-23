// elevator_button.cpp -- functions at file offsets 0x34d7e0 to 0x34d960.

// File offset 0x34d7e0, VA 0x10c4d7e0: it passes 0 to Other's method at 0x10995870, then passes the
// word at 0x470 to Other's method at 0x10a86090 and each entry of the word array at 0x480 to the
// same method of the matching entry of Other's pointer array at 0x438 (count at 0x43c); then it
// calls Other's method at 0x10c4c9c0, stores Other at 0x46c and calls the method at 0x10c4d510 on
// this object and on Other. The class, method, member, local and parameter names are invented; the
// offsets and the bytes are the binary's.

class UnkType_10c4d7e0
{
public:
    void Unk_10995870(int Value);
    void Unk_10a86090(void* Value);
    void Unk_10c4c9c0();
    void Unk_10c4d510();
    void Unk_10c4d7e0(UnkType_10c4d7e0* Other);

    unsigned char unk_0[0x438];
    UnkType_10c4d7e0** unk_438;
    int unk_43c;
    unsigned char unk_440[0x2c];
    UnkType_10c4d7e0* unk_46c;
    void* unk_470;
    unsigned char unk_474[0xc];
    void** unk_480;
};

// UnkType_10c4d7e0::Unk_10c4d7e0
void UnkType_10c4d7e0::Unk_10c4d7e0(UnkType_10c4d7e0* Other)
{
    int Index;

    Other->Unk_10995870(0);
    Other->Unk_10a86090(unk_470);
    for ( Index = 0; Index < Other->unk_43c; Index++ )
    {
        Other->unk_438[Index]->Unk_10a86090(unk_480[Index]);
    }
    Other->Unk_10c4c9c0();
    unk_46c = Other;
    Unk_10c4d510();
    Other->Unk_10c4d510();
}

// File offset 0x34d960, VA 0x10c4d960: it copies Other into this object member by member: the words
// at 0x0 and 0x4, the 12-byte block at 0x8, the member at 0x14 (through its method at 0x10c4d160),
// the word at 0x20, bits 0 and 1 of the word at 0x24 and the word at 0x28; it returns this object.
// The class, method, structure, member and parameter names are invented; the offsets and the bytes
// are the binary's.

struct UnkType_10c4d960_Vector
{
    float unk_0;
    float unk_4;
    float unk_8;
};

class UnkType_10c4d960_Member
{
public:
    UnkType_10c4d960_Member& Unk_10c4d160(const UnkType_10c4d960_Member& Other);

    unsigned char unk_0[0xc];
};

class UnkType_10c4d960
{
public:
    UnkType_10c4d960& Unk_10c4d960(const UnkType_10c4d960& Other);

    int unk_0;
    int unk_4;
    UnkType_10c4d960_Vector unk_8;
    UnkType_10c4d960_Member unk_14;
    int unk_20;
    unsigned int bUnk_24_0 : 1;
    unsigned int bUnk_24_1 : 1;
    int unk_28;
};

// UnkType_10c4d960::Unk_10c4d960
UnkType_10c4d960& UnkType_10c4d960::Unk_10c4d960(const UnkType_10c4d960& Other)
{
    unk_0 = Other.unk_0;
    unk_4 = Other.unk_4;
    unk_8 = Other.unk_8;
    unk_14.Unk_10c4d160(Other.unk_14);
    unk_20 = Other.unk_20;
    bUnk_24_0 = Other.bUnk_24_0;
    bUnk_24_1 = Other.bUnk_24_1;
    unk_28 = Other.unk_28;
    return *this;
}
