// quazal_result.cpp -- functions at file offsets 0x4aac00 to 0x4aaf80.

// File offset 0x4aac00, VA 0x10daac00: the copy constructor runs the base constructor at 0x10d8b2d0
// and copies the member at offset 4 of Other with the constructor at 0x10daa830. The class, member
// and parameter names are invented; the offset and the bytes are the binary's.

class UnkType_10daac00_Base
{
public:
    int unk_0;

    UnkType_10daac00_Base();
};

class UnkType_10daac00_Member
{
public:
    int unk_0;

    UnkType_10daac00_Member(const UnkType_10daac00_Member& Other);
};

class UnkType_10daac00 : public UnkType_10daac00_Base
{
public:
    UnkType_10daac00_Member unk_4;

    UnkType_10daac00(const UnkType_10daac00& Other);
};

// UnkType_10daac00::UnkType_10daac00
UnkType_10daac00::UnkType_10daac00(const UnkType_10daac00& Other)
    : unk_4(Other.unk_4)
{
}

// File offset 0x4aaf80, VA 0x10daaf80: it calls the method at 0x10daaec0 of the same object with
// the result of the method at 0x10d91090 of Source. The class, method and parameter names are
// invented; the offset and the bytes are the binary's.

class UnkType_10daaf80_Callee
{
public:
    int Unk_10d91090();
};

class UnkType_10daaf80
{
public:
    void Unk_10daaec0(int Value);
    void Unk_10daaf80(UnkType_10daaf80_Callee* Source);
};

// UnkType_10daaf80::Unk_10daaf80
void UnkType_10daaf80::Unk_10daaf80(UnkType_10daaf80_Callee* Source)
{
    Unk_10daaec0(Source->Unk_10d91090());
}
