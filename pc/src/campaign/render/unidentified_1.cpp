// unidentified_1.cpp -- method at VA 0x10a4bcc0: returns 1 when the argument's first dword and
// its floats at offsets 0x04, 0x08, 0x0c, 0x40 and 0x44 equal those of this object, and 0
// otherwise. The class and method names are invented; the offsets are the binary's.

class UnkType_10a4bcc0
{
public:
    int UnkMethod_10a4bcc0(UnkType_10a4bcc0 *Other);

private:
    int unk_00;
    float unk_04;
    float unk_08;
    float unk_0c;
    unsigned char unk_10[0x30];
    float unk_40;
    float unk_44;
};

int UnkType_10a4bcc0::UnkMethod_10a4bcc0(UnkType_10a4bcc0 *Other)
{
    if ( unk_00 == Other->unk_00 && unk_04 == Other->unk_04 && unk_08 == Other->unk_08
         && unk_0c == Other->unk_0c && unk_40 == Other->unk_40 && unk_44 == Other->unk_44 )
    {
        return 1;
    }
    return 0;
}
