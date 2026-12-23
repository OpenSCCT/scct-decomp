// simulation_checksums.cpp -- functions at file offsets 0x4f9510 to 0x4fa2f0.

#include "simulation_checksum_value.h"

// Constructor at VA 0x10df9510: constructs the member at offset 4 with the constructor at VA
// 0x10df4270, then clears the byte at offset 0. All names are invented.

class UnkType_10df4270
{
public:
    UnkType_10df4270();

private:
    int unk_00;
};

class UnkType_10df9510
{
public:
    UnkType_10df9510();

private:
    unsigned char unk_00;
    UnkType_10df4270 unk_04;
};

// UnkType_10df9510::UnkType_10df9510
UnkType_10df9510::UnkType_10df9510()
{
    unk_00 = 0;
}

// Constructor at VA 0x10df9b40: constructs its base (VA 0x10d9d560) and three rings of forty slots
// at 0x08, 0xb8 and 0x208, whose constructors clear their leading flag, the flag of every slot and
// their trailing flag. The class and member names are invented; the offsets and the address are the
// binary's.

template<class T> class UnkType_10df9b40_Slots
{
public:
    UnkType_10df9b40_Slots()
    {
        Flag = false;
    }

    struct Slot
    {
        Slot()
            : Used(false)
        {
        }

        bool Used;
        T Value;
    };

    Slot Slots[40];
    T Last;
    bool Flag;
};

template<class T> class UnkType_10df9b40_Ring
{
public:
    UnkType_10df9b40_Ring()
        : unk_00(false)
    {
    }

    bool unk_00;
    UnkType_10df9b40_Slots<T> Slots;
};

class UnkType_10df9b40_Base
{
public:
    UnkType_10df9b40_Base();

    int unk_00;
    int unk_04;
};

class UnkType_10df9b40 : public UnkType_10df9b40_Base
{
public:
    UnkType_10df9b40();

    UnkType_10df9b40_Ring<short> unk_08;
    int unk_b0;
    int unk_b4;
    UnkType_10df9b40_Ring<int> unk_b8;
    int unk_204;
    UnkType_10df9b40_Ring<short> unk_208;
};

// UnkType_10df9b40::UnkType_10df9b40
UnkType_10df9b40::UnkType_10df9b40()
{
}

// Method at VA 0x10df9c30: compares the member at 0x08 of its first argument with the names
// L"SimulationChecksum" and L"UserChecksum0" to L"UserChecksum2" (method at VA 0x10d7d020), then
// L"UserChecksum3" and L"UserChecksum4" (method at VA 0x10a9c7b0), stopping at the first match; it
// formats none of them and always returns false. The class, method and member names are invented;
// the strings and addresses are the binary's.

class UnkType_10df9c30_Name
{
public:
    UnkType_10df9c30_Name(const unsigned short* Text);
    ~UnkType_10df9c30_Name();

    int unk_00;
};

class UnkType_10df9c30_Key
{
public:
    bool Unk_10d7d020(const UnkType_10df9c30_Name& Name);
    bool Unk_10a9c7b0(const unsigned short* Name);
};

class UnkType_10df9c30_Arg
{
public:
    unsigned char unk_00[0x08];
    UnkType_10df9c30_Key unk_08;
};

class UnkType_10df9c30
{
public:
    bool Unk_10df9c30(UnkType_10df9c30_Arg* Arg, unsigned short* Out);
};

// UnkType_10df9c30::Unk_10df9c30
bool UnkType_10df9c30::Unk_10df9c30(UnkType_10df9c30_Arg* Arg, unsigned short* Out)
{
    if ( Arg->unk_08.Unk_10d7d020(UnkType_10df9c30_Name(L"SimulationChecksum")) )
    {
        return false;
    }
    if ( Arg->unk_08.Unk_10d7d020(UnkType_10df9c30_Name(L"UserChecksum0")) )
    {
        return false;
    }
    if ( Arg->unk_08.Unk_10d7d020(UnkType_10df9c30_Name(L"UserChecksum1")) )
    {
        return false;
    }
    if ( Arg->unk_08.Unk_10d7d020(UnkType_10df9c30_Name(L"UserChecksum2")) )
    {
        return false;
    }
    if ( Arg->unk_08.Unk_10a9c7b0(L"UserChecksum3") )
    {
        return false;
    }
    if ( Arg->unk_08.Unk_10a9c7b0(L"UserChecksum4") )
    {
        return false;
    }
    return false;
}

