// net_value_buffers.cpp -- functions at file offsets 0x19e4e0 to 0x1ff9f0.

// File offset 0x19e4e0, VA 0x10a9e4e0: a constructor: after the base constructor at VA 0x10d9d560
// it clears the byte at offset 0xc, the flags of the two 40-slot buffers at offsets 0x10 and 0x164
// and the byte after each buffer, and the byte at offset 0x160. The class and member names are
// invented; the offset and the bytes are the binary's.

class UnkType_10a9e4e0_Base
{
public:
    unsigned char unk_0[0xc];

    UnkType_10a9e4e0_Base();
};

struct UnkType_10a9e4e0_Slot
{
    unsigned char bSet;
    int Value;

    UnkType_10a9e4e0_Slot()
        : bSet(0)
    {
    }
};

struct UnkType_10a9e4e0_History
{
    UnkType_10a9e4e0_Slot Slots[40];
    int unk_140;
    unsigned char unk_144;

    UnkType_10a9e4e0_History()
        : unk_144(0)
    {
    }
};

class UnkType_10a9e4e0 : public UnkType_10a9e4e0_Base
{
public:
    unsigned char unk_c;
    UnkType_10a9e4e0_History unk_10;
    unsigned char unk_158[0x160 - 0x158];
    unsigned char unk_160;
    UnkType_10a9e4e0_History unk_164;

    UnkType_10a9e4e0();
};

// UnkType_10a9e4e0::UnkType_10a9e4e0
UnkType_10a9e4e0::UnkType_10a9e4e0()
    : unk_c(0), unk_160(0)
{
}

// Constructor at VA 0x10a9e540: constructs the member at 0x00 with the constructor at VA
// 0x10a9e4e0, then zeroes the values at 0x158 and 0x04. The class names are invented; the offsets
// and the address are the binary's.

class UnkType_10a9e540_10a9e4e0
{
public:
    UnkType_10a9e540_10a9e4e0();

private:
    int unk_00;
};

class UnkType_10a9e540
{
public:
    UnkType_10a9e540();

private:
    UnkType_10a9e540_10a9e4e0 unk_000;
    int unk_004;
    unsigned char unk_008[0x158 - 0x8];
    int unk_158;
};

// UnkType_10a9e540::UnkType_10a9e540
UnkType_10a9e540::UnkType_10a9e540()
{
    unk_158 = 0;
    unk_004 = 0;
}

// Constructor at VA 0x10a9e5e0: constructs the member at 0x00 with the constructor at VA
// 0x10a9e4e0, then zeroes the values at 0x158 and 0x04. The class names are invented; the offsets
// and the address are the binary's.

class UnkType_10a9e5e0_10a9e4e0
{
public:
    UnkType_10a9e5e0_10a9e4e0();

private:
    int unk_00;
};

class UnkType_10a9e5e0
{
public:
    UnkType_10a9e5e0();

private:
    UnkType_10a9e5e0_10a9e4e0 unk_000;
    int unk_004;
    unsigned char unk_008[0x158 - 0x8];
    int unk_158;
};

// UnkType_10a9e5e0::UnkType_10a9e5e0
UnkType_10a9e5e0::UnkType_10a9e5e0()
{
    unk_158 = 0;
    unk_004 = 0;
}

// Constructor at VA 0x10a9e630: constructs the member at 0x00 with the constructor at VA
// 0x10a9e4e0, then zeroes the values at 0x158 and 0x04. The class names are invented; the offsets
// and the address are the binary's.

class UnkType_10a9e630_10a9e4e0
{
public:
    UnkType_10a9e630_10a9e4e0();

private:
    int unk_00;
};

class UnkType_10a9e630
{
public:
    UnkType_10a9e630();

private:
    UnkType_10a9e630_10a9e4e0 unk_000;
    int unk_004;
    unsigned char unk_008[0x158 - 0x8];
    int unk_158;
};

// UnkType_10a9e630::UnkType_10a9e630
UnkType_10a9e630::UnkType_10a9e630()
{
    unk_158 = 0;
    unk_004 = 0;
}

// Constructor at VA 0x10aff990. It runs the empty base constructor at VA 0x10d9d560, then builds
// the two tables at 0x04 and 0x158: each clears its flag at 0x08, the flag of each of its 40
// eight-byte entries and its flag at 0x150. The class, method and member names are invented; the
// table's lookup is named after what its uses show.

class UnkType_10aff990_Base
{
public:
    UnkType_10aff990_Base();
};

struct UnkType_10aff990_Entry
{
    // UnkType_10aff990_Entry::UnkType_10aff990_Entry
    UnkType_10aff990_Entry()
        : unk_0(0)
    {
    }

    bool unk_0;
    int unk_4;
};

class UnkType_10aff990_Slots
{
public:
    // UnkType_10aff990_Slots::UnkType_10aff990_Slots
    UnkType_10aff990_Slots()
        : unk_144(0)
    {
    }

    UnkType_10aff990_Entry unk_000[40];
    int unk_140;
    bool unk_144;
};

class UnkType_10aff990_Table
{
public:
    // UnkType_10aff990_Table::UnkType_10aff990_Table
    UnkType_10aff990_Table()
        : unk_8(0)
    {
    }

    // UnkType_10aff990_Table::Unk_Lookup
    bool Unk_Lookup(unsigned int Id)
    {
        bool bFound;
        UnkType_10aff990_Entry& Entry = unk_c.unk_000[Id % 40];
        if ( Entry.unk_0 )
        {
            Entry.unk_0 = true;
            unk_0 = Entry.unk_4;
            bFound = true;
        }
        else
        {
            bFound = false;
        }
        if ( Id >= 20 )
        {
            unk_c.unk_000[(Id - 20) % 40].unk_0 = false;
        }
        return bFound;
    }

private:
    int unk_0;
    int unk_4;
    bool unk_8;
    UnkType_10aff990_Slots unk_c;
};

class UnkType_10aff990 : public UnkType_10aff990_Base
{
public:
    UnkType_10aff990();

private:
    int unk_000;
    UnkType_10aff990_Table unk_004;
    UnkType_10aff990_Table unk_158;
};

// UnkType_10aff990::UnkType_10aff990
UnkType_10aff990::UnkType_10aff990()
{
}

// Constructor at VA 0x10aff9f0: constructs the member at 0x00 with the constructor at VA
// 0x10aff990, then zeroes the values at 0x158 and 0x04. The class names are invented; the offsets
// and the address are the binary's.

class UnkType_10aff9f0_10aff990
{
public:
    UnkType_10aff9f0_10aff990();

private:
    int unk_00;
};

class UnkType_10aff9f0
{
public:
    UnkType_10aff9f0();

private:
    UnkType_10aff9f0_10aff990 unk_000;
    int unk_004;
    unsigned char unk_008[0x158 - 0x8];
    int unk_158;
};

// UnkType_10aff9f0::UnkType_10aff9f0
UnkType_10aff9f0::UnkType_10aff9f0()
{
    unk_158 = 0;
    unk_004 = 0;
}
