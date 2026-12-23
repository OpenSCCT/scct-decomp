// hk_import_lookup.cpp -- functions at file offsets 0x57c970 to 0x586950.

#include "memory_global.h"

// Thiscall method at VA 0x10e7c970: walks the array of object pointers at 0xec and returns the
// first object whose name (member at 0x08) the cdecl function at VA 0x10dffc00 reports equal to the
// name it is given (result 0), or null. guess: a lookup by name with a string comparison. The class
// and method names are invented.

int Unk_10dffc00(const unsigned short* First, const unsigned short* Second);

struct UnkType_10e7c970_Item
{
    int unk_00;
    int unk_04;
    const unsigned short* unk_08;
};

struct UnkType_10e7c970_Array
{
    UnkType_10e7c970_Item** unk_00;
    int unk_04;
    int unk_08;

    // UnkType_10e7c970_Array::Begin
    UnkType_10e7c970_Item** Begin()
    {
        return unk_00;
    }

    // UnkType_10e7c970_Array::End
    UnkType_10e7c970_Item** End()
    {
        return unk_00 + unk_04;
    }
};

class UnkType_10e7c970
{
public:
    UnkType_10e7c970_Item* Unk_10e7c970(const unsigned short* Name);

private:
    int unk_00[59];
    UnkType_10e7c970_Array unk_ec;
};

// UnkType_10e7c970::Unk_10e7c970
UnkType_10e7c970_Item* UnkType_10e7c970::Unk_10e7c970(const unsigned short* Name)
{
    for ( UnkType_10e7c970_Item** Item = unk_ec.Begin(); Item < unk_ec.End(); Item++ )
    {
        const unsigned short* ItemName = (*Item)->unk_08;
        if ( Unk_10dffc00(ItemName, Name) == 0 )
        {
            return *Item;
        }
    }
    return 0;
}

// Thiscall method at VA 0x10e7ca20: walks the array of object pointers at 0xf8 and returns the
// first object whose name (member at 0x08) the cdecl function at VA 0x10dffc00 reports equal to the
// name it is given (result 0), or null. guess: a lookup by name with a string comparison. The class
// and method names are invented.

struct UnkType_10e7ca20_Item
{
    int unk_00;
    int unk_04;
    const unsigned short* unk_08;
};

struct UnkType_10e7ca20_Array
{
    UnkType_10e7ca20_Item** unk_00;
    int unk_04;
    int unk_08;

    // UnkType_10e7ca20_Array::Begin
    UnkType_10e7ca20_Item** Begin()
    {
        return unk_00;
    }

    // UnkType_10e7ca20_Array::End
    UnkType_10e7ca20_Item** End()
    {
        return unk_00 + unk_04;
    }
};

class UnkType_10e7ca20
{
public:
    UnkType_10e7ca20_Item* Unk_10e7ca20(const unsigned short* Name);

private:
    int unk_00[62];
    UnkType_10e7ca20_Array unk_f8;
};

// UnkType_10e7ca20::Unk_10e7ca20
UnkType_10e7ca20_Item* UnkType_10e7ca20::Unk_10e7ca20(const unsigned short* Name)
{
    for ( UnkType_10e7ca20_Item** Item = unk_f8.Begin(); Item < unk_f8.End(); Item++ )
    {
        const unsigned short* ItemName = (*Item)->unk_08;
        if ( Unk_10dffc00(ItemName, Name) == 0 )
        {
            return *Item;
        }
    }
    return 0;
}

// Thiscall method at VA 0x10e7f490: walks the array of object pointers at 0xe4 and returns the
// first object whose name (member at 0x08) the cdecl function at VA 0x10dffc00 reports equal to the
// name it is given (result 0), or null. guess: a lookup by name with a string comparison. The class
// and method names are invented.

struct UnkType_10e7f490_Item
{
    int unk_00;
    int unk_04;
    const unsigned short* unk_08;
};

struct UnkType_10e7f490_Array
{
    UnkType_10e7f490_Item** unk_00;
    int unk_04;
    int unk_08;

    // UnkType_10e7f490_Array::Begin
    UnkType_10e7f490_Item** Begin()
    {
        return unk_00;
    }

    // UnkType_10e7f490_Array::End
    UnkType_10e7f490_Item** End()
    {
        return unk_00 + unk_04;
    }
};

class UnkType_10e7f490
{
public:
    UnkType_10e7f490_Item* Unk_10e7f490(const unsigned short* Name);

private:
    int unk_00[57];
    UnkType_10e7f490_Array unk_e4;
};

// UnkType_10e7f490::Unk_10e7f490
UnkType_10e7f490_Item* UnkType_10e7f490::Unk_10e7f490(const unsigned short* Name)
{
    for ( UnkType_10e7f490_Item** Item = unk_e4.Begin(); Item < unk_e4.End(); Item++ )
    {
        const unsigned short* ItemName = (*Item)->unk_08;
        if ( Unk_10dffc00(ItemName, Name) == 0 )
        {
            return *Item;
        }
    }
    return 0;
}