// Method at VA 0x10df9d00: calls the method at VA 0x10d9e850 on its first argument with the first
// word of each of the six 0x154-byte entries at 0x04. The class, method and member names are
// invented; the offsets and the address are the binary's.

class UnkType_10df9d00_Entry
{
public:
    int unk_00;
    unsigned char unk_04[0x150];
};

class UnkType_10df9d00_Target
{
public:
    void Unk_10d9e850(int Value);
};

class UnkType_10df9d00
{
public:
    void Unk_10df9d00(UnkType_10df9d00_Target* Target, int Arg1, int Arg2, int Arg3);

    int unk_00;
    UnkType_10df9d00_Entry unk_04[6];
};

// UnkType_10df9d00::Unk_10df9d00
void UnkType_10df9d00::Unk_10df9d00(UnkType_10df9d00_Target* Target, int Arg1, int Arg2, int Arg3)
{
    Target->Unk_10d9e850(unk_04[0].unk_00);
    Target->Unk_10d9e850(unk_04[1].unk_00);
    Target->Unk_10d9e850(unk_04[2].unk_00);
    Target->Unk_10d9e850(unk_04[3].unk_00);
    Target->Unk_10d9e850(unk_04[4].unk_00);
    Target->Unk_10d9e850(unk_04[5].unk_00);
}

// Method at VA 0x10df9e50: on entry 0 of the six 0x154-byte entries at 0x04, takes the value of the
// slot the argument selects in a ring of 40 eight-byte slots when that slot is set, clears the slot
// twenty places back, and returns whether a value was taken. The value type's destructor is the
// empty function at VA 0x10df4290. The class, method and member names are invented; the offsets and
// the address are the binary's.

class UnkType_10df9e50_Slot
{
public:
    bool unk_00;
    UnkType_10df9e50_Value unk_04;
};

class UnkType_10df9e50_Entry
{
public:
    UnkType_10df9e50_Value unk_00;
    int unk_04;
    int unk_08;
    UnkType_10df9e50_Slot unk_0c[40];
    int unk_14c;
    int unk_150;
};

class UnkType_10df9e50
{
public:
    bool Unk_10df9e50(unsigned int Index);

    int unk_00;
    UnkType_10df9e50_Entry unk_04[6];
};

// UnkType_10df9e50::Unk_10df9e50
bool UnkType_10df9e50::Unk_10df9e50(unsigned int Index)
{
    bool Found;
    UnkType_10df9e50_Entry& Entry = unk_04[0];
    UnkType_10df9e50_Slot& Slot = Entry.unk_0c[Index % 40];
    if ( Slot.unk_00 )
    {
        Slot.unk_00 = true;
        Entry.unk_00 = Slot.unk_04;
        Found = true;
    }
    else
    {
        Found = false;
    }
    if ( Index >= 20 )
    {
        Entry.unk_0c[( Index - 20 ) % 40].unk_00 = false;
    }
    return Found;
}

// Method at VA 0x10df9f30: on entry 1 of the six 0x154-byte entries at 0x04, takes the value of the
// slot the argument selects in a ring of 40 eight-byte slots when that slot is set, clears the slot
// twenty places back, and returns whether a value was taken. The value type's destructor is the
// empty function at VA 0x10df4290. The class, method and member names are invented; the offsets and
// the address are the binary's.

class UnkType_10df9f30_Value
{
public:
    ~UnkType_10df9f30_Value();

    UnkType_10df9f30_Value operator=(const UnkType_10df9f30_Value& Other)
    {
        unk_00 = Other.unk_00;
        return *this;
    }

    int unk_00;
};

class UnkType_10df9f30_Slot
{
public:
    bool unk_00;
    UnkType_10df9f30_Value unk_04;
};

class UnkType_10df9f30_Entry
{
public:
    UnkType_10df9f30_Value unk_00;
    int unk_04;
    int unk_08;
    UnkType_10df9f30_Slot unk_0c[40];
    int unk_14c;
    int unk_150;
};

class UnkType_10df9f30
{
public:
    bool Unk_10df9f30(unsigned int Index);

