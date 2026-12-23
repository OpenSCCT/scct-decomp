// do_ref.cpp -- functions at file offsets 0x48eb50 to 0x48ede0.

#include "quazal_globals.h"

// Thiscall method at VA 0x10d8eb50. Between the two calls on the object at 0x1131a678 (each skipped
// while the flag at 0x1131a67c is set) it decrements the 16-bit counts at 0x06 and 0x04; when the
// one at 0x04 reaches zero it stores 1 back and, after the second call, tail-calls the method at
// 0x10d86030. The class and method names are invented.

class UnkType_10d8eb50
{
public:
    void Unk_10d8eb50();
    void Unk_10d86030();

private:
    int unk_0;
    short unk_4;
    short unk_6;
};

// UnkType_10d8eb50::Unk_10d8eb50
void UnkType_10d8eb50::Unk_10d8eb50()
{
    bool bAlive = true;

    if ( !GUnk_1131a67c )
    {
        GUnk_1131a678.Unk_10d8b2f0();
    }
    unk_6--;
    if ( --unk_4 == 0 )
    {
        unk_4 = 1;
        bAlive = false;
    }
    if ( !GUnk_1131a67c )
    {
        GUnk_1131a678.Unk_10d8b300();
    }
    if ( !bAlive )
    {
        Unk_10d86030();
    }
}

// Thiscall method at VA 0x10d8ec20. It releases the object at 0x00, if any, through its method at
// 0x10d8eb50 when the flag at 0x08 is set or 0x10d86130 otherwise, and clears 0x00. Given a new
// object it stores it at 0x00 and, under the object at 0x1131a678 (skipped while the flag at
// 0x1131a67c is set), increments its 16-bit count at 0x04, and also the one at 0x06 when the flag
// at 0x08 is set. The class, method and member names are invented.

class UnkType_10d8ec20_Target
{
public:
    void Unk_10d86130();
    void Unk_10d8eb50();

    void IncrementUnk4()
    {
        if ( !GUnk_1131a67c )
        {
            GUnk_1131a678.Unk_10d8b2f0();
        }
        unk_4++;
        if ( !GUnk_1131a67c )
        {
            GUnk_1131a678.Unk_10d8b300();
        }
    }

    void IncrementUnk4And6()
    {
        if ( !GUnk_1131a67c )
        {
            GUnk_1131a678.Unk_10d8b2f0();
        }
        unk_4++;
        unk_6++;
        if ( !GUnk_1131a67c )
        {
            GUnk_1131a678.Unk_10d8b300();
        }
    }

    int unk_0;
    short unk_4;
    short unk_6;
};

class UnkType_10d8ec20
{
public:
    void Unk_10d8ec20(UnkType_10d8ec20_Target* Target);

private:
    UnkType_10d8ec20_Target* unk_0;
    int unk_4;
    bool unk_8;
};

// UnkType_10d8ec20::Unk_10d8ec20
void UnkType_10d8ec20::Unk_10d8ec20(UnkType_10d8ec20_Target* Target)
{
    if ( unk_0 )
    {
        if ( unk_8 )
        {
            unk_0->Unk_10d8eb50();
        }
        else
        {
            unk_0->Unk_10d86130();
        }
        unk_0 = 0;
    }
    if ( Target )
    {
        unk_0 = Target;
        if ( unk_8 )
        {
            Target->IncrementUnk4And6();
        }
        else
        {
            Target->IncrementUnk4();
        }
    }
}

// Thiscall method at VA 0x10d8ede0. It releases the object at 0x00, if any, through its method at
// 0x10d8eb50 when the flag at 0x08 is set or 0x10d86130 otherwise, and clears 0x00. Given an item,
// it then copies the item's word at 0x2c to 0x04 (reporting the code 0xe000000e through 0x10d977f0
// and storing 0 when the low 22 bits of that word are zero) and passes the item to its own method
// at 0x10d8ec20. It returns this. The class, method and member names are invented.

struct UnkType_10d8ede0_Item
{
    unsigned char unk_0[0x2c];
    unsigned int unk_2c;
};

class UnkType_10d8ede0_Target
{
public:
    void Unk_10d86130();
    void Unk_10d8eb50();
};

void Unk_10d977f0(int First, int Second, unsigned int Code, int Fourth);

class UnkType_10d8ede0
{
public:
    UnkType_10d8ede0& Unk_10d8ede0(UnkType_10d8ede0_Item* Item);
    void Unk_10d8ec20(UnkType_10d8ede0_Item* Item);

private:
    UnkType_10d8ede0_Target* unk_0;
    unsigned int unk_4;
    bool unk_8;
};

// UnkType_10d8ede0::Unk_10d8ede0
UnkType_10d8ede0& UnkType_10d8ede0::Unk_10d8ede0(UnkType_10d8ede0_Item* Item)
{
    unsigned int Value;

    if ( unk_0 )
    {
        if ( unk_8 )
        {
            unk_0->Unk_10d8eb50();
        }
        else
        {
            unk_0->Unk_10d86130();
        }
        unk_0 = 0;
    }
    if ( Item )
    {
        Value = Item->unk_2c;
        if ( ( Value & 0x3fffff ) == 0 )
        {
            Unk_10d977f0(0, 0, 0xe000000e, 0);
            Value = 0;
        }
        unk_4 = Value;
        Unk_10d8ec20(Item);
    }
    return *this;
}