// Thiscall method at VA 0x10e7fc40: walks the array of object pointers at 0x110 and returns the
// first object whose name (member at 0x08) the cdecl function at VA 0x10dffc00 reports equal to the
// name it is given (result 0), or null. guess: a lookup by name with a string comparison. The class
// and method names are invented.

struct UnkType_10e7fc40_Item
{
    int unk_00;
    int unk_04;
    const unsigned short* unk_08;
};

struct UnkType_10e7fc40_Array
{
    UnkType_10e7fc40_Item** unk_00;
    int unk_04;
    int unk_08;

    // UnkType_10e7fc40_Array::Begin
    UnkType_10e7fc40_Item** Begin()
    {
        return unk_00;
    }

    // UnkType_10e7fc40_Array::End
    UnkType_10e7fc40_Item** End()
    {
        return unk_00 + unk_04;
    }
};

class UnkType_10e7fc40
{
public:
    UnkType_10e7fc40_Item* Unk_10e7fc40(const unsigned short* Name);

private:
    int unk_00[68];
    UnkType_10e7fc40_Array unk_110;
};

// UnkType_10e7fc40::Unk_10e7fc40
UnkType_10e7fc40_Item* UnkType_10e7fc40::Unk_10e7fc40(const unsigned short* Name)
{
    for ( UnkType_10e7fc40_Item** Item = unk_110.Begin(); Item < unk_110.End(); Item++ )
    {
        const unsigned short* ItemName = (*Item)->unk_08;
        if ( Unk_10dffc00(ItemName, Name) == 0 )
        {
            return *Item;
        }
    }
    return 0;
}

// Thiscall method at VA 0x10e7fca0: walks the array of object pointers at 0x104 and returns the
// first object whose name (member at 0x08) the cdecl function at VA 0x10dffc00 reports equal to the
// name it is given (result 0), or null. guess: a lookup by name with a string comparison. The class
// and method names are invented.

struct UnkType_10e7fca0_Item
{
    int unk_00;
    int unk_04;
    const unsigned short* unk_08;
};

struct UnkType_10e7fca0_Array
{
    UnkType_10e7fca0_Item** unk_00;
    int unk_04;
    int unk_08;

    // UnkType_10e7fca0_Array::Begin
    UnkType_10e7fca0_Item** Begin()
    {
        return unk_00;
    }

    // UnkType_10e7fca0_Array::End
    UnkType_10e7fca0_Item** End()
    {
        return unk_00 + unk_04;
    }
};

class UnkType_10e7fca0
{
public:
    UnkType_10e7fca0_Item* Unk_10e7fca0(const unsigned short* Name);

private:
    int unk_00[65];
    UnkType_10e7fca0_Array unk_104;
};

// UnkType_10e7fca0::Unk_10e7fca0
UnkType_10e7fca0_Item* UnkType_10e7fca0::Unk_10e7fca0(const unsigned short* Name)
{
    for ( UnkType_10e7fca0_Item** Item = unk_104.Begin(); Item < unk_104.End(); Item++ )
    {
        const unsigned short* ItemName = (*Item)->unk_08;
        if ( Unk_10dffc00(ItemName, Name) == 0 )
        {
            return *Item;
        }
    }
    return 0;
}

// Thiscall method at VA 0x10e7fda0: walks the array of object pointers at 0x104 and sums the member
// at 0xe8 of every object whose name (third virtual method) the cdecl function at VA 0x10dffc00
// reports equal to "FastConstraintSolver". The class and method names are invented.

int Unk_10dffc00(const char* First, const char* Second);

class UnkType_10e7fda0_Item
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual const char* VirtualSlot2();

    int unk_04[0xe4 / 4];
    int unk_e8;
};

struct UnkType_10e7fda0_Array
{
    UnkType_10e7fda0_Item** unk_00;
    int unk_04;
    int unk_08;

    // UnkType_10e7fda0_Array::Begin
    UnkType_10e7fda0_Item** Begin()
    {
        return unk_00;
    }

    // UnkType_10e7fda0_Array::End
    UnkType_10e7fda0_Item** End()
    {
        return unk_00 + unk_04;
    }
};

class UnkType_10e7fda0
{
public:
    int Unk_10e7fda0();

private:
    int unk_00[0x104 / 4];
    UnkType_10e7fda0_Array unk_104;
};

// UnkType_10e7fda0::Unk_10e7fda0
int UnkType_10e7fda0::Unk_10e7fda0()
{
    int Total = 0;
    for ( UnkType_10e7fda0_Item** Item = unk_104.Begin(); Item < unk_104.End(); Item++ )
    {
        if ( Unk_10dffc00((*Item)->VirtualSlot2(), "FastConstraintSolver") == 0 )
        {
            Total += (*Item)->unk_e8;
        }
    }
    return Total;
}

// Thiscall method at VA 0x10e83c70: returns the first entry of the pointer array at 0xe4 whose name
// (0x08) the function at VA 0x10dffc00 reports equal to Name, or to the string that VA 0x10dffe20
// makes from the result of VA 0x10e00090 for Name (freed through the allocator's second virtual
// method after the test); null when none matches. guess: a lookup by name that also tries a
// converted spelling. All names are invented; the addresses are the binary's.