    int unk_00;
    UnkType_10df9f30_Entry unk_04[6];
};

// UnkType_10df9f30::Unk_10df9f30
bool UnkType_10df9f30::Unk_10df9f30(unsigned int Index)
{
    bool Found;
    UnkType_10df9f30_Entry& Entry = unk_04[1];
    UnkType_10df9f30_Slot& Slot = Entry.unk_0c[Index % 40];
    if ( Slot.unk_00 )
    {
        Slot.unk_00 = true;
        Entry.unk_00 = Slot.unk_04;
        Found = true;
    }
    else
    {
        Found = false;
    }
    if ( Index >= 20 )
    {
        Entry.unk_0c[( Index - 20 ) % 40].unk_00 = false;
    }
    return Found;
}

// Method at VA 0x10dfa020: on entry 2 of the six 0x154-byte entries at 0x04, takes the value of the
// slot the argument selects in a ring of 40 eight-byte slots when that slot is set, clears the slot
// twenty places back, and returns whether a value was taken. The value type's destructor is the
// empty function at VA 0x10df4290. The class, method and member names are invented; the offsets and
// the address are the binary's.

class UnkType_10dfa020_Value
{
public:
    ~UnkType_10dfa020_Value();

    UnkType_10dfa020_Value operator=(const UnkType_10dfa020_Value& Other)
    {
        unk_00 = Other.unk_00;
        return *this;
    }

    int unk_00;
};

class UnkType_10dfa020_Slot
{
public:
    bool unk_00;
    UnkType_10dfa020_Value unk_04;
};

class UnkType_10dfa020_Entry
{
public:
    UnkType_10dfa020_Value unk_00;
    int unk_04;
    int unk_08;
    UnkType_10dfa020_Slot unk_0c[40];
    int unk_14c;
    int unk_150;
};

class UnkType_10dfa020
{
public:
    bool Unk_10dfa020(unsigned int Index);

    int unk_00;
    UnkType_10dfa020_Entry unk_04[6];
};

// UnkType_10dfa020::Unk_10dfa020
bool UnkType_10dfa020::Unk_10dfa020(unsigned int Index)
{
    bool Found;
    UnkType_10dfa020_Entry& Entry = unk_04[2];
    UnkType_10dfa020_Slot& Slot = Entry.unk_0c[Index % 40];
    if ( Slot.unk_00 )
    {
        Slot.unk_00 = true;
        Entry.unk_00 = Slot.unk_04;
        Found = true;
    }
    else
    {
        Found = false;
    }
    if ( Index >= 20 )
    {
        Entry.unk_0c[( Index - 20 ) % 40].unk_00 = false;
    }
    return Found;
}

// Method at VA 0x10dfa110: on entry 3 of the six 0x154-byte entries at 0x04, takes the value of the
// slot the argument selects in a ring of 40 eight-byte slots when that slot is set, clears the slot
// twenty places back, and returns whether a value was taken. The value type's destructor is the
// empty function at VA 0x10df4290. The class, method and member names are invented; the offsets and
// the address are the binary's.

class UnkType_10dfa110_Value
{
public:
    ~UnkType_10dfa110_Value();

    UnkType_10dfa110_Value operator=(const UnkType_10dfa110_Value& Other)
    {
        unk_00 = Other.unk_00;
        return *this;
    }

    int unk_00;
};

class UnkType_10dfa110_Slot
{
public:
    bool unk_00;
    UnkType_10dfa110_Value unk_04;
};

class UnkType_10dfa110_Entry
{
public:
    UnkType_10dfa110_Value unk_00;
    int unk_04;
    int unk_08;
    UnkType_10dfa110_Slot unk_0c[40];
    int unk_14c;
    int unk_150;
};

class UnkType_10dfa110
{
public:
    bool Unk_10dfa110(unsigned int Index);

    int unk_00;
    UnkType_10dfa110_Entry unk_04[6];
};

