// hk_import_collections.cpp -- functions at file offsets 0x57f610 to 0x586b60.

#include "havok_globals.h"

// Constructor at VA 0x10e7f610: runs the base class constructor at VA 0x10e809c0, installs this
// class's vtable (VA 0x1114ef3c), constructs the empty array at 0xe4, calls the base method at VA
// 0x10e80900, stores its argument at 0xe0, counts the instance in the global at VA 0x111cf4cc and
// clears the member at 0xf0. The class names are invented; the addresses are the binary's.

class UnkType_10e7f610_10e809c0
{
public:
    UnkType_10e7f610_10e809c0();

    virtual void VirtualSlot0();

    void Unk_10e80900();

private:
    int unk_04[0xdc / 4];
};

struct UnkType_10e7f610_Array
{
    // UnkType_10e7f610_Array::UnkType_10e7f610_Array
    UnkType_10e7f610_Array()
        : unk_00(0), unk_04(0), unk_08(0x80000000)
    {
    }

    void* unk_00;
    int unk_04;
    unsigned int unk_08;
};

class UnkType_10e7f610 : public UnkType_10e7f610_10e809c0
{
public:
    UnkType_10e7f610(int Value);

private:
    int unk_e0;
    UnkType_10e7f610_Array unk_e4;
    int unk_f0;
};

// UnkType_10e7f610::UnkType_10e7f610
UnkType_10e7f610::UnkType_10e7f610(int Value)
{
    Unk_10e80900();
    unk_e0 = Value;
    GUnk_111cf4cc++;
    unk_f0 = 0;
}

// Constructor at VA 0x10e80130: runs the base class constructor at VA 0x10e809c0, installs this
// class's vtable (VA 0x1114efcc), constructs the empty arrays at 0x104 and 0x110, calls the base
// method at VA 0x10e80900, stores its argument at 0xe0 and counts the instance in the global at VA
// 0x111cf4d0. The class names are invented; the addresses are the binary's.

class UnkType_10e80130_10e809c0
{
public:
    UnkType_10e80130_10e809c0();

    virtual void VirtualSlot0();

    void Unk_10e80900();

private:
    int unk_04[0xdc / 4];
};

struct UnkType_10e80130_Array
{
    // UnkType_10e80130_Array::UnkType_10e80130_Array
    UnkType_10e80130_Array()
        : unk_00(0), unk_04(0), unk_08(0x80000000)
    {
    }

    void* unk_00;
    int unk_04;
    unsigned int unk_08;
};

class UnkType_10e80130 : public UnkType_10e80130_10e809c0
{
public:
    UnkType_10e80130(int Value);

private:
    int unk_e0;
    int unk_e4[0x20 / 4];
    UnkType_10e80130_Array unk_104;
    UnkType_10e80130_Array unk_110;
};

// UnkType_10e80130::UnkType_10e80130
UnkType_10e80130::UnkType_10e80130(int Value)
{
    Unk_10e80900();
    unk_e0 = Value;
    GUnk_111cf4d0++;
}

// Constructor at VA 0x10e84bc0: runs the base class constructor at VA 0x10e809c0, installs this
// class's vtable (VA 0x1114f950), calls the base method at VA 0x10e80900, stores its argument at
// 0xe0, clears the members at 0xe4-0xf4 and 0x140 and counts the instance in the global at VA
// 0x111cf4e8. The class names are invented; the addresses are the binary's.

class UnkType_10e84bc0_10e809c0
{
public:
    UnkType_10e84bc0_10e809c0();

    virtual void VirtualSlot0();

    void Unk_10e80900();

private:
    int unk_04[0xdc / 4];
};

class UnkType_10e84bc0 : public UnkType_10e84bc0_10e809c0
{
public:
    UnkType_10e84bc0(int Value);

private:
    int unk_e0;
    int unk_e4;
    int unk_e8;
    int unk_ec;
    int unk_f0;
    int unk_f4;
    int unk_f8[0x48 / 4];
    int unk_140;
};

// UnkType_10e84bc0::UnkType_10e84bc0
UnkType_10e84bc0::UnkType_10e84bc0(int Value)
{
    Unk_10e80900();
    unk_e0 = Value;
    unk_e4 = 0;
    unk_e8 = 0;
    unk_ec = 0;
    unk_f0 = 0;
    unk_f4 = 0;
    unk_140 = 0;
    GUnk_111cf4e8++;
}

// Constructor at VA 0x10e86b60: runs the base class constructor at VA 0x10e809c0, installs this
// class's vtable (VA 0x1114fba8), constructs the empty array at 0xe4, calls the base method at VA
// 0x10e80900, stores its argument at 0xe0, counts the instance in the global at VA 0x111cf4fc,
// clears the members at 0xf0-0xf5, passes the global object at VA 0x111cf450 to the method at VA
// 0x10ab7680 of the member at 0x100 and clears the member at 0x140. The class names are invented;
// the addresses are the binary's.

class UnkType_10e86b60_10e809c0
{
public:
    UnkType_10e86b60_10e809c0();

    virtual void VirtualSlot0();

    void Unk_10e80900();

private:
    int unk_04[0xdc / 4];
};

struct UnkType_10e86b60_Array
{
    // UnkType_10e86b60_Array::UnkType_10e86b60_Array
    UnkType_10e86b60_Array()
        : unk_00(0), unk_04(0), unk_08(0x80000000)
    {
    }

    void* unk_00;
    int unk_04;
    unsigned int unk_08;
};

class UnkType_10e86b60_100
{
public:
    void Unk_10ab7680(const UnkType_111cf450& Other);

private:
    int unk_00[0x40 / 4];
};

class UnkType_10e86b60 : public UnkType_10e86b60_10e809c0
{
public:
    UnkType_10e86b60(int Value);

private:
    int unk_e0;
    UnkType_10e86b60_Array unk_e4;
    int unk_f0;
    char unk_f4;
    char unk_f5;
    char unk_f6[2];
    int unk_f8[2];
    UnkType_10e86b60_100 unk_100;
    int unk_140;
};

// UnkType_10e86b60::UnkType_10e86b60
UnkType_10e86b60::UnkType_10e86b60(int Value)
{
    Unk_10e80900();
    unk_e0 = Value;
    GUnk_111cf4fc++;
    unk_f0 = 0;
    unk_f4 = 0;
    unk_f5 = 0;
    unk_100.Unk_10ab7680(GUnk_111cf450);
    unk_140 = 0;
}
