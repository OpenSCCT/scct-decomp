// static_mesh_actor.cpp -- virtual function 52 of AStaticMeshActor.

#include "../level/level_globals.h"

// File offset 0x8dc90, VA 0x1098dc90: it returns the array at offset 0x328 when its argument is
// nonzero or when one of its four words is nonzero, and 0 otherwise. The class and method names are
// invented; the offset and the bytes are the binary's.

class UnkType_1098dc90
{
public:
    int *UnkFindNonZero(unsigned char Flag);

private:
    unsigned char unk_00[0x328];    // not read by this function
    int unk_328[4];
};

// UnkType_1098dc90::UnkFindNonZero
int *UnkType_1098dc90::UnkFindNonZero(unsigned char Flag)
{
    if ( Flag != 0 )
    {
        return unk_328;
    }
    for ( int i = 0; i < 4; ++i )
    {
        if ( unk_328[i] != 0 )
        {
            return unk_328;
        }
    }
    return 0;
}

// File offset 0x8dce0, VA 0x1098dce0: it returns the word at offset 0x40 of the object that the
// pointer at offset 0x33c designates, or 0 when that pointer is null. The class and struct names
// are invented; the offset and the bytes are the binary's.

struct UnkType_1098dce0_Target
{
    unsigned char unk_00[0x40];     // not read by these functions
    int unk_40;
};

class UnkType_1098dce0
{
public:
    int UnkGet40() const;

private:
    unsigned char unk_00[0x33c];    // not read by this function
    UnkType_1098dce0_Target *unk_33c;
};

// UnkType_1098dce0::UnkGet40
int UnkType_1098dce0::UnkGet40() const
{
    if ( unk_33c != 0 )
    {
        return unk_33c->unk_40;
    }
    return 0;
}

// File offset 0x8dd00, VA 0x1098dd00: it stores its argument in the word at offset 0x40 of the
// object that the pointer at offset 0x33c designates, when that pointer is not null. The class,
// struct and method names are invented; the offset and the bytes are the binary's.

struct UnkType_1098dd00_Target
{
    unsigned char unk_00[0x40];     // not read by these functions
    int unk_40;
};

class UnkType_1098dd00
{
public:
    void UnkSet40(int Value);

private:
    unsigned char unk_00[0x33c];    // not read by this function
    UnkType_1098dd00_Target *unk_33c;
};

// UnkType_1098dd00::UnkSet40
void UnkType_1098dd00::UnkSet40(int Value)
{
    if ( unk_33c != 0 )
    {
        unk_33c->unk_40 = Value;
    }
}

// Method at VA 0x1098dd20: if the pointer at 0x33c is set, calls virtual slot 9 (vtable offset
// 0x24) on the object it points to; then clears the pointer. The class, member and method names are
// invented; the offset and the slot are the binary's.

class UnkType_1098dd20_33c
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
};

class UnkType_1098dd20
{
public:
    void Unk_1098dd20();

private:
    unsigned char unk_000[0x33c];
    UnkType_1098dd20_33c* unk_33c;
};

// UnkType_1098dd20::Unk_1098dd20
void UnkType_1098dd20::Unk_1098dd20()
{
    if ( unk_33c )
    {
        unk_33c->VirtualSlot9();
    }
    unk_33c = 0;
}

// Method at VA 0x1098fdb0: calls the method at VA 0x1098fd40, clears the byte at 0x2f4 and, when
// the value at 0x308 is set, sets the bytes at 0x22d and 0x22f. The class, member and method names
// are invented; the offsets and the address are the binary's.

class UnkType_1098fdb0
{
public:
    void Unk_1098fdb0();
    void Unk_1098fd40();

private:
    unsigned char unk_000[0x22d];
    bool unk_22d;
    unsigned char unk_22e;
    bool unk_22f;
    unsigned char unk_230[0x2f4 - 0x230];
    bool unk_2f4;
    unsigned char unk_2f5[0x308 - 0x2f5];
    int unk_308;
};

// UnkType_1098fdb0::Unk_1098fdb0
void UnkType_1098fdb0::Unk_1098fdb0()
{
    Unk_1098fd40();
    unk_2f4 = false;
    if ( unk_308 )
    {
        unk_22d = true;
        unk_22f = true;
    }
}

// File offset 0xc4040, VA 0x109c4040: it returns 1 when the word at offset 0x31c is nonzero, and 0
// otherwise. The class and method names are invented; the offset and the bytes are the binary's.

class UnkType_109c4040
{
public:
    int UnkHas31c() const;

private:
    unsigned char unk_00[0x31c];    // not read by this function
    int unk_31c;
};

// UnkType_109c4040::UnkHas31c
int UnkType_109c4040::UnkHas31c() const
{
    return unk_31c != 0;
}

// File offset 0xc40b0, VA 0x109c40b0: it returns 1 when bit 22 of the word at offset 0x28 is set
// and bit 17 of the word at 0x2c is not, and 0 otherwise. The class and method names are invented;
// the offset and the bytes are the binary's.

class UnkType_109c40b0
{
public:
    int UnkFlagPair() const;

private:
    unsigned char unk_00[0x28];     // not read by this function
    int unk_28;
    int unk_2c;
};

// UnkType_109c40b0::UnkFlagPair
int UnkType_109c40b0::UnkFlagPair() const
{
    if ( ( unk_28 & 0x400000 ) != 0 && ( unk_2c & 0x20000 ) == 0 )
    {
        return 1;
    }
    return 0;
}

// Method at VA 0x109c4110 returning a 64-byte record: when the global at VA 0x11232794 is set,
// returns what the method at VA 0x1092bcd0 returns; otherwise, unless the byte at 0x2f4 is set,
// stores that result at 0x2b4 and sets the byte, then returns the record at 0x2b4. guess: a cached
// matrix. The class, structure and method names are invented; the offsets and the addresses are the
// binary's.

struct UnkType_109c4110_Matrix
{
    float unk_00[16];
};

class UnkType_109c4110
{
public:
    UnkType_109c4110_Matrix Unk_109c4110();
    UnkType_109c4110_Matrix Unk_1092bcd0();

private:
    unsigned char unk_00[0x2b4];
    UnkType_109c4110_Matrix unk_2b4;
    unsigned char unk_2f4;
};

// UnkType_109c4110::Unk_109c4110
UnkType_109c4110_Matrix UnkType_109c4110::Unk_109c4110()
{
    if ( GUnk_11232794 )
    {
        return Unk_1092bcd0();
    }
    if ( !unk_2f4 )
    {
        unk_2b4 = Unk_1092bcd0();
        unk_2f4 = 1;
    }
    return unk_2b4;
}
