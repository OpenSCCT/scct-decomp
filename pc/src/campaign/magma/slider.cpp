// slider.cpp -- functions at file offsets 0x4342f0 to 0x45fca0.

#include "magma_globals.h"

// Thiscall at VA 0x10d342f0: stores at offset 4 the result of the method at VA 0x10d65530 of the
// object the global at VA 0x11317bf8 points to, called with its argument. All names are invented.

class UnkType_10d342f0
{
public:
    void Unk_10d342f0(int Value);

private:
    int unk_00;
    int unk_04;
};

// UnkType_10d342f0::Unk_10d342f0
void UnkType_10d342f0::Unk_10d342f0(int Value)
{
    unk_04 = GUnk_11317bf8->Unk_10d65530(Value);
}

// Method at VA 0x10d5fc50: calls the method at VA 0x10d5f5f0 with the float at 0x8c plus one,
// limited to the integer at 0x88. The class, member and method names are invented; the offsets and
// the address are the binary's.

class UnkType_10d5fc50
{
public:
    void Unk_10d5f5f0(float Value);
    void Unk_10d5fc50();

private:
    char unk_0[0x88];
    int unk_88;
    float unk_8c;
};

// UnkType_10d5fc50::Unk_10d5fc50
void UnkType_10d5fc50::Unk_10d5fc50()
{
    float Value = unk_8c + 1.0f;
    float Limit = (float)unk_88;

    Unk_10d5f5f0(Value < Limit ? Value : Limit);
}

// Method at VA 0x10d5fca0: calls the method at VA 0x10d5f5f0 with the float at 0x8c less one, at
// least the integer at 0x84. The class, member and method names are invented; the offsets and the
// address are the binary's.

class UnkType_10d5fca0
{
public:
    void Unk_10d5f5f0(float Value);
    void Unk_10d5fca0();

private:
    char unk_0[0x84];
    int unk_84;
    int unk_88;
    float unk_8c;
};

// UnkType_10d5fca0::Unk_10d5fca0
void UnkType_10d5fca0::Unk_10d5fca0()
{
    float Value = unk_8c - 1.0f;
    float Limit = (float)unk_84;

    Unk_10d5f5f0(Value > Limit ? Value : Limit);
}
