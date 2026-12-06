// versus_leaf_10c540.cpp -- copies the low bit of a one-byte argument into bit 0 of the
// bitfield word at 0x34, from the function at file offset 0x10c540 (VA 0x10a0c540).
// The class, member and method names are invented; the offsets and the argument size are the binary's.

class UnkType_10a0c540
{
public:
    unsigned char unk_00[0x34];
    unsigned int Unk34Bit0 : 1;

    void SetUnk34Bit0(unsigned char Value);
};

// SetUnk34Bit0: bit 0 of the word at 0x34 takes the low bit of Value; the other bits are kept.
void UnkType_10a0c540::SetUnk34Bit0(unsigned char Value)
{
    Unk34Bit0 = Value;
}
