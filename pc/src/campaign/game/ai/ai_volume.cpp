// ai_volume.cpp -- virtual function 61 of AEAIVolume.

// Method at VA 0x109994f0: calls the method at VA 0x1098dc80, then, if the pointer at 0x3e8 is set,
// the method at VA 0x1099aef0 on the object it points to with this object. The class, member and
// method names are invented; the offsets and the addresses are the binary's.

class UnkType_109994f0;

class UnkType_109994f0_1099aef0
{
public:
    void Unk_1099aef0(UnkType_109994f0* Owner);
};

class UnkType_109994f0
{
public:
    void Unk_109994f0();
    void Unk_1098dc80();

private:
    unsigned char unk_000[0x3e8];
    UnkType_109994f0_1099aef0* unk_3e8;
};

// UnkType_109994f0::Unk_109994f0
void UnkType_109994f0::Unk_109994f0()
{
    Unk_1098dc80();
    if ( unk_3e8 )
    {
        unk_3e8->Unk_1099aef0(this);
    }
}

// File offset 0x99530, VA 0x10999530: it stores its second argument in the word at offset 0x3b0
// when that word equals its first argument. The class and method names are invented; the offset and
// the bytes are the binary's.

class UnkType_10999530
{
public:
    void UnkSetIfEqual(int Expected, int NewValue);

private:
    unsigned char unk_00[0x3b0];    // not read by this function
    int unk_3b0;
};

// UnkType_10999530::UnkSetIfEqual
void UnkType_10999530::UnkSetIfEqual(int Expected, int NewValue)
{
    if ( unk_3b0 == Expected )
    {
        unk_3b0 = NewValue;
    }
}
