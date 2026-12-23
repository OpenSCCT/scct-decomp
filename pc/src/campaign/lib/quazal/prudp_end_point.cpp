// prudp_end_point.cpp -- functions at file offsets 0x4e7d70 to 0x4e7e60.

// File offset 0x4e7d70, VA 0x10de7d70: it returns the result of the method at 0x10de6fb0 of the
// object that the method at 0x10dce7f0 of the object at offset 4 returns for Value. The class,
// method and member names are invented; the offset and the bytes are the binary's.

class UnkType_10de7d70_Result
{
public:
    int Unk_10de6fb0();
};

class UnkType_10de7d70_Inner
{
public:
    UnkType_10de7d70_Result* Unk_10dce7f0(int Value);
};

class UnkType_10de7d70
{
public:
    int unk_0;
    UnkType_10de7d70_Inner* unk_4;

    int Unk_10de7d70(int Value);
};

// UnkType_10de7d70::Unk_10de7d70
int UnkType_10de7d70::Unk_10de7d70(int Value)
{
    return unk_4->Unk_10dce7f0(Value)->Unk_10de6fb0();
}

// File offset 0x4e7e60, VA 0x10de7e60: it returns the difference between the sixteen-bit values at
// 0x0 of this object and of Other, brought into -0x8000..0x8000 by adding or removing 0x10000. The
// class, method and member names are invented; the offsets and the bytes are the binary's.

extern "C" int __cdecl abs(int Value);
#pragma intrinsic(abs)

class UnkType_10de7e60
{
public:
    int Unk_10de7e60(const UnkType_10de7e60& Other) const;

    unsigned short unk_0;
};

// UnkType_10de7e60::Unk_10de7e60
int UnkType_10de7e60::Unk_10de7e60(const UnkType_10de7e60& Other) const
{
    int Mine = unk_0;
    int Theirs = Other.unk_0;
    int Delta = Mine - Theirs;

    if ( abs(Delta) < 0x8000 )
    {
        return Delta;
    }
    return Mine < Theirs ? Delta + 0x10000 : Delta - 0x10000;
}
