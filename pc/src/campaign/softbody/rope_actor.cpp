// rope_actor.cpp -- functions at file offsets 0xa6150 to 0xa6300.

// Method at VA 0x109a6150: if the pointer at 0x2b4 is set, calls the method at VA 0x10a562d0 on the
// object it points to with this object and its argument. The class, member and method names are
// invented; the offsets and the address are the binary's.

class UnkType_109a6150;

class UnkType_109a6150_10a562d0
{
public:
    void Unk_10a562d0(UnkType_109a6150* Owner, int Value);
};

class UnkType_109a6150
{
public:
    void Unk_109a6150(int Value);

private:
    unsigned char unk_000[0x2b4];
    UnkType_109a6150_10a562d0* unk_2b4;
};

// UnkType_109a6150::Unk_109a6150
void UnkType_109a6150::Unk_109a6150(int Value)
{
    if ( unk_2b4 )
    {
        unk_2b4->Unk_10a562d0(this, Value);
    }
}

// File offset 0xa6300, VA 0x109a6300: it returns the word at offset 0x2b4 when that word is
// nonzero. Otherwise it returns the word at offset 0x40 of the object that the pointer at offset
// 0x38 of the object at offset 0x7c designates, or 0 when that pointer is null. Its argument is not
// used. The class and method names are invented; the offset and the bytes are the binary's.

struct UnkType_109a6300_Target
{
    unsigned char unk_00[0x40];     // not read by this function
    int unk_40;
};

struct UnkType_109a6300_Mid
{
    unsigned char unk_00[0x38];     // not read by this function
    UnkType_109a6300_Target *unk_38;
};

class UnkType_109a6300
{
public:
    int UnkGetValue(int Unused) const;

private:
    unsigned char unk_00[0x7c];     // not read by this function
    UnkType_109a6300_Mid *unk_7c;
    unsigned char unk_80[0x234];    // not read by this function
    int unk_2b4;
};

// UnkType_109a6300::UnkGetValue
int UnkType_109a6300::UnkGetValue(int Unused) const
{
    if ( unk_2b4 != 0 )
    {
        return unk_2b4;
    }
    if ( unk_7c->unk_38 != 0 )
    {
        return unk_7c->unk_38->unk_40;
    }
    return 0;
}