const unsigned short* Unk_10e00090(const unsigned short* Name);

unsigned short* Unk_10dffe20(const unsigned short* Text);

struct UnkType_10e83c70_Entry
{
    int unk_00;
    int unk_04;
    const unsigned short* unk_08;
};

struct UnkType_10e83c70_Array
{
    UnkType_10e83c70_Entry** unk_00;
    int unk_04;
    int unk_08;

    // UnkType_10e83c70_Array::Begin
    UnkType_10e83c70_Entry** Begin()
    {
        return unk_00;
    }

    // UnkType_10e83c70_Array::End
    UnkType_10e83c70_Entry** End()
    {
        return unk_00 + unk_04;
    }
};

class UnkType_10e83c70
{
public:
    UnkType_10e83c70_Entry* Unk_10e83c70(const unsigned short* Name);

private:
    int unk_00[0xe4 / 4];
    UnkType_10e83c70_Array unk_e4;
};

// UnkType_10e83c70::Unk_10e83c70
UnkType_10e83c70_Entry* UnkType_10e83c70::Unk_10e83c70(const unsigned short* Name)
{
    for ( UnkType_10e83c70_Entry** Entry = unk_e4.Begin(); Entry < unk_e4.End(); Entry++ )
    {
        const unsigned short* EntryName = (*Entry)->unk_08;

        if ( Unk_10dffc00(EntryName, Name) == 0 )
        {
            return *Entry;
        }

        unsigned short* Converted = Unk_10dffe20(Unk_10e00090(Name));

        EntryName = (*Entry)->unk_08;
        if ( Unk_10dffc00(EntryName, Converted) == 0 )
        {
            GUnk_1131b3d8->VirtualSlot1(Converted);
            return *Entry;
        }
        GUnk_1131b3d8->VirtualSlot1(Converted);
    }
    return 0;
}

// Thiscall method at VA 0x10e84370: walks the array of object pointers at 0xe4 and returns the
// first object whose name (member at 0x08) the cdecl function at VA 0x10dffc00 reports equal to the
// name it is given (result 0), or null. guess: a lookup by name with a string comparison. The class
// and method names are invented.

struct UnkType_10e84370_Item
{
    int unk_00;
    int unk_04;
    const unsigned short* unk_08;
};

struct UnkType_10e84370_Array
{
    UnkType_10e84370_Item** unk_00;
    int unk_04;
    int unk_08;

    // UnkType_10e84370_Array::Begin
    UnkType_10e84370_Item** Begin()
    {
        return unk_00;
    }

    // UnkType_10e84370_Array::End
    UnkType_10e84370_Item** End()
    {
        return unk_00 + unk_04;
    }
};

class UnkType_10e84370
{
public:
    UnkType_10e84370_Item* Unk_10e84370(const unsigned short* Name);

private:
    int unk_00[57];
    UnkType_10e84370_Array unk_e4;
};

// UnkType_10e84370::Unk_10e84370
UnkType_10e84370_Item* UnkType_10e84370::Unk_10e84370(const unsigned short* Name)
{
    for ( UnkType_10e84370_Item** Item = unk_e4.Begin(); Item < unk_e4.End(); Item++ )
    {
        const unsigned short* ItemName = (*Item)->unk_08;
        if ( Unk_10dffc00(ItemName, Name) == 0 )
        {
            return *Item;
        }
    }
    return 0;
}

// Thiscall method at VA 0x10e86950: walks the array of object pointers at 0xe4 and returns the
// first object whose name (member at 0x08) the cdecl function at VA 0x10dffc00 reports equal to the
// name it is given (result 0), or null. guess: a lookup by name with a string comparison. The class
// and method names are invented.

struct UnkType_10e86950_Item
{
    int unk_00;
    int unk_04;
    const unsigned short* unk_08;
};

struct UnkType_10e86950_Array
{
    UnkType_10e86950_Item** unk_00;
    int unk_04;
    int unk_08;

    // UnkType_10e86950_Array::Begin
    UnkType_10e86950_Item** Begin()
    {
        return unk_00;
    }

    // UnkType_10e86950_Array::End
    UnkType_10e86950_Item** End()
    {
        return unk_00 + unk_04;
    }
};

class UnkType_10e86950
{
public:
    UnkType_10e86950_Item* Unk_10e86950(const unsigned short* Name);

private:
    int unk_00[57];
    UnkType_10e86950_Array unk_e4;
};

// UnkType_10e86950::Unk_10e86950
UnkType_10e86950_Item* UnkType_10e86950::Unk_10e86950(const unsigned short* Name)
{
    for ( UnkType_10e86950_Item** Item = unk_e4.Begin(); Item < unk_e4.End(); Item++ )
    {
        const unsigned short* ItemName = (*Item)->unk_08;
        if ( Unk_10dffc00(ItemName, Name) == 0 )
        {
            return *Item;
        }
    }
    return 0;
}
