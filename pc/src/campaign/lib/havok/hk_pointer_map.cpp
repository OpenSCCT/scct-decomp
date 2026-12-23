// hk_pointer_map.cpp -- functions at file offsets 0x501440 to 0x501480.

// File offset 0x501440, VA 0x10e01440: it finds Key in an open-addressed table of words at 0x0
// whose index mask is at 0x8, starting at the slot (Key >> 4) * 0x9e3779b1 and probing linearly; it
// returns the slot, or mask + 1 when an empty slot ends the search. The class, method, member and
// parameter names are invented; the offsets, the constant and the bytes are the binary's.

class UnkType_10e01440
{
public:
    unsigned int Unk_10e01440(unsigned int Key) const;

    unsigned int* unk_0;
    int unk_4;
    unsigned int unk_8;
};

// UnkType_10e01440::Unk_10e01440
unsigned int UnkType_10e01440::Unk_10e01440(unsigned int Key) const
{
    unsigned int Slot = ( Key >> 4 ) * 0x9e3779b1 & unk_8;

    while ( unk_0[Slot] != 0 )
    {
        if ( unk_0[Slot] == Key )
        {
            return Slot;
        }
        Slot = ( Slot + 1 ) & unk_8;
    }
    return unk_8 + 1;
}

// File offset 0x501480, VA 0x10e01480: it finds Key in an open-addressed table of words at 0x0
// (index mask at 0x8, probing from (Key >> 4) * 0x9e3779b1) and, when found, stores the value kept
// mask + 1 words after the key's slot in Value and returns 0; it returns 1 when Key is absent. The
// class, method, member and parameter names are invented; the offsets, the constant and the bytes
// are the binary's.

class UnkType_10e01480
{
public:
    int UnkFind(unsigned int Key) const
    {
        int Slot = ( Key >> 4 ) * 0x9e3779b1 & unk_8;

        while ( unk_0[Slot] != 0 )
        {
            if ( unk_0[Slot] == Key )
            {
                return Slot;
            }
            Slot = ( Slot + 1 ) & unk_8;
        }
        return unk_8 + 1;
    }

    int Unk_10e01480(unsigned int Key, unsigned int* Value) const;

    unsigned int* unk_0;
    int unk_4;
    int unk_8;
};

// UnkType_10e01480::Unk_10e01480
int UnkType_10e01480::Unk_10e01480(unsigned int Key, unsigned int* Value) const
{
    int Slot = UnkFind(Key);

    if ( Slot <= unk_8 )
    {
        *Value = unk_0[unk_8 + Slot + 1];
        return 0;
    }
    return 1;
}