// UnkType_10dfa110::Unk_10dfa110
bool UnkType_10dfa110::Unk_10dfa110(unsigned int Index)
{
    bool Found;
    UnkType_10dfa110_Entry& Entry = unk_04[3];
    UnkType_10dfa110_Slot& Slot = Entry.unk_0c[Index % 40];
    if ( Slot.unk_00 )
    {
        Slot.unk_00 = true;
        Entry.unk_00 = Slot.unk_04;
        Found = true;
    }
    else
    {
        Found = false;
    }
    if ( Index >= 20 )
    {
        Entry.unk_0c[( Index - 20 ) % 40].unk_00 = false;
    }
    return Found;
}

// Method at VA 0x10dfa200: on entry 4 of the six 0x154-byte entries at 0x04, takes the value of the
// slot the argument selects in a ring of 40 eight-byte slots when that slot is set, clears the slot
// twenty places back, and returns whether a value was taken. The value type's destructor is the
// empty function at VA 0x10df4290. The class, method and member names are invented; the offsets and
// the address are the binary's.

class UnkType_10dfa200_Value
{
public:
    ~UnkType_10dfa200_Value();

    UnkType_10dfa200_Value operator=(const UnkType_10dfa200_Value& Other)
    {
        unk_00 = Other.unk_00;
        return *this;
    }

    int unk_00;
};

class UnkType_10dfa200_Slot
{
public:
    bool unk_00;
    UnkType_10dfa200_Value unk_04;
};

class UnkType_10dfa200_Entry
{
public:
    UnkType_10dfa200_Value unk_00;
    int unk_04;
    int unk_08;
    UnkType_10dfa200_Slot unk_0c[40];
    int unk_14c;
    int unk_150;
};

class UnkType_10dfa200
{
public:
    bool Unk_10dfa200(unsigned int Index);

    int unk_00;
    UnkType_10dfa200_Entry unk_04[6];
};

// UnkType_10dfa200::Unk_10dfa200
bool UnkType_10dfa200::Unk_10dfa200(unsigned int Index)
{
    bool Found;
    UnkType_10dfa200_Entry& Entry = unk_04[4];
    UnkType_10dfa200_Slot& Slot = Entry.unk_0c[Index % 40];
    if ( Slot.unk_00 )
    {
        Slot.unk_00 = true;
        Entry.unk_00 = Slot.unk_04;
        Found = true;
    }
    else
    {
        Found = false;
    }
    if ( Index >= 20 )
    {
        Entry.unk_0c[( Index - 20 ) % 40].unk_00 = false;
    }
    return Found;
}

// Method at VA 0x10dfa2f0: on entry 5 of the six 0x154-byte entries at 0x04, takes the value of the
// slot the argument selects in a ring of 40 eight-byte slots when that slot is set, clears the slot
// twenty places back, and returns whether a value was taken. The value type's destructor is the
// empty function at VA 0x10df4290. The class, method and member names are invented; the offsets and
// the address are the binary's.

class UnkType_10dfa2f0_Value
{
public:
    ~UnkType_10dfa2f0_Value();

    UnkType_10dfa2f0_Value operator=(const UnkType_10dfa2f0_Value& Other)
    {
        unk_00 = Other.unk_00;
        return *this;
    }

    int unk_00;
};

class UnkType_10dfa2f0_Slot
{
public:
    bool unk_00;
    UnkType_10dfa2f0_Value unk_04;
};

class UnkType_10dfa2f0_Entry
{
public:
    UnkType_10dfa2f0_Value unk_00;
    int unk_04;
    int unk_08;
    UnkType_10dfa2f0_Slot unk_0c[40];
    int unk_14c;
    int unk_150;
};

class UnkType_10dfa2f0
{
public:
    bool Unk_10dfa2f0(unsigned int Index);

    int unk_00;
    UnkType_10dfa2f0_Entry unk_04[6];
};

// UnkType_10dfa2f0::Unk_10dfa2f0
bool UnkType_10dfa2f0::Unk_10dfa2f0(unsigned int Index)
{
    bool Found;
    UnkType_10dfa2f0_Entry& Entry = unk_04[5];
    UnkType_10dfa2f0_Slot& Slot = Entry.unk_0c[Index % 40];
    if ( Slot.unk_00 )
    {
        Slot.unk_00 = true;
        Entry.unk_00 = Slot.unk_04;
        Found = true;
    }
    else
    {
        Found = false;
    }
    if ( Index >= 20 )
    {
        Entry.unk_0c[( Index - 20 ) % 40].unk_00 = false;
    }
    return Found;
}
